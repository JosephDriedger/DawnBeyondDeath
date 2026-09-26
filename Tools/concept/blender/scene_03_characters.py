"""
Concept 03 - CHARACTER LINE-UP.
Auren, Soren, a Corrupt and a Lurker on a dark glass floor, each lit by the kind of light they carry.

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
sky_dome(top=(0.002, 0.002, 0.006), horizon=(0.008, 0.006, 0.014), bottom=(0.002, 0.002, 0.004), strength=1.0,
         glows=[dict(dir=(0.0, 1.0, 0.03), color=(1.0, 0.30, 0.08), strength=0.5, sharp=160.0)],
         clouds=0.25, cloud_scale=1.8)

# --- floor: dark glassy stone ------------------------------------------------
floor_mat = stone_material("Floor", (0.010, 0.010, 0.014), rough=0.20, bump=0.14, scale=1.5, tint2=(0.03, 0.03, 0.04))
bpy.ops.mesh.primitive_plane_add(size=200, location=(0, 0, 0))
floor = bpy.context.active_object
floor.data.materials.append(floor_mat)

# --- back-drop ruins (soft silhouettes) ------------------------------------------
rng = random.Random(11)
dark = stone_material("Dark", (0.03, 0.03, 0.038), rough=0.9, bump=0.5, scale=2.0)
bm = bmesh.new()
for i in range(12):
    x = -60 + i * 10.5 + rng.uniform(-3, 3)
    if -14 < x < 14:
        continue
    column_bm(bm, x, 34 + rng.uniform(-4, 10), -0.2, rng.uniform(12, 30), rng.uniform(1.2, 2.0), seed=i, broken=rng.uniform(0.2, 1.0),
              capital=False, plinth=(rng.random() < 0.5))
arch_bm(bm, (0, 30, 0), span=20, rise=10, depth=4.5, thickness=2.6, pier_h=17, pier_w=3.8, seed=3, missing=0.12, drop=0.9)
link_bm(bm, "Backdrop", dark)

# --- the four ------------------------------------------------------------------------
ak, cm = animkit()
cast = {}
spec = [("Auren", -2.55, 0.3, +16, lambda r: poses.stand(r, arms=0.24, elbow=16, head=(3, -6), drop=1.5)),
        ("Soren", 0.0, 2.7, 0, lambda r: poses.stand_tall(r, arms=0.03, head=(-5, 0))),
        ("Corrupt", 2.7, 0.6, -13, lambda r: poses.hunch(r, sag=12, arms=0.18, head=(16, 0), drop=7.0)),
        ("Lurker", 0.55, -1.7, +5, lambda r: poses.lurk(r, sag=38))]
for name, x, y, yaw, pf in spec:
    a, ms = import_character(name, loc=(x, y, 0), yaw=yaw)
    apply_pose(a, pf(ak.get_rig(name)))
    cast[name] = (a, ms, x, y)
for name, strength in (("Auren", 0.12), ("Soren", 1.3), ("Corrupt", 1.1), ("Lurker", 0.0)):
    for m in cast[name][1]:
        bb = m.material_slots[0].material.node_tree.nodes["Principled BSDF"]
        bb.inputs["Emission Strength"].default_value = strength
        if name == "Lurker":
            bb.inputs["Roughness"].default_value = 0.22


def rim(name, cx, cy, off, z, energy, color, target_z, spot=34):
    light('SPOT', (cx + off[0], cy + off[1], z), energy, color=color, size=0.4, spot=spot, blend=0.6,
          target=(cx, cy, target_z), name=name)


light('AREA', (0, -8.5, 6.5), 200, color=(0.65, 0.72, 1.0), size=8, target=(0, 0, 1.0), name="SoftKey")
ax, ay = cast["Auren"][2:]
light('POINT', (ax + 0.2, ay - 0.9, 1.15), 260, color=(1.0, 0.84, 0.52), size=0.3, name="AurenGlow")
rim("AurenRim", ax, ay, (0.9, 3.0), 2.6, 3000, (1.0, 0.82, 0.5), 1.2)
sx, sy = cast["Soren"][2:]
rim("SorenRim", sx, sy, (1.4, 3.4), 3.0, 6200, (0.58, 0.42, 1.0), 1.3, spot=36)
rim("SorenRimL", sx, sy, (-1.6, 2.6), 2.4, 2600, (0.5, 0.4, 0.95), 1.2, spot=30)
light('POINT', (sx, sy - 3.2, 1.9), 40, color=(0.7, 0.75, 1.0), size=0.4, name="SorenFace")
cx_, cy_ = cast["Corrupt"][2:]
light('POINT', (cx_, cy_ - 0.6, 1.3), 90, color=(1.0, 0.72, 0.30), size=0.3, name="CorruptEmber")
rim("CorruptRim", cx_, cy_, (1.3, 3.0), 2.8, 3800, (0.55, 0.4, 1.0), 1.2, spot=36)
lx, ly = cast["Lurker"][2:]
rim("LurkerRim", lx, ly, (-0.6, 2.6), 2.4, 2200, (0.92, 0.88, 0.78), 0.6, spot=30)
rim("LurkerSide", lx, ly, (2.6, -2.4), 2.0, 700, (0.85, 0.8, 0.9), 0.7, spot=28)

# --- mist -----------------------------------------------------------------------------------
fog_volume("Mist", (0, 6, 0.9), (34, 30, 2.4), density=0.05, color=(0.42, 0.38, 0.50), aniso=0.45, noise_scale=0.35)
fog_volume("Haze", (0, 14, 3), (70, 40, 6), density=0.0012, color=(0.18, 0.16, 0.24), aniso=0.5, noise_scale=0.05)

# --- camera ------------------------------------------------------------------------------------
cam = camera((0.1, -6.6, 1.0), (0.0, 0.9, 1.15), lens=34)

if FINAL:
    out = render_async("_raw_03.png")
else:
    out = render("_p03.png")
result = {"rendered": out}
