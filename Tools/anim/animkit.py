"""
Dawn Beyond Death - procedural animation toolkit (pure Python, no dependencies).

Runs both under system Python (offline previews) and under UE's embedded Python
(baking AnimSequences).  Poses are authored in COMPONENT SPACE, so the odd local
bone axes that the Blender -> FBX export produced never leak into the clip code.

Rig facts (verified against the UE reference pose dump in rigs.json):
    quaternion order   cs_q = parent_cs_q * local_q          (Hamilton, (x, y, z, w))
    position           P_c  = P_p + rot(parent_cs_q, local_t)
    character space    +Y forward, +X = character's LEFT, +Z up   (mesh space, cm)

Core identity that keeps everything simple
    A bone's animated component rotation is  Q_anim = D * Q_ref,  where D is the bone's
    cumulative delta expressed in component axes.  Then
        local_q = conj(Q_ref_parent) * (conj(D_parent) * D) * Q_ref_bone
    and every bone keeps its reference local translation (no stretching); only the
    root (Hips) gets a translation offset.
"""

import json
import math
import os

_HERE = os.path.dirname(os.path.abspath(__file__))
RIGS_PATH = os.path.join(_HERE, "rigs.json")

# ---------------------------------------------------------------------------
# vectors / quaternions
# ---------------------------------------------------------------------------
X = (1.0, 0.0, 0.0)   # character left
Y = (0.0, 1.0, 0.0)   # character forward
Z = (0.0, 0.0, 1.0)   # up
QI = (0.0, 0.0, 0.0, 1.0)


def V(fwd=0.0, left=0.0, up=0.0):
    """Build a component-space vector from character-space terms."""
    return (left, fwd, up)


def vadd(a, b): return (a[0] + b[0], a[1] + b[1], a[2] + b[2])
def vsub(a, b): return (a[0] - b[0], a[1] - b[1], a[2] - b[2])
def vmul(a, s): return (a[0] * s, a[1] * s, a[2] * s)
def vdot(a, b): return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
def vlen(a): return math.sqrt(vdot(a, a))


def vcross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def vnorm(a):
    l = vlen(a)
    return (0.0, 0.0, 1.0) if l < 1e-9 else (a[0] / l, a[1] / l, a[2] / l)


def vlerp(a, b, t): return (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t)


def qmul(a, b):
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (aw * bx + ax * bw + ay * bz - az * by,
            aw * by - ax * bz + ay * bw + az * bx,
            aw * bz + ax * by - ay * bx + az * bw,
            aw * bw - ax * bx - ay * by - az * bz)


def qconj(q): return (-q[0], -q[1], -q[2], q[3])


def qnorm(q):
    l = math.sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3])
    return QI if l < 1e-12 else (q[0] / l, q[1] / l, q[2] / l, q[3] / l)


def qrot(q, v):
    x, y, z, w = q
    vx, vy, vz = v
    cx = y * vz - z * vy
    cy = z * vx - x * vz
    cz = x * vy - y * vx
    c2x = y * cz - z * cy
    c2y = z * cx - x * cz
    c2z = x * cy - y * cx
    return (vx + 2 * (w * cx + c2x), vy + 2 * (w * cy + c2y), vz + 2 * (w * cz + c2z))


def qaxis(axis, deg):
    a = vnorm(axis)
    h = math.radians(deg) * 0.5
    s = math.sin(h)
    return (a[0] * s, a[1] * s, a[2] * s, math.cos(h))


def qfromto(a, b):
    """Shortest-arc rotation taking direction a onto direction b."""
    a = vnorm(a)
    b = vnorm(b)
    d = vdot(a, b)
    if d < -0.999999:
        axis = vcross(a, X)
        if vlen(axis) < 1e-3:
            axis = vcross(a, Y)
        return qaxis(axis, 180.0)
    c = vcross(a, b)
    return qnorm((c[0], c[1], c[2], 1.0 + d))


def qslerp(a, b, t):
    d = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]
    if d < 0.0:
        b = (-b[0], -b[1], -b[2], -b[3])
        d = -d
    if d > 0.9995:
        return qnorm(tuple(a[i] + (b[i] - a[i]) * t for i in range(4)))
    th = math.acos(d)
    s = math.sin(th)
    wa = math.sin((1 - t) * th) / s
    wb = math.sin(t * th) / s
    return tuple(a[i] * wa + b[i] * wb for i in range(4))


# character-space rotation helpers (positive = the natural reading of the name)
def lean_fwd(deg): return qaxis(X, -deg)        # top of the body tips forward
def turn_left(deg): return qaxis(Z, -deg)       # forward vector swings toward +X
def roll_left(deg): return qaxis(Y, deg)        # left side drops   (top tips toward +X? see preview)
def toes_up(deg): return qaxis(X, deg)


def qmul_all(*qs):
    out = QI
    for q in qs:
        out = qmul(out, q)
    return out


# ---------------------------------------------------------------------------
# easing / waves
# ---------------------------------------------------------------------------
def clamp(x, a=0.0, b=1.0): return a if x < a else b if x > b else x
def smooth(t):
    t = clamp(t)
    return t * t * (3 - 2 * t)
def smoother(t):
    t = clamp(t)
    return t * t * t * (t * (t * 6 - 15) + 10)
def lerp(a, b, t): return a + (b - a) * t
def remap(x, a, b, c=0.0, d=1.0): return c + (d - c) * clamp((x - a) / (b - a) if b != a else 0.0)
def sinw(phase, off=0.0): return math.sin(2 * math.pi * (phase + off))
def cosw(phase, off=0.0): return math.cos(2 * math.pi * (phase + off))
def pulse(t, a, b, fade=0.1):
    """1 between a and b with smooth ramps of width fade."""
    return smooth(remap(t, a - fade, a)) * (1 - smooth(remap(t, b, b + fade)))


def keyed(t, keys):
    """Piecewise smooth interpolation of [(time, value), ...] with ease between keys."""
    if t <= keys[0][0]:
        return keys[0][1]
    for (t0, v0), (t1, v1) in zip(keys, keys[1:]):
        if t <= t1:
            return lerp(v0, v1, smooth((t - t0) / (t1 - t0)))
    return keys[-1][1]


# ---------------------------------------------------------------------------
# rig
# ---------------------------------------------------------------------------
PRIMARY_CHILD = {
    "Hips": "Spine02",
    "LeftUpLeg": "LeftLeg", "LeftLeg": "LeftFoot", "LeftFoot": "LeftToeBase",
    "RightUpLeg": "RightLeg", "RightLeg": "RightFoot", "RightFoot": "RightToeBase",
    "Spine02": "Spine01", "Spine01": "Spine", "Spine": "neck",
    "LeftShoulder": "LeftArm", "LeftArm": "LeftForeArm", "LeftForeArm": "LeftHand",
    "RightShoulder": "RightArm", "RightArm": "RightForeArm", "RightForeArm": "RightHand",
    "neck": "Head", "Head": "head_end",
}

SIDES = ("Left", "Right")


class Rig(object):
    def __init__(self, name, path=RIGS_PATH):
        data = json.load(open(path))[name]
        self.name = name
        self.order = list(data["order"])
        b = data["bones"]
        self.parent = {n: (b[n]["parent"] if b[n]["parent"] not in (None, "None", "ERR") else None) for n in self.order}
        self.lt = {n: tuple(b[n]["local"]["t"]) for n in self.order}
        self.lq = {n: tuple(b[n]["local"]["q"]) for n in self.order}
        self.ct = {n: tuple(b[n]["cs"]["t"]) for n in self.order}
        self.cq = {n: tuple(b[n]["cs"]["q"]) for n in self.order}
        self.root = [n for n in self.order if self.parent[n] is None][0]
        # sanity: parents precede children
        seen = set()
        for n in self.order:
            p = self.parent[n]
            assert p is None or p in seen, "bone order not topological: %s" % n
            seen.add(n)

    def ref_dir(self, bone):
        child = PRIMARY_CHILD.get(bone)
        if child is None:
            return Y
        return vnorm(vsub(self.ct[child], self.ct[bone]))

    def length(self, bone):
        child = PRIMARY_CHILD.get(bone)
        return 0.0 if child is None else vlen(vsub(self.ct[child], self.ct[bone]))

    def height(self):
        return self.ct["head_end"][2]


_RIG_CACHE = {}


def get_rig(name):
    if name not in _RIG_CACHE:
        _RIG_CACHE[name] = Rig(name)
    return _RIG_CACHE[name]


# ---------------------------------------------------------------------------
# pose
# ---------------------------------------------------------------------------
class Pose(object):
    """Component-space pose.  D[bone] is the bone's cumulative delta rotation."""

    def __init__(self, rig):
        self.rig = rig
        self.D = {n: QI for n in rig.order}
        self.offset = (0.0, 0.0, 0.0)          # root translation, component axes

    # -- setting rotations -------------------------------------------------
    def local(self, bone, q):
        """Rotate `bone` by q (rest-frame axes) on top of its parent's motion."""
        p = self.rig.parent[bone]
        self.D[bone] = qmul(self.D[p] if p else QI, q)

    def absolute(self, bone, q):
        self.D[bone] = q

    def follow(self, bone, source=None, extra=QI):
        """Bone rigidly follows its parent (or `source`) plus an optional extra rotation."""
        s = source or self.rig.parent[bone]
        self.D[bone] = qmul(self.D[s], extra) if s else extra

    def aim(self, bone, direction):
        """Point the bone's primary axis along `direction` (component space)."""
        self.D[bone] = qfromto(self.rig.ref_dir(bone), direction)

    def aim_in(self, bone, frame_bone, direction):
        """Aim in the frame carried by `frame_bone` (e.g. torso-relative arm poses)."""
        self.D[bone] = qfromto(self.rig.ref_dir(bone), qrot(self.D[frame_bone], vnorm(direction)))

    # -- forward kinematics ------------------------------------------------
    def pos(self, bone):
        rig = self.rig
        chain = []
        b = bone
        while b is not None:
            chain.append(b)
            b = rig.parent[b]
        chain.reverse()
        p = vadd(rig.ct[chain[0]], self.offset)
        for parent, child in zip(chain, chain[1:]):
            p = vadd(p, qrot(self.D[parent], vsub(rig.ct[child], rig.ct[parent])))
        return p

    def positions(self):
        rig = self.rig
        P = {}
        for n in rig.order:
            par = rig.parent[n]
            if par is None:
                P[n] = vadd(rig.ct[n], self.offset)
            else:
                P[n] = vadd(P[par], qrot(self.D[par], vsub(rig.ct[n], rig.ct[par])))
        return P

    # -- export ------------------------------------------------------------
    def to_local(self):
        """{bone: (translation, quaternion)} in parent-bone space for AnimSequence tracks."""
        rig = self.rig
        out = {}
        for n in rig.order:
            par = rig.parent[n]
            if par is None:
                q = qmul(self.D[n], rig.cq[n])
                t = vadd(rig.ct[n], self.offset)
            else:
                d = qmul(qconj(self.D[par]), self.D[n])
                q = qmul(qmul(qconj(rig.cq[par]), d), rig.cq[n])
                t = rig.lt[n]
            out[n] = (t, qnorm(q))
        return out

    # -- high level helpers ------------------------------------------------
    def spine(self, pitch=0.0, roll=0.0, yaw=0.0, weights=(0.3, 0.3, 0.4)):
        """Distribute a lean/roll/twist over the three spine bones."""
        for bone, w in zip(("Spine02", "Spine01", "Spine"), weights):
            self.local(bone, qmul_all(turn_left(yaw * w), roll_left(roll * w), lean_fwd(pitch * w)))

    def neck_head(self, pitch=0.0, yaw=0.0, roll=0.0, neck_share=0.4):
        self.local("neck", qmul_all(turn_left(yaw * neck_share), roll_left(roll * neck_share), lean_fwd(pitch * neck_share)))
        self.local("Head", qmul_all(turn_left(yaw * (1 - neck_share)), roll_left(roll * (1 - neck_share)),
                                    lean_fwd(pitch * (1 - neck_share))))
        self.follow("head_end", "Head")
        self.follow("headfront", "Head")

    def shoulders(self, shrug_l=0.0, shrug_r=0.0):
        """Clavicles follow the top spine bone; shrug raises them (deg)."""
        self.local("LeftShoulder", roll_left(-shrug_l))
        self.local("RightShoulder", roll_left(shrug_r))

    def arm(self, side, upper, fore, wrist=QI, frame="Spine"):
        """Aim the arm chain using torso-frame directions given as V(fwd, left, up)."""
        # `upper`/`fore` are torso-frame vectors; left arm points to +X when out to the side.
        s = side
        self.aim_in(s + "Arm", frame, upper)
        self.aim_in(s + "ForeArm", frame, fore)
        self.D[s + "Hand"] = qmul(self.D[s + "ForeArm"], wrist)

    def leg_ik(self, side, ankle, foot_pitch=0.0, foot_yaw=0.0, foot_roll=0.0, toe_pitch=0.0, pole=None):
        """Two-bone IK for a leg.  `ankle` is the target ankle position in component space."""
        rig = self.rig
        up, kn, fo, to = side + "UpLeg", side + "Leg", side + "Foot", side + "ToeBase"
        A = self.pos(up)
        l1 = rig.length(up)
        l2 = rig.length(kn)
        to_t = vsub(ankle, A)
        dist = clamp(vlen(to_t), 1e-3, (l1 + l2) * 0.9995)
        dirv = vnorm(to_t)
        pole = pole or V(fwd=1.0, left=(0.12 if side == "Left" else -0.12))
        pv = vsub(pole, vmul(dirv, vdot(pole, dirv)))
        pv = vnorm(pv)
        a = (l1 * l1 - l2 * l2 + dist * dist) / (2 * dist)
        h = math.sqrt(max(l1 * l1 - a * a, 0.0))
        B = vadd(vadd(A, vmul(dirv, a)), vmul(pv, h))
        T = vadd(A, vmul(dirv, dist))
        self.D[up] = qfromto(rig.ref_dir(up), vsub(B, A))
        self.D[kn] = qfromto(rig.ref_dir(kn), vsub(T, B))
        fr = qmul_all(turn_left(foot_yaw), roll_left(foot_roll), toes_up(foot_pitch))
        self.D[fo] = fr
        self.D[to] = qmul(fr, toes_up(toe_pitch))

    def ankle_ref(self, side):
        return self.rig.ct[side + "Foot"]


# ---------------------------------------------------------------------------
# sequence sampling
# ---------------------------------------------------------------------------
class Clip(object):
    def __init__(self, name, fn, duration, loop=False, fps=30, doc="", asset=None, events=()):
        self.name = name
        self.asset = asset or name          # UE asset name the bake step writes
        self.events = list(events)          # [(time_seconds, "EventName")] -> anim notifies
        self.fn = fn                    # fn(rig, t_norm, ctx) -> Pose ; t_norm in [0, 1]
        self.duration = duration
        self.loop = loop
        self.fps = fps
        self.doc = doc

    @property
    def frames(self):
        n = int(round(self.duration * self.fps))
        if self.fps == 60 and n % 2:          # UE resamples to 30 fps: keep the key count on a 30 fps boundary
            n += 1
        return n

    def sample(self, rig, frame):
        n = self.frames
        t = frame / float(n)
        return self.fn(rig, t if not (self.loop and frame >= n) else 0.0, self)

    def keys(self, rig):
        """List of per-frame local transforms {bone: (t, q)} (frames + 1 keys)."""
        out = []
        for f in range(self.frames + 1):
            out.append(self.sample(rig, f).to_local())
        return out


def fix_quat_continuity(keys, bones):
    """Flip quaternion signs so consecutive keys take the short way round."""
    for b in bones:
        prev = None
        for k in keys:
            q = k[b][1]
            if prev is not None and (q[0] * prev[0] + q[1] * prev[1] + q[2] * prev[2] + q[3] * prev[3]) < 0:
                q = (-q[0], -q[1], -q[2], -q[3])
                k[b] = (k[b][0], q)
            prev = q
    return keys
