"""
Keyframe layer on top of animkit: describe an action as a handful of key poses and let the
kit spline between them.  Parameters not mentioned in a key are inherited from the previous key.

    K = keys(BASE, [
        (0.00, {}),
        (0.30, dict(hz=-14, sp=(20, 0, 0), la=arm(swing=-40, out=0.3, elbow=60))),
        (0.55, dict(hz=0,   sp=(-6, 0, 4), la=arm(swing=70, out=0.1, elbow=10))),
    ])
    pose = build(rig, K(t))          # t in seconds

Parameter names (all degrees / cm; rig space, +Y forward, +X = character left)
    hips  hx hy hz              hips offset (left, fwd, up)
    pel   pp pr py              pelvis pitch(lean fwd) / roll / yaw(left)
    sp    spine (pitch, roll, yaw)
    hd    head  (pitch, yaw, roll)
    sh    shrug (left, right)
    la ra arm(...) result       upper/fore direction pairs (torso frame), see arm()/armv()
    lf rf foot(...) result      ankle offset (x,y,z), pitch, yaw, roll, toe pitch
"""
import math

import animkit as ak
import common as cm
from animkit import Pose, V, qmul_all, lean_fwd, turn_left, roll_left, vnorm


# ---------------------------------------------------------------------------
# parameter constructors
# ---------------------------------------------------------------------------
def arm(swing=0.0, out=0.14, elbow=16.0, across=0.0):
    up, fo = cm.arm_dirs(swing, out, elbow, across)
    return up + fo


def armv(upper, fore):
    """upper/fore as V(fwd, out, up) (out = away from body for either side)."""
    return tuple(upper) + tuple(fore)


def foot(x=0.0, y=0.0, z=0.0, pitch=0.0, yaw=0.0, roll=0.0, toe=0.0):
    return (x, y, z, pitch, yaw, roll, toe)


# torso-frame arm shortcuts
ARM_DOWN = arm(2, 0.14, 16)


def base_params():
    return dict(hips=(0.0, 0.0, -1.5), pel=(0.0, 0.0, 0.0), sp=(0.0, 0.0, 0.0), hd=(0.0, 0.0, 0.0), sh=(0.0, 0.0),
                la=arm(2, 0.14, 16), ra=arm(2, 0.14, 16), lf=foot(), rf=foot(), spread=0.0)


BASE = base_params()


_ORDER = sorted(BASE)
_SIZES = {k: (len(v) if isinstance(v, (tuple, list)) else 1) for k, v in BASE.items()}


def flatten(p):
    v = []
    for k in _ORDER:
        x = p[k]
        v.extend(x if isinstance(x, (tuple, list)) else [x])
    return v


def unflatten(v):
    out = {}
    i = 0
    for k in _ORDER:
        n = _SIZES[k]
        out[k] = tuple(v[i:i + n]) if isinstance(BASE[k], (tuple, list)) else v[i]
        i += n
    return out


# ---------------------------------------------------------------------------
# key interpolation (cardinal spline through the keys, per component)
# ---------------------------------------------------------------------------
def keys(base, spec, tension=0.5):
    """spec = [(time, {overrides})...] ascending.  Returns f(t) -> params dict."""
    cur = dict(base)
    times, vals = [], []
    for t, ov in spec:
        cur = dict(cur)
        cur.update(ov)
        times.append(float(t))
        vals.append(flatten(cur))
    n = len(times)
    dim = len(vals[0])

    def tangent(i, d):
        a = vals[max(i - 1, 0)][d]
        b = vals[min(i + 1, n - 1)][d]
        t0 = times[max(i - 1, 0)]
        t1 = times[min(i + 1, n - 1)]
        return (b - a) / max(t1 - t0, 1e-6) * (2 * tension)

    def f(t):
        if t <= times[0]:
            return unflatten(vals[0])
        if t >= times[-1]:
            return unflatten(vals[-1])
        i = 0
        while times[i + 1] < t:
            i += 1
        t0, t1 = times[i], times[i + 1]
        h = t1 - t0
        u = (t - t0) / h
        h00 = 2 * u ** 3 - 3 * u ** 2 + 1
        h10 = u ** 3 - 2 * u ** 2 + u
        h01 = -2 * u ** 3 + 3 * u ** 2
        h11 = u ** 3 - u ** 2
        out = []
        for d in range(dim):
            m0 = tangent(i, d) * h
            m1 = tangent(i + 1, d) * h
            # equal neighbouring keys stay held (no overshoot)
            v = h00 * vals[i][d] + h10 * m0 + h01 * vals[i + 1][d] + h11 * m1
            if abs(vals[i][d] - vals[i + 1][d]) < 1e-9 and abs(m0) + abs(m1) < 1e-9:
                v = vals[i][d]
            out.append(v)
        return unflatten(out)

    return f


# ---------------------------------------------------------------------------
# params -> Pose
# ---------------------------------------------------------------------------
def build(rig, p, ground=True):
    P = Pose(rig)
    hx, hy, hz = p["hips"]
    P.offset = (hx, hy, hz)
    pp, pr, py = p["pel"]
    P.absolute(rig.root, qmul_all(turn_left(py), roll_left(pr), lean_fwd(pp)))
    P.spine(pitch=p["sp"][0], roll=p["sp"][1], yaw=p["sp"][2])
    P.neck_head(pitch=p["hd"][0], yaw=p["hd"][1], roll=p["hd"][2])
    P.shoulders(shrug_l=p["sh"][0], shrug_r=p["sh"][1])
    for side, key in (("Left", "la"), ("Right", "ra")):
        a = p[key]
        cm.set_arm_vec(P, side, tuple(a[0:3]), tuple(a[3:6]))
    for side, key, sgn in (("Left", "lf", 1.0), ("Right", "rf", -1.0)):
        f = p[key]
        ref = rig.ct[side + "Foot"]
        ankle = (ref[0] + f[0] * sgn + p["spread"] * sgn, ref[1] + f[1], ref[2] + f[2])
        P.leg_ik(side, ankle, foot_pitch=f[3], foot_yaw=f[4] * sgn, foot_roll=f[5] * sgn, toe_pitch=f[6])
    return P


def clip_from_keys(rig, kf, t):
    return build(rig, kf(t))


def add(p, **kw):
    """Return copy of params with component-wise additions (tuples added, scalars added)."""
    out = dict(p)
    for k, v in kw.items():
        cur = out[k]
        if isinstance(cur, (tuple, list)):
            out[k] = tuple(a + b for a, b in zip(cur, v))
        else:
            out[k] = cur + v
    return out


# ---------------------------------------------------------------------------
# registry helper shared by the per-character clip modules
# ---------------------------------------------------------------------------
def register(T, name, asset, fn, dur, loop=False, keyed=True, events=(), speed=None, doc=""):
    """Add a clip.  keyed=True: fn() returns a keys() function of time in seconds; else fn(rig, t_norm, clip)."""
    if keyed:
        kf = fn()
        pose_fn = lambda rig, t, clip: build(rig, kf(t * clip.duration))
    else:
        pose_fn = fn
    c = ak.Clip(name, pose_fn, dur, loop=loop, asset=asset, events=events, doc=doc, fps=(60 if speed else 30))
    c.speed = speed
    T[name] = c
    return c
