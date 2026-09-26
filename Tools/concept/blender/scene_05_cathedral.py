"""
Concept 05 - THE CATHEDRAL OF SILENCE (nave).
Auren walks the nave toward the rose window; frozen angels stand in the aisles; Soren waits on the dais.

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
render_setup(1920, 1080, samples=(192 if FINAL else 48), exposure=-0.6)
sc = bpy.context.scene
sc.render.image_settings.color_depth = '16'
try:
    sc.view_settings.look = 'AgX - Punchy'
except Exception:
    pass
if not FINAL:
    sc.render.resolution_percentage = 50

world(color=(0.002, 0.003, 0.008), strength=1.0)
rng = random.Random(5)

stone = stone_material("Stone", (0.11, 0.115, 0.13), rough=0.8, bump=0.5, scale=2.2, tint2=(0.2, 0.21, 0.24))
darkstone = stone_material("DarkStone", (0.05, 0.052, 0.062), rough=0.85, bump=0.6, scale=2.0)
statue_mat = stone_material("StatueStone", (0.12, 0.125, 0.14), rough=0.7, bump=0.2, scale=6.0, tint2=(0.24, 0.25, 0.28))
paving = paving_material("Paving", color=(0.055, 0.058, 0.07), scale=1.6, bump=0.5, rough=0.32, dust_amount=0.05,
                         mortar=(0.008, 0.008, 0.011))

# --- floor ---------------------------------------------------------------------------
bpy.ops.mesh.primitive_plane_add(size=1, location=(0, 70, 0))
fl = bpy.context.active_object
fl.scale = (52, 160, 1)
fl.data.materials.append(paving)

# --- nave structure ------------------------------------------------------------------
bm = bmesh.new()
YS = [16 + 15 * i for i in range(8)]
for i, y in enumerate(YS):
    arch_bm(bm, (0, y, 0), span=27, rise=13, depth=3.2, thickness=2.6, pier_h=30, pier_w=3.4, seed=10 + i, missing=0.06 + 0.03 * i,
            drop=0.6)
    # aisle piers behind the statues, tying into the walls
    for side in (-1, 1):
        column_bm(bm, side * 21.5, y, -0.2, 34, 1.6, seed=100 + i * 2 + (side > 0), broken=0.0, capital=True, plinth=True)
# side walls with lancet gaps
for side in (-1, 1):
    box_bm(bm, (side * 30, 70, 20), (2.5, 160, 40), jitter=0.0, seed=1)
link_bm(bm, "Nave", stone)

# broken tops / fallen debris in the middle distance
bm = bmesh.new()
for i in range(60):
    x = rng.uniform(-24, 24)
    y = rng.uniform(8, 120)
    if abs(x) < 2.6 and y < 100:
        continue
    box_bm(bm, (x, y, 0.15), (rng.uniform(0.4, 1.8), rng.uniform(0.4, 1.4), rng.uniform(0.15, 0.5)), rot_z=rng.uniform(0, 3.14),
           rot_x=rng.uniform(-0.2, 0.2), jitter=0.06, seed=i)
link_bm(bm, "Debris", darkstone, smooth=False)

# --- rose window ---------------------------------------------------------------------
gm = glow_material("Rose", (0.62, 0.74, 1.0), 9.0)
bpy.ops.mesh.primitive_circle_add(vertices=64, radius=10.5, fill_type='NGON', location=(0, 132, 34), rotation=(math.radians(90), 0, 0))
rose = bpy.context.active_object
rose.data.materials.append(gm)
bm = bmesh.new()
for k in range(8):
    a = k * math.pi / 8
    box_bm(bm, (0, 131.6, 34), (0.55, 0.5, 22.0), rot_y=a, jitter=0.0, seed=k)
for r in (3.6, 7.0):
    for k in range(24):
        a = k * math.tau / 24
        box_bm(bm, (r * math.cos(a), 131.6, 34 + r * math.sin(a)), (0.5, 0.5, 2 * math.pi * r / 24 + 0.05), rot_y=a + math.pi / 2,
               jitter=0.0, seed=k)
for k in range(48):
    a = k * math.tau / 48
    box_bm(bm, (10.6 * math.cos(a), 131.6, 34 + 10.6 * math.sin(a)), (1.0, 1.4, 1.75), rot_y=a + math.pi / 2, jitter=0.0, seed=k)
link_bm(bm, "RoseTracery", darkstone, smooth=False)
# the wall the window sits in, and two lancets beneath it
box_bm(bm2 := bmesh.new(), (0, 136.5, 25), (70, 5, 50), jitter=0.0, seed=2)
link_bm(bm2, "EndWall", darkstone, smooth=False)

# --- dais + altar ----------------------------------------------------------------------
bm = bmesh.new()
for i in range(4):
    box_bm(bm, (0, 116 + i * 2.0, 0.25 + i * 0.5), (24 - i * 3, 6, 0.5 + i * 1.0), jitter=0.0, seed=i)
box_bm(bm, (0, 124, 3.4), (7, 2.6, 2.4), jitter=0.02, seed=9)
link_bm(bm, "Dais", stone, smooth=False)

# --- frozen angels in the aisles ---------------------------------------------------------
ak, cm = animkit()
variants = []
for tag, pfn in (("open", lambda r: poses.reach(r)), ("raised", lambda r: poses.raised(r, 0.55)),
                 ("bowed", lambda r: poses.stand(r, arms=0.04, head=(26, 0), elbow=40))):
    a_arm, a_meshes = import_character("Auren", loc=(0, 0, 0), yaw=0)
    apply_pose(a_arm, pfn(ak.get_rig("Auren")))
    bpy.context.view_layer.update()
    st = bake_static(a_meshes[0], "Statue_" + tag, mat=statue_mat)
    st.hide_render = True
    st.hide_viewport = True
    variants.append(st)
    bpy.data.objects.remove(a_meshes[0], do_unlink=True)
    bpy.data.objects.remove(a_arm, do_unlink=True)

pl = bmesh.new()
for i, y in enumerate(YS[:-1]):
    yy = y + 7.5
    for side in (-1, 1):
        x = side * 10.2
        box_bm(pl, (x, yy, 0.6), (2.6, 2.6, 1.4), jitter=0.03, seed=300 + i)
        instance_of(variants[(i + (side > 0)) % 3], "Angel%d_%d" % (i, side), loc=(x, yy, 1.3),
                    rot=(0, 0, (math.pi / 2 if side < 0 else -math.pi / 2)), scale=3.6)
link_bm(pl, "AngelPlinths", stone, smooth=False)

# --- Soren on the dais ------------------------------------------------------------------------
s_arm, s_meshes = import_character("Soren", loc=(0, 121, 2.0), yaw=180)
apply_pose(s_arm, poses.stand_tall(ak.get_rig("Soren")))
for m in s_meshes:
    m.material_slots[0].material.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 1.4
light('POINT', (0, 119, 5), 60000, color=(0.6, 0.4, 1.0), size=1.0, name="SorenGlow")

# --- Auren -----------------------------------------------------------------------------------
arm, meshes = import_character("Auren", loc=(0.3, 4.0, 0.0), yaw=180)
apply_pose(arm, poses.walk(ak.get_rig("Auren"), 0.30, "walk"))
for m in meshes:
    m.material_slots[0].material.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 0.2
light('POINT', (0.3, 3.5, 1.1), 260, color=(1.0, 0.84, 0.52), size=0.4, name="AurenGlow")
light('POINT', (0.3, 6.0, 1.8), 90, color=(1.0, 0.92, 0.78), size=0.6, name="AurenAhead")

# --- light from the rose window --------------------------------------------------------------------
light('SPOT', (0, 130, 34), 6.0e5, color=(0.62, 0.74, 1.0), size=6, spot=58, blend=0.9, target=(0, 10, 0), name="RoseShaft")
light('AREA', (0, 60, 44), 6000, color=(0.5, 0.6, 1.0), size=40, target=(0, 60, 0), name="HighFill")
light('AREA', (0, -6, 6), 120, color=(0.6, 0.66, 1.0), size=8, target=(0.3, 6, 1.2), name="CamFill")
for side in (-1, 1):
    for i, y in enumerate((45, 75, 105)):
        light('SPOT', (side * 29, y, 30), 90000, color=(0.6, 0.7, 1.0), size=3, spot=40, blend=0.9, target=(side * 8, y, 0),
              name="Lancet%d_%d" % (side, i))

# --- atmosphere ----------------------------------------------------------------------------------------
fog_volume("NaveAir", (0, 70, 20), (56, 150, 42), density=0.0032, color=(0.35, 0.40, 0.58), aniso=0.6, noise_scale=0.04)
dust_mat = bpy.data.materials.new("Dust")
dust_mat.use_nodes = True
db = dust_mat.node_tree.nodes["Principled BSDF"]
db.inputs["Base Color"].default_value = (0.8, 0.85, 1.0, 1)
db.inputs["Emission Color"].default_value = (0.7, 0.8, 1.0, 1)
db.inputs["Emission Strength"].default_value = 0.6
flakes("Motes", 900, (0, 30, 0), 26, dust_mat, size=(0.01, 0.025), seed=4, height=(0.5, 18.0), streak=0.2)

# --- camera --------------------------------------------------------------------------------------------------
target = bpy.data.objects.new("FocusTarget", None)
sc.collection.objects.link(target)
target.location = (0.3, 4.0, 1.0)
cam = camera((-0.4, -3.6, 1.3), (0.0, 60.0, 9.0), lens=27, fstop=(2.4 if FINAL else 0), dof_obj=target)

if FINAL:
    out = render_async("_raw_05.png")
else:
    out = render("_p05.png")
result = {"rendered": out}
