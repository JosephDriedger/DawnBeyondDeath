"""
Seamless surface textures for the generated world (PRESENTATION.md section 4). Run with plain Python (numpy, scipy, Pillow):

    py -3 Tools/world/make_textures.py            (all)        py -3 Tools/world/make_textures.py masonry ash

Writes Tools/world/textures_out/T_DBD_<Name>_{D,N,M}.png, 1024 x 1024, tiling on both axes:
    _D  colour, near-grey around 0.5 so the region material instances still tint it (sRGB)
    _N  normal map, DirectX convention like the rest of Unreal (linear)
    _M  masks: R cavity (ambient occlusion), G roughness, B height (linear)
Then Tools/world/import_textures.py brings them into /Game/World/Textures.
"""
import os
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from scipy.spatial import cKDTree

N = 1024
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "textures_out")


# ── tiling building blocks ─────────────────────────────────────────────────────
def fbm(seed, beta=2.0, lo=1.0, hi=None):
    """Tileable fractal noise by spectral synthesis: power ~ 1/f^beta, band-limited to [lo, hi] cycles per tile. 0..1."""
    rng = np.random.default_rng(seed)
    fx = np.fft.fftfreq(N)[:, None] * N
    fy = np.fft.fftfreq(N)[None, :] * N
    f = np.sqrt(fx ** 2 + fy ** 2)
    amp = np.where(f > 0, 1.0 / np.maximum(f, 1e-6) ** (beta / 2.0), 0.0)
    amp[f < lo] = 0.0
    if hi is not None:
        amp[f > hi] = 0.0
    spec = amp * np.exp(1j * rng.uniform(0, 2 * np.pi, (N, N)))
    x = np.real(np.fft.ifft2(spec))
    return (x - x.min()) / (x.max() - x.min() + 1e-9)


def blur(x, s):
    return gaussian_filter(x, s, mode="wrap")


def smooth(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def voronoi(seed, count, jitter=1.0):
    """Periodic Voronoi on the tile: F1, F2 (in pixels) and the cell index of every pixel."""
    rng = np.random.default_rng(seed)
    g = int(np.ceil(np.sqrt(count)))
    base = (np.stack(np.meshgrid(np.arange(g), np.arange(g), indexing="ij"), -1).reshape(-1, 2) + 0.5) / g
    pts = (base + (rng.uniform(-0.5, 0.5, base.shape) * jitter / g)) % 1.0
    tree = cKDTree(pts, boxsize=1.0)
    yy, xx = np.meshgrid((np.arange(N) + 0.5) / N, (np.arange(N) + 0.5) / N, indexing="ij")
    d, i = tree.query(np.stack([xx.ravel(), yy.ravel()], -1), k=2)
    return d[:, 0].reshape(N, N) * N, d[:, 1].reshape(N, N) * N, i[:, 0].reshape(N, N), len(pts)


def crack_network(seed, count, warp, width, mask_lo=None):
    """Thin, jagged fracture lines: the edges of a Voronoi pattern on warped coordinates. 0..1 (1 = in a crack).
    mask_lo keeps them to patches (cracks run across part of a surface, not all of it)."""
    rng = np.random.default_rng(seed)
    pts = rng.uniform(0, 1, (count, 2))
    tree = cKDTree(pts, boxsize=1.0)
    yy, xx = np.meshgrid((np.arange(N) + 0.5) / N, (np.arange(N) + 0.5) / N, indexing="ij")
    wx = (fbm(seed + 1, 1.8, 3, 60) - 0.5) * warp
    wy = (fbm(seed + 2, 1.8, 3, 60) - 0.5) * warp
    q = np.stack([(xx + wx).ravel() % 1.0, (yy + wy).ravel() % 1.0], -1)
    d, _ = tree.query(q, k=2)
    edge = ((d[:, 1] - d[:, 0]) * N).reshape(N, N)
    c = smooth(width, 0.0, edge)
    if mask_lo is not None:
        c *= smooth(mask_lo, mask_lo + 0.15, fbm(seed + 3, 2.2, 1, 6))
    return c


def normal_from_height(h, strength):
    """DirectX normal map (green points down the image) from a height field, wrapping at the edges."""
    dx = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * 0.5 * strength
    dy = (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * 0.5 * strength
    n = np.stack([-dx, dy, np.ones_like(h)], -1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    return n * 0.5 + 0.5


def cavity(h, radius=6.0, k=4.0):
    """Darker where the surface sits below its surroundings: joints, pits, cracks."""
    return np.clip(1.0 - (blur(h, radius) - h) * k, 0.0, 1.0)


def save(name, colour, h, rough, nstrength):
    os.makedirs(OUT, exist_ok=True)
    c = np.clip(colour, 0, 1)
    if c.ndim == 2:
        c = np.stack([c] * 3, -1)
    Image.fromarray((c * 255 + 0.5).astype(np.uint8)).save(os.path.join(OUT, "T_DBD_%s_D.png" % name))
    n = normal_from_height(h, nstrength)
    Image.fromarray((n * 255 + 0.5).astype(np.uint8)).save(os.path.join(OUT, "T_DBD_%s_N.png" % name))
    m = np.stack([cavity(h), np.clip(rough, 0, 1), np.clip(h, 0, 1)], -1)
    Image.fromarray((m * 255 + 0.5).astype(np.uint8)).save(os.path.join(OUT, "T_DBD_%s_M.png" % name))
    print("%-10s colour %.2f±%.2f  height %.2f..%.2f" % (name, c.mean(), c.std(), h.min(), h.max()))


# ── the surfaces ───────────────────────────────────────────────────────────────
def masonry():
    """Dressed stone in courses (one tile = 3 m: eight courses of about 37 cm), chipped edges, mortar."""
    rng = np.random.default_rng(11)
    rows, gap, bevel = 8, 7.0, 10.0
    rh = N / rows
    yy, xx = np.meshgrid(np.arange(N), np.arange(N), indexing="ij")
    row = (yy // rh).astype(int)
    edge_y = np.minimum(yy - row * rh, (row + 1) * rh - yy)
    edge_x = np.zeros((N, N))
    block = np.zeros((N, N), int)
    value = np.zeros((N, N))
    for r in range(rows):
        widths = []
        while sum(widths) < N:
            widths.append(rng.uniform(150, 330))
        widths[-1] -= sum(widths) - N            # close the row exactly, so the tile repeats
        cuts = (np.cumsum([0] + widths) + rng.uniform(0, N)) % N
        cuts = np.sort(cuts)
        sel = row == r
        x = xx[sel].astype(float)
        d = np.abs(x[:, None] - cuts[None, :])
        d = np.minimum(d, N - d)                  # joints wrap around the tile edge
        edge_x[sel] = d.min(1)
        k = np.searchsorted(cuts, x) % len(cuts)
        block[sel] = r * 100 + k
        tone = rng.uniform(-1, 1, len(cuts) + 1)
        value[sel] = tone[k]
    chip = (fbm(3, 1.6, 8) - 0.5) * 9.0           # ragged, chipped arrises
    e = np.minimum(edge_x, edge_y) + chip
    face = smooth(gap * 0.5, gap * 0.5 + bevel, e)
    grain = fbm(4, 1.8, 4)
    pits = smooth(0.80, 0.95, fbm(5, 0.6, 60))
    h = 0.12 + face * (0.78 + 0.14 * grain - 0.12 * pits)
    stain = fbm(6, 2.6, 1, 6)
    colour = (0.47 + 0.07 * value + 0.10 * (grain - 0.5) - 0.12 * (stain - 0.5)) * (0.55 + 0.45 * face)
    colour -= 0.08 * pits
    rough = 0.78 + 0.12 * (1 - face) + 0.06 * (grain - 0.5)
    save("Masonry", colour, h, rough, 9.0)


def concrete():
    """Cast concrete and render, burnt and cracked (one tile = 4 m): panel joints, stains, aggregate, fracture lines."""
    base = fbm(21, 2.2, 2)
    fine = fbm(22, 1.2, 40)
    stain = fbm(23, 2.8, 1, 8)
    run = blur(fbm(24, 1.6, 6, 60), (70.0, 2.0))                 # water and soot run down the wall
    run = smooth(0.45, 0.9, (run - run.min()) / (run.max() - run.min())) * smooth(0.3, 0.7, fbm(29, 2.0, 1, 5))
    yy = np.arange(N)[:, None] * np.ones((1, N))
    panel = np.exp(-((yy % 256) - 1.5) ** 2 / 3.0)              # a formwork joint every metre
    crack = crack_network(26, 14, 0.06, 2.2, 0.45)
    aggregate = fbm(27, 0.2, 120)
    light = smooth(0.80, 0.92, aggregate)
    dark = smooth(0.25, 0.12, aggregate)
    pits = smooth(0.85, 0.97, fbm(28, 0.4, 90))
    h = 0.55 + 0.10 * (base - 0.5) + 0.04 * (fine - 0.5) - 0.40 * crack - 0.20 * pits - 0.12 * panel
    colour = 0.52 + 0.12 * (base - 0.5) + 0.05 * (fine - 0.5) - 0.24 * (stain - 0.5) - 0.08 * run
    colour += 0.07 * light - 0.07 * dark
    colour -= 0.30 * crack + 0.12 * pits + 0.07 * panel
    rough = 0.86 + 0.08 * (fine - 0.5) - 0.06 * run
    save("Concrete", colour, h, rough, 6.0)


def flagstone():
    """Irregular paving slabs with ash in the joints (one tile = 6 m, about 40 slabs)."""
    f1, f2, idx, count = voronoi(31, 40, 0.9)
    rng = np.random.default_rng(32)
    tone = rng.uniform(-1, 1, count)[idx]
    tilt = rng.uniform(-1, 1, (count, 2))
    yy, xx = np.meshgrid(np.arange(N) / N, np.arange(N) / N, indexing="ij")
    joint = (f2 - f1) * 0.5 + (fbm(33, 1.6, 10, 80) - 0.5) * 3.0
    face = smooth(3.0, 11.0, joint)
    grain = fbm(34, 1.7, 6)
    wear = fbm(35, 2.4, 2, 12)
    lean = (tilt[idx, 0] * np.sin(xx * 2 * np.pi) + tilt[idx, 1] * np.cos(yy * 2 * np.pi)) * 0.04   # slabs sit unevenly
    h = 0.10 + face * (0.75 + 0.12 * grain + lean)
    ash = 0.30 + 0.06 * fbm(36, 1.0, 50)
    stone = 0.50 + 0.07 * tone + 0.09 * (grain - 0.5) - 0.10 * (wear - 0.5)
    colour = ash * (1 - face) + stone * face
    rough = 0.80 + 0.12 * (1 - face) - 0.08 * wear * face
    save("Flagstone", colour, h, rough, 8.0)


def ash():
    """Ash and grit over a cracked crust, with stones (one tile = 4 m)."""
    soft = fbm(41, 2.2, 1, 12)
    mid = fbm(46, 1.8, 6, 60)
    grit = fbm(42, 0.8, 80)
    crust = crack_network(47, 70, 0.04, 2.5, 0.40)
    f1, f2, idx, count = voronoi(44, 700, 1.0)
    rng = np.random.default_rng(45)
    size = rng.uniform(4.0, 14.0, count)[idx] * (rng.uniform(0, 1, count)[idx] > 0.6)
    pebble = np.where(size > 0, smooth(size, size * 0.35 + 1e-3, f1), 0.0)
    tone = rng.uniform(-1, 1, count)[idx]
    h = 0.40 + 0.18 * (soft - 0.5) + 0.08 * (mid - 0.5) + 0.05 * (grit - 0.5) - 0.12 * crust + 0.35 * pebble
    colour = 0.50 + 0.22 * (soft - 0.5) + 0.10 * (mid - 0.5) + 0.12 * (grit - 0.5) - 0.18 * crust + 0.12 * pebble * tone
    rough = 0.93 - 0.12 * pebble
    save("Ash", colour, h, rough, 6.0)


def rock():
    """Fractured rock: ridged layers, strata and fracture lines (one tile = 5 m)."""
    def ridged(seed, lo, hi):
        return (1.0 - np.abs(fbm(seed, 2.0, lo, hi) - 0.5) * 2.0) ** 2
    layers = 0.5 * ridged(51, 2, 12) + 0.3 * ridged(52, 8, 40) + 0.2 * ridged(53, 30, 160)
    warp = fbm(54, 2.2, 1, 8)
    yy = np.arange(N)[:, None] * np.ones((1, N)) / N
    strata = 0.5 + 0.5 * np.sin((yy * 7 + warp * 1.2) * 2 * np.pi)
    crack = crack_network(55, 22, 0.08, 2.5)
    fine = fbm(56, 1.2, 40)
    h = 0.30 + 0.45 * layers + 0.08 * (strata - 0.5) + 0.04 * (fine - 0.5) - 0.30 * crack
    colour = 0.42 + 0.25 * (layers - 0.4) + 0.08 * (strata - 0.5) + 0.06 * (fine - 0.5) - 0.25 * crack
    rough = 0.86 + 0.06 * (fine - 0.5) - 0.06 * layers
    save("Rock", colour, h, rough, 9.0)


def bark():
    """Bark: long vertical plates split by fissures that wander down the trunk (one tile = 2.5 m)."""
    rng = np.random.default_rng(61)
    cols = 14
    yy, xx = np.meshgrid(np.arange(N) / N, np.arange(N) / N, indexing="ij")
    # The wander changes quickly down the trunk and only slowly across it, so fissures stay lengthwise, never looping.
    wander = np.zeros((N, N))
    for _ in range(14):
        kx, ky = rng.integers(0, 3), rng.integers(1, 12)
        wander += np.sin(2 * np.pi * (kx * xx + ky * yy) + rng.uniform(0, 2 * np.pi)) / ky
    wander *= 0.38 / (np.abs(wander).max() + 1e-6)
    u = xx * cols + wander
    d = np.abs(((u + 0.5) % 1.0) - 0.5) * 2.0                     # 0 mid-plate, 1 at a fissure
    width = 0.40 + 0.40 * blur(fbm(63, 1.5, 3, 40), (40.0, 2.0))     # furrows open wide and close again
    fissure = smooth(width, width + 0.2, d)
    # plates also break across, here and there
    col = np.floor(u).astype(int) % cols
    breaks = rng.uniform(0, 1, (cols, 4))
    keep = rng.uniform(0, 1, (cols, 4)) > 0.5
    cross = np.zeros((N, N))
    for k in range(4):
        near = smooth(0.012, 0.0, np.abs(((yy - breaks[col, k] + 0.01 * np.sin(xx * 60)) + 0.5) % 1.0 - 0.5))
        cross = np.maximum(cross, near * keep[col, k] * smooth(0.3, 0.6, fbm(66 + k, 1.5, 10, 80)))
    striation = blur(fbm(64, 1.2, 20, 200), (8.0, 0.6))
    fine = fbm(65, 1.0, 80)
    tone = rng.uniform(-1, 1, cols)[col]
    ridges = (1.0 - np.abs(blur(fbm(67, 1.6, 10, 120), (6.0, 0.8)) - 0.5) * 2.0) ** 3
    plate = (1.0 - fissure) * (1.0 - 0.7 * cross)
    h = 0.20 + 0.55 * plate + 0.10 * (striation - 0.5) + 0.08 * ridges * plate + 0.04 * (fine - 0.5)
    colour = 0.24 + 0.30 * plate + 0.06 * tone * plate + 0.10 * (striation - 0.5) + 0.08 * ridges * plate + 0.06 * (fine - 0.5)
    rough = 0.90 - 0.06 * plate
    save("Bark", colour, h, rough, 10.0)


SETS = {"masonry": masonry, "concrete": concrete, "flagstone": flagstone, "ash": ash, "rock": rock, "bark": bark}

if __name__ == "__main__":
    for name in (sys.argv[1:] or list(SETS)):
        SETS[name]()
