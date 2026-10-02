"""
Concept 11 - THE SICKNESS (SOREN.md beat F, the Library of Names).
Soren leans on the wall and hides a shaking hand in his sleeve; Auren sees the black veins at his wrist
and says nothing. The first time the dark appears in him.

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
render_setup(1920, 1080, samples=(192 if FINAL else 40), exposure=-0.3)
sc = bpy.context.scene
sc.render.image_settings.color_depth = '16'
try:
    sc.view_settings.look = 'AgX - Punchy'
except Exception:
    pass
if not FINAL:
    sc.render.resolution_percentage = 50

world(color=(0, 0, 0), strength=0.0)
sky_dome(top=(0.002, 0.002, 0.008), horizon=(0.010, 0.010, 0.022), bottom=(0.002, 0.002, 0.004), strength=1.0,
         glows=[], clouds=0.0)

# --- the reading room: pale stone floor, a long wall of name-shelves behind them ------------------------------
floor_mat = stone_material("Floor", (0.06, 0.065, 0.08), rough=0.30, bump=0.14, scale=1.4, tint2=(0.09, 0.10, 0.12))
bpy.ops.mesh.primitive_plane_add(size=80, location=(0, 10, 0))
bpy.context.active_object.data.materials.append(floor_mat)

wall_mat = stone_material("Wall", (0.10, 0.11, 0.13), rough=0.85, bump=0.4, scale=2.0)
bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 3.2, 4.5))
w = bpy.context.active_object
w.scale = (40, 0.6, 9)
w.data.materials.append(wall_mat)

# shelves: tall slots in the wall, each holding a row of small name-tablets (pale blocks)
tab = stone_material("Tablet", (0.30, 0.32, 0.36), rough=0.6, bump=0.3, scale=3.0)
rng = random.Random(31)
bm = bmesh.new()
for col in range(-9, 10):
    for row in range(5):
        if rng.random() < 0.1:
            continue
        box_bm(bm, (col * 1.05, 2.82, 0.8 + row * 1.5), (0.8, 0.12, 1.1), jitter=0.01, seed=col * 7 + row)
link_bm(bm, "Names", tab)

# the hand-prints Auren found on the wall at shoulder height (SOREN.md 3.3)
hp = stone_material("Print", (0.03, 0.03, 0.04), rough=0.9, bump=0.2, scale=2.0)
for i in range(3):
    bpy.ops.mesh.primitive_cube_add(size=1, location=(-1.2 + i * 0.16, 2.80, 1.62 + 0.05 * i))
    pr = bpy.context.active_object
    pr.scale = (0.1, 0.02, 0.17)
    pr.data.materials.append(hp)

# --- the two ---------------------------------------------------------------------------------------------
ak, cm = animkit()
AV = ak.V


def soren_leaning(rig):
    P = poses.stand(rig, arms=0.2, elbow=20, head=(10, 12), lean=8, drop=1.5)
    # right arm folded in to his chest: the sleeve hides the wrist
    cm.set_arm_vec(P, "Right", upper=AV(fwd=0.15, left=0.15, up=-0.95), fore=AV(fwd=0.55, left=-0.75, up=0.35))
    return P


def auren_watching(rig):
    P = poses.stand(rig, arms=0.18, elbow=22, head=(6, -14), drop=1.5)
    cm.set_arm_vec(P, "Right", upper=AV(fwd=0.30, left=0.30, up=-0.88), fore=AV(fwd=0.55, left=-0.45, up=0.35))
    return P


auren, a_ms = import_character("Auren", loc=(1.6, -1.5, 0), yaw=-142)
apply_pose(auren, auren_watching(ak.get_rig("Auren")))
soren, s_ms = import_character("Soren", loc=(-1.2, 1.4, 0), yaw=35)
apply_pose(soren, soren_leaning(ak.get_rig("Soren")))
for m in a_ms:
    bb = m.material_slots[0].material.node_tree.nodes["Principled BSDF"]
    bb.inputs["Emission Strength"].default_value = 0.12
for m in s_ms:
    restoration_spatial(m, 1.0, chest=(0.0, 120.0, 0.0), rmax=400.0, emit=0.4)

# the black veins at his wrist: violet threads crawling out of the cuff (approximate wrist position)
violet = emission_material("Vein", (0.50, 0.20, 1.0), 18.0)
for i, (dx, dz, ang) in enumerate(((0.00, 0.00, 0), (0.03, 0.05, 25), (-0.03, 0.09, -20), (0.02, 0.14, 40))):
    bpy.ops.mesh.primitive_cylinder_add(radius=0.004, depth=0.16, location=(-1.45 + dx, 0.45, 1.18 + dz))
    v = bpy.context.active_object
    v.rotation_euler = (math.radians(80), math.radians(ang), math.radians(20))
    v.data.materials.append(violet)
light('POINT', (-1.45, 0.35, 1.2), 60, color=(0.55, 0.3, 1.0), size=0.08, name="VeinGlow")

# tall windows' light, falling in long bars from the left
light('SPOT', (-9.0, -4.0, 8.5), 60000, color=(0.65, 0.78, 1.0), size=1.5, spot=30, blend=0.5, target=(0.0, 0.5, 0.8), name="WindowLight")
light('AREA', (1.0, -6.0, 3.0), 45, color=(0.7, 0.75, 1.0), size=6, target=(0, 0, 1.2), name="Soft")
light('SPOT', (-2.0, 4.8, 3.0), 2200, color=(1.0, 0.80, 0.50), size=0.4, spot=34, blend=0.6, target=(-1.2, 1.4, 1.3), name="SorenRim")
fog_volume("Dust", (0, 3, 3.0), (30, 14, 6), density=0.012, color=(0.45, 0.48, 0.60), aniso=0.6, noise_scale=0.2)

cam = camera((0.2, -6.2, 1.35), (0.2, 0.2, 1.3), lens=36)

if FINAL:
    out = render_async("_raw_11.png")
else:
    out = render("_p11.png")
result = {"rendered": out}
