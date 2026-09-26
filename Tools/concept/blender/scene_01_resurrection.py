"""
Concept 01 - THE RESURRECTION (Ashen Rise, Scene 1).
Auren wakes in the Resurrection Crater: a glassed bowl ringed with broken paving, ash falling, an ember glow on the
northern horizon, a column of unearned light coming down on him - and, far off on a ridge, Soren, watching.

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
FLOOR = -1.7
FINAL = QUALITY == "final"


def smooth(a, b, x):
    t = max(0.0, min(1.0, (x - a) / (b - a)))
    return t * t * (3 - 2 * t)


def H(x, y):
    r = math.hypot(x, y)
    far = 1.0 + smooth(45.0, 170.0, r) * 1.9
    big = fbm((x * 0.004 + 3.1, y * 0.004 + 1.7, 0.5), 5) * 34.0
    dunes = ridged((x * 0.03, y * 0.03, 9.0), 4) * 1.6
    fine = fbm((x * 0.25, y * 0.25, 4.0), 3) * 0.15
    rise = max(0.0, y) * 0.035
    ter = (big * 0.55 + dunes) * far + fine + rise
    ter += 11.0 * math.exp(-(((x - 32) / 55.0) ** 2 + ((y - 128) / 16.0) ** 2))      # Soren's ridge
    rim = 1.3 * math.exp(-(((r - 38.0) / 8.0) ** 2))
    t = smooth(20.0, 46.0, r)
    floor = FLOOR + 0.06 * fbm((x * 0.8, y * 0.8, 2.0), 3)
    return floor * (1 - t) + (ter + rim) * t


clear_scene()
render_setup(1920, 1080, samples=(160 if FINAL else 40), exposure=-0.35)
sc = bpy.context.scene
sc.render.image_settings.color_depth = '16'
try:
    sc.view_settings.look = 'AgX - Punchy'
except Exception:
    pass
if not FINAL:
    sc.render.resolution_percentage = 50

# --- sky / atmosphere -------------------------------------------------------
world(color=(0, 0, 0), strength=0.0)
sky_dome(top=(0.002, 0.003, 0.008), horizon=(0.018, 0.013, 0.02), bottom=(0.004, 0.004, 0.008), strength=1.0,
         glows=[dict(dir=(0.10, 1.0, 0.06), color=(1.0, 0.22, 0.04), strength=7.0, sharp=80.0),
                dict(dir=(-0.75, 1.0, 0.05), color=(1.0, 0.2, 0.05), strength=2.6, sharp=60.0),
                dict(dir=(0.16, 1.0, 0.10), color=(0.9, 0.28, 0.1), strength=0.35, sharp=9.0)],
         clouds=0.22, cloud_scale=2.0)

# --- materials --------------------------------------------------------------
ash = stone_material("Ash", (0.045, 0.047, 0.055), rough=0.95, bump=0.5, scale=1.2, tint2=(0.11, 0.115, 0.13))
glass = stone_material("CrackedGlass", (0.018, 0.017, 0.022), rough=0.22, bump=0.12, scale=0.8, tint2=(0.05, 0.05, 0.06),
                       ember_cracks=2.0, crack_scale=0.95, crack_thin=0.018, crack_radial=15.0)
stone = stone_material("Stone", (0.10, 0.10, 0.11), rough=0.9, bump=0.6, scale=2.5, tint2=(0.2, 0.2, 0.22))
darkstone = stone_material("DarkStone", (0.045, 0.046, 0.055), rough=0.85, bump=0.6, scale=2.0)

# --- terrain: dunes, rim, glassed floor ------------------------------------
land = terrain("Land", 1100, 560, H, ash)
bm = bmesh.new()
bmesh.ops.create_circle(bm, cap_ends=True, radius=21.0, segments=120)
bmesh.ops.triangulate(bm, faces=bm.faces)
for v in bm.verts:
    v.co.z = H(v.co.x, v.co.y) + 0.02
link_bm(bm, "GlassFloor", glass)

rng = random.Random(4)
# --- paving ring around the bowl (thin, broken, tilted) -----------------------
bm = bmesh.new()
for i in range(210):
    a = rng.uniform(0, 6.283)
    r = rng.uniform(7.5, 20.0)
    x, y = math.cos(a) * r, math.sin(a) * r
    if rng.random() < 0.30:
        continue
    z = H(x, y) + 0.03
    box_bm(bm, (x, y, z), (rng.uniform(1.2, 2.4), rng.uniform(0.9, 2.0), rng.uniform(0.10, 0.24)),
           rot_z=a + rng.uniform(-0.5, 0.5), rot_x=rng.uniform(-0.14, 0.14), rot_y=rng.uniform(-0.14, 0.14),
           jitter=0.06, seed=i)
link_bm(bm, "Paving", stone, smooth=False)

# --- the ring of stubs around the altar ---------------------------------------
bm = bmesh.new()
for i in range(11):
    a = 2 * math.pi * i / 11 + 0.15
    r = 5.6 + rng.uniform(-0.4, 0.4)
    x, y = math.cos(a) * r, math.sin(a) * r
    if i in (3, 4, 8):
        continue
    hh = rng.uniform(0.35, 0.8) if math.sin(a) < -0.55 else rng.uniform(1.4, 4.2)   # keep the camera side low and open
    column_bm(bm, x, y, H(x, y) - 0.1, hh, 0.36, seed=i, broken=1.0, capital=False, plinth=False,
              lean=(rng.uniform(-0.05, 0.05), rng.uniform(-0.05, 0.05)))
link_bm(bm, "RingStubs", stone)

bm = bmesh.new()
for i in range(44):
    a = 2 * math.pi * i / 44 + rng.uniform(-0.03, 0.03)
    if rng.random() < 0.42:
        continue
    r = 3.4 + rng.uniform(-0.15, 0.15)
    x, y = math.cos(a) * r, math.sin(a) * r
    if y < -0.8:
        continue
    box_bm(bm, (x, y, H(x, y) + rng.uniform(0.02, 0.10)), (rng.uniform(0.35, 1.0), rng.uniform(0.28, 0.5), rng.uniform(0.07, 0.34)),
           rot_z=a + math.pi / 2 + rng.uniform(-0.25, 0.25), rot_x=rng.uniform(-0.2, 0.2), rot_y=rng.uniform(-0.2, 0.2),
           jitter=0.05, seed=100 + i)
link_bm(bm, "AltarRing", darkstone, smooth=False)
for i, (fx, fy, fs) in enumerate(((-2.4, -2.3, 0.34), (3.2, -1.7, 0.26), (-1.1, -3.1, 0.2), (2.0, -2.6, 0.16), (-3.3, -1.0, 0.3))):
    rock("FG%d" % i, stone, (fx, fy, H(fx, fy) + fs * 0.25), fs, seed=50 + i)

# --- backdrop: the broken colonnade silhouetted against the ember glow --------
bm = bmesh.new()
for i in range(13):
    x = -60 + i * 9.6 + rng.uniform(-2, 2)
    y = 46 + 8 * math.sin(i * 0.9) + rng.uniform(-2, 2)
    hh = rng.uniform(10, 24)
    column_bm(bm, x, y, H(x, y) - 0.2, hh, rng.uniform(1.0, 1.5), seed=200 + i, broken=rng.uniform(0.1, 1.0),
              capital=(rng.random() < 0.35), lean=(rng.uniform(-0.03, 0.03), rng.uniform(-0.03, 0.03)))
for i in range(7):
    x = -34 + i * 11 + rng.uniform(-3, 3)
    y = 38 + rng.uniform(-4, 4)
    z = H(x, y)
    tmp = bmesh.new()
    column_bm(tmp, 0, 0, 0, 5.5, 1.1, seed=300 + i, broken=0.6, capital=False)
    rot = mathutils.Euler((0, math.radians(90 + rng.uniform(-6, 6)), rng.uniform(0, 6.28))).to_matrix()
    vm = {}
    for v in tmp.verts:
        vm[v] = bm.verts.new(rot @ v.co + Vector((x, y, z + 1.0)))
    for f in tmp.faces:
        try:
            bm.faces.new([vm[v] for v in f.verts])
        except ValueError:
            pass
    tmp.free()
arch_bm(bm, (-8, 62, H(-8, 62)), span=15, rise=8, depth=4.5, thickness=2.6, pier_h=17, pier_w=4.2, seed=6, missing=0.10, drop=0.7)
link_bm(bm, "Colonnade", stone)

# --- far ruins: skyline of broken piers and arches ---------------------------
bm = bmesh.new()
for i in range(22):
    x = rng.uniform(-300, 90)
    y = rng.uniform(150, 360)
    hh = rng.uniform(24, 70)
    column_bm(bm, x, y, H(x, y) - 1, hh, rng.uniform(2.4, 4.0), seed=400 + i, broken=rng.uniform(0.3, 1.0), capital=False)
arch_bm(bm, (-70, 210, H(-70, 210)), span=28, rise=14, depth=8, thickness=4.5, pier_h=34, pier_w=8, seed=8, missing=0.18, drop=1.2)
arch_bm(bm, (-150, 290, H(-150, 290)), span=22, rise=11, depth=6, thickness=3.5, pier_h=26, pier_w=6, seed=9, missing=0.25, drop=2.0)
arch_bm(bm, (40, 250, H(40, 250)), span=18, rise=9, depth=6, thickness=3.0, pier_h=40, pier_w=6, seed=10, missing=0.3, drop=2.6)
link_bm(bm, "FarRuins", darkstone)

# --- rubble + mid-collapse debris hanging in the air -------------------------
scatter_rocks(stone, 520, (-70, -70, 70, 80), 11, size=(0.10, 0.8), height_fn=H,
              exclude=lambda x, y: math.hypot(x, y) < 4.0)
scatter_rocks(darkstone, 240, (-300, 40, 140, 320), 12, size=(0.8, 4.5), height_fn=H)
scatter_rocks(stone, 46, (-34, -18, 34, 44), 21, size=(0.25, 1.1),
              height_fn=lambda x, y: H(x, y) + 3.5 + 9.0 * abs(fbm((x * 0.11, y * 0.11, 5.0), 2)),
              exclude=lambda x, y: math.hypot(x, y) < 5.0, name="Floaters", subdiv=2, rough=0.55)

# --- Soren on the far ridge --------------------------------------------------
ak, cm = animkit()
sx, sy = 32.0, 126.0
soren_arm, soren_meshes = import_character("Soren", loc=(sx, sy, H(sx, sy)), yaw=180)
soren_arm.scale = (0.03, 0.03, 0.03)          # 3x - he has to read at this distance
apply_pose(soren_arm, poses.stand_tall(ak.get_rig("Soren")))

# --- Auren rising --------------------------------------------------------------
arm, meshes = import_character("Auren", loc=(0, 0, H(0, 0)), yaw=8)
apply_pose(arm, poses.rise(ak.get_rig("Auren")))
for m in meshes:
    bsdf = m.material_slots[0].material.node_tree.nodes["Principled BSDF"]
    bsdf.inputs["Emission Strength"].default_value = 0.10
zc = H(0, 0)

# --- lights ------------------------------------------------------------------
light('POINT', (0.1, -0.5, zc + 0.9), 800, color=(1.0, 0.84, 0.52), size=0.35, name="AurenGlow")
light('POINT', (0.4, -2.2, zc + 1.5), 200, color=(1.0, 0.92, 0.78), size=0.5, name="AurenFace")
# the unearned light: a narrow column from above
grace = light('SPOT', (0.6, -0.6, zc + 46), 9.5e5, color=(1.0, 0.93, 0.80), size=1.5, spot=10, blend=0.7, name="GraceColumn")
grace.rotation_euler = (math.radians(180), 0, 0)
sun = light('SUN', (0, 0, 10), 1.0, color=(1.0, 0.42, 0.16), size=6, name="EmberRim")
sun.rotation_euler = (math.radians(96), 0, math.radians(180))
light('AREA', (-16, -12, zc + 6), 260, color=(0.45, 0.55, 1.0), size=10, target=(0, 0, zc + 1.0), name="ColdFill")

# --- atmosphere volumes / ash ---------------------------------------------------
flake_mat = bpy.data.materials.new("Flake")
flake_mat.use_nodes = True
fb = flake_mat.node_tree.nodes["Principled BSDF"]
fb.inputs["Base Color"].default_value = (0.75, 0.72, 0.72, 1)
fb.inputs["Emission Color"].default_value = (1.0, 0.85, 0.65, 1)
fb.inputs["Emission Strength"].default_value = 0.12
flakes("Ash", 2600, (0.0, -1.0, zc - 1.0), 16.0, flake_mat, size=(0.003, 0.008), seed=3, height=(0.0, 14.0), streak=0.6)
flakes("AshNear", 360, (0.0, -3.0, zc), 4.6, flake_mat, size=(0.004, 0.011), seed=5, height=(0.2, 3.5), streak=0.5)
fog_volume("BowlFog", (0, 0, zc + 20), (40, 40, 44), density=0.022, color=(0.55, 0.52, 0.58), aniso=0.72, noise_scale=0.12)
fog_volume("BowlMist", (0, 0, zc + 0.5), (46, 46, 2.0), density=0.03, color=(0.5, 0.45, 0.5), aniso=0.4, noise_scale=0.25)
fog_volume("FarFog", (-20, 210, zc + 16), (520, 420, 34), density=0.0060, color=(0.20, 0.19, 0.25), aniso=0.55, noise_scale=0.03)
fog_volume("MidFog", (0, 30, zc + 5), (160, 90, 12), density=0.010, color=(0.22, 0.21, 0.27), aniso=0.55, noise_scale=0.08)

# --- camera --------------------------------------------------------------------
target = bpy.data.objects.new("FocusTarget", None)
sc.collection.objects.link(target)
target.location = (0, 0, zc + 0.7)
cam = camera((1.6, -3.7, zc + 0.40), (-0.35, 3.0, zc + 1.5), lens=27, fstop=(2.0 if FINAL else 0), dof_obj=target)

if FINAL:
    out = render_async("_raw_01.png")
else:
    out = render("_p01.png")
result = {"rendered": out}
