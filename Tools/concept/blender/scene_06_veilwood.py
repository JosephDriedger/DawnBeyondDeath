"""
Concept 06 - THE VEILWOOD.
A Corrupt kneels in a clearing among the great twisted trees while Auren reaches out to it; Soren watches from the dark.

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


def H(x, y):
    r = math.hypot(x, y + 1.5)
    bowl = -0.5 * (1 - smooth(0, 9, r))
    return bowl + fbm((x * 0.05, y * 0.05, 1.3), 4) * 2.2 * smooth(6, 40, r) + fbm((x * 0.5, y * 0.5, 3.0), 3) * 0.12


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
sky_dome(top=(0.001, 0.002, 0.004), horizon=(0.004, 0.010, 0.012), bottom=(0.003, 0.006, 0.008), strength=1.0,
         glows=[dict(dir=(-1.0, 0.1, 0.25), color=(0.35, 0.75, 0.85), strength=0.12, sharp=18.0)],
         clouds=0.05, cloud_scale=2.0)

moss = stone_material("Moss", (0.009, 0.020, 0.017), rough=0.95, bump=0.7, scale=1.8, tint2=(0.05, 0.075, 0.06))
bark = stone_material("Bark", (0.022, 0.020, 0.024), rough=0.9, bump=1.0, scale=0.9, tint2=(0.06, 0.055, 0.055))
rng = random.Random(21)

terrain("Ground", 260, 260, H, moss, loc=(0, 0, 0))

# --- great trees -----------------------------------------------------------------------
bm = bmesh.new()


def giant(x, y, height, girth, seed):
    z = H(x, y) - 0.5
    r = random.Random(seed)
    # root flare
    for k in range(7):
        a = k * math.tau / 7 + r.uniform(-0.3, 0.3)
        ln = girth * r.uniform(1.8, 3.0)
        pts = [(x + math.cos(a) * girth * 0.4, y + math.sin(a) * girth * 0.4, z + girth * r.uniform(1.2, 1.8)),
               (x + math.cos(a) * ln * 0.55, y + math.sin(a) * ln * 0.55, z + girth * 0.55),
               (x + math.cos(a) * ln, y + math.sin(a) * ln, z - 0.4)]
        tube_bm(bm, pts, [girth * 0.34, girth * 0.2, girth * 0.07], sides=7, seed=seed + k, jitter=0.08, cap_end=False)
    dead_tree_bm(bm, (x, y, z), height, seed=seed, girth=girth, twist=0.16, branches=3, depth=2, lean=r.uniform(-0.2, 0.2))


for i in range(46):
    for _ in range(20):
        x = rng.uniform(-70, 40)
        y = rng.uniform(-30, 90)
        if math.hypot(x, y + 1.5) < 13:
            continue
        if x > 4 and y < 6:
            continue          # keep the camera side open
        break
    giant(x, y, rng.uniform(26, 46), rng.uniform(1.4, 2.6), 400 + i)
# a few immense trunks framing the shot
giant(-11.0, 6.0, 44, 3.4, 901)
giant(-4.5, 12.0, 46, 3.0, 902)
giant(9.0, 8.0, 40, 3.0, 903)
giant(-16.0, -11.0, 40, 2.8, 904)
link_bm(bm, "Trees", bark)

# canopy: dense dark masses overhead so no flat sky shows between the trunks
bm = bmesh.new()
for i in range(320):
    x, y = rng.uniform(-100, 25), rng.uniform(-60, 60)
    tmp = bmesh.new()
    bmesh.ops.create_icosphere(tmp, subdivisions=2, radius=1.0)
    sc_ = Vector((rng.uniform(9, 18), rng.uniform(9, 18), rng.uniform(3, 6)))
    zc_ = rng.uniform(24, 40)
    vm = {v: bm.verts.new(Vector((v.co.x * sc_.x + x, v.co.y * sc_.y + y, v.co.z * sc_.z + zc_)) + Vector((rng.uniform(-.4, .4), rng.uniform(-.4, .4), rng.uniform(-.4, .4)))) for v in tmp.verts}
    for f in tmp.faces:
        bm.faces.new([vm[v] for v in f.verts])
    tmp.free()
canopy = link_bm(bm, "Canopy", stone_material("Leaf", (0.006, 0.012, 0.010), rough=0.95, bump=0.3, scale=1.0))
canopy.visible_shadow = False

# fallen trunk + roots for Soren to stand on
bm = bmesh.new()
tube_bm(bm, [(-9, 15, H(-9, 15) + 1.3), (-3, 16.5, H(-3, 16.5) + 1.5), (4, 17.5, H(4, 17.5) + 1.0)], [1.5, 1.4, 1.0], sides=10, seed=5,
        jitter=0.05, cap_end=True)
link_bm(bm, "FallenTrunk", bark)

scatter_rocks(bark, 260, (-30, -20, 30, 40), 12, size=(0.1, 0.9), height_fn=H, name="Stones", exclude=lambda x, y: math.hypot(x, y + 1.5) < 3.4)

# --- characters ---------------------------------------------------------------------------
ak, cm = animkit()
c_arm, c_meshes = import_character("Corrupt", loc=(0.0, 0.0, H(0, 0)), yaw=0)
apply_pose(c_arm, poses.kneel(ak.get_rig("Corrupt"), head_drop=26, hands="lap"))
# partway restored: the gold is spreading from the heart
for m in c_meshes:
    restoration_spatial(m, 0.34, emit=2.4)

a_arm, a_meshes = import_character("Auren", loc=(-0.15, -3.1, H(-0.15, -3.1)), yaw=180)
apply_pose(a_arm, poses.reach(ak.get_rig("Auren"), 0.05))
for m in a_meshes:
    m.material_slots[0].material.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 0.25

s_arm, s_meshes = import_character("Soren", loc=(-17.0, -2.4, H(-17, -2.4)), yaw=-90)
apply_pose(s_arm, poses.stand_tall(ak.get_rig("Soren")))
for m in s_meshes:
    m.material_slots[0].material.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 1.6

# --- light -----------------------------------------------------------------------------------------
light('SPOT', (-24, -6, 34), 1.6e6, color=(0.45, 0.85, 0.95), size=6, spot=75, blend=1.0, target=(0, -1.5, 1.0), name="Moon")
light('POINT', (-0.15, -2.6, 1.3), 500, color=(1.0, 0.84, 0.52), size=0.4, name="AurenGlow")
light('POINT', (0.0, -0.5, 1.4), 120, color=(1.0, 0.78, 0.40), size=0.4, name="CorruptEmber")
light('AREA', (6, -8, 6), 70, color=(0.55, 0.85, 0.9), size=8, target=(0, -1.5, 1.2), name="SideFill")
light('POINT', (-15.0, -2.4, H(-15, -2.4) + 2.4), 3500, color=(0.6, 0.4, 1.0), size=1.0, name="SorenGlow")

# bioluminescence
teal = glow_material("Bio", (0.35, 1.0, 0.85), 6.0)
orb_pos = []
for _ in range(180):
    x = rng.uniform(-30, 1)
    y = rng.uniform(-10, 26)
    orb_pos.append((x, y, H(x, y) + rng.uniform(0.15, 2.4)))
glow_orbs("Bio", orb_pos, 0.03, teal)
for k in range(9):
    x, y = rng.uniform(-14, 4), rng.uniform(-8, 12)
    light('POINT', (x, y, H(x, y) + 1.2), 60, color=(0.35, 1.0, 0.85), size=0.3, name="BioLight%d" % k)
# glowing fungus on the roots of the big trees
bm = bmesh.new()
for _ in range(160):
    x, y = rng.uniform(-24, 6), rng.uniform(-12, 20)
    if math.hypot(x, y + 1.5) < 4:
        continue
    tmp = bmesh.new()
    bmesh.ops.create_icosphere(tmp, subdivisions=1, radius=rng.uniform(0.05, 0.16))
    vm = {v: bm.verts.new(v.co * Vector((1, 1, 0.5)) + Vector((x, y, H(x, y) + 0.05))) for v in tmp.verts}
    for f in tmp.faces:
        bm.faces.new([vm[v] for v in f.verts])
    tmp.free()
link_bm(bm, "Fungus", glow_material("Fungus", (0.2, 0.9, 0.7), 1.6))

spore = bpy.data.materials.new("Spore")
spore.use_nodes = True
sb = spore.node_tree.nodes["Principled BSDF"]
sb.inputs["Base Color"].default_value = (0.7, 1.0, 0.9, 1)
sb.inputs["Emission Color"].default_value = (0.6, 1.0, 0.85, 1)
sb.inputs["Emission Strength"].default_value = 1.2
flakes("Spores", 1400, (-4, 2, H(0, 0)), 16, spore, size=(0.004, 0.010), seed=9, height=(0.2, 9.0), streak=0.3)

fog_volume("Veil", (-14, 8, 8), (120, 100, 18), density=0.0022, color=(0.22, 0.38, 0.40), aniso=0.55, noise_scale=0.06)
fog_volume("GroundMist", (-4, 2, 0.5), (60, 60, 2.2), density=0.012, color=(0.35, 0.5, 0.5), aniso=0.4, noise_scale=0.22)

# --- camera ----------------------------------------------------------------------------------------------
target = bpy.data.objects.new("FocusTarget", None)
sc.collection.objects.link(target)
target.location = (0, -1.5, 1.2)
cam = camera((8.0, -3.4, 1.25), (-1.0, -1.3, 1.9), lens=32, fstop=(2.2 if FINAL else 0), dof_obj=target)

if FINAL:
    out = render_async("_raw_06.png")
else:
    out = render("_p06.png")
result = {"rendered": out}
