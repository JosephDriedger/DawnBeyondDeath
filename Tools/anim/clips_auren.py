"""
Auren - Angel of Light.  Measured, upright, reverent; the light in him is real but reduced.

Asset names are the ones the existing ABP_Auren / montages already reference, so baking replaces the old
Mixamo-style placeholders in place.  New gameplay clips (Sprint, Pulse, Beam, Kneel, Resurrect ...) get new assets.
"""
import math
from collections import OrderedDict

import animkit as ak
from animkit import Clip, V, sinw, cosw, smooth, lerp, clamp, keyed, remap
import common as cm
import posekit as pk
from posekit import arm, armv, foot, keys, build, BASE

REST_ARM = arm(2, 0.14, 16)


# ---------------------------------------------------------------------------
# locomotion
# ---------------------------------------------------------------------------
def idle(rig, t, clip):
    """Standing, breathing, weight settling; palms slightly open, head slowly scanning."""
    P = cm.stand(rig, hips_drop=1.6, hips_shift=(0.9 * sinw(t), 0.0),
                 pelvis=(0.0, 1.2 * sinw(t), 1.5 * sinw(t, 0.25)))
    breath = sinw(t * 2)
    P.spine(pitch=-1.5 + 0.8 * breath, roll=-1.0 * sinw(t), yaw=2.0 * sinw(t, 0.25))
    P.neck_head(pitch=2.5 + 0.8 * breath, yaw=11.0 * sinw(t, 0.05), roll=1.5 * sinw(t, 0.4))
    P.shoulders(shrug_l=1.2 * breath, shrug_r=1.2 * breath)
    cm.set_arm(P, "Left", swing=3 + 1.2 * sinw(t, 0.3), out=0.16, elbow=22 + 2 * breath)
    cm.set_arm(P, "Right", swing=2 - 1.2 * sinw(t, 0.3), out=0.16, elbow=20 + 2 * breath)
    cm.plant_feet(P, left=(0, 0, 0), right=(0, 0, 0), spread=0.3)
    return P


def walk_g():
    """Weary, reverent walk - what he does when the light is nearly gone."""
    return cm.gait_defaults(stride=62, lift=8, duty=0.62, hip_drop=2.6, bob=1.4, sway=1.5, lean=4.0,
                            arm_swing=13, elbow=20, arm_out=0.15, chest_twist=4.5, pelvis_yaw=4.0,
                            head_pitch=4.0, spine_bend=1.0)


def jog_g():
    return cm.gait_defaults(stride=88, lift=15, duty=0.42, hip_drop=4.5, bob=3.2, bob_phase=0.17, sway=1.0,
                            surge=1.0, lean=9.0, arm_swing=40, elbow=70, arm_out=0.06, chest_twist=9,
                            pelvis_yaw=6, toe_off=32, heel_strike=6, head_pitch=3, hips_lean=3)


def sprint_g():
    return cm.gait_defaults(stride=112, lift=22, duty=0.32, hip_drop=7.0, bob=4.5, bob_phase=0.15, sway=0.8,
                            surge=1.5, lean=15.0, arm_swing=58, elbow=82, arm_out=0.04, chest_twist=11,
                            pelvis_yaw=7, toe_off=38, heel_strike=0, head_pitch=5, hips_lean=5)


WALK_T, JOG_T, SPRINT_T = 0.80, 0.52, 0.50


# ---------------------------------------------------------------------------
# air
# ---------------------------------------------------------------------------
def _jump():
    rest = dict(BASE)
    return keys(rest, [
        (0.00, dict()),
        (0.20, dict(hips=(0, -3, -16), pel=(8, 0, 0), sp=(14, 0, 0), hd=(-4, 0, 0),
                    la=arm(-42, 0.22, 18), ra=arm(-42, 0.22, 18),
                    lf=foot(y=2, pitch=6), rf=foot(y=-2, pitch=6))),
        (0.31, dict(hips=(0, 2, 2), pel=(-2, 0, 0), sp=(-6, 0, 0), hd=(-14, 0, 0),
                    la=arm(100, 0.34, 12), ra=arm(100, 0.34, 12),
                    lf=foot(y=-2, z=5, pitch=-38, toe=10), rf=foot(y=-3, z=3, pitch=-38, toe=10))),
        (0.46, dict(hips=(0, 3, 0), pel=(0, 0, 0), sp=(-8, 0, 0), hd=(-12, 0, 0),
                    la=armv(V(fwd=0.15, left=0.95, up=0.35), V(fwd=0.1, left=1.0, up=0.55)),
                    ra=armv(V(fwd=0.15, left=0.95, up=0.35), V(fwd=0.1, left=1.0, up=0.55)),
                    lf=foot(y=14, z=26, pitch=-10), rf=foot(y=-12, z=10, pitch=-30, toe=8))),
        (0.867, dict(hips=(0, 2, 0), sp=(-6, 0, 0), hd=(-10, 0, 0),
                     la=armv(V(fwd=0.1, left=0.9, up=0.45), V(fwd=0.05, left=0.95, up=0.6)),
                     ra=armv(V(fwd=0.1, left=0.9, up=0.45), V(fwd=0.05, left=0.95, up=0.6)),
                     lf=foot(y=10, z=22, pitch=-8), rf=foot(y=-10, z=12, pitch=-26, toe=8))),
    ])


def _land():
    return keys(BASE, [
        (0.00, dict(hips=(0, 2, 0), sp=(-6, 0, 0), hd=(-10, 0, 0),
                    la=armv(V(fwd=0.1, left=0.9, up=0.45), V(fwd=0.05, left=0.95, up=0.6)),
                    ra=armv(V(fwd=0.1, left=0.9, up=0.45), V(fwd=0.05, left=0.95, up=0.6)),
                    lf=foot(y=8, z=18, pitch=-8), rf=foot(y=-8, z=10, pitch=-20))),
        (0.09, dict(hips=(0, -1, -22), pel=(6, 0, 0), sp=(20, 0, 0), hd=(-8, 0, 0),
                    la=arm(20, 0.55, 30), ra=arm(20, 0.55, 30),
                    lf=foot(y=4, z=0, pitch=4), rf=foot(y=-4, z=0, pitch=4))),
        (0.22, dict(hips=(0, -1, -26), pel=(8, 0, 0), sp=(22, 0, 0), hd=(-10, 0, 0),
                    la=arm(24, 0.5, 38), ra=arm(24, 0.5, 38))),
        (0.55, dict(hips=(0, 0, -6), pel=(2, 0, 0), sp=(4, 0, 0), hd=(0, 0, 0),
                    la=arm(6, 0.2, 20), ra=arm(6, 0.2, 20),
                    lf=foot(), rf=foot())),
        (0.867, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                     lf=foot(), rf=foot())),
    ])


def fall_loop(rig, t, clip):
    """Drifting down: arms lifted like a slow wingbeat, legs trailing."""
    w = sinw(t)
    w2 = sinw(t, 0.25)
    kf = dict(BASE)
    p = dict(BASE)
    p["hips"] = (0, 2, 0 + 1.0 * w)
    p["pel"] = (-3 + 1.5 * w2, 0, 0)
    p["sp"] = (-6, 1.0 * w2, 0)
    p["hd"] = (-8 + 2 * w, 0, 0)
    up = 0.42 + 0.14 * w
    p["la"] = armv(V(fwd=0.1, left=0.9, up=up), V(fwd=0.05, left=0.95, up=up + 0.15))
    p["ra"] = armv(V(fwd=0.1, left=0.9, up=up), V(fwd=0.05, left=0.95, up=up + 0.15))
    p["lf"] = foot(y=-5 + 3 * w2, z=16 + 2 * w, pitch=-24)
    p["rf"] = foot(y=4 - 3 * w2, z=20 - 2 * w, pitch=-30)
    return build(rig, p)


# ---------------------------------------------------------------------------
# light abilities
# ---------------------------------------------------------------------------
GATHER = armv(V(fwd=0.35, left=0.15, up=-0.9), V(fwd=0.85, left=-0.35, up=-0.10))      # hands meeting at the chest
BURST = armv(V(fwd=0.20, left=1.0, up=0.15), V(fwd=0.10, left=1.0, up=0.30))            # arms flung wide, palms out


def _pulse():
    return keys(BASE, [
        (0.00, dict()),
        (0.24, dict(hips=(0, -1, -10), pel=(4, 0, 0), sp=(10, 0, 0), hd=(8, 0, 0), la=GATHER, ra=GATHER,
                    lf=foot(y=4), rf=foot(y=-4))),
        (0.36, dict(hips=(0, -2, -13), sp=(13, 0, 0), hd=(10, 0, 0), la=GATHER, ra=GATHER)),
        (0.46, dict(hips=(0, 3, 3), pel=(-4, 0, 0), sp=(-10, 0, 0), hd=(-14, 0, 0), la=BURST, ra=BURST,
                    lf=foot(y=6, z=3, toe=15), rf=foot(y=-6, z=3, toe=15))),
        (0.62, dict(hips=(0, 2, 1), sp=(-8, 0, 0), hd=(-10, 0, 0),
                    la=armv(V(fwd=0.15, left=1.0, up=0.25), V(fwd=0.10, left=1.0, up=0.40)),
                    ra=armv(V(fwd=0.15, left=1.0, up=0.25), V(fwd=0.10, left=1.0, up=0.40)))),
        (0.90, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                    lf=foot(), rf=foot())),
    ])


def beam_loop(rig, t, clip):
    """Braced, right hand thrust forward, light pouring from the palm; a fine tremor through the body."""
    s = sinw(t * 6)
    s2 = sinw(t * 9, 0.13)
    breath = sinw(t)
    p = dict(BASE)
    p["hips"] = (0.0, 4.0, -13.0 + 0.4 * s)
    p["pel"] = (6, 0, -18)
    p["sp"] = (8 + 0.6 * s2, 0, 20)
    p["hd"] = (-4 + 0.6 * s, -12, 0)
    p["sh"] = (0.0, 3.0 + 0.5 * breath)
    p["ra"] = armv(V(fwd=1.0, left=0.02, up=0.14 + 0.01 * s), V(fwd=1.0, left=0.0, up=0.16 + 0.015 * s2))
    p["la"] = armv(V(fwd=0.1, left=0.95, up=-0.2), V(fwd=0.55, left=0.55, up=-0.25))
    p["lf"] = foot(x=4, y=22, z=0, pitch=2)
    p["rf"] = foot(x=8, y=-20, z=0, pitch=-8, yaw=-18)
    return build(rig, p)


# ---------------------------------------------------------------------------
# melee-style montages (kept for the existing AM_ assets)
# ---------------------------------------------------------------------------
def _attack_01():
    """Open-palm strike: coil back, whip through."""
    return keys(BASE, [
        (0.00, dict()),
        (0.26, dict(hips=(0, -2, -9), pel=(2, 0, 24), sp=(6, 0, -24), hd=(0, 14, 0),
                    ra=armv(V(fwd=-0.3, left=0.7, up=0.35), V(fwd=0.15, left=0.35, up=0.75)),
                    la=armv(V(fwd=0.55, left=0.1, up=-0.55), V(fwd=0.75, left=-0.3, up=-0.35)),
                    lf=foot(y=4), rf=foot(y=-8, yaw=-10))),
        (0.38, dict(hips=(0, 8, -12), pel=(6, 0, -22), sp=(10, 0, 30), hd=(-2, -16, 0),
                    ra=armv(V(fwd=1.0, left=0.05, up=0.05), V(fwd=1.0, left=0.0, up=0.12)),
                    la=armv(V(fwd=-0.2, left=0.6, up=-0.4), V(fwd=0.0, left=0.4, up=-0.6)),
                    lf=foot(y=20, pitch=2), rf=foot(y=-10, yaw=-14, pitch=-14))),
        (0.55, dict(hips=(0, 8, -12), sp=(10, 0, 26), hd=(-2, -14, 0))),
        (1.00, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                    lf=foot(), rf=foot())),
    ])


def _attack_02():
    """Backhand sweep with the left arm, weight travelling onto the right foot."""
    return keys(BASE, [
        (0.00, dict()),
        (0.24, dict(hips=(0, -1, -10), pel=(2, 0, -26), sp=(4, 0, 26), hd=(0, -14, 0),
                    la=armv(V(fwd=0.35, left=-0.6, up=0.55), V(fwd=0.55, left=-0.5, up=0.4)),
                    ra=armv(V(fwd=0.2, left=0.5, up=-0.8), V(fwd=0.5, left=0.3, up=-0.6)),
                    lf=foot(y=-8, yaw=10), rf=foot(y=6))),
        (0.36, dict(hips=(0, 6, -11), pel=(4, 0, 26), sp=(8, 0, -30), hd=(-2, 16, 0),
                    la=armv(V(fwd=0.55, left=0.85, up=0.05), V(fwd=0.45, left=1.0, up=0.10)),
                    ra=armv(V(fwd=-0.2, left=0.55, up=-0.7), V(fwd=0.0, left=0.4, up=-0.75)),
                    lf=foot(y=-2, yaw=14), rf=foot(y=22))),
        (0.52, dict(hips=(0, 6, -11), sp=(8, 0, -26))),
        (1.00, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                    lf=foot(), rf=foot())),
    ])


def _charged():
    """Rise on the toes with both palms lifted, then bring the light down like a hammer."""
    RAISE = armv(V(fwd=0.15, left=0.35, up=0.95), V(fwd=0.05, left=0.2, up=1.0))
    SLAM = armv(V(fwd=0.9, left=0.15, up=-0.45), V(fwd=1.0, left=0.05, up=-0.15))
    return keys(BASE, [
        (0.00, dict()),
        (0.30, dict(hips=(0, -1, -8), sp=(4, 0, 0), la=GATHER, ra=GATHER, hd=(6, 0, 0))),
        (1.00, dict(hips=(0, -2, 4), pel=(-4, 0, 0), sp=(-14, 0, 0), hd=(-22, 0, 0), la=RAISE, ra=RAISE,
                    lf=foot(y=2, z=6, pitch=-30, toe=20), rf=foot(y=-2, z=6, pitch=-30, toe=20))),
        (1.12, dict(hips=(0, 10, -22), pel=(10, 0, 0), sp=(28, 0, 0), hd=(6, 0, 0), la=SLAM, ra=SLAM,
                    lf=foot(y=16, z=0, pitch=4), rf=foot(y=-10, z=0, pitch=4))),
        (1.35, dict(hips=(0, 10, -22), sp=(30, 0, 0), hd=(8, 0, 0))),
        (1.83, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                    lf=foot(), rf=foot())),
    ])


def _dash():
    """A burst of light carries him forward: low lean, arms swept back, legs trailing."""
    SWEPT = armv(V(fwd=-0.85, left=0.35, up=-0.35), V(fwd=-0.9, left=0.25, up=-0.3))
    return keys(BASE, [
        (0.00, dict()),
        (0.14, dict(hips=(0, -4, -16), pel=(10, 0, 0), sp=(18, 0, 0), hd=(-8, 0, 0), la=SWEPT, ra=SWEPT,
                    lf=foot(y=6), rf=foot(y=-10, pitch=-12))),
        (0.30, dict(hips=(0, 10, -6), pel=(28, 0, 0), sp=(22, 0, 0), hd=(-30, 0, 0), la=SWEPT, ra=SWEPT,
                    lf=foot(y=-26, z=24, pitch=-30, toe=10), rf=foot(y=-38, z=18, pitch=-40, toe=10))),
        (0.62, dict(hips=(0, 10, -6), pel=(28, 0, 0), sp=(22, 0, 0), hd=(-30, 0, 0),
                    lf=foot(y=-22, z=22, pitch=-30), rf=foot(y=-34, z=16, pitch=-40))),
        (0.82, dict(hips=(0, 4, -12), pel=(10, 0, 0), sp=(12, 0, 0), hd=(-8, 0, 0),
                    la=arm(20, 0.4, 30), ra=arm(20, 0.4, 30), lf=foot(y=12), rf=foot(y=-6))),
        (0.967, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                     lf=foot(), rf=foot())),
    ])


# ---------------------------------------------------------------------------
# reactions
# ---------------------------------------------------------------------------
def _hit_front():
    return keys(BASE, [
        (0.00, dict()),
        (0.10, dict(hips=(0, -7, -4), pel=(-8, 0, 0), sp=(-14, 0, 0), hd=(-22, 0, 0),
                    la=arm(-20, 0.5, 30), ra=arm(-20, 0.5, 30), lf=foot(y=-6), rf=foot(y=-6))),
        (0.30, dict(hips=(0, -5, -6), pel=(-4, 0, 0), sp=(-8, 0, 0), hd=(-10, 0, 0))),
        (0.70, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                    lf=foot(), rf=foot())),
    ])


def _hit_back():
    return keys(BASE, [
        (0.00, dict()),
        (0.12, dict(hips=(0, 8, -8), pel=(14, 0, 0), sp=(22, 0, 0), hd=(18, 0, 0), sh=(6, 6),
                    la=armv(V(fwd=0.5, left=0.6, up=0.3), V(fwd=0.5, left=0.6, up=0.4)),
                    ra=armv(V(fwd=0.5, left=0.6, up=0.3), V(fwd=0.5, left=0.6, up=0.4)),
                    lf=foot(y=6), rf=foot(y=16, z=4, pitch=-10))),
        (0.34, dict(hips=(0, 10, -10), pel=(12, 0, 0), sp=(20, 0, 0), hd=(14, 0, 0),
                    lf=foot(y=8), rf=foot(y=22, z=0))),
        (0.60, dict(hips=(0, 4, -6), pel=(4, 0, 0), sp=(8, 0, 0), hd=(6, 0, 0), sh=(0, 0),
                    la=arm(10, 0.3, 30), ra=arm(10, 0.3, 30), lf=foot(y=4), rf=foot(y=14))),
        (0.867, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                     lf=foot(), rf=foot())),
    ])


# legs straight out along the ground when lying on the back (ankle offsets from the standing ref pose)
LIE_LEG = dict(y=74.0, z=-5.0)
LIE_HIPS = (0.0, 0.0, -63.0)


def _death():
    """Recoil, knees fold, and he falls back into the ash with his arms open."""
    OPEN = armv(V(fwd=-0.1, left=1.0, up=-0.2), V(fwd=-0.1, left=1.0, up=-0.2))
    return keys(BASE, [
        (0.00, dict()),
        (0.16, dict(hips=(0, -6, -8), pel=(-6, 0, 0), sp=(-12, 0, 0), hd=(-18, 0, 0),
                    la=arm(-30, 0.5, 20), ra=arm(-30, 0.5, 20), lf=foot(y=-4), rf=foot(y=-4))),
        (0.42, dict(hips=(0, -14, -34), pel=(-16, 0, 0), sp=(-10, 0, 0), hd=(-10, 0, 0),
                    la=arm(-10, 0.6, 30), ra=arm(-10, 0.6, 30),
                    lf=foot(y=-26, z=-2, pitch=-70), rf=foot(y=-26, z=-2, pitch=-70))),
        (0.72, dict(hips=(0, -18, -55), pel=(-55, 0, 0), sp=(-8, 0, 0), hd=(-8, 0, 0), la=OPEN, ra=OPEN,
                    lf=foot(y=40, z=-2, pitch=0), rf=foot(y=40, z=-2, pitch=0))),
        (0.90, dict(hips=(0, -3, LIE_HIPS[2]), pel=(-90, 0, 0), sp=(-2, 0, 0), hd=(-6, 12, 6), la=OPEN, ra=OPEN,
                    lf=foot(x=4, y=LIE_LEG["y"], z=LIE_LEG["z"], pitch=-12), rf=foot(x=6, y=LIE_LEG["y"] - 2, z=LIE_LEG["z"], pitch=-16))),
        (1.10, dict(hips=(0, -3, LIE_HIPS[2]), pel=(-90, 0, 0), hd=(-4, 16, 8))),
    ])


# ---------------------------------------------------------------------------
# shrine / resurrection
# ---------------------------------------------------------------------------
LAP = armv(V(fwd=0.25, left=0.22, up=-0.94), V(fwd=0.90, left=-0.25, up=-0.35))
KNEEL = dict(hips=(0, -6, -44), pel=(4, 0, 0), sp=(6, 0, 0), hd=(20, 0, 0), la=LAP, ra=LAP,
             lf=foot(y=-30, z=-2, pitch=-70), rf=foot(y=-30, z=-2, pitch=-70))


def _kneel_start():
    return keys(BASE, [
        (0.00, dict()),
        (0.40, dict(hips=(0, -2, -12), pel=(2, 0, 0), sp=(4, 0, 0), hd=(6, 0, 0))),
        (0.85, dict(hips=(0, -6, -34), pel=(4, 0, 0), sp=(6, 0, 0), hd=(12, 0, 0), la=arm(20, 0.3, 40), ra=arm(20, 0.3, 40),
                    lf=foot(y=-6, z=0, pitch=-30), rf=foot(y=-26, z=-2, pitch=-70))),
        (1.40, dict(KNEEL)),
    ])


def kneel_loop(rig, t, clip):
    b = sinw(t)
    p = dict(BASE)
    p.update(KNEEL)
    p["hips"] = (0, -6, -44 + 0.4 * b)
    p["sp"] = (6 + 0.8 * b, 0, 0)
    p["hd"] = (20 + 1.5 * sinw(t, 0.1), 2 * sinw(t, 0.3), 0)
    p["sh"] = (1.0 * b, 1.0 * b)
    return build(rig, p)


def _kneel_end():
    return keys(BASE, [
        (0.00, dict(KNEEL)),
        (0.45, dict(hips=(0, -6, -40), sp=(2, 0, 0), hd=(-6, 0, 0), la=LAP, ra=LAP)),
        (0.85, dict(hips=(0, -6, -34), pel=(4, 0, 0), hd=(0, 0, 0), la=arm(20, 0.3, 40), ra=arm(20, 0.3, 40),
                    lf=foot(y=-6, z=0, pitch=-30), rf=foot(y=-26, z=-2, pitch=-70))),
        (1.20, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20),
                    lf=foot(), rf=foot())),
    ])


def _resurrect():
    """Wakes on his back in the crater, breathes, sits, kneels on one knee, stands into the light."""
    SIDE = armv(V(fwd=0.15, left=0.35, up=-0.9), V(fwd=0.15, left=0.35, up=-0.9))
    lie = dict(hips=(0, -3, LIE_HIPS[2]), pel=(-90, 0, 0), sp=(-2, 0, 0), hd=(-4, 10, 4), la=SIDE, ra=SIDE,
               lf=foot(x=4, y=LIE_LEG["y"], z=LIE_LEG["z"], pitch=-12), rf=foot(x=6, y=LIE_LEG["y"] - 2, z=LIE_LEG["z"], pitch=-16))
    sit = dict(hips=(0, -2, -63), pel=(-4, 0, 0), sp=(10, 0, 0), hd=(6, 0, 0),
               la=armv(V(fwd=-0.3, left=0.55, up=-0.7), V(fwd=-0.3, left=0.55, up=-0.8)),
               ra=armv(V(fwd=-0.3, left=0.55, up=-0.7), V(fwd=-0.3, left=0.55, up=-0.8)),
               lf=foot(x=6, y=70, z=-5, pitch=-12), rf=foot(x=6, y=68, z=-5, pitch=-14))
    kneel1 = dict(hips=(0, 10, -42), pel=(28, 0, -6), sp=(10, 0, 8), hd=(-30, -6, 0),
                  la=armv(V(fwd=0.35, left=0.30, up=-0.88), V(fwd=0.85, left=0.10, up=-0.55)),
                  ra=armv(V(fwd=0.55, left=0.55, up=-0.75), V(fwd=0.40, left=0.55, up=-0.90)),
                  lf=foot(x=-4, y=-30, z=-2, pitch=-70), rf=foot(y=34, z=0, pitch=0))
    return keys(BASE, [
        (0.00, dict(lie)),
        (0.60, dict(sp=(-3, 0, 0), hd=(-5, 8, 3))),
        (1.20, dict(sp=(-2, 0, 0), hd=(-3, 12, 4), la=armv(V(fwd=0.25, left=0.3, up=-0.85), V(fwd=0.3, left=0.3, up=-0.9)))),
        (2.00, dict(hd=(8, -4, 0), sp=(2, 0, 0), ra=armv(V(fwd=0.5, left=0.15, up=-0.75), V(fwd=0.9, left=-0.2, up=-0.3)))),   # hand to chest
        (3.00, dict(sit)),
        (3.90, dict(hips=(0, 4, -50), pel=(14, 0, 0), sp=(14, 0, 0), hd=(-8, 0, 0),
                    lf=foot(x=6, y=42, z=-2, pitch=-6), rf=foot(x=6, y=40, z=-2, pitch=-8))),
        (4.90, dict(kneel1)),
        (5.90, dict(hips=(0, 3, -12), pel=(6, 0, 0), sp=(2, 0, 0), hd=(-20, 0, 0),
                    la=arm(10, 0.4, 24), ra=arm(10, 0.4, 24), lf=foot(y=4), rf=foot(y=-6))),
        (7.00, dict(hips=(0, 0, -1.6), pel=(0, 0, 0), sp=(-3, 0, 0), hd=(-10, 0, 0), la=arm(8, 0.3, 24), ra=arm(8, 0.3, 24),
                    lf=foot(), rf=foot())),
    ])


def _take_lantern():
    """Both hands open and low to receive the lantern, a held beat, then it is drawn in to the chest."""
    CUP = armv(V(fwd=0.55, left=0.20, up=-0.70), V(fwd=0.95, left=-0.15, up=-0.15))
    CHEST = armv(V(fwd=0.25, left=0.15, up=-0.90), V(fwd=0.70, left=-0.55, up=0.05))
    return keys(BASE, [
        (0.00, dict()),
        (0.60, dict(hips=(0, 1, -2), sp=(5, 0, 0), hd=(5, 0, 0), la=CUP, ra=CUP)),
        (1.50, dict(hips=(0, 1, -2), sp=(5, 0, 0), hd=(8, 0, 0), la=CUP, ra=CUP)),
        (2.10, dict(hips=(0, 0, -1.6), sp=(2, 0, 0), hd=(4, 0, 0), la=CHEST, ra=CHEST)),
        (2.80, dict(hips=(0, 0, -1.6), sp=(-1.5, 0, 0), hd=(2.5, 0, 0), la=arm(3, 0.16, 22), ra=arm(2, 0.16, 20))),
    ])


# ---------------------------------------------------------------------------
# registry
# ---------------------------------------------------------------------------
def _kf(fn):
    kf = fn()
    return lambda rig, t, clip: build(rig, kf(t * clip.duration))


def build_table():
    T = OrderedDict()

    def add(name, asset, fn, dur, loop=False, keyed_=True, events=(), speed=None):
        c = Clip(name, _kf(fn) if keyed_ else fn, dur, loop=loop, asset=asset, events=events, fps=(60 if speed else 30))
        c.speed = speed
        T[name] = c
        return c

    add("idle", "Auren_Idle", idle, 6.0, loop=True, keyed_=False)
    add("walk", "Auren_Unarmed_Walk_Fwd", lambda r, t, c: cm.gait_pose(r, t, walk_g()), WALK_T, loop=True, keyed_=False,
        speed=cm.cycle_speed(walk_g(), WALK_T))
    add("jog", "Auren_Unarmed_Jog_Fwd", lambda r, t, c: cm.gait_pose(r, t, jog_g()), JOG_T, loop=True, keyed_=False,
        speed=cm.cycle_speed(jog_g(), JOG_T))
    add("sprint", "Auren_Sprint", lambda r, t, c: cm.gait_pose(r, t, sprint_g()), SPRINT_T, loop=True, keyed_=False,
        speed=cm.cycle_speed(sprint_g(), SPRINT_T))
    add("jump", "Auren_Jump", _jump, 0.867, events=[(0.25, "Takeoff")])
    add("fall", "Auren_Fall_Loop", fall_loop, 3.0, loop=True, keyed_=False)
    add("land", "Auren_Land", _land, 0.867, events=[(0.09, "Footstep")])
    add("pulse", "Auren_Pulse", _pulse, 0.90, events=[(0.44, "PulseRelease")])
    add("beam", "Auren_Beam_Loop", beam_loop, 1.2, loop=True, keyed_=False)
    add("attack1", "Auren_Attack_01", _attack_01, 1.0, events=[(0.36, "Strike")])
    add("attack2", "Auren_Attack_02", _attack_02, 1.0, events=[(0.35, "Strike")])
    add("charged", "Auren_ChargedAttack", _charged, 1.833, events=[(1.10, "Strike")])
    add("dash", "Auren_Dash", _dash, 0.967, events=[(0.16, "DashStart")])
    add("hit_front", "Auren_HitReact_Front_Lgt_01", _hit_front, 0.70)
    add("hit_back", "Auren_HitReact_Back_Med_01", _hit_back, 0.867)
    add("death", "Auren_Death_Front_01", _death, 1.10, events=[(0.75, "BodyDown")])
    add("kneel_start", "Auren_Kneel_Start", _kneel_start, 1.40)
    add("kneel_loop", "Auren_Kneel_Loop", kneel_loop, 4.0, loop=True, keyed_=False)
    add("kneel_end", "Auren_Kneel_End", _kneel_end, 1.20)
    add("resurrect", "Auren_Resurrect", _resurrect, 7.0, events=[(3.0, "SitUp"), (5.9, "Stand")])
    add("take_lantern", "Auren_TakeLantern", _take_lantern, 2.80)
    return T

