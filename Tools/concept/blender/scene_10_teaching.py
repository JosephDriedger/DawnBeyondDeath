"""
Concept 10 - TEACHING (SOREN.md beat C, the Standing Stones / the Lantern Titan summit).
Soren stands behind Auren, his hand over Auren's, holding the Beam steady at a sky full of stars.

Run in Blender:  QUALITY = "preview" | "final"  then exec(open(this file).read())
"""
import math
import random
import sys

exec(open("D:/DawnBeyondDeath/Tools/concept/blender/bl_common.py").read())
exec(open("D:/DawnBeyondDeath/Tools/concept/blender/bl_env.py").read())
if "D:/DawnBeyondDeath/Tools/concept/blender/" not in sys.path:
    sys.path.insert(0, "D:/DawnBeyondDeath/Tools/concept/blender/")
import importlib
import poses
importlib.reload(poses)

QUALITY = globals().get("QUALITY", "preview")
FINAL = QUALITY == "final"

clear_scene()
render_setup(1920, 1080, samples=(192 if FINAL else 40), exposure=-0.2)
sc = bpy.context.scene
sc.render.image_settings.color_depth = '16'
try:
    sc.view_settings.look = 'AgX - Punchy'
except Exception:
    pass
if not FINAL:
    sc.render.resolution_percentage = 50

world(color=(0, 0, 0), strength=0.0)
sky_dome(top=(0.002, 0.004, 0.020), horizon=(0.020, 0.040, 0.060), bottom=(0.002, 0.003, 0.006), strength=1.0,
         glows=[dict(dir=(0.35, 1.0, 0.25), color=(0.55, 0.80, 1.0), strength=0.25, sharp=70.0)],
         clouds=0.05, cloud_scale=1.4)

# stars
rng = random.Random(4)
star = emission_material("Star", (0.8, 0.9, 1.0), 40.0)
for i in range(260):
    a = rng.uniform(0, 2 * math.pi)
    e = rng.uniform(0.12, 1.2)
    r = 400.0
    p = (r * math.cos(e) * math.sin(a), r * math.cos(e) * math.cos(a) + 0.0, r * math.sin(e))
    if p[1] < 20:
        continue
    bpy.ops.mesh.primitive_uv_sphere_add(radius=rng.uniform(0.35, 0.9), location=p, segments=8, ring_count=6)
    bpy.context.active_object.data.materials.append(star)

# the summit: a stone terrace and a ring of standing stones
floor_mat = stone_material("Floor", (0.030, 0.034, 0.040), rough=0.35, bump=0.2, scale=1.4, tint2=(0.05, 0.06, 0.07))
bpy.ops.mesh.primitive_plane_add(size=120, location=(0, 20, 0))
bpy.context.active_object.data.materials.append(floor_mat)
dark = stone_material("Stones", (0.06, 0.07, 0.085), rough=0.85, bump=0.5, scale=2.0)
bm = bmesh.new()
for i in range(9):
    a = math.radians(-70 + i * 17.5)
    box_bm(bm, (14 * math.sin(a), 14 * math.cos(a) + 3, 2.2), (1.0 + rng.uniform(0, 0.8), 0.9, rng.uniform(4.0, 6.5)),
           rot_z=a, jitter=0.05, seed=i, chip=0.2)
link_bm(bm, "Standing", dark)

# --- the two ---------------------------------------------------------------------------------------------
ak, cm = animkit()
AV = ak.V


def auren_beam(rig):
    P = poses.stand(rig, arms=0.2, elbow=20, head=(-20, 0), lean=-3, drop=1.5)
    cm.set_arm_vec(P, "Right", upper=AV(fwd=0.70, left=0.10, up=0.35), fore=AV(fwd=0.80, left=-0.05, up=0.55))
    cm.set_arm_vec(P, "Left", upper=AV(fwd=0.25, left=0.40, up=-0.80), fore=AV(fwd=0.55, left=0.35, up=-0.30))
    return P


def soren_steady(rig):
    P = poses.stand(rig, arms=0.2, elbow=20, head=(-14, 0), drop=1.5)
    cm.set_arm_vec(P, "Right", upper=AV(fwd=0.80, left=0.0, up=0.45), fore=AV(fwd=0.82, left=-0.05, up=0.52))
    cm.set_arm_vec(P, "Left", upper=AV(fwd=0.25, left=0.40, up=-0.80), fore=AV(fwd=0.55, left=0.35, up=-0.30))
    return P


# Auren in front facing the camera's right (+X); Soren half a step behind, a little taller
auren, a_ms = import_character("Auren", loc=(0.0, 0.0, 0), yaw=82)
apply_pose(auren, auren_beam(ak.get_rig("Auren")))
soren, s_ms = import_character("Soren", loc=(-0.38, 0.12, 0), yaw=80)
apply_pose(soren, soren_steady(ak.get_rig("Soren")))
for m in a_ms:
    bb = m.material_slots[0].material.node_tree.nodes["Principled BSDF"]
    bb.inputs["Emission Strength"].default_value = 0.12
for m in s_ms:
    restoration_spatial(m, 1.0, chest=(0.0, 120.0, 0.0), rmax=400.0, emit=0.5)

# the Beam, up and out into the stars
beam = emission_material("Beam", (1.0, 0.90, 0.62), 25.0)
d = mathutils.Vector((0.80, 0.10, 0.60)).normalized()
start = mathutils.Vector((0.45, 0.0, 1.42))
length = 60.0
bpy.ops.mesh.primitive_cylinder_add(radius=0.05, depth=length, location=start + d * length / 2)
bo = bpy.context.active_object
bo.rotation_euler = d.to_track_quat('Z', 'Y').to_euler()
bo.data.materials.append(beam)
bpy.ops.mesh.primitive_uv_sphere_add(radius=0.12, location=start)
bpy.context.active_object.data.materials.append(beam)
light('POINT', tuple(start), 900, color=(1.0, 0.86, 0.55), size=0.2, name="BeamGlow")

light('AREA', (-1.5, -7.0, 5.0), 90, color=(0.55, 0.72, 1.0), size=7, target=(0, 0, 1.3), name="MoonKey")
light('SPOT', (-3.0, 3.5, 3.2), 3600, color=(1.0, 0.80, 0.48), size=0.4, spot=34, blend=0.6, target=(-0.55, 0.65, 1.3), name="SorenRim")
light('SPOT', (3.0, 4.0, 3.0), 2400, color=(0.6, 0.78, 1.0), size=0.4, spot=34, blend=0.6, target=(0, 0, 1.3), name="AurenRim")
fog_volume("Mist", (0, 6, 0.5), (40, 30, 1.2), density=0.02, color=(0.30, 0.38, 0.52), aniso=0.45, noise_scale=0.3)

cam = camera((0.6, -5.4, 1.2), (0.55, 0.0, 1.55), lens=32)

if FINAL:
    out = render_async("_raw_10.png")
else:
    out = render("_p10.png")
result = {"rendered": out}
