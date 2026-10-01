"""
Soren - The Hollow.  Upright, certain, unhurried.  He never rushes; when he moves it is because he has decided to.
Soren had no animations before this file; every clip is a new asset under /Game/Characters/Soren/Animations.
"""
import math
from collections import OrderedDict

import animkit as ak
from animkit import V, sinw, cosw, smooth, lerp, clamp
import common as cm
import posekit as pk
from posekit import arm, armv, foot, keys, build, BASE, register

# hands clasped behind the back
BEHIND = armv(V(fwd=-0.30, left=0.12, up=-0.94), V(fwd=-0.70, left=-0.55, up=-0.45))
POISE = dict(hips=(0, 0, -0.8), pel=(0, 0, 0), sp=(-3, 0, 0), hd=(-3, 0, 0), sh=(0, 0), la=BEHIND, ra=BEHIND,
             lf=foot(x=1), rf=foot(x=1))


def poised():
    p = dict(BASE)
    p.update(POISE)
    return p


def idle(rig, t, clip):
    b = sinw(t * 2)
    s = sinw(t)
    p = poised()
    p["hips"] = (0.6 * s, 0, -0.8 + 0.2 * b)
    p["pel"] = (0, 0.8 * s, 1.0 * sinw(t, 0.25))
    p["sp"] = (-3 + 0.5 * b, -0.6 * s, 1.5 * sinw(t, 0.25))
    p["hd"] = (-3 + 1.0 * sinw(t, 0.1), 6 * sinw(t, 0.05), 2.0 * sinw(t, 0.4))
    p["sh"] = (0.6 * b, 0.6 * b)
    return build(rig, p)


def watch(rig, t, clip):
    """Arms folded, head slightly lowered - how he stands on a ridge and watches Auren pass."""
    FOLDED = armv(V(fwd=0.55, left=-0.05, up=-0.85), V(fwd=0.45, left=-0.85, up=0.05))
    b = sinw(t * 2)
    p = poised()
    p["la"] = FOLDED
    p["ra"] = armv(V(fwd=0.55, left=-0.05, up=-0.85), V(fwd=0.40, left=-0.85, up=0.10))
    p["hd"] = (4 + 0.8 * b, -6 + 4 * sinw(t, 0.2), 1.5)
    p["sp"] = (0.5 + 0.5 * b, 0, 0)
    p["hips"] = (-1.0 * sinw(t), 0, -0.8)
    p["pel"] = (0, 0, 2.0)
    return build(rig, p)


def walk_g():
    return cm.gait_defaults(stride=76, lift=8, duty=0.60, hip_drop=1.8, bob=1.2, sway=1.0, surge=0.3, lean=0.5,
                            pelvis_yaw=3.5, pelvis_roll=1.5, chest_twist=2.5, arm_swing=6, elbow=10, arm_out=0.08,
                            head_pitch=-2.0, toe_off=20, heel_strike=12, arm_asym=0.0)


def run_g():
    return cm.gait_defaults(stride=100, lift=17, duty=0.42, hip_drop=4.0, bob=2.8, bob_phase=0.16, sway=0.9, surge=0.9,
                            lean=10.0, arm_swing=34, elbow=60, arm_out=0.05, chest_twist=8, pelvis_yaw=6, toe_off=30,
                            heel_strike=6, head_pitch=2, hips_lean=3)


WALK_T, RUN_T = 0.63, 0.68


def walk_pose(rig, t, clip):
    """Walk with the hands kept clasped behind him (arms overridden after the gait solve)."""
    P = cm.gait_pose(rig, t, walk_g())
    b = 1.0
    cm.set_arm_vec(P, "Left", tuple(BEHIND[0:3]), tuple(BEHIND[3:6]))
    cm.set_arm_vec(P, "Right", tuple(BEHIND[0:3]), tuple(BEHIND[3:6]))
    return P


def _strike():
    """One clean diagonal cut with the right hand, a single step in behind it."""
    return keys(poised(), [
        (0.00, dict()),
        (0.24, dict(hips=(0, -2, -6), pel=(2, 0, -20), sp=(4, 0, -22), hd=(0, 14, 0),
                    ra=armv(V(fwd=-0.2, left=0.85, up=0.55), V(fwd=0.05, left=0.6, up=0.8)),
                    la=armv(V(fwd=0.4, left=0.15, up=-0.85), V(fwd=0.75, left=-0.3, up=-0.5)),
                    lf=foot(y=4), rf=foot(y=-10, yaw=-12))),
        (0.36, dict(hips=(0, 10, -9), pel=(6, 0, 24), sp=(10, 0, 30), hd=(4, -18, 0),
                    ra=armv(V(fwd=0.95, left=-0.15, up=-0.35), V(fwd=1.0, left=-0.2, up=-0.2)),
                    la=armv(V(fwd=-0.4, left=0.7, up=-0.55), V(fwd=-0.3, left=0.6, up=-0.7)),
                    lf=foot(y=26), rf=foot(y=-12, yaw=-16, pitch=-16))),
        (0.55, dict(hips=(0, 10, -9), sp=(10, 0, 26))),
        (0.90, dict(POISE, lf=foot(x=1), rf=foot(x=1))),
    ])


def _wrath():
    """Draws the dark in with his arms low, then flings it outward: an area burst."""
    LOW = armv(V(fwd=0.15, left=0.65, up=-0.7), V(fwd=0.25, left=0.55, up=-0.75))
    HIGH = armv(V(fwd=0.1, left=0.55, up=0.8), V(fwd=0.05, left=0.25, up=1.0))
    OUT = armv(V(fwd=0.2, left=1.0, up=0.05), V(fwd=0.1, left=1.0, up=0.1))
    return keys(poised(), [
        (0.00, dict()),
        (0.55, dict(hips=(0, 0, -14), pel=(6, 0, 0), sp=(12, 0, 0), hd=(10, 0, 0), la=LOW, ra=LOW,
                    lf=foot(x=6), rf=foot(x=6))),
        (1.20, dict(hips=(0, -2, 2), pel=(-6, 0, 0), sp=(-14, 0, 0), hd=(-22, 0, 0), la=HIGH, ra=HIGH,
                    lf=foot(x=6, z=4, pitch=-24, toe=14), rf=foot(x=6, z=4, pitch=-24, toe=14))),
        (1.42, dict(hips=(0, 4, -8), pel=(8, 0, 0), sp=(16, 0, 0), hd=(-6, 0, 0), la=OUT, ra=OUT,
                    lf=foot(x=8, z=0), rf=foot(x=8, z=0))),
        (1.90, dict(hips=(0, 3, -7), sp=(12, 0, 0), la=OUT, ra=OUT)),
        (2.40, dict(POISE, lf=foot(x=1), rf=foot(x=1))),
    ])


def _finishing():
    """The scripted loss: he steps over the fallen Auren, lifts one hand, and lets it fall - no triumph in it."""
    HAND_UP = armv(V(fwd=0.55, left=0.2, up=0.75), V(fwd=0.9, left=0.05, up=0.4))
    HAND_DOWN = armv(V(fwd=0.75, left=0.1, up=-0.65), V(fwd=1.0, left=0.05, up=-0.2))
    return keys(poised(), [
        (0.00, dict()),
        (0.90, dict(hips=(0, 8, -2), sp=(-2, 0, 0), hd=(6, 0, 0), lf=foot(y=18), rf=foot(y=-6))),
        (1.70, dict(hips=(0, 12, -3), sp=(-6, 0, 0), hd=(-6, 0, 0), ra=HAND_UP, la=BEHIND, lf=foot(y=22), rf=foot(y=-4))),
        (2.30, dict(hips=(0, 12, -3), sp=(-8, 0, 0), hd=(-10, 0, 0), ra=HAND_UP)),
        (2.75, dict(hips=(0, 12, -14), pel=(4, 0, 0), sp=(12, 0, 0), hd=(14, 0, 0), ra=HAND_DOWN)),
        (3.50, dict(hips=(0, 12, -8), sp=(6, 0, 0), hd=(22, 0, 0), ra=armv(V(fwd=0.3, left=0.15, up=-0.95), V(fwd=0.4, left=0.1, up=-0.9)))),
    ])


KNEEL_S = dict(hips=(0, -4, -46), pel=(2, 0, 0), sp=(6, 0, 0), hd=(6, 0, 0), sh=(0, 0),
               la=armv(V(fwd=0.25, left=0.22, up=-0.94), V(fwd=0.85, left=-0.2, up=-0.4)),
               ra=armv(V(fwd=0.25, left=0.22, up=-0.94), V(fwd=0.85, left=-0.2, up=-0.4)),
               lf=foot(y=-30, z=-2, pitch=-70), rf=foot(y=-30, z=-2, pitch=-70))


def _kneel():
    """The Passing: the Hollow kneels to the dawn."""
    return keys(poised(), [
        (0.00, dict()),
        (0.80, dict(hips=(0, -2, -14), sp=(6, 0, 0), hd=(4, 0, 0), lf=foot(y=4), rf=foot(y=-6))),
        (1.80, dict(hips=(0, -4, -34), sp=(8, 0, 0), hd=(4, 0, 0),
                    la=armv(V(fwd=0.2, left=0.3, up=-0.9), V(fwd=0.5, left=0.1, up=-0.6)),
                    ra=armv(V(fwd=0.2, left=0.3, up=-0.9), V(fwd=0.5, left=0.1, up=-0.6)),
                    lf=foot(y=-6, z=0, pitch=-30), rf=foot(y=-26, z=-2, pitch=-70))),
        (2.60, dict(KNEEL_S, hd=(-14, 0, 0))),
    ])


def kneel_loop(rig, t, clip):
    b = sinw(t)
    p = dict(BASE)
    p.update(KNEEL_S)
    p["hips"] = (0, -4, -46 + 0.3 * b)
    p["sp"] = (4 + 0.6 * b, 0, 0)
    p["hd"] = (-14 + 1.2 * sinw(t, 0.1), 2 * sinw(t, 0.3), 0)
    return build(rig, p)


# ---------------------------------------------------------------------------
# the memories (SOREN.md): Soren as he was - open, warm, still upright
# ---------------------------------------------------------------------------
_BELLY = armv(V(fwd=0.30, left=0.10, up=-0.90), V(fwd=0.60, left=-0.75, up=-0.20))


def _laugh():
    """Head thrown back, a hand to his belly, shoulders shaking - the only time he is not composed."""
    ks = [(0.00, dict()),
          (0.30, dict(hips=(0, 0, -2.2), sp=(-6, 0, 0), hd=(-15, 0, 0), ra=_BELLY, la=_BELLY, sh=(2, 2)))]
    t = 0.30
    for i in range(10):
        t += 0.17
        up = i % 2 == 0
        ks.append((round(t, 3), dict(hips=(0, 0, -2.2 if up else -1.2), sp=(-9 if up else -3, 0, 0),
                                      hd=(-19 if up else -11, 0, 0), sh=(3.2, 3.2) if up else (0.8, 0.8))))
    ks.append((2.45, dict(hips=(0, 0, -1.4), sp=(-3, 0, 0), hd=(-6, 4, 0), sh=(1, 1))))
    ks.append((2.90, dict(POISE, lf=foot(x=1), rf=foot(x=1))))
    return keys(poised(), ks)


def _hand_over():
    """He holds the lantern out to Auren with his right hand, a small bow of the head, and lets go."""
    OUT = armv(V(fwd=0.75, left=0.12, up=-0.35), V(fwd=1.0, left=-0.10, up=0.05))
    return keys(poised(), [
        (0.00, dict()),
        (0.70, dict(hips=(0, 3, -2), sp=(5, 0, 0), hd=(4, 0, 0), ra=OUT, la=BEHIND)),
        (1.50, dict(hips=(0, 3, -2), sp=(5, 0, 0), hd=(6, 0, 0), ra=OUT)),
        (1.90, dict(hips=(0, 2, -1.5), sp=(3, 0, 0), hd=(2, 0, 0),
                    ra=armv(V(fwd=0.55, left=0.12, up=-0.65), V(fwd=0.85, left=-0.10, up=-0.15)))),
        (2.50, dict(POISE, lf=foot(x=1), rf=foot(x=1))),
    ])


def _hide_hand():
    """The sickness: he turns a trembling hand into his sleeve and straightens as if nothing were wrong."""
    ks = [(0.00, dict()),
          (0.60, dict(hips=(0, 0, -2), sp=(4, 0, 0), hd=(12, -8, 0), sh=(2.5, 2.5), ra=_BELLY))]
    t = 0.60
    for i in range(8):
        t += 0.16
        ks.append((round(t, 3), dict(ra=armv(V(fwd=0.30 + 0.03 * (i % 2), left=0.10, up=-0.90),
                                              V(fwd=0.60, left=-0.75 + 0.06 * (i % 2), up=-0.20 + 0.05 * (i % 2))))))
    ks.append((2.40, dict(hips=(0, 0, -1), sp=(-1, 0, 0), hd=(0, 0, 0), sh=(0, 0), ra=BEHIND)))
    ks.append((3.00, dict(POISE, lf=foot(x=1), rf=foot(x=1))))
    return keys(poised(), ks)


def _step_back():
    """The Refusal: one step back from the door, a hand lifted, palm out - not yet."""
    PALM = armv(V(fwd=0.45, left=0.35, up=0.15), V(fwd=0.90, left=0.15, up=0.40))
    return keys(poised(), [
        (0.00, dict()),
        (0.45, dict(hips=(0, -6, -2), pel=(-5, 0, 0), sp=(-5, 0, 0), hd=(-4, 0, 0), ra=PALM, la=BEHIND,
                    lf=foot(y=-8), rf=foot(y=-14))),
        (1.10, dict(hips=(0, -6, -2), pel=(-5, 0, 0), sp=(-5, 0, 0), hd=(-2, 0, 0), ra=PALM)),
        (1.70, dict(POISE, lf=foot(x=1), rf=foot(x=1))),
    ])


def build_table():
    T = OrderedDict()
    register(T, "idle", "Soren_Idle", idle, 6.0, loop=True, keyed=False)
    register(T, "watch", "Soren_Watch", watch, 6.0, loop=True, keyed=False)
    register(T, "walk", "Soren_Walk", walk_pose, WALK_T, loop=True, keyed=False, speed=cm.cycle_speed(walk_g(), WALK_T))
    register(T, "run", "Soren_Run", lambda r, t, c: cm.gait_pose(r, t, run_g()), RUN_T, loop=True, keyed=False,
             speed=cm.cycle_speed(run_g(), RUN_T))
    register(T, "strike", "Soren_Strike", _strike, 0.90, events=[(0.36, "Strike")])
    register(T, "wrath", "Soren_Wrath", _wrath, 2.40, events=[(1.42, "WrathRelease")])
    register(T, "finishing", "Soren_Finishing", _finishing, 3.50, events=[(2.30, "FinishingStart"), (2.75, "FinishingHit")])
    register(T, "kneel", "Soren_Kneel", _kneel, 2.60)
    register(T, "kneel_loop", "Soren_Kneel_Loop", kneel_loop, 5.0, loop=True, keyed=False)
    register(T, "laugh", "Soren_Laugh", _laugh, 2.90)
    register(T, "hand_over", "Soren_HandOver", _hand_over, 2.50)
    register(T, "hide_hand", "Soren_HideHand", _hide_hand, 3.00)
    register(T, "step_back", "Soren_StepBack", _step_back, 1.70)
    return T
