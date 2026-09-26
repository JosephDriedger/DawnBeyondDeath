"""Batch contact sheets via the Blender MCP:  JOBS = [("Corrupt","walk"),...]; exec(open(this).read())"""
import io, shutil, contextlib
_res = {}
for _ch, _cl in JOBS:
    CHAR, CLIP, NFRAMES = _ch, _cl, globals().get("NF", 8)
    with contextlib.redirect_stdout(io.StringIO()):
        exec(open("D:/DawnBeyondDeath/Tools/anim/blender_sheet.py").read())
    for _v in ("side", "front"):
        shutil.copy("D:/DawnBeyondDeath/Tools/anim/_previews/_row_%s.png" % _v,
                    "D:/DawnBeyondDeath/Tools/anim/_previews/_%s_%s_%s.png" % (_ch, _cl, _v))
    _res[_ch + "_" + _cl] = "ok"
result = _res
