"""
Concept 02 - THE PROCESSIONAL WAY (Ashen Rise vista).
Auren walks the old road north.  Headless stone angels line it; the Fallen Colossus lies in the ash beside the road;
the Ember Spire burns on the horizon; Lurkers wait at the very edge of his light.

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


def road_x(y):
    return 22.0 * math.sin(y / 230.0)


def road_h(y):
    return 0.02 * y


def H(x, y):
    dx = x - road_x(y)
    dist = abs(dx)
    r = math.hypot(x, y - 300)
    far = 1.0 + smooth(80, 320, r) * 1.7
    big = fbm((x * 0.004 + 3.1, y * 0.004 + 1.7, 0.5), 5) * 34.0 * (0.22 + 0.78 * smooth(70, 260, dist))
    dunes = ridged((x * 0.03, y * 0.03, 9.0), 4) * 1.8
    fine = fbm((x * 0.25, y * 0.25, 4.0), 3) * 0.15
    ter = (big * 0.5 + dunes) * far + fine + road_h(y) * 0.9
    t = smooth(7.0, 42.0, dist)
    return road_h(y) * (1 - t) + ter * t


clear_scene()
render_setup(1920, 1080, samples=(160 if FINAL else 40), exposure=-0.45)
sc = bpy.context.scene
sc.render.image_settings.color_depth = '16'
try:
    sc.view_settings.look = 'AgX - Punchy'
except Exception:
    pass
if not FINAL:
    sc.render.resolution_percentage = 50

world(color=(0, 0, 0), strength=0.0)
sky_dome(top=(0.002, 0.003, 0.009), horizon=(0.016, 0.012, 0.018), bottom=(0.004, 0.004, 0.008), strength=1.0,
         glows=[dict(dir=(0.0, 1.0, 0.045), color=(1.0, 0.22, 0.04), strength=3.4, sharp=110.0),
                dict(dir=(0.0, 1.0, 0.09), color=(1.0, 0.3, 0.08), strength=0.16, sharp=14.0),
                dict(dir=(-0.9, 1.0, 0.04), color=(1.0, 0.2, 0.05), strength=1.0, sharp=50.0),
                dict(dir=(0.9, 1.0, 0.04), color=(1.0, 0.2, 0.05), strength=1.0, sharp=50.0)],
         clouds=0.22, cloud_scale=2.0)

# --- materials --------------------------------------------------------------
ash = stone_material("Ash", (0.045, 0.047, 0.055), rough=0.95, bump=0.5, scale=1.2, tint2=(0.11, 0.115, 0.13))
paving = paving_material("Paving", color=(0.036, 0.036, 0.042), scale=1.05, bump=0.8, dust_amount=0.38, mortar=(0.004, 0.004, 0.005))
stone = stone_material("Stone", (0.10, 0.10, 0.11), rough=0.9, bump=0.6, scale=2.5, tint2=(0.2, 0.2, 0.22))
darkstone = stone_material("DarkStone", (0.045, 0.046, 0.055), rough=0.85, bump=0.6, scale=2.0)
statue_mat = stone_material("StatueStone", (0.075, 0.072, 0.075), rough=0.85, bump=0.25, scale=6.0, tint2=(0.17, 0.165, 0.165))
colossus_mat = stone_material("ColossusStone", (0.05, 0.048, 0.05), rough=0.85, bump=0.4, scale=0.05, tint2=(0.12, 0.11, 0.11),
                              ember_cracks=1.8, crack_scale=0.09, crack_thin=0.03)

# --- terrain + road ---------------------------------------------------------
terrain("Land", 1700, 700, H, ash, loc=(0, 650, 0))
road_ribbon("Road", road_x, road_h, 9.0, -60, 1150, 2.0, paving)
rng = random.Random(7)

# kerb stones + broken slabs along the road edge
bm = bmesh.new()
for i in range(300):
    y = rng.uniform(22, 380)
    side = rng.choice((-1, 1))
    x = road_x(y) + side * rng.uniform(4.8, 6.0)
    box_bm(bm, (x, y, H(x, y) + 0.1), (rng.uniform(0.6, 1.6), rng.uniform(0.5, 1.2), rng.uniform(0.1, 0.4)),
           rot_z=rng.uniform(0, 3.14), rot_x=rng.uniform(-0.2, 0.2), rot_y=rng.uniform(-0.2, 0.2), jitter=0.05, seed=i)
link_bm(bm, "RoadDebris", stone, smooth=False)

# --- statues: bake Auren in three poses, chop the heads off ------------------
ak, cm = animkit()
statue_meshes = []
for tag, pfn in (("open", lambda r: poses.reach(r)), ("raised", lambda r: poses.raised(r, 0.55)),
                 ("bowed", lambda r: poses.stand(r, arms=0.04, head=(26, 0), elbow=40))):
    a_arm, a_meshes = import_character("Auren", loc=(0, 0, 0), yaw=0)
    apply_pose(a_arm, pfn(ak.get_rig("Auren")))
    bpy.context.view_layer.update()
    st = bake_static(a_meshes[0], "Statue_" + tag, mat=statue_mat, remove_head=True, head_box=(-0.17, 0.17, -0.32, 0.12, 1.33))
    st.hide_render = True
    st.hide_viewport = True
    statue_meshes.append(st)
    bpy.data.objects.remove(a_meshes[0], do_unlink=True)
    bpy.data.objects.remove(a_arm, do_unlink=True)

plinth_bm = bmesh.new()
for i in range(16):
    y = 16 + 21.0 * i
    for side in (-1, 1):
        if rng.random() < 0.12:
            continue
        x = road_x(y) + side * (6.6 + rng.uniform(-0.4, 0.5))
        z = H(x, y)
        box_bm(plinth_bm, (x, y, z + 0.5), (1.5, 1.5, 1.2), rot_z=rng.uniform(-0.1, 0.1), jitter=0.04, seed=900 + i)
        if rng.random() < 0.14:
            continue        # a missing statue - just the plinth remains
        src = statue_meshes[rng.randrange(3)]
        yaw = (math.pi / 2 if side < 0 else -math.pi / 2) + rng.uniform(-0.3, 0.3)
        if rng.random() < 0.18:
            instance_of(src, "Toppled%d_%d" % (i, side), loc=(x + side * 0.6, y, z + 0.55),
                        rot=(math.radians(rng.choice((-80, 80))), 0, yaw), scale=3.2)
        else:
            instance_of(src, "Statue%d_%d" % (i, side), loc=(x, y, z + 1.05), rot=(0, 0, yaw), scale=3.2)
link_bm(plinth_bm, "Plinths", stone, smooth=False)

# --- the Fallen Colossus -------------------------------------------------------
a_arm, a_meshes = import_character("Auren", loc=(0, 0, 0), yaw=0)
apply_pose(a_arm, poses.reach(ak.get_rig("Auren"), 0.0))
bpy.context.view_layer.update()
colossus = bake_static(a_meshes[0], "Colossus", mat=colossus_mat)
bpy.data.objects.remove(a_meshes[0], do_unlink=True)
bpy.data.objects.remove(a_arm, do_unlink=True)
CX, CY = -95.0, 470.0
colossus.scale = (125, 125, 125)
colossus.rotation_euler = (math.radians(-90), math.radians(-38), math.radians(90))
colossus.location = (CX, CY, H(CX, CY) + 18)

# --- the Ember Spire -------------------------------------------------------------
bm = bmesh.new()
SX, SY = 34.0, 1180.0
column_bm(bm, SX, SY, H(SX, SY) - 4, 300, 15.0, seg=28, rings=18, taper=0.42, jitter=0.02, seed=77, broken=0.7, capital=False, plinth=False, fluted=False,
          lean=(-0.035, 0.01))
spire = link_bm(bm, "EmberSpire", stone_material("SpireStone", (0.045, 0.044, 0.05), rough=0.85, bump=0.4, scale=0.06,
                                                 ember_cracks=3.0, crack_scale=0.05, crack_thin=0.03))
light('POINT', (SX - 8, SY, H(SX, SY) + 296), 3.5e7, color=(1.0, 0.35, 0.10), size=6, name="SpireFire")

# --- broken ruins flanking the road (silhouettes for depth) --------------------
bm = bmesh.new()
for i in range(48):
    side = rng.choice((-1, 1))
    y = rng.uniform(60, 640)
    x = road_x(y) + side * rng.uniform(34, 170)
    if -215 < x < -5 and 380 < y < 560:
        continue
    hh = rng.uniform(12, 48)
    column_bm(bm, x, y, H(x, y) - 0.6, hh, rng.uniform(1.4, 2.8), seed=500 + i, broken=rng.uniform(0.2, 1.0),
              capital=(rng.random() < 0.3), plinth=(rng.random() < 0.6))
for (ax, ay, sp, ri, pier) in ((-52, 250, 20, 10, 22), (60, 330, 24, 12, 28), (-90, 480, 30, 15, 36), (95, 560, 26, 13, 30)):
    arch_bm(bm, (road_x(ay) + ax, ay, H(road_x(ay) + ax, ay)), span=sp, rise=ri, depth=6, thickness=3.6, pier_h=pier, pier_w=6,
            seed=int(ay), missing=0.2, drop=1.6, rot_z=rng.uniform(-0.4, 0.4))
link_bm(bm, "SideRuins", darkstone)

scatter_rocks(stone, 700, (-90, -40, 90, 260), 12, size=(0.12, 0.9), height_fn=H,
              exclude=lambda x, y: abs(x - road_x(y)) < 4.4)
scatter_rocks(darkstone, 900, (-9, -10, 9, 230), 31, size=(0.04, 0.22), height_fn=H, name="RoadPebbles")
scatter_rocks(darkstone, 220, (-260, 100, 260, 900), 13, size=(1.0, 6.0), height_fn=H,
              exclude=lambda x, y: abs(x - road_x(y)) < 10)
scatter_rocks(stone, 44, (-60, 30, 60, 260), 21, size=(0.4, 2.0),
              height_fn=lambda x, y: H(x, y) + 5 + 20.0 * abs(fbm((x * 0.05, y * 0.05, 5.0), 2)),
              exclude=lambda x, y: abs(x - road_x(y)) < 4, name="Floaters", subdiv=2, rough=0.55)

# --- Lurkers at the edge of the light ------------------------------------------
lurk_pos = [(-9.5, 12), (10.5, 20), (-12, 34), (13, 46), (-9, 62), (11, 78)]
for k, (lx, ly) in enumerate(lurk_pos):
    lx = road_x(ly) + lx
    ang = math.atan2(road_x(ly) - lx + rng.uniform(-3, 3), -(0.5 * -1 + rng.uniform(-6, 6)))
    l_arm, l_meshes = import_character("Lurker", loc=(lx, ly, H(lx, ly)), yaw=math.degrees(math.atan2(-lx * 0 + (road_x(ly) - lx), 8.0)))
    apply_pose(l_arm, poses.lurk(ak.get_rig("Lurker")))
    for lm in l_meshes:
        lb = lm.material_slots[0].material.node_tree.nodes["Principled BSDF"]
        lb.inputs["Emission Strength"].default_value = 0.3
        lb.inputs["Roughness"].default_value = 0.3

# --- Auren, walking north ---------------------------------------------------------
arm, meshes = import_character("Auren", loc=(0.2, 0, road_h(0)), yaw=180)
apply_pose(arm, poses.walk(ak.get_rig("Auren"), 0.30, "walk"))
for m in meshes:
    m.material_slots[0].material.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 0.45

# --- lights -----------------------------------------------------------------------
zc = road_h(0)
light('POINT', (0.2, 0.5, zc + 1.0), 1800, color=(1.0, 0.84, 0.52), size=0.4, name="AurenGlow")
light('POINT', (0.2, 2.2, zc + 1.6), 500, color=(1.0, 0.92, 0.78), size=0.6, name="AurenAhead")
sun = light('SUN', (0, 0, 10), 0.9, color=(1.0, 0.42, 0.16), size=6, name="EmberRim")
sun.rotation_euler = (math.radians(96), 0, math.radians(180))
light('AREA', (-14, -6, zc + 8), 240, color=(0.45, 0.55, 1.0), size=12, target=(0, 30, zc + 1.0), name="ColdFill")
light('AREA', (-4, -12, zc + 4), 190, color=(1.0, 0.86, 0.62), size=6, target=(0.2, 0, zc + 1.2), name="AurenBack")
light('AREA', (0, 40, zc + 26), 14000, color=(0.55, 0.62, 1.0), size=30, target=(0, 45, zc), name="LurkerSheen")

# --- atmosphere ---------------------------------------------------------------------
flake_mat = bpy.data.materials.new("Flake")
flake_mat.use_nodes = True
fb = flake_mat.node_tree.nodes["Principled BSDF"]
fb.inputs["Base Color"].default_value = (0.75, 0.72, 0.72, 1)
fb.inputs["Emission Color"].default_value = (1.0, 0.85, 0.65, 1)
fb.inputs["Emission Strength"].default_value = 0.12
flakes("Ash", 3200, (0.0, 10.0, zc - 1.0), 22.0, flake_mat, size=(0.003, 0.009), seed=3, height=(0.0, 16.0), streak=0.6)
spark_mat = glow_material("Spark", (1.0, 0.45, 0.12), 14.0)
flakes("Embers", 520, (0.0, 130.0, zc + 4.0), 95.0, spark_mat, size=(0.05, 0.16), seed=8, height=(0.0, 34.0), streak=0.5, squash=1.6)
fog_volume("FarFog", (0, 620, zc + 22), (1000, 1500, 56), density=0.0021, color=(0.16, 0.15, 0.20), aniso=0.55, noise_scale=0.018)
fog_volume("RoadMist", (0, 160, zc + 1.6), (140, 520, 3.4), density=0.020, color=(0.36, 0.32, 0.36), aniso=0.4, noise_scale=0.05)

# --- camera --------------------------------------------------------------------------
target = bpy.data.objects.new("FocusTarget", None)
sc.collection.objects.link(target)
target.location = (0.2, 0, zc + 1.0)
cam = camera((2.4, -5.4, zc + 1.25), (-0.6, 75.0, road_h(75) + 5.5), lens=32, fstop=(2.2 if FINAL else 0), dof_obj=target)

if FINAL:
    out = render_async("_raw_02.png")
else:
    out = render("_p02.png")
result = {"rendered": out}
