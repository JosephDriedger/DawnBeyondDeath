"""
Procedural environment kit for the Dawn Beyond Death concept renders (runs inside Blender).

    exec(open("D:/DawnBeyondDeath/Tools/concept/blender/bl_common.py").read())
    exec(open("D:/DawnBeyondDeath/Tools/concept/blender/bl_env.py").read())

Every builder returns a Blender object (or a list) already linked to the scene collection.
Units are metres.  All randomness is seeded so scenes are reproducible.
"""
import math
import random

import bmesh
import bpy
import mathutils
from mathutils import Vector, noise

# ---------------------------------------------------------------------------
# object plumbing
# ---------------------------------------------------------------------------
def link_bm(bm, name, mat=None, loc=(0, 0, 0), rot=(0, 0, 0), smooth=True, scale=(1, 1, 1)):
    me = bpy.data.meshes.new(name)
    bm.normal_update()
    bm.to_mesh(me)
    bm.free()
    if smooth:
        for p in me.polygons:
            p.use_smooth = True
    ob = bpy.data.objects.new(name, me)
    ob.location = loc
    ob.rotation_euler = rot
    ob.scale = scale
    bpy.context.scene.collection.objects.link(ob)
    if mat is not None:
        ob.data.materials.append(mat)
    return ob


def fbm(p, octaves=5, h=0.5, lac=2.0):
    return noise.fractal(Vector(p), h, lac, octaves, noise_basis='PERLIN_ORIGINAL')


def ridged(p, octaves=5, h=0.9, lac=2.0, offset=1.0, gain=2.0):
    return noise.ridged_multi_fractal(Vector(p), h, lac, octaves, offset, gain, noise_basis='PERLIN_ORIGINAL')


# ---------------------------------------------------------------------------
# materials
# ---------------------------------------------------------------------------
def stone_material(name, color, rough=0.85, bump=0.35, scale=6.0, tint2=None, ember_cracks=0.0, crack_scale=3.0,
                   crack_color=(1.0, 0.32, 0.08), wet=0.0, crack_thin=0.03, crack_radial=0.0, crack_core=(1.0, 0.78, 0.42)):
    """Noisy stone / ash material with optional ember-glow cracks (voronoi edges) and layered detail."""
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    bsdf = nt.nodes["Principled BSDF"]
    bsdf.inputs["Roughness"].default_value = rough
    if "Specular IOR Level" in bsdf.inputs:
        bsdf.inputs["Specular IOR Level"].default_value = 0.35
    tc = nt.nodes.new("ShaderNodeTexCoord")
    mp = nt.nodes.new("ShaderNodeMapping")
    nt.links.new(tc.outputs["Object"], mp.inputs["Vector"])
    n1 = nt.nodes.new("ShaderNodeTexNoise")
    n1.inputs["Scale"].default_value = scale
    n1.inputs["Detail"].default_value = 12
    n1.inputs["Roughness"].default_value = 0.62
    nt.links.new(mp.outputs[0], n1.inputs["Vector"])
    n2 = nt.nodes.new("ShaderNodeTexNoise")
    n2.inputs["Scale"].default_value = scale * 6.0
    n2.inputs["Detail"].default_value = 8
    nt.links.new(mp.outputs[0], n2.inputs["Vector"])
    mixn = nt.nodes.new("ShaderNodeMath")
    mixn.operation = 'ADD'
    mixn.use_clamp = True
    nt.links.new(n1.outputs["Fac"], mixn.inputs[0])
    mixn.inputs[1].default_value = 0.0
    mul2 = nt.nodes.new("ShaderNodeMath")
    mul2.operation = 'MULTIPLY_ADD'
    nt.links.new(n2.outputs["Fac"], mul2.inputs[0])
    mul2.inputs[1].default_value = 0.3
    nt.links.new(n1.outputs["Fac"], mul2.inputs[2])
    bump_n = nt.nodes.new("ShaderNodeBump")
    bump_n.inputs["Strength"].default_value = bump
    bump_n.inputs["Distance"].default_value = 0.4
    nt.links.new(mul2.outputs[0], bump_n.inputs["Height"])
    nt.links.new(bump_n.outputs["Normal"], bsdf.inputs["Normal"])
    ramp = nt.nodes.new("ShaderNodeValToRGB")
    c = color
    t2 = tint2 or tuple(min(1.0, x * 1.7) for x in c)
    ramp.color_ramp.elements[0].color = (*[x * 0.45 for x in c], 1)
    ramp.color_ramp.elements[1].color = (*t2, 1)
    nt.links.new(mul2.outputs[0], ramp.inputs[0])
    nt.links.new(ramp.outputs[0], bsdf.inputs["Base Color"])
    if wet > 0:
        bsdf.inputs["Roughness"].default_value = rough * (1 - wet)
    if ember_cracks > 0:
        vor = nt.nodes.new("ShaderNodeTexVoronoi")
        vor.feature = 'DISTANCE_TO_EDGE'
        vor.inputs["Scale"].default_value = crack_scale
        # distort the coordinates so cracks wander
        dist = nt.nodes.new("ShaderNodeTexNoise")
        dist.inputs["Scale"].default_value = crack_scale * 0.7
        mix_v = nt.nodes.new("ShaderNodeMix")
        mix_v.data_type = 'VECTOR'
        mix_v.inputs[0].default_value = 0.35
        nt.links.new(mp.outputs[0], mix_v.inputs[4])
        nt.links.new(dist.outputs["Color"], mix_v.inputs[5])
        nt.links.new(mp.outputs[0], dist.inputs["Vector"])
        nt.links.new(mix_v.outputs[1], vor.inputs["Vector"])
        cr = nt.nodes.new("ShaderNodeValToRGB")
        cr.color_ramp.elements[0].position = 0.0
        cr.color_ramp.elements[0].color = (1, 1, 1, 1)
        cr.color_ramp.elements[1].position = crack_thin
        cr.color_ramp.elements[1].color = (0, 0, 0, 1)
        nt.links.new(vor.outputs["Distance"], cr.inputs[0])
        em = nt.nodes.new("ShaderNodeMix")
        em.data_type = 'RGBA'
        em.blend_type = 'MULTIPLY'
        em.inputs[0].default_value = 1.0
        em.inputs[6].default_value = (*crack_color, 1)
        nt.links.new(cr.outputs[0], em.inputs[7])
        if crack_radial > 0:
            # gold at the centre (where Auren woke) fading out to ember orange, stronger near the centre
            ln = nt.nodes.new("ShaderNodeVectorMath")
            ln.operation = 'LENGTH'
            nt.links.new(tc.outputs["Object"], ln.inputs[0])
            mr2 = nt.nodes.new("ShaderNodeMapRange")
            mr2.inputs[1].default_value = 0.0
            mr2.inputs[2].default_value = crack_radial
            mr2.inputs[3].default_value = 1.0
            mr2.inputs[4].default_value = 0.0
            nt.links.new(ln.outputs["Value"], mr2.inputs[0])
            cm_ = nt.nodes.new("ShaderNodeMix")
            cm_.data_type = 'RGBA'
            nt.links.new(mr2.outputs[0], cm_.inputs[0])
            cm_.inputs[6].default_value = (*crack_color, 1)
            cm_.inputs[7].default_value = (*crack_core, 1)
            nt.links.new(cm_.outputs[2], em.inputs[6])
            st = nt.nodes.new("ShaderNodeMath")
            st.operation = 'MULTIPLY_ADD'
            st.inputs[1].default_value = ember_cracks * 1.6
            st.inputs[2].default_value = ember_cracks * 0.4
            nt.links.new(mr2.outputs[0], st.inputs[0])
            nt.links.new(st.outputs[0], bsdf.inputs["Emission Strength"])
        else:
            bsdf.inputs["Emission Strength"].default_value = ember_cracks
        nt.links.new(em.outputs[2], bsdf.inputs["Emission Color"])
    return m


def glow_material(name, color, strength=8.0):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    em = nt.nodes.new("ShaderNodeEmission")
    em.inputs[0].default_value = (*color, 1)
    em.inputs[1].default_value = strength
    nt.links.new(em.outputs[0], out.inputs[0])
    return m


# ---------------------------------------------------------------------------
# terrain
# ---------------------------------------------------------------------------
def terrain(name, size, res, height_fn, mat, loc=(0, 0, 0), smooth=True):
    """Square heightfield: size in metres, res segments per side, height_fn(x, y) -> z."""
    bm = bmesh.new()
    bmesh.ops.create_grid(bm, x_segments=res, y_segments=res, size=size / 2.0)
    for v in bm.verts:
        v.co.z = height_fn(v.co.x, v.co.y)
    return link_bm(bm, name, mat, loc, smooth=smooth)


# ---------------------------------------------------------------------------
# architecture
# ---------------------------------------------------------------------------
def _ring(bm, cx, cy, z, r, seg, jitter, rng, phase=0.0):
    vs = []
    for i in range(seg):
        a = phase + 2 * math.pi * i / seg
        rr = r * (1 + rng.uniform(-jitter, jitter))
        vs.append(bm.verts.new((cx + math.cos(a) * rr, cy + math.sin(a) * rr, z)))
    return vs


def _bridge(bm, ra, rb, close=True):
    n = len(ra)
    for i in range(n):
        j = (i + 1) % n
        try:
            bm.faces.new((ra[i], ra[j], rb[j], rb[i]))
        except ValueError:
            pass


def column_bm(bm, x, y, z0, height, radius, seg=18, rings=10, taper=0.88, jitter=0.015, seed=0, broken=0.0,
              capital=True, fluted=True, lean=(0.0, 0.0), plinth=True):
    """
    A stone column added into `bm`.  broken (0..1) shears the top off at a jagged height; lean tilts it.
    """
    rng = random.Random(seed)
    h = height * (1 - broken * rng.uniform(0.25, 0.6))
    prev = None
    top_ring = None
    for k in range(rings + 1):
        t = k / rings
        rr = radius * (1 - (1 - taper) * t) * (1 + 0.04 * math.sin(t * math.pi))  # entasis
        z = z0 + h * t
        cx = x + lean[0] * t * h
        cy = y + lean[1] * t * h
        ring = []
        for i in range(seg):
            a = 2 * math.pi * i / seg
            flute = (1 - 0.06 * (1 + math.cos(a * 12)) * 0.5) if fluted else 1.0
            r2 = rr * flute * (1 + rng.uniform(-jitter, jitter))
            zz = z
            if k == rings and broken > 0:
                zz += rng.uniform(-0.35, 0.35) * radius * broken * 4
            ring.append(bm.verts.new((cx + math.cos(a) * r2, cy + math.sin(a) * r2, zz)))
        if prev:
            _bridge(bm, prev, ring)
        prev = ring
    # cap
    try:
        bm.faces.new(prev[::-1])
    except ValueError:
        pass
    # base plinth
    if plinth:
        b0 = _ring(bm, x, y, z0 - 0.02, radius * 1.32, 4, 0.0, rng, math.pi / 4)
        b1 = _ring(bm, x, y, z0 + radius * 0.5, radius * 1.22, 4, 0.0, rng, math.pi / 4)
        _bridge(bm, b0, b1)
        try:
            bm.faces.new(b1[::-1])
        except ValueError:
            pass
    if capital and broken < 0.15:
        zc = z0 + h
        c0 = _ring(bm, x + lean[0] * h, y + lean[1] * h, zc, radius * taper * 1.05, 4, 0.0, rng, math.pi / 4)
        c1 = _ring(bm, x + lean[0] * h, y + lean[1] * h, zc + radius * 0.7, radius * 1.55, 4, 0.0, rng, math.pi / 4)
        _bridge(bm, c0, c1)
        try:
            bm.faces.new(c1[::-1])
        except ValueError:
            pass


def box_bm(bm, center, size, rot_z=0.0, rot_x=0.0, rot_y=0.0, jitter=0.0, seed=0, chip=0.0):
    """Add a (slightly ruined) box: 8 verts, optional vertex jitter for crumbled edges."""
    rng = random.Random(seed)
    sx, sy, sz = size
    corners = []
    for dx in (-0.5, 0.5):
        for dy in (-0.5, 0.5):
            for dz in (-0.5, 0.5):
                corners.append(Vector((dx * sx, dy * sy, dz * sz)))
    rot = mathutils.Euler((rot_x, rot_y, rot_z)).to_matrix()
    vs = []
    for c in corners:
        c = c + Vector((rng.uniform(-jitter, jitter), rng.uniform(-jitter, jitter), rng.uniform(-jitter, jitter)))
        vs.append(bm.verts.new(Vector(center) + rot @ c))
    idx = [(0, 1, 3, 2), (4, 6, 7, 5), (0, 4, 5, 1), (2, 3, 7, 6), (0, 2, 6, 4), (1, 5, 7, 3)]
    for f in idx:
        try:
            bm.faces.new([vs[i] for i in f])
        except ValueError:
            pass


def arch_bm(bm, center, span, rise, depth, thickness, rot_z=0.0, blocks=15, pier_h=4.0, pier_w=1.4, seed=0,
            missing=0.0, drop=0.0):
    """Round arch of wedge-shaped voussoirs on two piers.  center is the ground point under the arch centre."""
    rng = random.Random(seed)
    cx, cy, cz = center
    rz = mathutils.Euler((0, 0, rot_z)).to_matrix()

    def P(x, z, y=0.0):
        return Vector((cx, cy, cz)) + rz @ Vector((x, y, z))

    # piers
    for sx in (-1, 1):
        px = sx * (span / 2 + pier_w / 2)
        box_bm(bm, P(px, pier_h / 2), (pier_w, depth, pier_h), rot_z=rot_z, jitter=0.05, seed=rng.randint(0, 9999))
    # arch ring
    r_in = span / 2
    r_out = span / 2 + thickness
    for i in range(blocks):
        if rng.random() < missing:
            continue
        a0 = math.pi * i / blocks
        a1 = math.pi * (i + 1) / blocks - 0.012
        d = rng.uniform(0, drop)
        pts = []
        for (a, r) in ((a0, r_in), (a1, r_in), (a1, r_out), (a0, r_out)):
            pts.append((-math.cos(a) * r, math.sin(a) * r * (rise / (span / 2)) + pier_h - d))
        f, b = [], []
        for (x, z) in pts:
            f.append(bm.verts.new(P(x, z, -depth / 2)))
            b.append(bm.verts.new(P(x, z, depth / 2)))
        for q in ((0, 1, 2, 3), ):
            try:
                bm.faces.new([f[i] for i in q][::-1])
                bm.faces.new([b[i] for i in q])
            except ValueError:
                pass
        for i0 in range(4):
            j0 = (i0 + 1) % 4
            try:
                bm.faces.new((f[i0], f[j0], b[j0], b[i0]))
            except ValueError:
                pass


def rock(name, mat, loc, size, seed=0, subdiv=2, squash=0.7, rough=0.35):
    """One noisy boulder / rubble chunk."""
    rng = random.Random(seed)
    bm = bmesh.new()
    bmesh.ops.create_icosphere(bm, subdivisions=subdiv, radius=1.0)
    off = rng.uniform(0, 100)
    for v in bm.verts:
        n = fbm((v.co.x * 1.6 + off, v.co.y * 1.6, v.co.z * 1.6), 4)
        f = 1.0 + n * rough
        # flatten some faces for a chiselled look
        v.co = Vector((v.co.x * f, v.co.y * f, v.co.z * f * squash))
    return link_bm(bm, name, mat, loc, rot=(rng.uniform(0, 6), rng.uniform(0, 6), rng.uniform(0, 6)),
                   scale=(size, size * rng.uniform(0.7, 1.2), size), smooth=True)


def scatter_rocks(mat, count, area, seed, size=(0.15, 1.2), height_fn=None, keep=None, name="Rock", exclude=None, subdiv=1, rough=0.4):
    """Scatter many rocks into ONE mesh object (fast)."""
    rng = random.Random(seed)
    bm = bmesh.new()
    x0, y0, x1, y1 = area
    placed = 0
    tries = 0
    while placed < count and tries < count * 6:
        tries += 1
        x, y = rng.uniform(x0, x1), rng.uniform(y0, y1)
        if keep and not keep(x, y):
            continue
        if exclude and exclude(x, y):
            continue
        z = height_fn(x, y) if height_fn else 0.0
        s = rng.uniform(*size) ** 1.0
        tmp = bmesh.new()
        bmesh.ops.create_icosphere(tmp, subdivisions=subdiv, radius=1.0)
        off = rng.uniform(0, 100)
        rot = mathutils.Euler((rng.uniform(0, 6.28), rng.uniform(0, 6.28), rng.uniform(0, 6.28))).to_matrix()
        sc = Vector((s, s * rng.uniform(0.6, 1.3), s * rng.uniform(0.4, 0.9)))
        vmap = {}
        for v in tmp.verts:
            n = fbm((v.co.x * 2 + off, v.co.y * 2, v.co.z * 2), 3)
            p = v.co * (1 + n * rough)
            p = Vector((p.x * sc.x, p.y * sc.y, p.z * sc.z))
            p = rot @ p + Vector((x, y, z + s * 0.1))
            vmap[v] = bm.verts.new(p)
        for f in tmp.faces:
            try:
                bm.faces.new([vmap[v] for v in f.verts])
            except ValueError:
                pass
        tmp.free()
        placed += 1
    return link_bm(bm, name, mat, smooth=(subdiv > 1))


# ---------------------------------------------------------------------------
# tubes / trees / roots
# ---------------------------------------------------------------------------
def tube_bm(bm, pts, radii, sides=8, seed=0, jitter=0.03, cap_end=True):
    """Loft a ring of `sides` verts along polyline pts with per-point radii."""
    rng = random.Random(seed)
    rings = []
    pts = [Vector(p) for p in pts]
    for i, p in enumerate(pts):
        if i == 0:
            t = (pts[1] - pts[0]).normalized()
        elif i == len(pts) - 1:
            t = (pts[-1] - pts[-2]).normalized()
        else:
            t = (pts[i + 1] - pts[i - 1]).normalized()
        up = Vector((0, 0, 1)) if abs(t.z) < 0.95 else Vector((1, 0, 0))
        a = t.cross(up).normalized()
        b = t.cross(a).normalized()
        ring = []
        for k in range(sides):
            ang = 2 * math.pi * k / sides
            r = radii[i] * (1 + rng.uniform(-jitter, jitter))
            ring.append(bm.verts.new(p + (a * math.cos(ang) + b * math.sin(ang)) * r))
        rings.append(ring)
    for i in range(len(rings) - 1):
        _bridge(bm, rings[i], rings[i + 1])
    if cap_end:
        try:
            bm.faces.new(rings[-1][::-1])
        except ValueError:
            pass
    return rings


def dead_tree_bm(bm, base, height, seed=0, girth=0.25, twist=0.5, branches=3, depth=3, lean=0.0):
    """A stripped, gnarled tree: twisting trunk, forked branches."""
    rng = random.Random(seed)

    def branch(start, dirv, length, radius, level):
        segs = 7
        pts, rad = [], []
        p = Vector(start)
        d = Vector(dirv).normalized()
        for i in range(segs + 1):
            pts.append(p.copy())
            rad.append(max(0.01, radius * (1 - i / (segs + 0.6))))
            d = (d + Vector((rng.uniform(-twist, twist), rng.uniform(-twist, twist), rng.uniform(-0.1, 0.25) * (1 if level == 0 else 1)))) .normalized()
            if level == 0:
                d = (d + Vector((lean * 0.2, 0, 0.25))).normalized()
            p = p + d * (length / segs)
        tube_bm(bm, pts, rad, sides=6, seed=rng.randint(0, 999))
        if level < depth:
            for _ in range(rng.randint(2, branches)):
                k = rng.randint(3, segs)
                nd = (Vector((rng.uniform(-1, 1), rng.uniform(-1, 1), rng.uniform(0.15, 1.0))) + d * 0.3).normalized()
                branch(pts[k], nd, length * rng.uniform(0.45, 0.7), rad[k] * 0.75, level + 1)

    branch(Vector(base), Vector((lean, 0, 1)), height, girth, 0)


# ---------------------------------------------------------------------------
# atmosphere: ash flakes / spores as a single mesh of tiny quads
# ---------------------------------------------------------------------------
def flakes(name, count, center, radius, mat, size=(0.006, 0.02), seed=0, height=(0.0, 8.0), squash=1.0, streak=0.0):
    rng = random.Random(seed)
    bm = bmesh.new()
    for _ in range(count):
        r = radius * (rng.random() ** 0.6)
        a = rng.uniform(0, 6.283)
        x = center[0] + math.cos(a) * r
        y = center[1] + math.sin(a) * r * squash
        z = center[2] + rng.uniform(*height)
        s = rng.uniform(*size)
        rot = mathutils.Euler((rng.uniform(0, 6.28), rng.uniform(0, 6.28), rng.uniform(0, 6.28))).to_matrix()
        hs = s / 2
        k = rng.uniform(1.0, 1.0 + streak)
        pts = [Vector((-hs, -hs * k, 0)), Vector((hs, -hs * k, 0)), Vector((hs, hs * k, 0)), Vector((-hs, hs * k, 0))]
        vs = [bm.verts.new(Vector((x, y, z)) + rot @ p) for p in pts]
        bm.faces.new(vs)
    return link_bm(bm, name, mat, smooth=False)


def glow_orbs(name, positions, radius, mat):
    bm = bmesh.new()
    for p in positions:
        tmp = bmesh.new()
        bmesh.ops.create_icosphere(tmp, subdivisions=2, radius=radius)
        vm = {v: bm.verts.new(v.co + Vector(p)) for v in tmp.verts}
        for f in tmp.faces:
            bm.faces.new([vm[v] for v in f.verts])
        tmp.free()
    return link_bm(bm, name, mat)


def fog_volume(name, loc, size, density=0.02, color=(0.6, 0.6, 0.7), aniso=0.3, noise_scale=0.0, noise_detail=0.0):
    """A volumetric box (Principled Volume) - optionally noisy for wispy ground fog."""
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
    o = bpy.context.active_object
    o.name = name
    o.scale = Vector(size)
    m = bpy.data.materials.new(name + "_mat")
    m.use_nodes = True
    nt = m.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    vol = nt.nodes.new("ShaderNodeVolumePrincipled")
    vol.inputs["Color"].default_value = (*color, 1)
    vol.inputs["Anisotropy"].default_value = aniso
    if noise_scale > 0:
        tc = nt.nodes.new("ShaderNodeTexCoord")
        nz = nt.nodes.new("ShaderNodeTexNoise")
        nz.inputs["Scale"].default_value = noise_scale
        nz.inputs["Detail"].default_value = noise_detail or 6
        nt.links.new(tc.outputs["Object"], nz.inputs["Vector"])
        mr = nt.nodes.new("ShaderNodeMapRange")
        mr.inputs[1].default_value = 0.35
        mr.inputs[2].default_value = 0.8
        mr.inputs[4].default_value = density
        mr.inputs[3].default_value = 0.0
        nt.links.new(nz.outputs["Fac"], mr.inputs[0])
        nt.links.new(mr.outputs[0], vol.inputs["Density"])
    else:
        vol.inputs["Density"].default_value = density
    nt.links.new(vol.outputs[0], out.inputs[1])
    o.data.materials.append(m)
    o.display_type = 'BOUNDS'
    return o


# ---------------------------------------------------------------------------
# baked static statues from the real character models
# ---------------------------------------------------------------------------
def bake_static(mesh_obj, name, mat=None, remove_head=False, head_box=None):
    """
    Bake the current (posed) evaluated mesh of `mesh_obj` into a standalone static object in WORLD metres, origin at
    the world origin (so instance copies can be positioned with .location / .scale).  Optionally chops the head off
    (headless statues): head_box = (xmin, xmax, ymin, ymax, zmin) in the mesh's baked metres frame.
    """
    dg = bpy.context.evaluated_depsgraph_get()
    oe = mesh_obj.evaluated_get(dg)
    me = bpy.data.meshes.new_from_object(oe, depsgraph=dg)
    me.transform(mesh_obj.matrix_world)
    me.name = name
    bm = bmesh.new()
    bm.from_mesh(me)
    if remove_head and head_box is not None:
        x0, x1, y0, y1, z0 = head_box
        kill = [v for v in bm.verts if v.co.z > z0 and x0 < v.co.x < x1 and y0 < v.co.y < y1]
        bmesh.ops.delete(bm, geom=kill, context='VERTS')
    bm.to_mesh(me)
    bm.free()
    ob = bpy.data.objects.new(name, me)
    bpy.context.scene.collection.objects.link(ob)
    if mat is not None:
        me.materials.clear()
        me.materials.append(mat)
    return ob


def instance_of(src, name, loc=(0, 0, 0), rot=(0, 0, 0), scale=1.0, mat=None):
    """Linked duplicate (shares mesh data); optional per-object material override."""
    ob = bpy.data.objects.new(name, src.data)
    ob.location = loc
    ob.rotation_euler = rot
    ob.scale = (scale, scale, scale) if not hasattr(scale, "__len__") else scale
    bpy.context.scene.collection.objects.link(ob)
    if mat is not None:
        ob.material_slots[0].link = 'OBJECT'
        ob.material_slots[0].material = mat
    return ob


def hide_render(*objs):
    for o in objs:
        o.hide_render = True
        o.hide_viewport = True


# ---------------------------------------------------------------------------
# paving + road ribbon
# ---------------------------------------------------------------------------
def paving_material(name, color=(0.09, 0.09, 0.10), mortar=(0.012, 0.012, 0.014), scale=0.42, bump=0.5, rough=0.85,
                    dust=(0.045, 0.047, 0.055), dust_amount=0.55):
    """Flagstone paving using the Brick texture in world XY (object coords), broken up with noise."""
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    bsdf = nt.nodes["Principled BSDF"]
    bsdf.inputs["Roughness"].default_value = rough
    tc = nt.nodes.new("ShaderNodeTexCoord")
    mp = nt.nodes.new("ShaderNodeMapping")
    nt.links.new(tc.outputs["Object"], mp.inputs["Vector"])
    br = nt.nodes.new("ShaderNodeTexBrick")
    br.inputs["Scale"].default_value = scale
    br.inputs["Mortar Size"].default_value = 0.025
    br.inputs["Bias"].default_value = 0.0
    br.inputs["Brick Width"].default_value = 1.6
    br.inputs["Row Height"].default_value = 1.0
    br.inputs["Color1"].default_value = (*color, 1)
    br.inputs["Color2"].default_value = (*[c * 1.6 for c in color], 1)
    br.inputs["Mortar"].default_value = (*mortar, 1)
    nt.links.new(mp.outputs[0], br.inputs["Vector"])
    nz = nt.nodes.new("ShaderNodeTexNoise")
    nz.inputs["Scale"].default_value = 2.2
    nz.inputs["Detail"].default_value = 10
    nt.links.new(tc.outputs["Object"], nz.inputs["Vector"])
    mix = nt.nodes.new("ShaderNodeMix")
    mix.data_type = 'RGBA'
    mix.blend_type = 'MULTIPLY'
    mix.inputs[0].default_value = 0.7
    nt.links.new(br.outputs["Color"], mix.inputs[6])
    nt.links.new(nz.outputs["Color"], mix.inputs[7])
    # drifted ash / dust settling over the slabs
    nz2 = nt.nodes.new("ShaderNodeTexNoise")
    nz2.inputs["Scale"].default_value = 0.35
    nz2.inputs["Detail"].default_value = 12
    nz2.inputs["Roughness"].default_value = 0.7
    nt.links.new(tc.outputs["Object"], nz2.inputs["Vector"])
    ramp2 = nt.nodes.new("ShaderNodeMapRange")
    ramp2.inputs[1].default_value = 0.42
    ramp2.inputs[2].default_value = 0.72
    ramp2.inputs[3].default_value = 0.0
    ramp2.inputs[4].default_value = dust_amount
    nt.links.new(nz2.outputs["Fac"], ramp2.inputs[0])
    dmix = nt.nodes.new("ShaderNodeMix")
    dmix.data_type = 'RGBA'
    nt.links.new(ramp2.outputs[0], dmix.inputs[0])
    nt.links.new(mix.outputs[2], dmix.inputs[6])
    dmix.inputs[7].default_value = (*dust, 1)
    nt.links.new(dmix.outputs[2], bsdf.inputs["Base Color"])
    inv = nt.nodes.new("ShaderNodeMath")
    inv.operation = 'MULTIPLY_ADD'
    nt.links.new(br.outputs["Fac"], inv.inputs[0])
    inv.inputs[1].default_value = 1.0
    nt.links.new(nz.outputs["Fac"], inv.inputs[2])
    bu = nt.nodes.new("ShaderNodeBump")
    bu.inputs["Strength"].default_value = bump
    bu.inputs["Distance"].default_value = 0.05
    nt.links.new(inv.outputs[0], bu.inputs["Height"])
    nt.links.new(bu.outputs["Normal"], bsdf.inputs["Normal"])
    return m


def road_ribbon(name, x_of_y, z_of_y, width, y0, y1, step, mat, dz=0.03):
    """A flat strip following a centre-line (x_of_y, z_of_y) from y0..y1."""
    bm = bmesh.new()
    ys = []
    y = y0
    while y <= y1:
        ys.append(y)
        y += step
    rows = []
    for y in ys:
        xc = x_of_y(y)
        rows.append((bm.verts.new((xc - width / 2, y, z_of_y(y) + dz)), bm.verts.new((xc + width / 2, y, z_of_y(y) + dz))))
    for a, b in zip(rows, rows[1:]):
        bm.faces.new((a[0], a[1], b[1], b[0]))
    return link_bm(bm, name, mat, smooth=False)
