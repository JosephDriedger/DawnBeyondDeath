"""
Shared building blocks for the Dawn Beyond Death procedural clips: standing pose,
gait cycle, arm helpers.  All angles in degrees, lengths in cm (rig space).
"""

import math

import animkit as ak
from animkit import (V, Pose, qaxis, qmul_all, lean_fwd, turn_left, roll_left, toes_up,
                     sinw, cosw, smooth, lerp, clamp, remap, keyed)


# ---------------------------------------------------------------------------
# arms
# ---------------------------------------------------------------------------
def arm_dirs(swing_deg=0.0, out=0.10, elbow_deg=15.0, across=0.0):
    """
    Torso-frame upper-arm / forearm directions for a hanging arm.
    swing_deg > 0 swings the arm FORWARD; elbow_deg bends the forearm forward.
    `out` is the lateral component (positive = away from the body).
    across pulls the forearm toward the body centre-line.
    """
    a = math.radians(swing_deg)
    e = math.radians(swing_deg + elbow_deg)
    upper = V(fwd=math.sin(a), left=out, up=-math.cos(a))
    fore = V(fwd=math.sin(e), left=out * 0.6 - across, up=-math.cos(e))
    return upper, fore


def set_arm(pose, side, swing=0.0, out=0.10, elbow=15.0, across=0.0, wrist=ak.QI):
    upper, fore = arm_dirs(swing, out, elbow, across)
    sgn = 1.0 if side == "Left" else -1.0
    upper = (upper[0] * sgn, upper[1], upper[2])
    fore = (fore[0] * sgn, fore[1], fore[2])
    pose.arm(side, upper, fore, wrist)


def set_arm_vec(pose, side, upper, fore, wrist=ak.QI):
    """upper / fore given as V(fwd, out, up) where `out` is away from the body for either side."""
    sgn = 1.0 if side == "Left" else -1.0
    pose.arm(side, (upper[0] * sgn, upper[1], upper[2]), (fore[0] * sgn, fore[1], fore[2]), wrist)


# ---------------------------------------------------------------------------
# standing base
# ---------------------------------------------------------------------------
def stand(rig, hips_drop=0.0, hips_shift=(0.0, 0.0), pelvis=(0.0, 0.0, 0.0),
          foot_spread=0.0, foot_fwd=(0.0, 0.0)):
    """
    Feet planted at their reference positions; hips lowered by hips_drop (cm) and shifted
    by (left, fwd).  pelvis = (pitch, roll, yaw) degrees.  Returns a Pose with the legs
    solved (spine / arms left for the caller).
    """
    p = Pose(rig)
    p.offset = (hips_shift[0], hips_shift[1], -hips_drop)
    p.absolute(rig.root, qmul_all(turn_left(pelvis[2]), roll_left(pelvis[1]), lean_fwd(pelvis[0])))
    return p


def plant_feet(pose, left=(0, 0, 0), right=(0, 0, 0), left_pitch=0.0, right_pitch=0.0,
               left_toe=0.0, right_toe=0.0, spread=0.0, left_yaw=0.0, right_yaw=0.0):
    rig = pose.rig
    for side, off, pitch, toe, yaw, sgn in (("Left", left, left_pitch, left_toe, left_yaw, 1.0),
                                              ("Right", right, right_pitch, right_toe, right_yaw, -1.0)):
        ref = rig.ct[side + "Foot"]
        ankle = (ref[0] + off[0] + spread * sgn, ref[1] + off[1], ref[2] + off[2])
        pose.leg_ik(side, ankle, foot_pitch=pitch, toe_pitch=toe, foot_yaw=yaw)


# ---------------------------------------------------------------------------
# gait
# ---------------------------------------------------------------------------
def gait_defaults(**kw):
    g = dict(stride=60.0, lift=9.0, duty=0.6, hip_drop=1.5, bob=1.6, bob_phase=0.05, sway=1.6,
             surge=0.6, lean=3.0, pelvis_yaw=5.0, pelvis_roll=2.5, chest_twist=6.0,
             arm_swing=22.0, elbow=18.0, arm_out=0.10, head_pitch=0.0, head_yaw=0.0,
             foot_out=0.0, toe_off=26.0, heel_strike=14.0, stance_shift=0.0, spine_bend=0.0,
             hips_lean=0.0, arm_asym=0.0, head_bob=0.0, foot_fwd_bias=0.0, wrist=0.0,
             hip_lag=0.0, crouch=0.0)
    g.update(kw)
    return g


def _foot(rig, side, s, g):
    """Ankle target offset (component space) and foot/toe pitch for foot phase s in [0,1)."""
    duty = g["duty"]
    stride = g["stride"]
    if s < duty:
        u = s / duty
        y = stride * (0.5 - u) + g["stance_shift"]
        z = 0.0
        # heel strike -> flat -> toe-off
        if u < 0.18:
            pitch = lerp(g["heel_strike"], 0.0, smooth(u / 0.18))
        elif u < 0.7:
            pitch = 0.0
        else:
            pitch = -g["toe_off"] * smooth((u - 0.7) / 0.3)
        z += max(0.0, -pitch) * 0.22            # heel lifts as the foot rolls onto the toe
    else:
        u = (s - duty) / (1.0 - duty)
        y = stride * (-0.5 + smooth(clamp(u * 1.08))) + g["stance_shift"]
        z = g["lift"] * (math.sin(math.pi * clamp(u ** 0.85)) ** 1.1)
        pitch = lerp(-g["toe_off"], g["heel_strike"], smooth(u)) if u < 0.9 else g["heel_strike"]
        z += max(0.0, -pitch) * 0.22 * (1 - u)
    return y, z, pitch


def gait_pose(rig, phase, g, base=None):
    """One frame of a symmetric walk / run cycle.  phase in [0,1); left foot contacts at 0."""
    P = base or Pose(rig)
    ph = phase % 1.0
    bob = -g["bob"] * cosw(2 * ph - 2 * g["bob_phase"]) * 1.0
    P.offset = (g["sway"] * -sinw(ph),                      # hips shift toward the stance foot
                g["surge"] * cosw(2 * ph - 2 * g["bob_phase"]) + g["hip_lag"],
                -g["hip_drop"] - g["crouch"] + bob * 0.5 + g["bob"] * 0.5)
    yaw = -g["pelvis_yaw"] * cosw(ph)
    roll = g["pelvis_roll"] * sinw(ph)
    P.absolute(rig.root, qmul_all(turn_left(yaw), roll_left(roll), lean_fwd(g["hips_lean"])))

    # spine: lean + counter twist
    P.spine(pitch=g["lean"] + g["spine_bend"], roll=-roll * 1.2 * 0.5 + 0.0,
            yaw=g["chest_twist"] * cosw(ph) - yaw * 0.0)
    P.neck_head(pitch=g["head_pitch"] - g["lean"] * 0.7 + g["head_bob"] * cosw(2 * ph),
                yaw=g["head_yaw"] - (g["chest_twist"] * cosw(ph)) * 0.5 + yaw * 0.6, roll=-roll * 0.6)
    P.shoulders()
    for side, off in (("Left", 0.0), ("Right", 0.5)):
        s = (ph + off) % 1.0
        swing = -g["arm_swing"] * cosw(ph, off) + g["arm_asym"] * (1 if side == "Left" else -1)
        # elbows bend more when the arm swings forward
        elbow = g["elbow"] + max(0.0, swing) * 0.6
        set_arm(P, side, swing=swing, out=g["arm_out"], elbow=elbow)
    # legs
    for side, off, sgn in (("Left", 0.0, 1.0), ("Right", 0.5, -1.0)):
        s = (ph + off) % 1.0
        y, z, pitch = _foot(rig, side, s, g)
        ref = rig.ct[side + "Foot"]
        ankle = (ref[0] + sgn * g["foot_out"], ref[1] + y + g["foot_fwd_bias"], ref[2] + z)
        P.leg_ik(side, ankle, foot_pitch=pitch, toe_pitch=max(0.0, -pitch) * 0.3)
    return P


def cycle_speed(g, period):
    """Natural ground speed (cm/s) of a gait: stance travel divided by stance time."""
    return g["stride"] / (g["duty"] * period)
