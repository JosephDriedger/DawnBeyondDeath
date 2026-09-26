"""
Fly the debug camera through a region and contact-sheet the result.

    py -3 Tools/world/survey.py <map> <sheet-name> "name:tx,ty:cx,cy,up,yaw,pitch" ...

  tx,ty      where Auren is teleported (metres) so the chunks around the view are streamed in
  cx,cy,up   camera position (metres) and height above the ground under it
  yaw,pitch  degrees

Screenshots land in Dawn_Beyond_Death/Saved/Screenshots (DBD_<name>.png) and a 2-up sheet <sheet-name>.png.
"""
import os
import subprocess
import sys

EXE = "C:/UE_5.8.0/Engine/Binaries/Win64/UnrealEditor.exe"
PROJ = "D:/DawnBeyondDeath/Dawn_Beyond_Death/Dawn_Beyond_Death.uproject"
SHOTS = "D:/DawnBeyondDeath/Dawn_Beyond_Death/Saved/Screenshots/"
SETTLE = 9.0


def main():
    map_path, sheet = sys.argv[1], sys.argv[2]
    views = sys.argv[3:]
    steps = []
    t = 3.0
    names = []
    for v in views:
        name, tp, cam = v.split(":")
        names.append(name)
        steps.append("%.1f:tp=%s" % (t, tp))
        steps.append("%.1f:camg=%s" % (t + 0.5, cam))
        steps.append("%.1f:shot=%s" % (t + SETTLE, name))
        t += SETTLE + 1.0
    steps.append("%.1f:quit" % (t + 1.0))
    for n in names:
        p = SHOTS + "DBD_%s.png" % n
        if os.path.exists(p):
            os.remove(p)
    env = dict(os.environ, MSYS_NO_PATHCONV="1")
    cmd = [EXE, PROJ, map_path, "-game", "-RenderOffScreen", "-ResX=1280", "-ResY=720", "-nosound", "-log", "-nocursor", "-DBDTest=" + ";".join(steps)]
    subprocess.run(cmd, env=env, timeout=int(t + 120), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    subprocess.run([sys.executable, "D:/DawnBeyondDeath/Tools/anim/shots_sheet.py", sheet + ".png"] + names)


main()
