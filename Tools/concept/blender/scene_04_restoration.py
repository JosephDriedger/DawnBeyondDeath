"""
Concept 04 - RESTORATION.  One Corrupt, three moments: consumed -> turning -> restored.
The purified armour shifts from dark violet to warm white-gold (see WORLDS.md, `Restoration`).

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
sky_dome(top=(0.002, 0.002, 0.006), horizon=(0.006, 0.005, 0.012), bottom=(0.002, 0.002, 0.004), strength=1.0,
         glows=[dict(dir=(-0.62, 1.0, 0.05), color=(0.40, 0.22, 0.85), strength=0.10, sharp=90.0),
                dict(dir=(0.0, 1.0, 0.05), color=(1.0, 0.55, 0.22), strength=0.18, sharp=90.0),
                dict(dir=(0.62, 1.0, 0.05), color=(1.0, 0.86, 0.55), strength=0.55, sharp=90.0)],
         clouds=0.04, cloud_scale=1.8)

floor_mat = stone_material("Floor", (0.010, 0.010, 0.014), rough=0.18, bump=0.12, scale=1.5, tint2=(0.03, 0.03, 0.04))
bpy.ops.mesh.primitive_plane_add(size=200, location=(0, 0, 0))
floor = bpy.context.active_object
floor.data.materials.append(floor_mat)

ak, cm = animkit()
XS = (-2.5, 0.0, 2.5)
AMOUNTS = (0.0, 0.62, 1.0)
spec = [lambda r: poses.hunch(r, sag=16, arms=0.14, head=(22, 0), drop=8.0),
        lambda r: poses.hunch(r, sag=6, arms=0.22, head=(6, 0), drop=4.0),
        lambda r: poses.stand(r, arms=0.34, elbow=22, head=(-9, 0), drop=1.5)]
cast = []
for i, (x, amt, pf) in enumerate(zip(XS, AMOUNTS, spec)):
    a, ms = import_character("Corrupt", loc=(x, 0.0, 0), yaw=(-6, 0, 6)[i])
    apply_pose(a, pf(ak.get_rig("Corrupt")))
    for m in ms:
        restoration_spatial(m, amt, emit=2.2) if amt > 0 else None
        if amt == 0:
            bb = m.material_slots[0].material.node_tree.nodes["Principled BSDF"]
            bb.inputs["Emission Strength"].default_value = 1.1
    cast.append((a, ms, x))

light('AREA', (0, -8.5, 6.5), 170, color=(0.70, 0.74, 1.0), size=8, target=(0, 0, 1.0), name="SoftKey")
cols = [((0.55, 0.40, 1.0), 3800), ((1.0, 0.62, 0.34), 3800), ((1.0, 0.88, 0.60), 4600)]
for (a, ms, x), (c, e) in zip(cast, cols):
    light('SPOT', (x + 1.3, 3.0, 2.8), e, color=c, size=0.4, spot=36, blend=0.6, target=(x, 0, 1.2),
          name="Rim%.0f" % x)
light('POINT', (2.5, -0.9, 1.3), 200, color=(1.0, 0.84, 0.5), size=0.3, name="GoldFill")
light('POINT', (0.0, -0.9, 1.3), 90, color=(1.0, 0.66, 0.36), size=0.3, name="EmberFill")
light('POINT', (-2.5, -0.9, 1.3), 60, color=(1.0, 0.72, 0.30), size=0.3, name="VioletEmber")

fog_volume("Mist", (0, 4, 0.9), (34, 26, 2.4), density=0.05, color=(0.42, 0.38, 0.50), aniso=0.45, noise_scale=0.35)

cam = camera((0.0, -6.4, 1.1), (0.0, 0.0, 1.15), lens=34)

if FINAL:
    out = render_async("_raw_04.png")
else:
    out = render("_p04.png")
result = {"rendered": out}
