"""py -3 tile.py out.png view clip1 clip2 ...  -> vertical stack of the per-clip rows saved by the batch previewer."""
import sys, os
from PIL import Image, ImageDraw
d = os.path.join(os.path.dirname(os.path.abspath(__file__)), "_previews")
out, view, names = sys.argv[1], sys.argv[2], sys.argv[3:]
rows = [Image.open(os.path.join(d, "_%s_%s.png" % (n, view))).convert("RGB") for n in names]
W = max(r.width for r in rows); H = sum(r.height for r in rows)
im = Image.new("RGB", (W, H)); y = 0
for n, r in zip(names, rows):
    im.paste(r, (0, y)); ImageDraw.Draw(im).text((6, y + 4), n, fill=(255, 255, 0)); y += r.height
im.save(os.path.join(d, out)); print(im.size)
