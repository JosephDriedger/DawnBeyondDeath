"""Stack the side/front rows written by blender_sheet.py into one labelled PNG."""
import sys, os
from PIL import Image, ImageDraw
d = os.path.join(os.path.dirname(os.path.abspath(__file__)), "_previews")
name = sys.argv[1]
a = Image.open(os.path.join(d, "_row_side.png")); b = Image.open(os.path.join(d, "_row_front.png"))
im = Image.new("RGB", (a.width, a.height + b.height + 22), (20, 20, 26))
ImageDraw.Draw(im).text((6, 4), name + (" " + sys.argv[2] if len(sys.argv) > 2 else ""), fill=(220, 220, 220))
im.paste(a, (0, 22)); im.paste(b, (0, 22 + a.height))
out = os.path.join(d, name + "_mesh.png"); im.save(out); print(out)
