"""Summarise an Unreal CSV profile (csvprofile start/stop): frame, game, render, RHI and GPU times in ms, the worst
frames, and with --spikes N what filled each of the N worst frames.

usage: py -3 csvstats.py <profile.csv> [label] [--spikes N]
"""
import csv
import sys

import numpy as np


def read(path):
    """The header and the frame rows. A capture whose stats grew repeats the full header at the end; use that one."""
    with open(path, newline="", encoding="utf-8", errors="replace") as f:
        reader = csv.reader(f)
        header = next(reader)
        rows = [r for r in reader if r and not r[0].startswith("[") and len(r) >= len(header) // 2]
    if rows and rows[-1][0] == header[0]:
        header = rows.pop()
    return header, rows


def num(v):
    try:
        return float(v)
    except ValueError:
        return 0.0


def column(header, rows, name):
    if name not in header:
        return None
    i = header.index(name)
    return np.array([num(r[i]) if i < len(r) else 0.0 for r in rows])


# Where the time in a frame went: the engine's exclusive timers and the game's own DBD/* stats.
SPIKE_PREFIXES = ("Exclusive/", "DBD/", "PSO/", "FileIO/", "LevelStreaming/", "Scheduler/", "RenderThreadIdle/")


def summary(header, rows, label):
    print("== %s  (%d frames)" % (label, len(rows)))
    for name in ("FrameTime", "GameThreadTime", "RenderThreadTime", "RHIThreadTime", "GPUTime"):
        a = column(header, rows, name)
        if a is None or not len(a):
            continue
        print("  %-17s avg %6.2f  p95 %6.2f  p99 %6.2f  max %7.2f  >33ms %4d  >50ms %3d" % (
            name, a.mean(), np.percentile(a, 95), np.percentile(a, 99), a.max(), (a > 33.3).sum(), (a > 50).sum()))
    for name in ("RHI/DrawCalls", "RHI/PrimitivesDrawn"):
        a = column(header, rows, name)
        if a is not None and len(a):
            print("  %-22s avg %10.0f  max %10.0f" % (name, a.mean(), a.max()))
    ft = column(header, rows, "FrameTime")
    if ft is None:
        return
    gt, rt, gpu = (column(header, rows, n) for n in ("GameThreadTime", "RenderThreadTime", "GPUTime"))
    worst = np.argsort(ft)[-5:][::-1]
    print("  worst frames (index: frame/game/render/gpu ms):", ", ".join(
        "%d: %.0f/%.0f/%.0f/%.0f" % (i, ft[i], gt[i] if gt is not None else -1, rt[i] if rt is not None else -1,
                                     gpu[i] if gpu is not None else -1) for i in worst))


def spikes(header, rows, count, top=10):
    fi = header.index("FrameTime")
    for i in sorted(range(len(rows)), key=lambda k: -num(rows[k][fi]))[:count]:
        row = rows[i]
        stats = sorted(((num(row[j]), h) for j, h in enumerate(header)
                        if j < len(row) and h.startswith(SPIKE_PREFIXES) and num(row[j]) > 0.5), reverse=True)
        print("frame %d  %.1f ms" % (i, num(row[fi])))
        for v, h in stats[:top]:
            print("    %8.2f  %s" % (v, h))


if __name__ == "__main__":
    args = [a for a in sys.argv[1:]]
    n_spikes = 0
    if "--spikes" in args:
        k = args.index("--spikes")
        n_spikes = int(args[k + 1])
        del args[k:k + 2]
    header, rows = read(args[0])
    summary(header, rows, args[1] if len(args) > 1 else args[0])
    if n_spikes:
        spikes(header, rows, n_spikes)
