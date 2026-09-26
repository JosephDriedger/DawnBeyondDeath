"""
Corrupt - a fallen angel still carrying a remnant of light.  Heavy, hunched, dragging; the stoop eases when it is restored.
Replaces the placeholder Mixamo clips in place (same asset names) and adds the kneel / purify pair used for restoration.
"""
import math
from collections import OrderedDict

import animkit as ak
from animkit import V, sinw, cosw, smooth, lerp, clamp
import common as cm
import posekit as pk
from posekit import arm, armv, foot, keys, build, BASE, register

HANG = armv(V(fwd=0.22, left=0.18, up=-0.95), V(fwd=0.30, left=0.12, up=-0.92))        # arms hanging long and forward
STOOP = dict(hips=(0, 4, -8), pel=(4, 0, 0), sp=(16, 0, 0), hd=(16, 0, 0), sh=(3, 3), la=HANG, ra=HANG)


def stooped():
    p = dict(BASE)
    p.update(STOOP)
    return p


# ---------------------------------------------------------------------------
# locomotion
# ---------------------------------------------------------------------------
def idle(rig, t, clip):
    b = sinw(t * 2)
    s = sinw(t)
    p = stooped()
    p["hips"] = (1.4 * s, 4, -8 + 0.5 * b)
    p["pel"] = (4, 1.5 * s, 2 * sinw(t, 0.2))
    p["sp"] = (16 + 1.5 * b, -1.5 * s, 3 * sinw(t, 0.3))
    p["hd"] = (16 + 4 * sinw(t, 0.15), 8 * sinw(t, 0.6), 3 * sinw(t, 0.35))
    p["sh"] = (3 + 1.5 * b, 3 + 1.5 * b)
    swing = 3 + 2 * sinw(t, 0.3)
    p["la"] = armv(V(fwd=0.22 + 0.03 * sinw(t, 0.2), left=0.18, up=-0.95), V(fwd=0.30 + 0.05 * sinw(t, 0.5), left=0.12, up=-0.92))
    p["ra"] = armv(V(fwd=0.20 - 0.03 * sinw(t, 0.2), left=0.18, up=-0.95), V(fwd=0.28 - 0.05 * sinw(t, 0.5), left=0.12, up=-0.92))
    p["lf"] = foot(x=3, y=0)
    p["rf"] = foot(x=3, y=-3)
    return build(rig, p)


def walk_g():
    return cm.gait_defaults(stride=88, lift=9, duty=0.66, hip_drop=9.0, bob=2.2, sway=3.4, surge=0.4, lean=13.0,
                            pelvis_yaw=6.0, pelvis_roll=4.0, chest_twist=7.0, arm_swing=10, elbow=18, arm_out=0.20,
                            head_pitch=15.0, toe_off=14, heel_strike=10, spine_bend=2.0, foot_out=4.0,
                            arm_asym=3.0, head_bob=1.5)


def run_g():
    return cm.gait_defaults(stride=98, lift=13, duty=0.50, hip_drop=13.0, bob=4.2, bob_phase=0.14, sway=3.0, surge=1.2,
                            lean=22.0, pelvis_yaw=7.0, pelvis_roll=4.5, chest_twist=9.0, arm_swing=34, elbow=34, arm_out=0.20,
                            head_pitch=14.0, toe_off=20, heel_strike=8, spine_bend=3.0, foot_out=4.0, arm_asym=4.0,
                            head_bob=2.0, hips_lean=4.0)


WALK_T, RUN_T = 0.90, 0.65


# ---------------------------------------------------------------------------
# combat
# ---------------------------------------------------------------------------
def _attack():
    """Two fists hauled overhead, then a slam that drives the whole weight down."""
    UP = armv(V(fwd=-0.25, left=0.40, up=0.90), V(fwd=0.20, left=0.15, up=0.95))
    DOWN = armv(V(fwd=0.75, left=0.15, up=-0.65), V(fwd=1.0, left=0.05, up=-0.30))
    s = stooped()
    return keys(s, [
        (0.00, dict()),
        (0.42, dict(hips=(0, -4, -3), pel=(-6, 0, 0), sp=(-14, 0, 0), hd=(-6, 0, 0), la=UP, ra=UP, sh=(6, 6),
                    lf=foot(y=-6), rf=foot(y=-10))),
        (0.56, dict(hips=(0, 12, -22), pel=(16, 0, 0), sp=(34, 0, 0), hd=(16, 0, 0), la=DOWN, ra=DOWN,
                    lf=foot(y=20), rf=foot(y=-8, pitch=-8))),
        (0.72, dict(hips=(0, 12, -22), sp=(36, 0, 0))),
        (1.033, dict(STOOP, lf=foot(), rf=foot())),
    ])


def _hit():
    return keys(stooped(), [
        (0.00, dict()),
        (0.12, dict(hips=(0, -8, -6), pel=(-8, 0, 0), sp=(-8, 0, 6), hd=(-14, 12, 0), sh=(8, 8),
                    la=armv(V(fwd=0.5, left=0.55, up=0.05), V(fwd=0.5, left=0.35, up=0.35)),
                    ra=armv(V(fwd=0.4, left=0.45, up=-0.3), V(fwd=0.5, left=0.15, up=-0.1)),
                    lf=foot(y=-8), rf=foot(y=-6))),
        (0.40, dict(hips=(0, -5, -9), sp=(6, 0, 4), hd=(6, 10, 0))),
        (0.70, dict(hips=(0, 2, -9), sp=(18, 0, -3), hd=(18, -6, 0))),
        (1.00, dict(STOOP, lf=foot(), rf=foot())),
    ])


PRONE = dict(hips=(0, -2, -62), pel=(90, 0, 0), sp=(2, 0, 0), hd=(-4, 40, 0),
             la=armv(V(fwd=0.0, left=1.0, up=0.15), V(fwd=0.0, left=1.0, up=0.15)),
             ra=armv(V(fwd=0.2, left=1.0, up=-0.1), V(fwd=0.5, left=0.9, up=-0.1)),
             lf=foot(x=6, y=-92, z=-6, pitch=-80), rf=foot(x=6, y=-92, z=-6, pitch=-80))
KNEEL_C = dict(hips=(0, 2, -50), pel=(8, 0, 0), sp=(18, 0, 0), hd=(26, 0, 0), sh=(4, 4),
               la=armv(V(fwd=0.35, left=0.22, up=-0.92), V(fwd=0.45, left=0.10, up=-0.88)),
               ra=armv(V(fwd=0.35, left=0.22, up=-0.92), V(fwd=0.45, left=0.10, up=-0.88)),
               lf=foot(y=-36, z=-2, pitch=-70), rf=foot(y=-36, z=-2, pitch=-70))


def _death():
    return keys(stooped(), [
        (0.00, dict()),
        (0.50, dict(hips=(0, -6, -8), pel=(-4, 0, 0), sp=(2, 0, 0), hd=(-10, 6, 0), sh=(8, 8),
                    la=armv(V(fwd=0.5, left=0.55, up=0.15), V(fwd=0.5, left=0.4, up=0.3)),
                    ra=armv(V(fwd=0.5, left=0.55, up=0.15), V(fwd=0.5, left=0.4, up=0.3)))),
        (1.30, dict(hips=(0, 0, -30), pel=(6, 0, 0), sp=(14, 0, 0), hd=(20, 0, 0),
                    lf=foot(y=-18, z=-1, pitch=-45), rf=foot(y=-12, z=-1, pitch=-30))),
        (1.90, dict(KNEEL_C)),
        (2.50, dict(KNEEL_C, hips=(0, 4, -50), sp=(22, 0, 0), hd=(30, 4, 0))),
        (3.10, dict(hips=(0, 10, -52), pel=(48, 0, 0), sp=(12, 0, 0), hd=(8, 20, 0),
                    la=armv(V(fwd=0.9, left=0.35, up=-0.3), V(fwd=0.9, left=0.35, up=-0.3)),
                    ra=armv(V(fwd=0.9, left=0.35, up=-0.3), V(fwd=0.9, left=0.35, up=-0.3)),
                    lf=foot(y=-46, z=-2, pitch=-75), rf=foot(y=-46, z=-2, pitch=-75))),
        (3.667, dict(PRONE)),
    ])


# ---------------------------------------------------------------------------
# restoration
# ---------------------------------------------------------------------------
def kneel_loop(rig, t, clip):
    b = sinw(t)
    p = dict(BASE)
    p.update(KNEEL_C)
    p["hips"] = (0, 2, -50 + 0.5 * b)
    p["sp"] = (18 + 1.2 * b, 0.8 * sinw(t, 0.25), 0)
    p["hd"] = (26 + 2 * sinw(t, 0.1), 3 * sinw(t, 0.3), 0)
    p["sh"] = (4 + 1.5 * b, 4 + 1.5 * b)
    return build(rig, p)


def _purify():
    """The light takes hold: head comes up, the stoop lifts, arms open, and the Corrupt rises whole."""
    OPEN = armv(V(fwd=0.55, left=0.62, up=-0.55), V(fwd=0.85, left=0.35, up=-0.25))
    up = dict(hips=(0, 0, -1.5), pel=(0, 0, 0), sp=(-2, 0, 0), hd=(-8, 0, 0), sh=(0, 0), la=OPEN, ra=OPEN,
              lf=foot(x=2), rf=foot(x=2))
    return keys(BASE, [
        (0.00, dict(KNEEL_C)),
        (0.80, dict(KNEEL_C, hd=(10, 0, 0), sp=(10, 0, 0))),
        (1.60, dict(KNEEL_C, hips=(0, 4, -46), hd=(-16, 0, 0), sp=(2, 0, 0), sh=(0, 0), la=armv(V(fwd=0.5, left=0.4, up=-0.75), V(fwd=0.7, left=0.2, up=-0.5)),
                    ra=armv(V(fwd=0.5, left=0.4, up=-0.75), V(fwd=0.7, left=0.2, up=-0.5)))),
        (2.60, dict(hips=(0, 8, -30), pel=(10, 0, 0), sp=(6, 0, 0), hd=(-18, 0, 0), sh=(0, 0),
                    lf=foot(x=-2, y=-20, z=-1, pitch=-50), rf=foot(y=30, z=0, pitch=0), la=OPEN, ra=OPEN)),
        (3.40, dict(up, hd=(-14, 0, 0))),
        (4.20, dict(up, hd=(-10, 0, 0), la=armv(V(fwd=0.3, left=0.32, up=-0.9), V(fwd=0.5, left=0.2, up=-0.75)),
                    ra=armv(V(fwd=0.3, left=0.32, up=-0.9), V(fwd=0.5, left=0.2, up=-0.75)))),
    ])


# ---------------------------------------------------------------------------
def build_table():
    T = OrderedDict()
    register(T, "idle", "Corrupt_Idle", idle, 4.0, loop=True, keyed=False)
    register(T, "walk", "Corrupt_Walking", lambda r, t, c: cm.gait_pose(r, t, walk_g()), WALK_T, loop=True, keyed=False,
             speed=cm.cycle_speed(walk_g(), WALK_T))
    register(T, "run", "Corrupt_Running", lambda r, t, c: cm.gait_pose(r, t, run_g()), RUN_T, loop=True, keyed=False,
             speed=cm.cycle_speed(run_g(), RUN_T))
    register(T, "attack", "Corrupt_Attack", _attack, 1.033, events=[(0.56, "Strike")])
    register(T, "hit", "Corrupt_HIt", _hit, 1.0)
    register(T, "death", "Corrupt_Death", _death, 3.667, events=[(1.9, "Kneel"), (3.4, "BodyDown")])
    register(T, "kneel_loop", "Corrupt_Kneel_Loop", kneel_loop, 4.0, loop=True, keyed=False)
    register(T, "purify", "Corrupt_Purify", _purify, 4.2, events=[(1.6, "LightRises"), (3.4, "Standing")])
    return T
