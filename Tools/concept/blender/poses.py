"""
Named poses for the concept renders, built with the animation toolkit (Tools/anim) so the same math that will
drive the in-game animation drives these.  Every function takes the animkit Rig and returns a Pose.

    ak, cm = animkit()
    rig = ak.get_rig("Auren")
    apply_pose(arm, poses.rise(rig))

Angles in degrees; torso-frame arm vectors are V(fwd, out, up) with `out` = away from the body for either arm.
"""
import math


def _mods():
    import animkit as ak
    import common as cm
    return ak, cm


def _legs_planted(P, cm, left=(0, 0, 0), right=(0, 0, 0), left_pitch=0.0, right_pitch=0.0, spread=0.0):
    cm.plant_feet(P, left=left, right=right, left_pitch=left_pitch, right_pitch=right_pitch, spread=spread)


def stand(rig, arms=0.12, elbow=18, head=(0.0, 0.0), lean=0.0, drop=1.5, shift=0.0, spread=0.0):
    ak, cm = _mods()
    P = cm.stand(rig, hips_drop=drop, hips_shift=(shift, 0.0))
    P.spine(pitch=lean)
    P.neck_head(pitch=head[0], yaw=head[1])
    P.shoulders()
    cm.set_arm(P, "Left", swing=2, out=arms, elbow=elbow)
    cm.set_arm(P, "Right", swing=2, out=arms, elbow=elbow)
    _legs_planted(P, cm, spread=spread)
    return P


def rise(rig):
    """Waking: one knee down, one hand braced on the ground, head lifting toward the light."""
    ak, cm = _mods()
    V = ak.V
    P = ak.Pose(rig)
    P.offset = (0.0, 12.0, -40.0)
    P.absolute(rig.root, ak.qmul_all(ak.turn_left(-6), ak.lean_fwd(32)))
    P.spine(pitch=10, yaw=8)
    P.neck_head(pitch=-34, yaw=-6)
    P.shoulders()
    cm.set_arm_vec(P, "Left", upper=V(fwd=0.35, left=0.30, up=-0.88), fore=V(fwd=0.85, left=0.10, up=-0.55))
    cm.set_arm_vec(P, "Right", upper=V(fwd=0.55, left=0.55, up=-0.75), fore=V(fwd=0.40, left=0.55, up=-0.90))
    ref = rig.ct
    P.leg_ik("Right", (ref["RightFoot"][0], ref["RightFoot"][1] + 34, ref["RightFoot"][2]), foot_pitch=0)
    P.leg_ik("Left", (ref["LeftFoot"][0] + 4, ref["LeftFoot"][1] - 30, ref["LeftFoot"][2] - 2), foot_pitch=-70,
             pole=V(fwd=0.9, left=0.1, up=-0.3))
    return P


def kneel(rig, head_drop=18, hands="lap"):
    """Kneeling upright (prayer / shrine): both knees down, torso straight, head bowed."""
    ak, cm = _mods()
    V = ak.V
    P = ak.Pose(rig)
    P.offset = (0.0, -6.0, -44.0)
    P.absolute(rig.root, ak.lean_fwd(4))
    P.spine(pitch=6)
    P.neck_head(pitch=head_drop)
    P.shoulders()
    if hands == "lap":
        for side in ("Left", "Right"):
            cm.set_arm_vec(P, side, upper=V(fwd=0.25, left=0.22, up=-0.94), fore=V(fwd=0.90, left=-0.25, up=-0.35))
    elif hands == "open":
        for side in ("Left", "Right"):
            cm.set_arm_vec(P, side, upper=V(fwd=0.15, left=0.75, up=-0.35), fore=V(fwd=0.45, left=0.75, up=0.15))
    elif hands == "ground":
        for side in ("Left", "Right"):
            cm.set_arm_vec(P, side, upper=V(fwd=0.65, left=0.45, up=-0.6), fore=V(fwd=0.55, left=0.15, up=-0.82))
    ref = rig.ct
    for side, sgn in (("Left", 1), ("Right", -1)):
        P.leg_ik(side, (ref[side + "Foot"][0], ref[side + "Foot"][1] - 30, ref[side + "Foot"][2] - 2), foot_pitch=-70,
                 pole=V(fwd=0.9, left=0.05 * sgn, up=-0.4))
    return P


def walk(rig, phase=0.25, kind="walk"):
    ak, cm = _mods()
    if kind == "walk":
        g = cm.gait_defaults(stride=58, lift=8, duty=0.62, hip_drop=1.8, bob=1.4, sway=1.4, lean=2.0, arm_swing=14,
                             elbow=16, arm_out=0.14, chest_twist=4.5, pelvis_yaw=4.0, head_pitch=1.5)
    else:
        g = cm.gait_defaults(stride=78, lift=14, duty=0.40, hip_drop=4.0, bob=3.2, bob_phase=0.17, sway=1.0, surge=1.0,
                             lean=9.0, arm_swing=42, elbow=68, arm_out=0.06, chest_twist=9, pelvis_yaw=6, toe_off=32,
                             heel_strike=6, head_pitch=3, hips_lean=3)
    return cm.gait_pose(rig, phase, g)


def reach(rig, height=0.0):
    """Purification / mercy: arms lowered and open, palms up, head lifted."""
    ak, cm = _mods()
    V = ak.V
    P = stand(rig, arms=0.3, head=(-6, 0))
    for side in ("Left", "Right"):
        cm.set_arm_vec(P, side, upper=V(fwd=0.55, left=0.60, up=-0.55 + height), fore=V(fwd=0.85, left=0.35, up=-0.25 + height))
    return P


def raised(rig, spread=0.9):
    """Arms lifted in a wide V - a burst of light (Pulse) or a plea."""
    ak, cm = _mods()
    V = ak.V
    P = stand(rig, head=(-14, 0), lean=-4)
    for side in ("Left", "Right"):
        cm.set_arm_vec(P, side, upper=V(fwd=0.20, left=spread, up=0.55), fore=V(fwd=0.15, left=spread, up=0.85))
    return P


def hunch(rig, sag=14, arms=0.12, head=(20, 0), drop=8.0):
    """The Corrupt's heavy stoop - shoulders forward, arms hanging long."""
    ak, cm = _mods()
    V = ak.V
    P = cm.stand(rig, hips_drop=drop, hips_shift=(0, 4))
    P.spine(pitch=sag)
    P.neck_head(pitch=head[0], yaw=head[1])
    P.shoulders(shrug_l=4, shrug_r=4)
    for side in ("Left", "Right"):
        cm.set_arm_vec(P, side, upper=V(fwd=0.25, left=0.15 + arms, up=-0.95), fore=V(fwd=0.30, left=0.10 + arms, up=-0.92))
    _legs_planted(P, cm, spread=2.0)
    return P


def lurk(rig, sag=38):
    """The Lurker's folded, ready crouch."""
    ak, cm = _mods()
    V = ak.V
    P = cm.stand(rig, hips_drop=26, hips_shift=(0, 12))
    P.absolute(rig.root, ak.lean_fwd(20))
    P.spine(pitch=sag)
    P.neck_head(pitch=-30)
    P.shoulders()
    for side in ("Left", "Right"):
        cm.set_arm_vec(P, side, upper=V(fwd=0.55, left=0.35, up=-0.7), fore=V(fwd=0.5, left=0.25, up=-0.82))
    ref = rig.ct
    for side, sgn in (("Left", 1), ("Right", -1)):
        P.leg_ik(side, (ref[side + "Foot"][0] + sgn * 8, ref[side + "Foot"][1] + 4, ref[side + "Foot"][2]),
                 pole=V(fwd=1.0, left=0.35 * sgn, up=0.05))
    return P


def stand_tall(rig, arms=0.03, head=(-6, 0)):
    """Soren: upright, certain, weight even, hands at his sides."""
    return stand(rig, arms=arms, elbow=8, head=head, lean=-2, drop=0.5)
