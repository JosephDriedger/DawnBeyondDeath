"""
Blender helpers for the Dawn Beyond Death concept renders.
Executed inside Blender through the MCP bridge:

    exec(open("D:/DawnBeyondDeath/Tools/concept/blender/bl_common.py").read())

Units: metres. Characters are the real project models (armature scaled 0.01 from cm).
"""
import math
import os
import random

import bpy
import mathutils

CHAR_DIR = "D:/DawnBeyondDeath/Dawn_Beyond_Death/Content/Characters/"
OUT_DIR = "D:/DawnBeyondDeath/Concept/"
V = mathutils.Vector


def clear_scene():
    for o in list(bpy.data.objects):
        bpy.data.objects.remove(o, do_unlink=True)
    for coll in (bpy.data.meshes, bpy.data.materials, bpy.data.lights, bpy.data.cameras, bpy.data.curves,
                 bpy.data.armatures, bpy.data.images, bpy.data.node_groups, bpy.data.worlds):
        for b in list(coll):
            if b.users == 0:
                coll.remove(b)


def render_setup(w=1920, h=1080, samples=96, engine='CYCLES', denoise=True, exposure=0.0, look='AgX'):
    sc = bpy.context.scene
    sc.render.engine = engine
    sc.render.resolution_x, sc.render.resolution_y = w, h
    sc.render.resolution_percentage = 100
    if engine == 'CYCLES':
        sc.cycles.device = 'GPU'
        sc.cycles.samples = samples
        sc.cycles.use_denoising = denoise
        sc.cycles.max_bounces = 6
        sc.cycles.volume_bounces = 2
        sc.cycles.volume_step_rate = 1.0
        prefs = bpy.context.preferences.addons['cycles'].preferences
        prefs.compute_device_type = 'OPTIX'
        prefs.get_devices()
        for d in prefs.devices:
            d.use = (d.type == 'OPTIX')
    sc.view_settings.view_transform = look
    sc.view_settings.exposure = exposure
    sc.render.image_settings.file_format = 'PNG'
    sc.render.image_settings.color_depth = '8'
    return sc


def world(color=(0.01, 0.01, 0.015), strength=1.0, fog_density=0.0, fog_color=(0.5, 0.5, 0.6), aniso=0.3):
    w = bpy.data.worlds.new("W")
    bpy.context.scene.world = w
    w.use_nodes = True
    nt = w.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputWorld")
    bg = nt.nodes.new("ShaderNodeBackground")
    bg.inputs[0].default_value = (*color, 1)
    bg.inputs[1].default_value = strength
    nt.links.new(bg.outputs[0], out.inputs[0])
    if fog_density > 0:
        vol = nt.nodes.new("ShaderNodeVolumePrincipled")
        vol.inputs["Color"].default_value = (*fog_color, 1)
        vol.inputs["Density"].default_value = fog_density
        vol.inputs["Anisotropy"].default_value = aniso
        nt.links.new(vol.outputs[0], out.inputs[1])
    return w


def sky_world(top, horizon, bottom=None, strength=1.0, glow_color=None, glow_dir=None, glow_sharp=8.0, glow_strength=0.0,
              fog_density=0.0, fog_color=(0.4, 0.4, 0.5), aniso=0.4):
    """
    Gradient sky by view elevation (top / horizon / bottom colours) plus an optional soft glow around a
    direction (ember glow, dawn glow).  Uses the Environment-space direction (Texture Coordinate 'Window' is not
    view-independent, so we use the 'Generated' coords of the world, which map the sphere to 0..1).
    """
    w = bpy.data.worlds.new("Sky")
    bpy.context.scene.world = w
    w.use_nodes = True
    nt = w.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputWorld")
    bg = nt.nodes.new("ShaderNodeBackground")
    bg.inputs[1].default_value = strength
    tc = nt.nodes.new("ShaderNodeTexCoord")
    # direction vector in -1..1: (Generated - 0.5) * 2
    sub = nt.nodes.new("ShaderNodeVectorMath")
    sub.operation = 'SUBTRACT'
    sub.inputs[1].default_value = (0.5, 0.5, 0.5)
    mul = nt.nodes.new("ShaderNodeVectorMath")
    mul.operation = 'SCALE'
    mul.inputs["Scale"].default_value = 2.0
    nt.links.new(tc.outputs["Generated"], sub.inputs[0])
    nt.links.new(sub.outputs[0], mul.inputs[0])
    norm = nt.nodes.new("ShaderNodeVectorMath")
    norm.operation = 'NORMALIZE'
    nt.links.new(mul.outputs[0], norm.inputs[0])
    sep = nt.nodes.new("ShaderNodeSeparateXYZ")
    nt.links.new(norm.outputs[0], sep.inputs[0])
    mr = nt.nodes.new("ShaderNodeMapRange")
    mr.inputs[1].default_value = -0.35
    mr.inputs[2].default_value = 0.85
    nt.links.new(sep.outputs["Z"], mr.inputs[0])
    ramp = nt.nodes.new("ShaderNodeValToRGB")
    cr = ramp.color_ramp
    cr.elements[0].position = 0.0
    cr.elements[0].color = (*(bottom or horizon), 1)
    cr.elements[1].position = 1.0
    cr.elements[1].color = (*top, 1)
    e = cr.elements.new(0.3)
    e.color = (*horizon, 1)
    nt.links.new(mr.outputs[0], ramp.inputs[0])
    color_out = ramp.outputs[0]
    if glow_dir is not None and glow_strength > 0:
        d = V(glow_dir).normalized()
        dot = nt.nodes.new("ShaderNodeVectorMath")
        dot.operation = 'DOT_PRODUCT'
        dot.inputs[1].default_value = (d.x, d.y, d.z)
        nt.links.new(norm.outputs[0], dot.inputs[0])
        cl = nt.nodes.new("ShaderNodeMath")
        cl.operation = 'MAXIMUM'
        cl.inputs[1].default_value = 0.0
        nt.links.new(dot.outputs["Value"], cl.inputs[0])
        pw = nt.nodes.new("ShaderNodeMath")
        pw.operation = 'POWER'
        pw.inputs[1].default_value = glow_sharp
        nt.links.new(cl.outputs[0], pw.inputs[0])
        gs = nt.nodes.new("ShaderNodeMath")
        gs.operation = 'MULTIPLY'
        gs.inputs[1].default_value = glow_strength
        nt.links.new(pw.outputs[0], gs.inputs[0])
        rgb = nt.nodes.new("ShaderNodeRGB")
        rgb.outputs[0].default_value = (*glow_color, 1)
        gm = nt.nodes.new("ShaderNodeMix")
        gm.data_type = 'RGBA'
        gm.blend_type = 'MULTIPLY'
        gm.inputs[0].default_value = 1.0
        nt.links.new(rgb.outputs[0], gm.inputs[6])
        nt.links.new(gs.outputs[0], gm.inputs[7])
        add = nt.nodes.new("ShaderNodeMix")
        add.data_type = 'RGBA'
        add.blend_type = 'ADD'
        add.inputs[0].default_value = 1.0
        nt.links.new(color_out, add.inputs[6])
        nt.links.new(gm.outputs[2], add.inputs[7])
        color_out = add.outputs[2]
    nt.links.new(color_out, bg.inputs[0])
    nt.links.new(bg.outputs[0], out.inputs[0])
    if fog_density > 0:
        vol = nt.nodes.new("ShaderNodeVolumePrincipled")
        vol.inputs["Color"].default_value = (*fog_color, 1)
        vol.inputs["Density"].default_value = fog_density
        vol.inputs["Anisotropy"].default_value = aniso
        nt.links.new(vol.outputs[0], out.inputs[1])
    return w


def camera(loc, look_at, lens=50, sensor=36, dof_obj=None, fstop=0.0, roll=0.0):
    cd = bpy.data.cameras.new("Cam")
    cd.lens = lens
    cd.sensor_width = sensor
    cd.clip_start = 0.05
    cd.clip_end = 20000.0
    cam = bpy.data.objects.new("Cam", cd)
    bpy.context.scene.collection.objects.link(cam)
    cam.location = V(loc)
    d = V(look_at) - V(loc)
    cam.rotation_euler = d.to_track_quat('-Z', 'Y').to_euler()
    if roll:
        cam.rotation_euler.rotate_axis('Z', math.radians(roll))
    if fstop > 0:
        cd.dof.use_dof = True
        cd.dof.aperture_fstop = fstop
        if dof_obj is not None:
            cd.dof.focus_object = dof_obj
        else:
            cd.dof.focus_distance = d.length
    bpy.context.scene.camera = cam
    return cam


def light(kind, loc, energy, color=(1, 1, 1), size=1.0, target=None, name="L", spot=45, blend=0.5, rot=None):
    ld = bpy.data.lights.new(name, kind)
    ld.energy = energy
    ld.color = color
    if kind == 'AREA':
        ld.size = size
    elif kind == 'POINT':
        ld.shadow_soft_size = size
    elif kind == 'SPOT':
        ld.shadow_soft_size = size
        ld.spot_size = math.radians(spot)
        ld.spot_blend = blend
    elif kind == 'SUN':
        ld.angle = math.radians(size)
    lo = bpy.data.objects.new(name, ld)
    bpy.context.scene.collection.objects.link(lo)
    lo.location = V(loc)
    if target is not None:
        d = V(target) - V(loc)
        lo.rotation_euler = d.to_track_quat('-Z', 'Y').to_euler()
    if rot is not None:
        lo.rotation_euler = rot
    return lo


def material(name, color=(0.1, 0.1, 0.1), rough=0.8, metal=0.0, emit=None, emit_strength=0.0, alpha=1.0,
             noise_bump=0.0, noise_scale=8.0):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    bsdf = nt.nodes["Principled BSDF"]
    bsdf.inputs["Base Color"].default_value = (*color, 1)
    bsdf.inputs["Roughness"].default_value = rough
    bsdf.inputs["Metallic"].default_value = metal
    if emit is not None:
        bsdf.inputs["Emission Color"].default_value = (*emit, 1)
        bsdf.inputs["Emission Strength"].default_value = emit_strength
    bsdf.inputs["Alpha"].default_value = alpha
    if noise_bump > 0:
        tc = nt.nodes.new("ShaderNodeTexCoord")
        nz = nt.nodes.new("ShaderNodeTexNoise")
        nz.inputs["Scale"].default_value = noise_scale
        nz.inputs["Detail"].default_value = 8
        nz.inputs["Roughness"].default_value = 0.65
        bump = nt.nodes.new("ShaderNodeBump")
        bump.inputs["Strength"].default_value = noise_bump
        nt.links.new(tc.outputs["Object"], nz.inputs["Vector"])
        nt.links.new(nz.outputs["Fac"], bump.inputs["Height"])
        nt.links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])
        ramp = nt.nodes.new("ShaderNodeValToRGB")
        ramp.color_ramp.elements[0].color = (*[c * 0.55 for c in color], 1)
        ramp.color_ramp.elements[1].color = (*[min(1, c * 1.35) for c in color], 1)
        nt.links.new(nz.outputs["Fac"], ramp.inputs[0])
        nt.links.new(ramp.outputs[0], bsdf.inputs["Base Color"])
    return m


def emission_material(name, color, strength):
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


def volume_box(loc, size, density=0.02, color=(0.6, 0.6, 0.7), aniso=0.3, name="Fog"):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
    o = bpy.context.active_object
    o.name = name
    o.scale = V(size)
    m = bpy.data.materials.new(name + "M")
    m.use_nodes = True
    nt = m.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    vol = nt.nodes.new("ShaderNodeVolumePrincipled")
    vol.inputs["Color"].default_value = (*color, 1)
    vol.inputs["Density"].default_value = density
    vol.inputs["Anisotropy"].default_value = aniso
    nt.links.new(vol.outputs[0], out.inputs[1])
    o.data.materials.append(m)
    o.display_type = 'WIRE'
    return o


def import_character(name, loc=(0, 0, 0), yaw=0.0):
    """Import SK_<name>_Rigged.fbx and return (armature, [meshes])."""
    before = set(bpy.data.objects.keys())
    bpy.ops.import_scene.fbx(filepath=CHAR_DIR + f"{name}/SK_{name}_Rigged.fbx")
    new = [bpy.data.objects[n] for n in bpy.data.objects.keys() if n not in before]
    arm = [o for o in new if o.type == 'ARMATURE'][0]
    meshes = [o for o in new if o.type == 'MESH']
    # The FBX carries an action that pins the armature to the origin; drop it so we can pose/position freely.
    arm.animation_data_clear()
    # Meshes are parented to the armature (scaled 0.01) - only the armature is positioned.
    arm.location = V(loc)
    arm.rotation_euler[2] = math.radians(yaw)
    for m in meshes:
        m.location = (0, 0, 0)
    return arm, meshes


def bone_rot(arm, bone, euler_deg, mode='XYZ'):
    pb = arm.pose.bones[bone]
    pb.rotation_mode = mode
    pb.rotation_euler = tuple(math.radians(a) for a in euler_deg)


def render(path):
    sc = bpy.context.scene
    sc.render.filepath = path if os.path.isabs(path) else OUT_DIR + path
    bpy.ops.render.render(write_still=True)
    return sc.render.filepath


# ---------------------------------------------------------------------------
# posing through the animation toolkit (Tools/anim)
# ---------------------------------------------------------------------------
def animkit():
    """Import the pure-python animation toolkit (animkit / common) from Tools/anim."""
    import sys
    p = "D:/DawnBeyondDeath/Tools/anim"
    if p not in sys.path:
        sys.path.insert(0, p)
    import importlib
    import animkit as ak
    import common as cm
    importlib.reload(ak)
    importlib.reload(cm)
    return ak, cm


def apply_pose(arm, pose):
    """
    Drive a Blender armature from an animkit Pose.

    animkit works in Unreal component space (+Y forward); Blender's imported rig is the same rig with Y mirrored,
    so positions map (x, y, z) -> (x, -y, z) and a rotation quaternion (x, y, z, w) -> (-x, y, -z, w).
    """
    rig = pose.rig
    P = pose.positions()
    for name in rig.order:
        pb = arm.pose.bones[name]
        bone = arm.data.bones[name]
        rest = bone.matrix_local.to_3x3()
        d = pose.D[name]
        dq = mathutils.Quaternion((d[3], -d[0], d[1], -d[2]))
        rot = dq.to_matrix() @ rest
        m = rot.to_4x4()
        m.translation = mathutils.Vector((P[name][0], -P[name][1], P[name][2]))
        pb.matrix = m
        bpy.context.view_layer.update()


def rest_pose(arm):
    for pb in arm.pose.bones:
        pb.rotation_mode = 'QUATERNION'
        pb.rotation_quaternion = (1, 0, 0, 0)
        pb.location = (0, 0, 0)
    bpy.context.view_layer.update()


def restoration_material(mesh, amount=1.0, shadow=(0.30, 0.25, 0.18), mid=(0.85, 0.78, 0.62), high=(1.0, 0.82, 0.42),
                         emit_strength=0.0):
    """
    Give a Corrupt's material a 'Restoration' blend: 0 = original dark violet look, 1 = light white-gold.
    Implemented as a gradient-map of the base colour luminance mixed over the original.
    Returns the mix node so the value can be animated / stepped.
    """
    m = mesh.material_slots[0].material
    nt = m.node_tree
    bsdf = nt.nodes["Principled BSDF"]
    tex = nt.nodes["Image Texture"]
    lum = nt.nodes.new("ShaderNodeRGBToBW")
    ramp = nt.nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.elements[0].position = 0.0
    ramp.color_ramp.elements[0].color = (*shadow, 1)
    ramp.color_ramp.elements[1].position = 1.0
    ramp.color_ramp.elements[1].color = (*high, 1)
    e = ramp.color_ramp.elements.new(0.32)
    e.color = (*mid, 1)
    mix = nt.nodes.new("ShaderNodeMix")
    mix.data_type = 'RGBA'
    mix.inputs[0].default_value = amount
    mix.name = "Restoration"
    nt.links.new(tex.outputs["Color"], lum.inputs[0])
    nt.links.new(lum.outputs[0], ramp.inputs[0])
    nt.links.new(tex.outputs["Color"], mix.inputs[6])
    nt.links.new(ramp.outputs[0], mix.inputs[7])
    nt.links.new(mix.outputs[2], bsdf.inputs["Base Color"])
    if emit_strength > 0:
        nt.links.new(mix.outputs[2], bsdf.inputs["Emission Color"])
        bsdf.inputs["Emission Strength"].default_value = emit_strength
    return mix


# ---------------------------------------------------------------------------
# sky dome (emissive sphere) - predictable gradient + glows, also lights the scene
# ---------------------------------------------------------------------------
def sky_dome(top, horizon, bottom=None, radius=6000.0, strength=1.0, glows=(), clouds=0.0, cloud_color=None, cloud_scale=2.2,
             center=(0, 0, 0), stars=0.0):
    """
    glows: list of dicts {dir:(x,y,z), color:(r,g,b), strength:float, sharp:float}.
    clouds: 0..1 amount of noisy cloud/smoke modulation of the sky gradient.
    """
    import bmesh as _bm
    bm = _bm.new()
    _bm.ops.create_uvsphere(bm, u_segments=96, v_segments=48, radius=radius)
    me = bpy.data.meshes.new("SkyDome")
    bm.to_mesh(me)
    bm.free()
    ob = bpy.data.objects.new("SkyDome", me)
    ob.location = V(center)
    bpy.context.scene.collection.objects.link(ob)
    ob.visible_shadow = False
    m = bpy.data.materials.new("SkyDomeMat")
    m.use_nodes = True
    nt = m.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    em = nt.nodes.new("ShaderNodeEmission")
    em.inputs[1].default_value = strength
    tc = nt.nodes.new("ShaderNodeTexCoord")
    norm = nt.nodes.new("ShaderNodeVectorMath")
    norm.operation = 'NORMALIZE'
    nt.links.new(tc.outputs["Object"], norm.inputs[0])
    sep = nt.nodes.new("ShaderNodeSeparateXYZ")
    nt.links.new(norm.outputs[0], sep.inputs[0])
    mr = nt.nodes.new("ShaderNodeMapRange")
    mr.inputs[1].default_value = -0.30
    mr.inputs[2].default_value = 0.80
    nt.links.new(sep.outputs["Z"], mr.inputs[0])
    if clouds > 0:
        # warp the elevation with big soft noise so the horizon band breaks up like smoke
        nz = nt.nodes.new("ShaderNodeTexNoise")
        nz.inputs["Scale"].default_value = cloud_scale
        nz.inputs["Detail"].default_value = 8
        nz.inputs["Roughness"].default_value = 0.6
        nt.links.new(norm.outputs[0], nz.inputs["Vector"])
        add = nt.nodes.new("ShaderNodeMath")
        add.operation = 'MULTIPLY_ADD'
        add.inputs[1].default_value = clouds
        nt.links.new(nz.outputs["Fac"], add.inputs[0])
        nt.links.new(mr.outputs[0], add.inputs[2])
        elev = add.outputs[0]
        cl = nt.nodes.new("ShaderNodeMath")
        cl.operation = 'ADD'
        cl.use_clamp = True
        cl.inputs[1].default_value = -clouds * 0.5
        nt.links.new(elev, cl.inputs[0])
        elev = cl.outputs[0]
    else:
        elev = mr.outputs[0]
    ramp = nt.nodes.new("ShaderNodeValToRGB")
    cr = ramp.color_ramp
    cr.elements[0].position = 0.0
    cr.elements[0].color = (*(bottom or horizon), 1)
    cr.elements[1].position = 1.0
    cr.elements[1].color = (*top, 1)
    e = cr.elements.new(0.27)
    e.color = (*horizon, 1)
    nt.links.new(elev, ramp.inputs[0])
    color_out = ramp.outputs[0]
    for gi, g in enumerate(glows):
        d = V(g["dir"]).normalized()
        dot = nt.nodes.new("ShaderNodeVectorMath")
        dot.operation = 'DOT_PRODUCT'
        dot.inputs[1].default_value = (d.x, d.y, d.z)
        nt.links.new(norm.outputs[0], dot.inputs[0])
        cl = nt.nodes.new("ShaderNodeMath")
        cl.operation = 'MAXIMUM'
        cl.inputs[1].default_value = 0.0
        nt.links.new(dot.outputs["Value"], cl.inputs[0])
        pw = nt.nodes.new("ShaderNodeMath")
        pw.operation = 'POWER'
        pw.inputs[1].default_value = g.get("sharp", 20.0)
        nt.links.new(cl.outputs[0], pw.inputs[0])
        gs = nt.nodes.new("ShaderNodeMath")
        gs.operation = 'MULTIPLY'
        gs.inputs[1].default_value = g.get("strength", 1.0)
        nt.links.new(pw.outputs[0], gs.inputs[0])
        rgb = nt.nodes.new("ShaderNodeRGB")
        rgb.outputs[0].default_value = (*g["color"], 1)
        gm = nt.nodes.new("ShaderNodeMix")
        gm.data_type = 'RGBA'
        gm.blend_type = 'MULTIPLY'
        gm.inputs[0].default_value = 1.0
        nt.links.new(rgb.outputs[0], gm.inputs[6])
        nt.links.new(gs.outputs[0], gm.inputs[7])
        add2 = nt.nodes.new("ShaderNodeMix")
        add2.data_type = 'RGBA'
        add2.blend_type = 'ADD'
        add2.inputs[0].default_value = 1.0
        nt.links.new(color_out, add2.inputs[6])
        nt.links.new(gm.outputs[2], add2.inputs[7])
        color_out = add2.outputs[2]
    nt.links.new(color_out, em.inputs[0])
    nt.links.new(em.outputs[0], out.inputs[0])
    ob.data.materials.append(m)
    return ob


def render_async(path):
    """
    Schedule a still render on Blender's main-thread timer so the MCP call returns immediately.
    A sentinel file  <path>.done  is written when the render finishes (or <path>.err on failure).
    """
    sc = bpy.context.scene
    full = path if os.path.isabs(path) else OUT_DIR + path
    for ext in (".done", ".err"):
        if os.path.exists(full + ext):
            os.remove(full + ext)

    def _job():
        try:
            sc.render.filepath = full
            bpy.ops.render.render(write_still=True)
            open(full + ".done", "w").write("ok")
        except Exception as e:  # noqa
            open(full + ".err", "w").write(str(e))
        return None

    bpy.app.timers.register(_job, first_interval=0.5)
    return full


def restoration_spatial(mesh, amount, chest=(0.0, 120.0, 0.0), rmax=130.0, soft=16.0, emit=7.0, perturb=22.0,
                        shadow=(0.34, 0.27, 0.19), mid=(0.90, 0.82, 0.66), high=(1.0, 0.84, 0.46), glow=(1.0, 0.72, 0.28)):
    """
    Spatial 'restoration' for a Corrupt's material.  A front expands from the chest ember (object-space cm):
    inside it the dark violet armour is gradient-mapped to warm white-gold and glows; the front edge burns brightest.
    amount 0..1 = how far the front has travelled (0 = untouched, 1 = fully restored).
    """
    m = mesh.material_slots[0].material
    nt = m.node_tree
    bsdf = nt.nodes["Principled BSDF"]
    tex = nt.nodes["Image Texture"]
    tc = nt.nodes.new("ShaderNodeTexCoord")
    dist = nt.nodes.new("ShaderNodeVectorMath")
    dist.operation = 'DISTANCE'
    dist.inputs[1].default_value = chest
    nt.links.new(tc.outputs["Object"], dist.inputs[0])
    nz = nt.nodes.new("ShaderNodeTexNoise")
    nz.inputs["Scale"].default_value = 0.05
    nz.inputs["Detail"].default_value = 6
    nt.links.new(tc.outputs["Object"], nz.inputs["Vector"])
    jit = nt.nodes.new("ShaderNodeMath")
    jit.operation = 'MULTIPLY_ADD'
    nt.links.new(nz.outputs["Fac"], jit.inputs[0])
    jit.inputs[1].default_value = perturb
    nt.links.new(dist.outputs["Value"], jit.inputs[2])
    R = amount * (rmax + soft + perturb)
    mr = nt.nodes.new("ShaderNodeMapRange")
    mr.inputs[1].default_value = R - soft
    mr.inputs[2].default_value = R
    mr.inputs[3].default_value = 1.0
    mr.inputs[4].default_value = 0.0
    nt.links.new(jit.outputs[0], mr.inputs[0])
    fac = mr.outputs[0]
    lum = nt.nodes.new("ShaderNodeRGBToBW")
    nt.links.new(tex.outputs["Color"], lum.inputs[0])
    ramp = nt.nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.elements[0].position = 0.0
    ramp.color_ramp.elements[0].color = (*shadow, 1)
    ramp.color_ramp.elements[1].position = 1.0
    ramp.color_ramp.elements[1].color = (*high, 1)
    e = ramp.color_ramp.elements.new(0.30)
    e.color = (*mid, 1)
    nt.links.new(lum.outputs[0], ramp.inputs[0])
    mix = nt.nodes.new("ShaderNodeMix")
    mix.data_type = 'RGBA'
    nt.links.new(fac, mix.inputs[0])
    nt.links.new(tex.outputs["Color"], mix.inputs[6])
    nt.links.new(ramp.outputs[0], mix.inputs[7])
    nt.links.new(mix.outputs[2], bsdf.inputs["Base Color"])
    # burning front: fac*(1-fac)*4 peaks at the boundary
    one = nt.nodes.new("ShaderNodeMath")
    one.operation = 'SUBTRACT'
    one.inputs[0].default_value = 1.0
    nt.links.new(fac, one.inputs[1])
    edge = nt.nodes.new("ShaderNodeMath")
    edge.operation = 'MULTIPLY'
    nt.links.new(fac, edge.inputs[0])
    nt.links.new(one.outputs[0], edge.inputs[1])
    est = nt.nodes.new("ShaderNodeMath")
    est.operation = 'MULTIPLY_ADD'
    est.inputs[1].default_value = emit * 4.0
    nt.links.new(edge.outputs[0], est.inputs[0])
    base_glow = nt.nodes.new("ShaderNodeMath")
    base_glow.operation = 'MULTIPLY'
    base_glow.inputs[1].default_value = emit * 0.10
    nt.links.new(fac, base_glow.inputs[0])
    nt.links.new(base_glow.outputs[0], est.inputs[2])
    nt.links.new(est.outputs[0], bsdf.inputs["Emission Strength"])
    # restored gold is polished metal, not clay
    for sock, val in (("Metallic", 0.85), ("Roughness", 0.30)):
        mf = nt.nodes.new("ShaderNodeMix")
        mf.data_type = 'FLOAT'
        mf.inputs[2].default_value = bsdf.inputs[sock].default_value
        mf.inputs[3].default_value = val
        nt.links.new(fac, mf.inputs[0])
        nt.links.new(mf.outputs[0], bsdf.inputs[sock])
    for l in list(nt.links):
        if l.to_node == bsdf and l.to_socket.name == "Emission Color":
            nt.links.remove(l)
    bsdf.inputs["Emission Color"].default_value = (*glow, 1)
    return mix
