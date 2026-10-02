"""
Concept 09 - LAUGHING (SOREN.md beat B, the Ember Quarter fountain plaza, when it was a street of lit windows).
Auren lets a little light go; Soren, who has been serious all day, laughs.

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
render_setup(1920, 1080, samples=(192 if FINAL else 40), exposure=-0.5)
sc = bpy.context.scene
sc.render.image_settings.color_depth = '16'
try:
    sc.view_settings.look = 'AgX - Punchy'
except Exception:
    pass
if not FINAL:
    sc.render.resolution_percentage = 50

world(color=(0, 0, 0), strength=0.0)
sky_dome(top=(0.006, 0.008, 0.030), horizon=(0.10, 0.045, 0.03), bottom=(0.01, 0.008, 0.012), strength=1.0,
         glows=[dict(dir=(0.0, 1.0, 0.02), color=(1.0, 0.55, 0.22), strength=0.9, sharp=40.0)],
         clouds=0.2, cloud_scale=1.8)

# --- the street: paving, and two rows of houses with lit windows -----------------------------------------
pave = paving_material("Paving", color=(0.10, 0.10, 0.12))
bpy.ops.mesh.primitive_plane_add(size=120, location=(0, 20, 0))
bpy.context.active_object.data.materials.append(pave)

wall = stone_material("Wall", (0.16, 0.14, 0.15), rough=0.9, bump=0.4, scale=2.0)
window = glow_material("Window", (1.0, 0.72, 0.36), strength=9.0)
rng = random.Random(9)
for side in (-1, 1):
    y = 3.0
    while y < 46:
        depth = rng.uniform(4.0, 6.5)
        h = rng.uniform(6.5, 11.0)
        bpy.ops.mesh.primitive_cube_add(size=1, location=(side * 6.2, y + depth / 2, h / 2))
        b = bpy.context.active_object
        b.scale = (3.0, depth, h)
        b.data.materials.append(wall)
        face = side * (6.2 - 1.5)
        for wy in (y + 1.0, y + depth - 1.0):
            for wz in (2.4, 5.0, 7.6):
                if wz < h - 1 and rng.random() < 0.85:
                    bpy.ops.mesh.primitive_plane_add(size=1, location=(face - side * 0.02, wy, wz))
                    w = bpy.context.active_object
                    w.rotation_euler = (math.radians(90), 0, math.radians(90))
                    w.scale = (0.9, 1.3, 1.0)
                    w.data.materials.append(window)
        y += depth + rng.uniform(0.2, 0.8)

# the dry fountain in the plaza behind them
bpy.ops.mesh.primitive_cylinder_add(radius=2.2, depth=0.6, location=(0, 11, 0.3))
bpy.context.active_object.data.materials.append(wall)
bpy.ops.mesh.primitive_cylinder_add(radius=0.5, depth=2.2, location=(0, 11, 1.4))
bpy.context.active_object.data.materials.append(wall)

# --- the two -----------------------------------------------------------------------------------------
ak, cm = animkit()
AV = ak.V


def auren_pose(rig):
    P = poses.stand(rig, arms=0.2, elbow=20, head=(-4, 8), drop=1.5)
    # left palm raised, offering a mote of light; right hand loose
    cm.set_arm_vec(P, "Left", upper=AV(fwd=0.35, left=0.25, up=-0.85), fore=AV(fwd=0.80, left=-0.05, up=0.55))
    return P


def soren_laugh(rig):
    P = poses.stand(rig, arms=0.2, elbow=20, head=(-22, -10), lean=-7, drop=1.5)
    # one hand to his chest, the other on his side: a laugh that surprised him
    cm.set_arm_vec(P, "Right", upper=AV(fwd=0.25, left=0.20, up=-0.92), fore=AV(fwd=0.55, left=-0.65, up=0.45))
    return P


auren, a_ms = import_character("Auren", loc=(-0.85, 0, 0), yaw=76)
apply_pose(auren, auren_pose(ak.get_rig("Auren")))
soren, s_ms = import_character("Soren", loc=(0.85, 0, 0), yaw=-72)
apply_pose(soren, soren_laugh(ak.get_rig("Soren")))
for m in a_ms:
    bb = m.material_slots[0].material.node_tree.nodes["Principled BSDF"]
    bb.inputs["Emission Strength"].default_value = 0.10
for m in s_ms:
    restoration_spatial(m, 1.0, chest=(0.0, 120.0, 0.0), rmax=400.0, emit=0.5)

# the mote Auren has let go
mote = emission_material("Mote", (1.0, 0.86, 0.55), 60.0)
bpy.ops.mesh.primitive_uv_sphere_add(radius=0.05, location=(-0.30, -0.1, 1.55))
bpy.context.active_object.data.materials.append(mote)
light('POINT', (-0.30, -0.15, 1.55), 500, color=(1.0, 0.82, 0.5), size=0.1, name="MoteLight")

light('AREA', (0.0, -7.0, 4.5), 90, color=(1.0, 0.74, 0.46), size=8, target=(0, 0, 1.2), name="WindowKey")
light('SPOT', (-2.4, 3.0, 2.8), 2200, color=(0.6, 0.78, 1.0), size=0.4, spot=34, blend=0.6, target=(-1.0, 0, 1.3), name="AurenRim")
light('SPOT', (2.6, 3.0, 2.8), 3600, color=(1.0, 0.78, 0.46), size=0.4, spot=34, blend=0.6, target=(1.0, 0, 1.3), name="SorenRim")
fog_volume("Haze", (0, 22, 4), (30, 60, 9), density=0.008, color=(0.40, 0.28, 0.22), aniso=0.5, noise_scale=0.1)

cam = camera((0.5, -5.2, 1.3), (0.0, 0.0, 1.3), lens=38)

if FINAL:
    out = render_async("_raw_09.png")
else:
    out = render("_p09.png")
result = {"rendered": out}
