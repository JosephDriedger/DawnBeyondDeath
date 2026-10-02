"""
Concept 08 - THE OATH (SOREN.md beat A, Veilwood's Drowned Chapel).
Two young Angels light the first lantern from each other's light and promise to keep each other.
Soren is the warm gold figure; Auren is cold white-blue, the way the game's memory ghosts read.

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
sky_dome(top=(0.004, 0.010, 0.012), horizon=(0.020, 0.040, 0.040), bottom=(0.002, 0.004, 0.005), strength=1.0,
         glows=[dict(dir=(0.0, 1.0, 0.04), color=(0.35, 0.85, 0.70), strength=0.35, sharp=60.0)],
         clouds=0.15, cloud_scale=1.6)

# --- the chapel floor and its broken arch ---------------------------------------------------------
floor_mat = stone_material("Floor", (0.020, 0.024, 0.026), rough=0.28, bump=0.16, scale=1.4, tint2=(0.04, 0.05, 0.05))
bpy.ops.mesh.primitive_plane_add(size=200, location=(0, 0, 0))
bpy.context.active_object.data.materials.append(floor_mat)

rng = random.Random(21)
dark = stone_material("Dark", (0.12, 0.15, 0.16), rough=0.85, bump=0.5, scale=2.0)
bm = bmesh.new()
arch_bm(bm, (0, 5.5, 0), span=9, rise=4.5, depth=2.0, thickness=1.3, pier_h=6.0, pier_w=1.7, seed=5, missing=0.14, drop=0.5)
for i in range(7):
    x = -26 + i * 8.5 + rng.uniform(-2, 2)
    if abs(x) < 7:
        continue
    column_bm(bm, x, 15 + rng.uniform(-3, 8), -0.2, rng.uniform(5, 13), rng.uniform(0.7, 1.1), seed=i, broken=rng.uniform(0.2, 0.9),
              capital=False, plinth=(rng.random() < 0.5))
link_bm(bm, "Chapel", dark)

# --- the two ---------------------------------------------------------------------------------------
ak, cm = animkit()
AV = ak.V


def hold_lantern(rig):
    P = poses.stand(rig, arms=0.2, elbow=20, head=(14, 0), drop=1.5)
    for side in ("Left", "Right"):
        cm.set_arm_vec(P, side, upper=AV(fwd=0.30, left=0.34, up=-0.88), fore=AV(fwd=0.93, left=-0.12, up=0.14))
    return P


auren, a_ms = import_character("Auren", loc=(-0.62, 0, 0), yaw=88)
apply_pose(auren, hold_lantern(ak.get_rig("Auren")))
soren, s_ms = import_character("Soren", loc=(0.62, 0, 0), yaw=-92)
apply_pose(soren, hold_lantern(ak.get_rig("Soren")))

for m in a_ms:
    bb = m.material_slots[0].material.node_tree.nodes["Principled BSDF"]
    bb.inputs["Emission Strength"].default_value = 0.10
for m in s_ms:
    restoration_spatial(m, 1.0, chest=(0.0, 120.0, 0.0), rmax=400.0, emit=0.5)

# --- the lantern, lit from both hands ---------------------------------------------------------------
iron = material("Iron", color=(0.03, 0.03, 0.035), rough=0.5, metal=0.8)
flame = emission_material("Flame", (1.0, 0.78, 0.42), 40.0)
glass = material("Glass", color=(1.0, 0.85, 0.55), rough=0.1, emit=(1.0, 0.8, 0.45), emit_strength=3.0, alpha=0.6)
LZ = 1.02
bpy.ops.mesh.primitive_uv_sphere_add(radius=0.05, location=(0, 0, LZ))
bpy.context.active_object.data.materials.append(flame)
bpy.ops.mesh.primitive_cylinder_add(radius=0.085, depth=0.20, location=(0, 0, LZ))
bpy.context.active_object.data.materials.append(glass)
for dx, dy in ((0.085, 0.085), (-0.085, 0.085), (0.085, -0.085), (-0.085, -0.085)):
    bpy.ops.mesh.primitive_cylinder_add(radius=0.008, depth=0.22, location=(dx * 0.8, dy * 0.8, LZ))
    bpy.context.active_object.data.materials.append(iron)
bpy.ops.mesh.primitive_cone_add(radius1=0.12, radius2=0.01, depth=0.08, location=(0, 0, LZ + 0.14))
bpy.context.active_object.data.materials.append(iron)
bpy.ops.mesh.primitive_cylinder_add(radius=0.10, depth=0.02, location=(0, 0, LZ - 0.11))
bpy.context.active_object.data.materials.append(iron)

light('POINT', (0, 0, LZ), 700, color=(1.0, 0.78, 0.45), size=0.12, name="LanternLight")
light('AREA', (0.5, -7.5, 4.5), 60, color=(0.55, 0.85, 0.78), size=7, target=(0, 0, 1.2), name="SoftKey")
light('SPOT', (-2.2, 3.2, 2.8), 2600, color=(0.55, 0.78, 1.0), size=0.4, spot=34, blend=0.6, target=(-0.62, 0, 1.3), name="AurenRim")
light('SPOT', (2.2, 3.2, 2.8), 3200, color=(1.0, 0.80, 0.48), size=0.4, spot=34, blend=0.6, target=(0.62, 0, 1.3), name="SorenRim")

light('SPOT', (-3.0, -2.5, 6.0), 30000, color=(0.45, 0.80, 0.72), size=1.0, spot=40, blend=0.7, target=(0, 5.5, 3.0), name="ArchWash")
light('SPOT', (4.0, 1.0, 0.4), 3500, color=(1.0, 0.78, 0.45), size=0.5, spot=45, blend=0.7, target=(0, 6.5, 2.5), name="ArchWarm")
fog_volume("Mist", (0, 6, 0.6), (30, 22, 1.4), density=0.02, color=(0.30, 0.46, 0.44), aniso=0.45, noise_scale=0.35)
fog_volume("Haze", (0, 40, 4), (200, 150, 9), density=0.012, color=(0.14, 0.20, 0.20), aniso=0.5, noise_scale=0.05)

cam = camera((0.35, -5.3, 1.25), (0.0, 0.0, 1.22), lens=40)

if FINAL:
    out = render_async("_raw_08.png")
else:
    out = render("_p08.png")
result = {"rendered": out}
