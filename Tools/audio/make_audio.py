"""
Synthesises every sound in AUDIO.md and writes 44.1 kHz 16-bit mono WAVs to Tools/audio/out/.

    py -3 make_audio.py            # all cues
    py -3 make_audio.py Pulse Hurt # just these

Pure numpy/scipy. Each file's peak, RMS and (for loops) seam error are printed so a bad render shows up without
listening. Loops are cross-faded at the seam so they repeat without a click.
"""
import os
import sys
import wave

import numpy as np
from scipy import signal

SR = 44100
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "out")
RNG = np.random.RandomState(1701)

# ---------------------------------------------------------------------------------------------------------------------
# DSP kit
# ---------------------------------------------------------------------------------------------------------------------


def t_(dur):
    return np.arange(int(dur * SR)) / SR


def noise(dur):
    return RNG.standard_normal(int(dur * SR)).astype(np.float64)


def pink(dur):
    n = int(dur * SR)
    X = np.fft.rfft(RNG.standard_normal(n))
    f = np.maximum(np.fft.rfftfreq(n, 1.0 / SR), 20.0)
    return np.fft.irfft(X / np.sqrt(f), n)


def lp(x, fc, order=2):
    return signal.sosfilt(signal.butter(order, min(fc, SR * 0.45), "low", fs=SR, output="sos"), x)


def hp(x, fc, order=2):
    return signal.sosfilt(signal.butter(order, fc, "high", fs=SR, output="sos"), x)


def bp(x, lo, hi, order=2):
    return signal.sosfilt(signal.butter(order, [lo, min(hi, SR * 0.45)], "band", fs=SR, output="sos"), x)


def env_exp(n, tau):
    return np.exp(-np.arange(n) / (tau * SR))


def env_ar(n, attack, release):
    e = np.ones(n)
    a = max(1, int(attack * SR))
    r = max(1, int(release * SR))
    e[:a] = np.linspace(0, 1, a)
    e[-r:] *= np.linspace(1, 0, r)
    return e


def sine(freq, dur, phase=0.0):
    t = t_(dur)
    f = freq if np.ndim(freq) else np.full_like(t, freq)
    return np.sin(2 * np.pi * np.cumsum(f) / SR + phase)


def sweep(f0, f1, dur, curve=3.0):
    t = t_(dur)
    k = 1 - np.exp(-curve * t / dur)
    k /= k[-1]
    return sine(f0 + (f1 - f0) * k, dur)


def saw(freq, dur):
    t = t_(dur)
    return 2 * ((freq * t) % 1.0) - 1


def bell(freq, dur, tau=1.4, partials=((1, 1.0), (2.01, 0.55), (2.76, 0.35), (4.07, 0.22), (5.4, 0.12))):
    n = int(dur * SR)
    out = np.zeros(n)
    for ratio, amp in partials:
        out += amp * sine(freq * ratio, dur) * env_exp(n, tau / (0.6 + 0.4 * ratio))
    a = int(0.004 * SR)
    out[:a] *= np.linspace(0, 1, a)
    return out


def reverb(x, rt60=2.5, wet=0.3, seed=3, tone=6000.0):
    rng = np.random.RandomState(seed)
    n = int(rt60 * SR)
    ir = rng.standard_normal(n) * np.exp(-6.9 * np.arange(n) / n)
    ir = lp(ir, tone, 1)
    ir[:int(0.012 * SR)] *= np.linspace(0, 1, int(0.012 * SR))
    ir /= np.sqrt((ir ** 2).sum())
    w = signal.fftconvolve(x, ir)[:len(x) + n // 2]
    y = np.zeros(len(w))
    y[:len(x)] += x * (1 - wet)
    return y + w * wet * 1.2


def pad(a, b):
    n = max(len(a), len(b))
    return np.pad(a, (0, n - len(a))), np.pad(b, (0, n - len(b)))


def mix(*parts):
    n = max(len(p) for p in parts)
    out = np.zeros(n)
    for p in parts:
        out[:len(p)] += p
    return out


def place(dst, src, at):
    i = int(at * SR)
    if i >= len(dst):
        return
    n = min(len(src), len(dst) - i)
    dst[i:i + n] += src[:n]


def slow_lfo(dur, rate, depth=0.5, seed=0):
    """Smooth random modulation in [1-depth, 1]."""
    rng = np.random.RandomState(seed)
    n = int(dur * SR)
    k = max(2, int(dur * rate) + 2)
    pts = rng.rand(k)
    x = np.interp(np.linspace(0, k - 1, n), np.arange(k), pts)
    return 1 - depth * x


def make_loop(x, xfade=2.0):
    """x is body + xfade of extra tail; returns the body with the tail folded onto the head."""
    X = int(xfade * SR)
    N = len(x) - X
    y = x[:N].copy()
    w = np.sin(np.linspace(0, np.pi / 2, X)) ** 2
    y[:X] = x[:X] * w + x[N:N + X] * (1 - w)
    return y


def fade_out(x, secs):
    n = min(len(x), int(secs * SR))
    x = x.copy()
    x[-n:] *= np.linspace(1, 0, n) ** 1.5
    return x


def norm(x, peak):
    m = np.abs(x).max()
    return x * (peak / m) if m > 0 else x


# ---------------------------------------------------------------------------------------------------------------------
# beds
# ---------------------------------------------------------------------------------------------------------------------
LOOP_X = 3.0


def amb_ash():
    d = 28.0 + LOOP_X
    n = int(d * SR)
    wind = bp(pink(d), 140, 900) * slow_lfo(d, 0.18, 0.7, 1) + 0.6 * bp(pink(d), 400, 1600) * slow_lfo(d, 0.25, 0.8, 2)
    drone = (sine(55, d) * 0.5 + sine(82.4, d) * 0.3 + sine(110.3, d) * 0.15) * slow_lfo(d, 0.08, 0.5, 3)
    ticks = np.zeros(n)
    for _ in range(int(d * 0.7)):
        c = bp(noise(0.012), 2000, 5500) * env_exp(int(0.012 * SR), 0.003)
        place(ticks, c * RNG.uniform(0.2, 0.7), RNG.uniform(0, d - 0.1))
    x = wind * 0.9 + drone * 0.9 + ticks * 0.6
    return make_loop(x, LOOP_X)


def amb_veil():
    d = 28.0 + LOOP_X
    n = int(d * SR)
    hush = lp(pink(d), 700) * slow_lfo(d, 0.15, 0.5, 4) * 0.7
    padv = (sine(110, d) * 0.35 + sine(164.8, d) * 0.25 + sine(220, d) * 0.2 + sine(277.2, d) * 0.1) * slow_lfo(d, 0.1, 0.6, 5)
    pings = np.zeros(n)
    scale = [523.25, 587.33, 698.46, 783.99, 880.0, 1046.5, 1174.7]
    for _ in range(int(d * 0.45)):
        f = RNG.choice(scale) * RNG.choice([0.5, 1, 1, 2])
        place(pings, bell(f, 3.0, tau=1.0, partials=((1, 1.0), (2.0, 0.3), (3.0, 0.1))) * RNG.uniform(0.15, 0.45), RNG.uniform(0, d - 3))
    pings = reverb(pings, 3.0, 0.5, 7)[:n]
    x = hush + padv * 0.8 + pings * 0.9
    return make_loop(x, LOOP_X)


def amb_cath():
    d = 36.0 + LOOP_X
    n = int(d * SR)
    floor = lp(pink(d), 400) * 0.15 * slow_lfo(d, 0.1, 0.6, 6)
    notes = np.zeros(n)
    for i, f in enumerate([55.0, 82.4, 110.0, 73.4, 55.0, 98.0]):
        dur = 8.0
        body = (sine(f, dur) * 0.6 + sine(f * 2, dur) * 0.25 + sine(f * 3.01, dur) * 0.12)
        body *= np.sin(np.linspace(0, np.pi, int(dur * SR))) ** 2
        place(notes, body, i * 6.5 + RNG.uniform(0, 1.0))
    notes = reverb(notes, 6.0, 0.55, 9, 3000)[:n]
    x = floor + notes * 0.9
    return make_loop(x, LOOP_X)


def amb_dawn():
    d = 28.0 + LOOP_X
    chord = [146.8, 220.0, 293.7, 369.99, 440.0]
    padv = np.zeros(int(d * SR))
    for i, f in enumerate(chord):
        s = lp(saw(f, d) * 0.5 + saw(f * 1.004, d) * 0.5, 1100)
        padv += s * slow_lfo(d, 0.07 + 0.02 * i, 0.7, 10 + i) * (0.5 - 0.05 * i)
    wind = bp(pink(d), 200, 1200) * slow_lfo(d, 0.2, 0.7, 20) * 0.5
    x = padv * 0.45 + wind
    return make_loop(x, LOOP_X)


def amb_menu():
    d = 24.0 + LOOP_X
    padv = np.zeros(int(d * SR))
    for i, f in enumerate([110.0, 130.8, 164.8, 220.0]):
        padv += (sine(f, d) * 0.5 + sine(f * 2.003, d) * 0.15) * slow_lfo(d, 0.09 + 0.03 * i, 0.7, 30 + i)
    x = reverb(padv * 0.3, 3.0, 0.4, 11)[:int(d * SR)] + lp(pink(d), 500) * 0.1
    return make_loop(x, LOOP_X)


def mus_soren():
    bpm = 70.0
    beat = 60.0 / bpm
    d = beat * 32 + 2.0
    n = int(d * SR)
    out = np.zeros(n)
    kick = sweep(130, 42, 0.35) * env_exp(int(0.35 * SR), 0.12)
    for i in range(32):
        place(out, kick * (1.0 if i % 4 == 0 else 0.6), i * beat)
        if i % 2 == 1:
            place(out, bp(noise(0.12), 800, 3000) * env_exp(int(0.12 * SR), 0.03) * 0.3, i * beat + beat * 0.5)
    drone = lp(saw(55, d) * 0.5 + saw(55.8, d) * 0.5, 300) * 0.5 + lp(saw(82.4, d), 250) * 0.25
    drone *= slow_lfo(d, 0.2, 0.4, 40)
    rise = np.zeros(n)
    for k in range(4):
        r = (sweep(300, 900 + 100 * k, beat * 6) * np.sin(np.linspace(0, np.pi, int(beat * 6 * SR))) ** 2)
        place(rise, r * 0.25, k * beat * 8)
    x = out * 0.8 + drone * 0.8 + rise
    return make_loop(x, 2.0)


def light_shimmer():
    d = 20.0 + LOOP_X
    out = np.zeros(int(d * SR))
    for i, f in enumerate([1760.0, 2349.3, 2637.0, 3136.0]):
        out += sine(f, d) * slow_lfo(d, 0.3 + 0.1 * i, 0.9, 50 + i) * 0.2
    out += hp(noise(d), 5000) * 0.03 * slow_lfo(d, 0.5, 0.8, 60)
    out = reverb(out, 2.5, 0.5, 13)[:int(d * SR)]
    return make_loop(out, LOOP_X)


# ---------------------------------------------------------------------------------------------------------------------
# effects
# ---------------------------------------------------------------------------------------------------------------------
def pulse():
    sw = sweep(900, 90, 0.7) * env_exp(int(0.7 * SR), 0.18)
    puff = lp(noise(0.5), 3000) * env_exp(int(0.5 * SR), 0.1)
    thump = sine(60, 0.5) * env_exp(int(0.5 * SR), 0.14)
    return reverb(mix(sw * 0.7, puff * 0.5, thump * 0.9), 1.0, 0.2)


def beam_loop():
    d = 4.0 + 1.0
    vib = 1 + 0.004 * np.sin(2 * np.pi * 2 * t_(d))
    out = np.zeros(int(d * SR))
    for k, a in enumerate([1.0, 0.5, 0.35, 0.2, 0.12]):
        out += a * sine(220 * (k + 1) * vib, d)
    out += bp(noise(d), 800, 2500) * 0.08
    out *= 1 + 0.08 * np.sin(2 * np.pi * 4 * t_(d))
    return make_loop(out, 1.0)


def beam_purify():
    out = np.zeros(int(3.5 * SR))
    for i, f in enumerate([523.25, 659.25, 783.99, 1046.5, 1318.5]):
        place(out, bell(f, 2.5, tau=1.6), i * 0.14)
    return reverb(out, 2.5, 0.35, 15)


def light_step():
    n = int(0.6 * SR)
    f = np.linspace(400, 3200, n)
    w = bp(noise(0.6), 500, 4000) * env_ar(n, 0.05, 0.4)
    s = sine(np.linspace(300, 950, n), 0.6) * env_ar(n, 0.04, 0.4) * 0.25
    return w * 0.6 + s


def sanctum():
    b = bell(440.0, 3.0, tau=2.0)
    sh = hp(noise(3.0), 2500) * env_ar(int(3.0 * SR), 0.8, 2.0) * 0.12
    low = sine(110, 3.0) * env_ar(int(3.0 * SR), 0.3, 2.4) * 0.3
    return reverb(mix(b, sh, low), 3.0, 0.4, 16)


def unlock():
    out = np.zeros(int(2.4 * SR))
    for i, f in enumerate([783.99, 987.77, 1174.7]):
        place(out, bell(f, 1.8, tau=1.2), i * 0.2)
    return reverb(out, 2.0, 0.3, 17)


def hurt():
    thud = sweep(150, 55, 0.3) * env_exp(int(0.3 * SR), 0.08)
    rat = lp(noise(0.2), 900) * env_exp(int(0.2 * SR), 0.05)
    return mix(thud, rat * 0.5)


def death():
    return reverb(bell(55, 6.0, tau=4.0, partials=((1, 1.0), (2.76, 0.4), (5.4, 0.15))), 4.0, 0.4, 18)


def respawn():
    n = int(2.0 * SR)
    r = sweep(200, 700, 2.0, 2.0) * env_ar(n, 0.8, 1.0) * 0.25
    return reverb(mix(r, bell(659.25, 1.8, tau=1.2) * 0.7), 2.0, 0.3, 19)


def step():
    n = int(0.18 * SR)
    return lp(noise(0.18), 900) * env_exp(n, 0.03) * 0.8 + sine(120, 0.18) * env_exp(n, 0.04) * 0.6


def kneel():
    return reverb(bell(392.0, 3.0, tau=2.0), 2.5, 0.3, 20)


def grace():
    out = np.zeros(int(2.0 * SR))
    place(out, bell(523.25, 1.5, tau=1.0), 0.0)
    place(out, bell(783.99, 1.5, tau=1.0), 0.22)
    return reverb(out, 1.8, 0.3, 21)


def lantern():
    n = int(0.9 * SR)
    wh = bp(noise(0.9), 300, 2500) * env_ar(n, 0.35, 0.5) * 0.4
    out = mix(wh, np.pad(bell(659.25, 1.6, tau=1.2) * 0.7, (int(0.3 * SR), 0)))
    return reverb(out, 1.6, 0.25, 22)


def lurker_lunge():
    n = int(0.7 * SR)
    hiss = bp(noise(0.7), 600, 4000) * env_ar(n, 0.05, 0.4) * 0.5
    snap = sweep(240, 70, 0.15) * env_exp(int(0.15 * SR), 0.05)
    out = hiss.copy()
    place(out, snap, 0.3)
    return out


def lurker_die():
    out = np.zeros(int(0.6 * SR))
    for k in range(18):
        c = bp(noise(0.02), 1200, 6000) * env_exp(int(0.02 * SR), 0.006)
        place(out, c * RNG.uniform(0.2, 0.8) * (1 - k / 22), RNG.uniform(0, 0.4))
    return out


def corrupt_moan():
    d = 2.4
    n = int(d * SR)
    vib = 1 + 0.02 * np.sin(2 * np.pi * 4.5 * t_(d))
    src = saw(1, d) * 0 + signal.sawtooth(2 * np.pi * np.cumsum(82 * vib) / SR)
    voice = bp(src, 400, 650) + 0.6 * bp(src, 900, 1300)
    return voice * env_ar(n, 0.5, 1.2) * 0.8


def corrupt_destroy():
    thud = sine(70, 0.5) * env_exp(int(0.5 * SR), 0.1)
    fall = sweep(420, 80, 0.8) * env_exp(int(0.8 * SR), 0.25) * 0.5
    return mix(thud, fall, lp(noise(0.3), 1200) * env_exp(int(0.3 * SR), 0.05) * 0.4)


def soren_appear():
    return reverb(bell(98, 6.0, tau=3.5, partials=((1, 1.0), (2.0, 0.5), (2.76, 0.35), (4.1, 0.15))), 4.5, 0.4, 23)


def soren_strike():
    n = int(0.8 * SR)
    w = bp(noise(0.8), 200, 2500) * env_ar(n, 0.18, 0.5) * 0.7
    hit = sweep(120, 45, 0.5) * env_exp(int(0.5 * SR), 0.15)
    out = w.copy()
    place(out, hit, 0.18)
    return out


def soren_wrath():
    n = int(3.0 * SR)
    sub = sweep(120, 38, 3.0, 4.0) * env_ar(n, 0.02, 2.4)
    ring = sweep(800, 1600, 3.0, 2.0) * env_exp(n, 1.0) * 0.25
    nz = lp(noise(3.0), 2000) * env_exp(n, 0.4) * 0.5
    return reverb(mix(sub * 0.9, ring, nz), 2.0, 0.3, 24)


def soren_break():
    crack = hp(noise(0.3), 800) * env_exp(int(0.3 * SR), 0.04)
    ring = np.zeros(int(3.0 * SR))
    for f, a in ((2093, 0.3), (3136, 0.25), (4186, 0.2), (6272, 0.12)):
        ring += a * sine(f * RNG.uniform(0.98, 1.02), 3.0) * env_exp(len(ring), 1.0 / (f / 2000.0) ** 0.5)
    low = sweep(90, 35, 1.0) * env_exp(int(1.0 * SR), 0.3) * 0.8
    return reverb(mix(crack, ring, low), 2.5, 0.35, 25)


def memory_in():
    b = bell(523.25, 3.0, tau=1.6)[::-1]
    sw = lp(noise(3.0), 1800) * np.sin(np.linspace(0, np.pi / 2, int(3.0 * SR))) ** 2 * 0.25
    return reverb(mix(b * 0.6, sw), 2.5, 0.35, 26)


def memory_out():
    return reverb(bell(392.0, 3.0, tau=1.8), 3.0, 0.45, 27) * 0.7


def end_purify():
    d = 10.0
    n = int(d * SR)
    out = np.zeros(n)
    for i, f in enumerate([261.63, 329.63, 392.0, 523.25, 659.25, 783.99]):
        v = sine(f, d) + 0.3 * sine(f * 2, d)
        out += v * np.clip(np.linspace(0, 1, n) * 2 - 0.2 * i, 0, 1) ** 2 * 0.18
    sh = hp(noise(d), 4000) * np.linspace(0, 1, n) ** 2 * 0.04
    return fade_out(reverb(out + sh, 4.0, 0.5, 28)[:n], 4.0)


def end_elim():
    d = 10.0
    n = int(d * SR)
    out = sine(110, d) * 0.5 + sine(55, d) * 0.5 + sine(165, d) * 0.15
    out *= env_exp(n, 4.0)
    return fade_out(reverb(out, 3.0, 0.3, 29)[:n], 3.0)


def spit():
    n = int(0.5 * SR)
    pluck = sweep(420, 110, 0.35) * env_exp(int(0.35 * SR), 0.09)
    whoosh = bp(noise(0.5), 500, 2500) * env_ar(n, 0.04, 0.4) * 0.35
    return mix(pluck * 0.8, whoosh)


def bolt_break():
    n = int(0.6 * SR)
    ring = bell(880.0, 0.6, tau=0.25, partials=((1, 1.0), (2.4, 0.5), (4.1, 0.3)))
    crack = hp(noise(0.12), 1500) * env_exp(int(0.12 * SR), 0.02) * 0.5
    return reverb(mix(ring * 0.7, crack), 1.0, 0.2, 31)


def impact():
    # a block of the falling city striking the ground: a deep thud, then stone breaking and settling
    n = int(2.2 * SR)
    thud = sweep(95, 32, 0.6) * env_exp(int(0.6 * SR), 0.18)
    body = lp(noise(0.5), 300) * env_exp(int(0.5 * SR), 0.09) * 0.9
    crumble = bp(noise(2.2), 400, 3500) * env_ar(n, 0.05, 1.9) * slow_lfo(2.2, 9.0, 0.7, 5) * 0.35
    return reverb(mix(thud * 1.1, body, crumble), 2.4, 0.3, 41)


def rumble():
    # a building coming down somewhere far off: long, low, rolling
    n = int(6.0 * SR)
    roll = lp(pink(6.0), 140) * env_ar(n, 1.2, 4.0) * slow_lfo(6.0, 1.3, 0.6, 9)
    cracks = bp(noise(6.0), 300, 1200) * env_ar(n, 2.0, 3.5) * slow_lfo(6.0, 6.0, 0.9, 13) * 0.15
    return reverb(mix(roll, cracks), 4.0, 0.4, 43)


def ui_click():
    n = int(0.09 * SR)
    return sine(1200, 0.09) * env_exp(n, 0.02) * 0.6 + bp(noise(0.09), 2000, 6000) * env_exp(n, 0.004) * 0.3


def ui_hover():
    n = int(0.07 * SR)
    return sine(820, 0.07) * env_exp(n, 0.02) * 0.4


# name -> (function, peak, loop?)
CUES = {
    "Amb_Ash": (amb_ash, 0.55, True), "Amb_Veil": (amb_veil, 0.55, True), "Amb_Cath": (amb_cath, 0.55, True),
    "Amb_Dawn": (amb_dawn, 0.55, True), "Amb_Menu": (amb_menu, 0.55, True), "Mus_Soren": (mus_soren, 0.7, True),
    "Light_Shimmer": (light_shimmer, 0.5, True),
    "Pulse": (pulse, 0.8, False), "Beam_Loop": (beam_loop, 0.45, True), "Beam_Purify": (beam_purify, 0.7, False),
    "LightStep": (light_step, 0.7, False), "Sanctum": (sanctum, 0.75, False), "Unlock": (unlock, 0.7, False),
    "Hurt": (hurt, 0.8, False), "Death": (death, 0.85, False), "Respawn": (respawn, 0.7, False),
    "Step": (step, 0.5, False), "Kneel": (kneel, 0.7, False), "Grace": (grace, 0.7, False), "Lantern": (lantern, 0.7, False),
    "Lurker_Lunge": (lurker_lunge, 0.8, False), "Lurker_Die": (lurker_die, 0.7, False),
    "Corrupt_Moan": (corrupt_moan, 0.7, False), "Corrupt_Destroy": (corrupt_destroy, 0.8, False),
    "Soren_Appear": (soren_appear, 0.85, False), "Soren_Strike": (soren_strike, 0.85, False),
    "Soren_Wrath": (soren_wrath, 0.9, False), "Soren_Break": (soren_break, 0.9, False),
    "Memory_In": (memory_in, 0.65, False), "Memory_Out": (memory_out, 0.6, False),
    "End_Purify": (end_purify, 0.8, False), "End_Elim": (end_elim, 0.8, False),
    "Spit": (spit, 0.75, False), "Bolt_Break": (bolt_break, 0.7, False),
    "Impact": (impact, 0.9, False), "Rumble": (rumble, 0.7, False),
    "Ui_Click": (ui_click, 0.6, False), "Ui_Hover": (ui_hover, 0.45, False),
}


def write_wav(path, x):
    pcm = (np.clip(x, -1, 1) * 32767).astype(np.int16)
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes(pcm.tobytes())


def main():
    os.makedirs(OUT, exist_ok=True)
    want = sys.argv[1:] or list(CUES)
    for name in want:
        fn, peak, loop = CUES[name]
        x = fn().astype(np.float64)
        x = x - x.mean()
        x = norm(x, peak)
        write_wav(os.path.join(OUT, name + ".wav"), x)
        rms = float(np.sqrt((x ** 2).mean()))
        seam = ""
        if loop:
            k = int(0.01 * SR)
            seam = " seam=%.3f" % abs(x[-1] - x[0])
        print("%-16s %5.1fs peak=%.2f rms=%.3f%s" % (name, len(x) / SR, np.abs(x).max(), rms, seam))


if __name__ == "__main__":
    main()
