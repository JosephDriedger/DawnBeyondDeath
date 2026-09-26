"""Auren - Angel of Light.  Measured, upright, reverent; the light in him is real but reduced."""
import math
from collections import OrderedDict

import animkit as ak
from animkit import Clip, V, sinw, cosw, smooth, lerp, clamp, keyed, remap, qmul_all, lean_fwd, turn_left, roll_left
import common as cm


def idle(rig, t, clip):
    """Standing, breathing, weight settling; palms slightly open, head slowly scanning."""
    P = cm.stand(rig, hips_drop=1.6, hips_shift=(0.9 * sinw(t), 0.0),
                 pelvis=(0.0, 1.2 * sinw(t), 1.5 * sinw(t, 0.25)))
    breath = sinw(t * 2)
    P.spine(pitch=-1.5 + 0.8 * breath, roll=-1.0 * sinw(t), yaw=2.0 * sinw(t, 0.25))
    P.neck_head(pitch=2.5 + 0.8 * breath, yaw=11.0 * sinw(t, 0.05), roll=1.5 * sinw(t, 0.4))
    P.shoulders(shrug_l=1.2 * breath, shrug_r=1.2 * breath)
    cm.set_arm(P, "Left", swing=3 + 1.2 * sinw(t, 0.3), out=0.16, elbow=22 + 2 * breath, across=0.0)
    cm.set_arm(P, "Right", swing=2 - 1.2 * sinw(t, 0.3), out=0.16, elbow=20 + 2 * breath)
    shift = sinw(t)
    cm.plant_feet(P, left=(0, 0, 0), right=(0, 0, 0), spread=0.3)
    return P


def walk_g():
    return cm.gait_defaults(stride=58, lift=8, duty=0.62, hip_drop=1.8, bob=1.4, sway=1.4, lean=2.0,
                            arm_swing=14, elbow=16, arm_out=0.14, chest_twist=4.5, pelvis_yaw=4.0,
                            head_pitch=1.5)


def jog_g():
    return cm.gait_defaults(stride=78, lift=14, duty=0.40, hip_drop=4.0, bob=3.2, bob_phase=0.17, sway=1.0,
                            surge=1.0, lean=9.0, arm_swing=42, elbow=68, arm_out=0.06, chest_twist=9,
                            pelvis_yaw=6, toe_off=32, heel_strike=6, head_pitch=3, hips_lean=3)


def sprint_g():
    return cm.gait_defaults(stride=100, lift=20, duty=0.30, hip_drop=6.0, bob=4.5, bob_phase=0.15, sway=0.8,
                            surge=1.5, lean=14.0, arm_swing=58, elbow=80, arm_out=0.04, chest_twist=11,
                            pelvis_yaw=7, toe_off=38, heel_strike=0, head_pitch=5, hips_lean=5)


def build():
    T = OrderedDict()
    T["idle"] = Clip("idle", idle, 4.0, loop=True)
    T["walk"] = Clip("walk", lambda r, t, c: cm.gait_pose(r, t, walk_g()), 0.72, loop=True)
    T["jog"] = Clip("jog", lambda r, t, c: cm.gait_pose(r, t, jog_g()), 0.56, loop=True)
    T["sprint"] = Clip("sprint", lambda r, t, c: cm.gait_pose(r, t, sprint_g()), 0.46, loop=True)
    return T
