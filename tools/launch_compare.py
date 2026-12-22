#!/usr/bin/env python3
"""Shared-method standing-start analysis for both engines' 20 Hz telem.csv files (T25).

  python3 launch_compare.py telem.csv [telem.csv ...]

t0 = the first sample with throttle >= 0.95 and speed >= 0.3 m/s; t100 = the interpolated
100 km/h crossing after it. The same code on both engines' CSVs removes the method
difference between the original's vision/digit metric and the port's carlog grid.
"""
import csv
import sys


def launch(path):
    rows = list(csv.DictReader(open(path)))
    t0 = None
    for r in rows:
        if float(r['thr']) >= 0.95 and float(r['speed']) >= 0.3:
            t0 = float(r['et'])
            break
    if t0 is None:
        return None
    prev = None
    for r in rows:
        et, v = float(r['et']), float(r['speed']) * 3.6
        if et < t0:
            continue
        if v >= 100.0 and prev and prev[1] < 100.0:
            t = prev[0] + (100.0 - prev[1]) * (et - prev[0]) / (v - prev[1])
            return t0, t, t - t0
        prev = (et, v)
    return None


if __name__ == '__main__':
    vals = []
    for p in sys.argv[1:]:
        r = launch(p)
        name = p.split('/')[-2] if '/' in p else p
        if r:
            vals.append(r[2])
            print(f"{name}: t0 {r[0]:.3f} t100 {r[1]:.3f} 0-100 {r[2]:.3f} s")
        else:
            print(f"{name}: no launch window")
    if vals:
        print(f"mean {sum(vals) / len(vals):.3f} s (n={len(vals)}, spread {max(vals) - min(vals):.3f})")
