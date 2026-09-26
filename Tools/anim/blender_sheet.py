"""
Contact sheets of a procedural clip on the REAL skinned character (Blender, Workbench - fast).

Run through the Blender MCP:
    CHAR, CLIP, NFRAMES = "Auren", "walk", 8
    exec(open("D:/DawnBeyondDeath/Tools/anim/blender_sheet.py").read())
Writes Tools/anim/_previews/<char>_<clip>_mesh.png  (side row on top, front row below).
"""
import math
import os
import sys

exec(open("D:/DawnBeyondDeath/Tools/concept/blender/bl_common.py").read())

ANIM_DIR = "D:/DawnBeyondDeath/Tools/anim"
if ANIM_DIR not in sys.path:
    sys.path.insert(0, ANIM_DIR)
import importlib
import animkit as _ak
import clips as _clips
for _m in ("animkit", "common", "posekit", "clips_auren", "clips_corrupt", "clips_lurker", "clips_soren", "clips"):
    if _m in sys.modules:
        importlib.reload(sys.modules[_m])
import clips as _clips  # noqa: E402
import animkit as _ak  # noqa: E402

CHAR = globals().get("CHAR", "Auren")
CLIP = globals().get("CLIP", "walk")
NFRAMES = globals().get("NFRAMES", 8)
SPACING = globals().get("SPACING", 1.9)
OUT = ANIM_DIR + "/_previews/"
os.makedirs(OUT, exist_ok=True)


def _render_row(view, frames, table_clip):
    clear_scene()
    sc = bpy.context.scene
    sc.render.engine = 'BLENDER_WORKBENCH'
    spacing = 1.35 if view == "side" else 1.9
    sc.render.resolution_x = 260 * len(frames)
    sc.render.resolution_y = 420
    sc.render.image_settings.file_format = 'PNG'
    sc.display.shading.light = 'STUDIO'
    sc.display.shading.color_type = 'MATERIAL'
    sc.display.shading.show_shadows = True
    sc.display.shading.show_cavity = False
    sc.world = bpy.data.worlds.new("W")
    sc.world.color = (0.16, 0.17, 0.2)
    sc.display.shading.background_type = 'WORLD'
    rig = _ak.get_rig(CHAR)
    yaw = 90 if view == "side" else 0
    span = spacing * len(frames)
    for i, f in enumerate(frames):
        x = -span / 2 + spacing * (i + 0.5)
        arm, ms = import_character(CHAR, loc=(x, 0, 0), yaw=yaw)
        apply_pose(arm, table_clip.sample(rig, f))
    bpy.ops.mesh.primitive_plane_add(size=200, location=(0, 0, -0.01))
    fl = bpy.context.active_object
    mat = bpy.data.materials.new("F")
    mat.diffuse_color = (0.30, 0.31, 0.34, 1)
    fl.data.materials.append(mat)
    cam_data = bpy.data.cameras.new("C")
    cam_data.type = 'ORTHO'
    cam_data.ortho_scale = span
    cam = bpy.data.objects.new("C", cam_data)
    sc.collection.objects.link(cam)
    vis_h = span * 420.0 / (260.0 * len(frames))
    cam.location = (0, -12, vis_h * 0.5 - 0.22)
    cam.rotation_euler = (math.radians(90), 0, 0)
    sc.camera = cam
    path = OUT + "_row_%s.png" % view
    sc.render.filepath = path
    bpy.ops.render.render(write_still=True)
    return path


_table = _clips.clip_table(CHAR)
_c = _table[CLIP]
_n = _c.frames
if _c.loop:
    _frames = [int(i * _n / NFRAMES) for i in range(NFRAMES)]
else:
    _frames = [int(round(i * _n / float(NFRAMES - 1))) for i in range(NFRAMES)]
_p1 = _render_row("side", _frames, _c)
_p2 = _render_row("front", _frames, _c)
result = {"rows": [_p1, _p2], "frames": _frames}
