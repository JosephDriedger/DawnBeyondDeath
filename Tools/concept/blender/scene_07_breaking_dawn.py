"""
Concept 07 - BREAKING DAWN.
The last terrace: Auren and Soren stand side by side at the broken edge and watch the sun come up over a sea of cloud.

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


def smooth(a, b, x):
    t = max(0.0, min(1.0, (x - a) / (b - a)))
    return t * t * (3 - 2 * t)


clear_scene()
render_setup(1920, 1080, samples=(192 if FINAL else 40), exposure=-0.1)
sc = bpy.context.scene
sc.render.image_settings.color_depth = '16'
try:
    sc.view_settings.look = 'AgX - Punchy'
except Exception:
    pass
if not FINAL:
    sc.render.resolution_percentage = 50

world(color=(0, 0, 0), strength=0.0)
sky_dome(top=(0.006, 0.014, 0.07), horizon=(0.20, 0.085, 0.05), bottom=(0.06, 0.03, 0.03), strength=1.0,
         glows=[dict(dir=(0.0, 1.0, 0.07), color=(1.0, 0.62, 0.22), strength=40.0, sharp=900.0),
                dict(dir=(0.0, 1.0, 0.07), color=(1.0, 0.42, 0.10), strength=6.0, sharp=30.0),
                dict(dir=(0.0, 1.0, 0.20), color=(1.0, 0.55, 0.3), strength=0.12, sharp=5.0)],
         clouds=0.7, cloud_scale=3.0)

rng = random.Random(3)
stone = stone_material("Stone", (0.16, 0.15, 0.15), rough=0.85, bump=0.6, scale=2.4, tint2=(0.28, 0.26, 0.24))
darkstone = stone_material("DarkStone", (0.09, 0.085, 0.09), rough=0.9, bump=0.6, scale=2.0)
paving = paving_material("Paving", color=(0.12, 0.11, 0.115), scale=1.2, bump=0.6, rough=0.75, dust_amount=0.15,
                         mortar=(0.02, 0.02, 0.022))

# --- terrace ------------------------------------------------------------------------------
bm = bmesh.new()
box_bm(bm, (0, -12, -1.5), (46, 30, 3.0), jitter=0.0, seed=1)
link_bm(bm, "Terrace", paving, smooth=False)
bm = bmesh.new()
# ragged edge blocks and a cliff face dropping into cloud
for i in range(40):
    x = rng.uniform(-22, 22)
    box_bm(bm, (x, 3.0 + rng.uniform(-0.6, 0.8), -1.4 - rng.uniform(0, 2.0)), (rng.uniform(1.2, 3.0), rng.uniform(1.0, 2.4), rng.uniform(1.0, 2.6)),
           rot_z=rng.uniform(-0.3, 0.3), jitter=0.06, seed=i)
box_bm(bm, (0, 2.0, -40), (60, 4.0, 76), jitter=0.0, seed=200)
link_bm(bm, "Cliff", darkstone, smooth=False)

# ruined balustrade + a broken arch
bm = bmesh.new()
for i, x in enumerate([-16, -12, -8.5, 9.5, 13, 17, 20]):
    column_bm(bm, x, rng.uniform(0.2, 1.4), -0.2, rng.uniform(1.2, 9.0), rng.uniform(0.5, 0.75), seed=50 + i, broken=rng.uniform(0.2, 0.8),
              capital=False, plinth=True)
arch_bm(bm, (-15.0, -9, 0), span=8, rise=5, depth=2.2, thickness=1.3, pier_h=9, pier_w=1.8, seed=8, missing=0.35, drop=0.5, rot_z=0.35)
arch_bm(bm, (16.0, -13, 0), span=9, rise=6, depth=2.2, thickness=1.4, pier_h=12, pier_w=2.0, seed=9, missing=0.3, drop=0.6, rot_z=-0.3)
link_bm(bm, "Ruins", stone)
scatter_rocks(darkstone, 160, (-22, -26, 22, 2), 12, size=(0.05, 0.5), name="Rubble")

# --- distant peaks above the clouds ---------------------------------------------------------------
peak_mat = stone_material("Peaks", (0.05, 0.05, 0.075), rough=0.95, bump=0.3, scale=0.05)


def PH(x, y):
    wy = y + 900.0
    return (ridged((x * 0.0022, y * 0.0022, 3.0), 4, h=1.1) * 60 + fbm((x * 0.006, y * 0.006, 1.0), 3) * 30) * smooth(-150, 500, y) - 40


terrain("Peaks", 2600, 420, PH, peak_mat, loc=(0, 1400, 0))

# --- characters ------------------------------------------------------------------------------------
ak, cm = animkit()
a_arm, a_meshes = import_character("Auren", loc=(-1.25, -0.2, 0), yaw=180)
apply_pose(a_arm, poses.stand(ak.get_rig("Auren"), arms=0.10, elbow=14, head=(-9, 0), drop=1.5))
for m in a_meshes:
    m.material_slots[0].material.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 0.10
s_arm, s_meshes = import_character("Soren", loc=(1.25, -0.2, 0), yaw=180)
apply_pose(s_arm, poses.stand_tall(ak.get_rig("Soren"), head=(-8, 0)))
for m in s_meshes:
    m.material_slots[0].material.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 0.35

# --- light --------------------------------------------------------------------------------------------
sun = light('SUN', (0, 0, 10), 5.0, color=(1.0, 0.68, 0.38), size=3, name="Dawn")
sun.rotation_euler = (math.radians(96), 0, math.radians(180))
light('AREA', (0, -12, 5), 700, color=(1.0, 0.78, 0.58), size=10, target=(0, 0, 1.3), name="WarmFill")
light('AREA', (-10, -6, 9), 200, color=(0.55, 0.65, 1.0), size=10, target=(0, 0, 1.3), name="SkyFill")

# --- clouds -----------------------------------------------------------------------------------------------
def CH(x, y):
    return fbm((x * 0.012, y * 0.012, 2.0), 5) * 8 + ridged((x * 0.05, y * 0.05, 7.0), 3) * 1.8 - 4.0 - 60.0 * (1 - smooth(-690, -560, y))


cloud_mat = material("CloudSea", color=(0.92, 0.62, 0.50), rough=1.0, emit=(1.0, 0.5, 0.3), emit_strength=0.6)
terrain("CloudSea", 1500, 340, CH, cloud_mat, loc=(0, 720, -5))
fog_volume("CloudNear", (0, 40, -6), (300, 90, 8), density=0.03, color=(0.95, 0.72, 0.58), aniso=0.55, noise_scale=0.04)
fog_volume("Haze", (0, 250, 30), (1800, 900, 120), density=0.0007, color=(0.9, 0.5, 0.3), aniso=0.7, noise_scale=0.004)

mote = bpy.data.materials.new("Mote")
mote.use_nodes = True
mb = mote.node_tree.nodes["Principled BSDF"]
mb.inputs["Base Color"].default_value = (1.0, 0.85, 0.6, 1)
mb.inputs["Emission Color"].default_value = (1.0, 0.75, 0.4, 1)
mb.inputs["Emission Strength"].default_value = 3.0
flakes("Motes", 500, (0, 8, 1.0), 16, mote, size=(0.006, 0.016), seed=6, height=(0.0, 9.0), streak=0.4)

# --- camera --------------------------------------------------------------------------------------------------
target = bpy.data.objects.new("FocusTarget", None)
sc.collection.objects.link(target)
target.location = (0, -0.2, 1.2)
cam = camera((0.5, -5.4, 1.0), (0.0, 30.0, 4.6), lens=30, fstop=(2.8 if FINAL else 0), dof_obj=target)

if FINAL:
    out = render_async("_raw_07.png")
else:
    out = render("_p07.png")
result = {"rendered": out}
