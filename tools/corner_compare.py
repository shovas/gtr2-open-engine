#!/usr/bin/env python3
"""One offline corner analysis for both engines' shared-map telem.csv files (AM2 row 5).

  python3 tools/corner_compare.py [--hold=S] [--vmin=KMH] telem.csv [telem.csv ...]

Each CSV is the 20 Hz rfShared reader's output (telemread), the same schema on both sides.
The window is anchored at the first sample at or above --vmin (the arms' matched entry
speed), lasts --hold seconds and keeps only samples with all four wheels DRY (surf == 0).
Per sample: the heading from the x,z positions (0.2 s central difference) times the speed
is the lateral g the path carries; the map's ax is the engine's own body-frame estimate.
A per-file table is printed, then a speed-binned cross-engine table so the two are
compared at matched speed. No game run, no machine-specific path.
"""
import csv
import math
import sys

DRY = ('surf_fl', 'surf_fr', 'surf_rl', 'surf_rr')


def load(path):
    """The CSV's samples with the position-derived heading and the dry flag."""
    rows = list(csv.DictReader(open(path)))
    pts = []
    for i, r in enumerate(rows):
        if i - 2 < 0 or i + 2 >= len(rows):
            continue
        a, b = rows[i - 2], rows[i + 2]
        dx = float(b['x']) - float(a['x'])
        dz = float(b['z']) - float(a['z'])
        pts.append({'et': float(r['et']), 'psi': math.atan2(-dx, -dz), 'v': float(r['speed']),
                    'steer': float(r['steer']), 'ax': float(r['ax']) / 9.81,
                    'dry': all(float(r[k]) == 0 for k in DRY)})
    for j in range(2, len(pts) - 2):
        p = pts[j]
        dt = pts[j + 1]['et'] - pts[j - 1]['et']
        d = pts[j + 1]['psi'] - pts[j - 1]['psi']
        while d > math.pi:
            d -= 2 * math.pi
        while d < -math.pi:
            d += 2 * math.pi
        p['hr'] = p['v'] * (d / dt) / 9.81 if dt > 0 else 0.0
    return pts


def main(paths, hold, vmin, bin_by):
    series = {}
    for path in paths:
        pts = load(path)
        name = path.split('/')[-2] if '/' in path else path
        hits = [j for j in range(len(pts)) if pts[j]['v'] * 3.6 >= vmin]
        if not hits:
            print(f"{name}: never reached {vmin:.0f} km/h")
            continue
        t0 = pts[hits[0]]['et']
        w = [p for p in pts[hits[0]:] if p['et'] - t0 <= hold and p['dry'] and p['v'] * 3.6 >= vmin]
        series[name] = w
        rat = [abs(p['ax']) / abs(p['hr']) for p in w if abs(p['hr']) > 0.1]
        print(f"{name}: entry et {t0:.2f} dry samples {len(w)} max|steer| {max(abs(p['steer']) for p in w):.2f}"
              f" speed {min(p['v'] for p in w) * 3.6:.0f}-{max(p['v'] for p in w) * 3.6:.0f} km/h")
        if rat:
            print(f"  mean |ax_map|/|lat_hr| = {sum(rat) / len(rat):.3f}")
        print(f"  {'t+t0':>6} {'km/h':>6} {'steer':>6} {'ax g':>7} {'hr g':>7}")
        for p in w[::2]:
            print(f"  {p['et'] - t0:6.2f} {p['v'] * 3.6:6.1f} {p['steer']:6.2f} {p['ax']:+7.3f} {p['hr']:+7.3f}")
    names = list(series)
    if len(names) >= 2:
        if bin_by == 'steer':
            print("\nsteer bins: mean km/h / mean |lat_hr| / mean |ax| per engine")
            print(f"{'|steer|':>10} " + " ".join(f"{n[:14]:>14}" for n in names))
            edges = [i / 10.0 for i in range(0, 11)]
            for lo, hi in zip(edges, edges[1:]):
                cells = []
                for n in names:
                    s = [p for p in series[n] if lo <= abs(p['steer']) < hi]
                    if s:
                        cells.append(f"{sum(p['v'] for p in s) / len(s) * 3.6:.0f}/"
                                     f"{sum(abs(p['hr']) for p in s) / len(s):.2f}/"
                                     f"{sum(abs(p['ax']) for p in s) / len(s):.2f}")
                    else:
                        cells.append("-")
                print(f"{lo:4.1f}-{hi:<5.1f} " + " ".join(f"{c:>14}" for c in cells))
        else:
            print("\nspeed bins: mean |steer| / mean |lat_hr| / mean |ax| per engine")
            print(f"{'km/h':>10} " + " ".join(f"{n[:14]:>14}" for n in names))
            for lo in range(20, 160, 10):
                cells = []
                for n in names:
                    s = [p for p in series[n] if lo <= p['v'] * 3.6 < lo + 10]
                    if s:
                        cells.append(f"{sum(abs(p['steer']) for p in s) / len(s):.2f}/"
                                     f"{sum(abs(p['hr']) for p in s) / len(s):.2f}/"
                                     f"{sum(abs(p['ax']) for p in s) / len(s):.2f}")
                    else:
                        cells.append("-")
                print(f"{lo:4d}-{lo + 10:<5d} " + " ".join(f"{c:>14}" for c in cells))


if __name__ == '__main__':
    hold, vmin, bin_by = 3.0, 55.0, 'speed'
    args = sys.argv[1:]
    while args and args[0].startswith('--'):
        k, v = args[0][2:].split('=', 1)
        if k == 'hold':
            hold = float(v)
        elif k == 'vmin':
            vmin = float(v)
        elif k == 'bin':
            bin_by = v
        else:
            sys.exit(f"unknown option --{k}")
        args = args[1:]
    main(args, hold, vmin, bin_by)
