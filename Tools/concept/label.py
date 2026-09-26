"""
Caption overlay for the concept renders (system Python + PIL).

    py -3 label.py in.png out.png --title "THE FOUR" --sub "Dawn Beyond Death" \
        --tag 290,960,AUREN,"Angel of Light" --tag 900,960,SOREN,"The Hollow"

Tags are x,y,NAME,role (x = centre).  Names are letter-spaced capitals in Georgia; roles are small italics.
"""
import argparse

from PIL import Image, ImageDraw, ImageFont

FONTS = "C:/Windows/Fonts/"


def font(name, size):
    return ImageFont.truetype(FONTS + name, size)


def spaced(draw, xy, text, fnt, fill, spacing, anchor="m"):
    widths = [draw.textlength(c, font=fnt) for c in text]
    total = sum(widths) + spacing * (len(text) - 1)
    x, y = xy
    if anchor == "m":
        x -= total / 2
    elif anchor == "r":
        x -= total
    for c, w in zip(text, widths):
        draw.text((x, y), c, font=fnt, fill=fill)
        x += w + spacing
    return total


def label(src, dst, title=None, sub=None, tags=(), gold=(232, 205, 150)):
    im = Image.open(src).convert("RGB")
    W, H = im.size
    s = W / 1920.0
    layer = Image.new("RGBA", im.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(layer)
    if title:
        spaced(d, (W / 2, 46 * s), title, font("georgia.ttf", int(46 * s)), gold + (255,), 14 * s)
        if sub:
            spaced(d, (W / 2, 108 * s), sub, font("georgiai.ttf", int(22 * s)), (200, 192, 214, 220), 5 * s)
    for x, y, name, role in tags:
        spaced(d, (x * s, y * s), name, font("georgia.ttf", int(28 * s)), gold + (255,), 9 * s)
        spaced(d, (x * s, (y + 42) * s), role, font("georgiai.ttf", int(18 * s)), (205, 198, 220, 210), 2 * s)
    # soft shadow under the text for legibility
    shadow = layer.copy().filter(__import__("PIL.ImageFilter", fromlist=["GaussianBlur"]).GaussianBlur(4 * s))
    r, g, b, a = shadow.split()
    shadow = Image.merge("RGBA", (r.point(lambda v: 0), g.point(lambda v: 0), b.point(lambda v: 0), a.point(lambda v: int(v * 0.8))))
    out = Image.alpha_composite(Image.alpha_composite(im.convert("RGBA"), shadow), layer)
    out.convert("RGB").save(dst)
    return dst


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--title")
    ap.add_argument("--sub")
    ap.add_argument("--tag", action="append", default=[])
    a = ap.parse_args()
    tags = []
    for t in a.tag:
        x, y, name, role = t.split(",", 3)
        tags.append((float(x), float(y), name, role))
    print(label(a.src, a.dst, a.title, a.sub, tags))
