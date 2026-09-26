"""
Lurker - a starved, faceless, fully consumed angel.  Folded low, too long in the limb, quick and wrong.
Same asset names as the placeholder Mixamo clips so ABP_Lurker and AM_Lurker_Attack keep working.
"""
import math
from collections import OrderedDict

import animkit as ak
from animkit import V, sinw, cosw, smooth, lerp, clamp
import common as cm
import posekit as pk
from posekit import arm, armv, foot, keys, build, BASE, register

DANGLE = armv(V(fwd=0.55, left=0.30, up=-0.72), V(fwd=0.55, left=0.22, up=-0.80))
FOLD = dict(hips=(0, 10, -28), pel=(16, 0, 0), sp=(34, 0, 0), hd=(-26, 0, 0), sh=(6, 6), la=DANGLE, ra=DANGLE,
            lf=foot(x=8, y=8, pitch=0), rf=foot(x=8, y=-2, pitch=0))


def folded():
    p = dict(BASE)
    p.update(FOLD)
    return p


def idle(rig, t, clip):
    """Crouched and quivering, head cocking to listen; a spasm every few seconds."""
    b = sinw(t * 3)
    s = sinw(t)
    spasm = max(0.0, sinw(t * 2, 0.15)) ** 8
    p = folded()
    p["hips"] = (2.0 * s, 10, -28 + 0.8 * b)
    p["sp"] = (34 + 1.5 * b + 3 * spasm, 2 * s, 5 * sinw(t, 0.3))
    p["hd"] = (-26 + 4 * sinw(t * 2, 0.4), 22 * sinw(t, 0.2) + 6 * spasm, 8 * sinw(t * 2, 0.7))
    p["sh"] = (6 + 2 * b + 4 * spasm, 6 + 2 * b + 4 * spasm)
    p["la"] = armv(V(fwd=0.55 + 0.06 * sinw(t * 3, 0.1), left=0.30, up=-0.72), V(fwd=0.55 + 0.1 * spasm, left=0.22, up=-0.80))
    p["ra"] = armv(V(fwd=0.52 - 0.06 * sinw(t * 3, 0.1), left=0.30, up=-0.72), V(fwd=0.55 - 0.1 * spasm, left=0.22, up=-0.80))
    return build(rig, p)


def walk_g():
    """Patrol skulk: deep crouch, long placed steps, arms trailing forward like feelers."""
    return cm.gait_defaults(stride=105, lift=16, duty=0.62, hip_drop=26.0, bob=1.6, sway=2.4, surge=0.6, lean=26.0,
                            pelvis_yaw=8.0, pelvis_roll=3.0, chest_twist=10.0, arm_swing=14, elbow=16, arm_out=0.34,
                            head_pitch=-22.0, toe_off=22, heel_strike=6, spine_bend=6.0, foot_out=6.0, arm_asym=10.0,
                            head_bob=3.0)


def run_g():
    """The lope: nearly on all fours, arms reaching then hauling."""
    return cm.gait_defaults(stride=120, lift=20, duty=0.38, hip_drop=26.0, bob=5.0, bob_phase=0.14, sway=2.0, surge=2.0,
                            lean=36.0, pelvis_yaw=9.0, pelvis_roll=4.0, chest_twist=12.0, arm_swing=58, elbow=30, arm_out=0.30,
                            head_pitch=-30.0, toe_off=30, heel_strike=0, spine_bend=8.0, foot_out=6.0, hips_lean=8.0,
                            head_bob=3.0)


WALK_T, RUN_T = 0.85, 0.58


def _attack():
    """Coil, spring with the arms stretched long, rake left-right on landing, drag back to a crouch."""
    REACH = armv(V(fwd=1.0, left=0.10, up=0.20), V(fwd=1.0, left=0.05, up=0.15))
    RAKE_L = armv(V(fwd=0.85, left=0.75, up=-0.1), V(fwd=0.7, left=0.85, up=-0.05))
    RAKE_R = armv(V(fwd=0.85, left=0.35, up=-0.2), V(fwd=0.9, left=0.05, up=-0.2))
    BACK = armv(V(fwd=-0.6, left=0.35, up=-0.55), V(fwd=-0.55, left=0.30, up=-0.6))
    return keys(folded(), [
        (0.00, dict()),
        (0.14, dict(hips=(0, -6, -38), pel=(22, 0, 0), sp=(46, 0, 0), hd=(-40, 0, 0), la=BACK, ra=BACK,
                    lf=foot(x=8, y=-8, pitch=0), rf=foot(x=8, y=-14, pitch=0))),
        (0.34, dict(hips=(0, 24, -8), pel=(44, 0, 0), sp=(38, 0, 0), hd=(-50, 0, 0), la=REACH, ra=REACH,
                    lf=foot(x=8, y=-26, z=30, pitch=-30), rf=foot(x=8, y=-34, z=26, pitch=-35))),
        (0.52, dict(hips=(0, 26, -34), pel=(28, 0, 0), sp=(38, 0, 12), hd=(-40, -8, 0), la=RAKE_L, ra=RAKE_R,
                    lf=foot(x=8, y=14, z=0, pitch=4), rf=foot(x=8, y=-2, z=0))),
        (0.76, dict(hips=(0, 26, -34), pel=(28, 0, 0), sp=(38, 0, -14), hd=(-40, 8, 0), la=RAKE_R, ra=RAKE_L)),
        (1.40, dict(FOLD)),
    ])


def _hit():
    return keys(folded(), [
        (0.00, dict()),
        (0.10, dict(hips=(0, -8, -20), pel=(-6, 0, 0), sp=(12, 0, 14), hd=(-6, 26, 0), sh=(10, 10),
                    la=armv(V(fwd=0.2, left=0.85, up=0.3), V(fwd=0.3, left=0.8, up=0.5)),
                    ra=armv(V(fwd=0.2, left=0.85, up=0.3), V(fwd=0.3, left=0.8, up=0.5)))),
        (0.35, dict(hips=(0, 0, -24), sp=(26, 0, -8), hd=(-30, -14, 0))),
        (0.90, dict(FOLD)),
    ])


def death(rig, t, clip):
    """Convulses, unfolds, and drops in a heap - the shaking dies with it."""
    T = clip.duration
    s = t * T
    shake = (1 - smooth(clamp((s - 0.4) / 1.6))) * math.sin(s * 70.0)
    kf = keys(folded(), [
        (0.00, dict()),
        (0.40, dict(hips=(0, -2, -22), sp=(22, 0, 8), hd=(-10, 20, 8), sh=(10, 10),
                    la=armv(V(fwd=0.3, left=0.8, up=0.3), V(fwd=0.4, left=0.7, up=0.5)),
                    ra=armv(V(fwd=0.3, left=0.8, up=0.3), V(fwd=0.4, left=0.7, up=0.5)))),
        (1.30, dict(hips=(0, 8, -48), pel=(30, 0, 0), sp=(30, 0, -10), hd=(10, -20, 0),
                    lf=foot(x=8, y=-20, z=-2, pitch=-60), rf=foot(x=8, y=-24, z=-2, pitch=-60))),
        (2.10, dict(hips=(0, 14, -58), pel=(70, 0, 0), sp=(20, 0, 0), hd=(0, 30, 0),
                    la=armv(V(fwd=0.9, left=0.5, up=-0.2), V(fwd=0.9, left=0.5, up=-0.2)),
                    ra=armv(V(fwd=0.6, left=0.7, up=-0.1), V(fwd=0.6, left=0.7, up=-0.1)),
                    lf=foot(x=8, y=-50, z=-4, pitch=-78), rf=foot(x=8, y=-60, z=-4, pitch=-78))),
        (2.967, dict(hips=(0, 10, -62), pel=(90, 0, 0), sp=(2, 0, 0), hd=(0, 34, 0),
                     lf=foot(x=8, y=-92, z=-6, pitch=-80), rf=foot(x=8, y=-92, z=-6, pitch=-80))),
    ])
    p = kf(s)
    p["sp"] = (p["sp"][0], p["sp"][1] + 3 * shake, p["sp"][2] + 5 * shake)
    p["hd"] = (p["hd"][0] + 4 * shake, p["hd"][1], p["hd"][2] + 6 * shake)
    return build(rig, p)


def build_table():
    T = OrderedDict()
    register(T, "idle", "Lurker_Idle", idle, 3.0, loop=True, keyed=False)
    register(T, "walk", "Lurker_Walking", lambda r, t, c: cm.gait_pose(r, t, walk_g()), WALK_T, loop=True, keyed=False,
             speed=cm.cycle_speed(walk_g(), WALK_T))
    register(T, "run", "Lurker_Running", lambda r, t, c: cm.gait_pose(r, t, run_g()), RUN_T, loop=True, keyed=False,
             speed=cm.cycle_speed(run_g(), RUN_T))
    register(T, "attack", "Lurker_Attack", _attack, 1.40, events=[(0.30, "Lunge"), (0.52, "Strike")])
    register(T, "hit", "Lurker_Hit", _hit, 0.90)
    register(T, "death", "Lurker_Death", death, 2.967, keyed=False, events=[(1.9, "BodyDown")])
    return T
