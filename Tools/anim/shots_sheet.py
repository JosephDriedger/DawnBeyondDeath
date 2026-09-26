"""py -3 shots_sheet.py out.png name1 name2 ...   -> contact sheet of Saved/Screenshots/DBD_<name>.png (2 per row)."""
import sys, os
from PIL import Image, ImageDraw
d = "D:/DawnBeyondDeath/Dawn_Beyond_Death/Saved/Screenshots/"
out, names = sys.argv[1], sys.argv[2:]
ims = [Image.open(d + "DBD_%s.png" % n).convert("RGB") for n in names]
w, h = 640, 360
cols = 2
rows = (len(ims) + cols - 1) // cols
sheet = Image.new("RGB", (w * cols, h * rows))
for i, (n, im) in enumerate(zip(names, ims)):
    im = im.resize((w, h)); ImageDraw.Draw(im).text((6, 4), n, fill=(255, 255, 0))
    sheet.paste(im, ((i % cols) * w, (i // cols) * h))
sheet.save(d + out); print(d + out)
