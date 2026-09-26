"""
Offline skeleton previews for the procedural clips (system Python + Pillow).

    py -3 preview.py Auren idle            -> _previews/Auren_idle.png
    py -3 preview.py Auren all             -> every Auren clip
    py -3 preview.py all all               -> everything

Each contact sheet: side view row + front view row, evenly spaced frames across the clip.
Left bones are blue, right bones orange, spine/head white, ground line grey.
"""

import os
import sys

from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import animkit as ak  # noqa: E402
import clips  # noqa: E402

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "_previews")


def colour(bone):
    if bone.startswith("Left"):
        return (90, 170, 255)
    if bone.startswith("Right"):
        return (255, 160, 70)
    return (235, 235, 235)


def draw_pose(draw, pose, ox, oy, scale, view, ground_z=0.0, cx=0.0):
    rig = pose.rig
    P = pose.positions()

    def proj(p):
        if view == "side":
            return (ox + (p[1] - cx) * scale, oy - p[2] * scale)
        if view == "front":
            return (ox + (p[0] - 0.0) * scale, oy - p[2] * scale)
        return (ox + p[0] * scale, oy - p[1] * scale)          # top

    if view != "top":
        draw.line([ox - 90, oy - ground_z * scale, ox + 90, oy - ground_z * scale], fill=(70, 70, 70), width=1)
    for n in rig.order:
        par = rig.parent[n]
        if par is None:
            continue
        a, b = proj(P[par]), proj(P[n])
        draw.line([a, b], fill=colour(n), width=3)
    for n in rig.order:
        x, y = proj(P[n])
        r = 2
        draw.ellipse([x - r, y - r, x + r, y + r], fill=(255, 255, 255))
    hx, hy = proj(P["Head"])
    draw.ellipse([hx - 7, hy - 16, hx + 7, hy - 2], outline=(200, 200, 200))
    # facing tick on the head (headfront)
    fx, fy = proj(P["headfront"])
    draw.ellipse([fx - 3, fy - 3, fx + 3, fy + 3], outline=(255, 90, 90))


def render(char, clip, nframes=8, scale=1.7, views=("side", "front")):
    rig = ak.get_rig(char)
    n = clip.frames
    picks = [int(round(i * (n if clip.loop else n) / float(nframes if clip.loop else nframes - 1)))
             for i in range(nframes)]
    if clip.loop:
        picks = [int(i * n / nframes) for i in range(nframes)]
    cell_w, cell_h = 200, int(rig.height() * scale + 60)
    W, H = cell_w * nframes, cell_h * len(views) + 24
    img = Image.new("RGB", (W, H), (18, 18, 24))
    d = ImageDraw.Draw(img)
    d.text((6, 4), "%s / %s   %.2fs  %d frames  %s" % (char, clip.name, clip.duration, n, "loop" if clip.loop else "once"),
           fill=(200, 200, 200))
    for vi, view in enumerate(views):
        for i, f in enumerate(picks):
            pose = clip.sample(rig, f)
            oy = 24 + vi * cell_h + cell_h - 30
            draw_pose(d, pose, i * cell_w + cell_w / 2, oy, scale, view)
            if vi == 0:
                d.text((i * cell_w + 4, 24), "f%d" % f, fill=(140, 140, 160))
    if not os.path.isdir(OUT):
        os.makedirs(OUT)
    path = os.path.join(OUT, "%s_%s.png" % (char, clip.name))
    img.save(path)
    return path


def main():
    chars = sys.argv[1] if len(sys.argv) > 1 else "Auren"
    which = sys.argv[2] if len(sys.argv) > 2 else "all"
    nframes = int(sys.argv[3]) if len(sys.argv) > 3 else 8
    for ch in (clips.CHARACTERS if chars == "all" else [chars]):
        table = clips.clip_table(ch)
        for name, clip in table.items():
            if which == "all" or which == name:
                print(render(ch, clip, nframes))


if __name__ == "__main__":
    main()
