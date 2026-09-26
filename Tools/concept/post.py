"""
Post-processing for Blender renders (system Python + OpenCV/numpy).

    py -3 post.py in.png out.png [--bloom 0.35] [--vignette 0.35] [--grain 0.012] [--grade ashen|forest|cathedral|dawn|none]

Reads 8- or 16-bit PNGs, adds highlight bloom, a soft halation tint, colour grade, vignette and film grain, writes 8-bit PNG.
"""
import argparse
import sys

import cv2
import numpy as np

GRADES = {
    # (shadow tint, highlight tint, saturation, contrast)
    "ashen": ((0.94, 1.00, 1.10), (1.10, 1.00, 0.88), 0.92, 1.08),
    "forest": ((0.86, 1.04, 1.02), (1.02, 1.06, 0.96), 0.95, 1.08),
    "cathedral": ((0.92, 0.98, 1.12), (1.10, 1.04, 0.90), 0.85, 1.10),
    "dawn": ((0.98, 0.98, 1.10), (1.14, 1.02, 0.86), 1.02, 1.04),
    "none": ((1, 1, 1), (1, 1, 1), 1.0, 1.0),
}


def load(path):
    img = cv2.imread(path, cv2.IMREAD_UNCHANGED)
    if img.dtype == np.uint16:
        x = img.astype(np.float32) / 65535.0
    else:
        x = img.astype(np.float32) / 255.0
    return x[..., :3][..., ::-1].copy()          # BGR -> RGB


def process(src, dst, bloom=0.35, vignette=0.35, grain=0.012, grade="ashen", halation=0.25, seed=7, size=None):
    x = load(src)
    h, w = x.shape[:2]
    # -- bloom: wide soft glow from highlights
    hi = np.clip(x - 0.62, 0, None)
    acc = np.zeros_like(x)
    for s, wt in ((w * 0.004, 0.5), (w * 0.012, 0.35), (w * 0.035, 0.25)):
        acc += cv2.GaussianBlur(hi, (0, 0), max(1.0, s)) * wt
    x = x + acc * bloom * 2.2
    # -- halation: warm fringe around the brightest lights
    if halation > 0:
        hh = np.clip(x - 0.85, 0, None)
        hb = cv2.GaussianBlur(hh, (0, 0), w * 0.01)
        x = x + hb * np.array([1.0, 0.45, 0.2], np.float32) * halation
    # -- grade
    sh, hl, sat, con = GRADES.get(grade, GRADES["none"])
    lum = (x * np.array([0.2126, 0.7152, 0.0722], np.float32)).sum(-1, keepdims=True)
    t = np.clip(lum, 0, 1)
    tint = np.array(sh, np.float32) * (1 - t) + np.array(hl, np.float32) * t
    x = x * tint
    lum = (x * np.array([0.2126, 0.7152, 0.0722], np.float32)).sum(-1, keepdims=True)
    x = lum + (x - lum) * sat
    x = np.clip(x, 0, 1)
    x = np.clip((x - 0.5) * con + 0.5, 0, 1) if con != 1.0 else x
    # -- vignette
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    d = np.sqrt(((xx - w / 2) / (w / 2)) ** 2 + ((yy - h / 2) / (h / 2)) ** 2) / 1.4142
    x = x * (1 - np.clip(d, 0, 1)[..., None] ** 2.2 * vignette)
    # -- chromatic aberration (very slight, edges only)
    if w >= 1200:
        k = 0.0012
        r = cv2.resize(x[..., 0], None, fx=1 + k, fy=1 + k, interpolation=cv2.INTER_LINEAR)
        b = cv2.resize(x[..., 2], None, fx=1 - k, fy=1 - k, interpolation=cv2.INTER_LINEAR)
        def crop(im):
            ih, iw = im.shape
            y0, x0 = max(0, (ih - h) // 2), max(0, (iw - w) // 2)
            out = im[y0:y0 + h, x0:x0 + w]
            return cv2.copyMakeBorder(out, 0, h - out.shape[0], 0, w - out.shape[1], cv2.BORDER_REFLECT)
        x[..., 0] = crop(r)
        pad = cv2.copyMakeBorder(b, (h - b.shape[0]) // 2, h - b.shape[0] - (h - b.shape[0]) // 2,
                                 (w - b.shape[1]) // 2, w - b.shape[1] - (w - b.shape[1]) // 2, cv2.BORDER_REFLECT)
        x[..., 2] = pad
    # -- grain
    if grain > 0:
        rng = np.random.RandomState(seed)
        g = rng.randn(h, w, 1).astype(np.float32) * grain
        x = np.clip(x + g * (0.35 + 0.65 * (1 - x)), 0, 1)
    out = (np.clip(x, 0, 1) * 255 + 0.5).astype(np.uint8)
    if size:
        out = cv2.resize(out, size, interpolation=cv2.INTER_AREA)
    cv2.imwrite(dst, out[..., ::-1])
    return dst


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--bloom", type=float, default=0.35)
    ap.add_argument("--vignette", type=float, default=0.35)
    ap.add_argument("--grain", type=float, default=0.012)
    ap.add_argument("--grade", default="ashen")
    ap.add_argument("--halation", type=float, default=0.25)
    a = ap.parse_args()
    print(process(a.src, a.dst, a.bloom, a.vignette, a.grain, a.grade, a.halation))
