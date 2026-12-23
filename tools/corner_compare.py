#!/usr/bin/env python3
"""One offline corner analysis for both engines' shared-map telem.csv files (AM2 row 5).

  python3 tools/corner_compare.py [--vmin=KMH] [--vmax=KMH] [--steer-min=F] [--hold=S]
                                  [--bin=speed|steer] [--lag] telem.csv [telem.csv ...]

Each CSV is the 20 Hz rfShared reader's output (telemread), the same schema on both sides.
The reader can repeat a sample (exact duplicate `et`), so rows are deduplicated by `et` and
sorted first. The path kinematics come from a local least-squares quadratic fit of x(t), z(t)
over a +-0.2 s window of the selected (dry) samples: velocity and acceleration at the
sample, then curvature k = (vx*az - vz*ax)/|v|^3 and path lateral g = |v|^2*k/9.81.
The map's ax is the engine's own body-frame estimate; its mean is reported signed (no
rectified |noise|). --lag fits the time shift tau that best aligns map ax(t) with path g(t-tau),
which is how the port estimator's window average is separated from a real difference.
"""
import csv
import math
import sys

DRY = ('surf_fl', 'surf_fr', 'surf_rl', 'surf_rr')
FIT_W = 0.2


def load(path):
    """Rows deduplicated by et (the last read wins) and sorted."""
    by_t = {}
    for r in csv.DictReader(open(path)):
        try:
            by_t[round(float(r['et']), 6)] = r
        except (KeyError, ValueError):
            continue
    out = []
    for et in sorted(by_t):
        r = by_t[et]
        out.append({'et': et, 'x': float(r['x']), 'z': float(r['z']), 'v': float(r['speed']),
                    'steer': float(r['steer']), 'ax': float(r['ax']) / 9.81,
                    'slip': float(r['slip_deg']) if 'slip_deg' in r and r['slip_deg'] else None,
                    'dry': all(float(r[k]) == 0 for k in DRY)})
    return out


def _solve3(a, b):
    """Gaussian elimination for a 3x3 system (the quadratic fit's normal equations)."""
    m = [row[:] + [b[i]] for i, row in enumerate(a)]
    for c in range(3):
        p = max(range(c, 3), key=lambda r: abs(m[r][c]))
        if abs(m[p][c]) < 1e-12:
            return None
        m[c], m[p] = m[p], m[c]
        for r in range(3):
            if r != c:
                f = m[r][c] / m[c][c]
                for k in range(c, 4):
                    m[r][k] -= f * m[c][k]
    return [m[i][3] / m[i][i] for i in range(3)]


def kin(pts, j, w=FIT_W):
    """Velocity, curvature and path lateral g at pts[j] from a local quadratic fit."""
    tj = pts[j]['et']
    win = [p for p in pts if abs(p['et'] - tj) <= w and p['dry']]
    if len(win) < 4:
        return None
    s = [sum((p['et'] - tj) ** k for p in win) for k in range(5)]
    a = [[s[0], s[1], s[2]], [s[1], s[2], s[3]], [s[2], s[3], s[4]]]
    cx = _solve3(a, [sum(p['x'] * (p['et'] - tj) ** k for p in win) for k in range(3)])
    cz = _solve3(a, [sum(p['z'] * (p['et'] - tj) ** k for p in win) for k in range(3)])
    if not cx or not cz:
        return None
    vx, vz, ax, az = cx[1], cz[1], 2 * cx[2], 2 * cz[2]
    v = math.hypot(vx, vz)
    if v < 1.0:
        return None
    k = (vx * az - vz * ax) / v ** 3
    return {'v': v, 'k': k, 'path_g': v * v * abs(k) / 9.81, 'lat_signed': v * v * k / 9.81}


def circle(pts):
    """Kasa circle fit: centre, R, rms of the radial residuals."""
    n = len(pts)
    if n < 3:
        return None
    sx = sum(p[0] for p in pts); sy = sum(p[1] for p in pts)
    sxx = sum(p[0] ** 2 for p in pts); syy = sum(p[1] ** 2 for p in pts); sxy = sum(p[0] * p[1] for p in pts)
    sx3 = sum(p[0] ** 3 for p in pts); sxy2 = sum(p[0] * p[1] ** 2 for p in pts)
    sx2y = sum(p[0] ** 2 * p[1] for p in pts); sy3 = sum(p[1] ** 3 for p in pts)
    d, e, f = _solve3([[sxx, sxy, sx], [sxy, syy, sy], [sx, sy, n]],
                      [-(sx3 + sxy2), -(sx2y + sy3), -(sxx + syy)])
    cx, cy = -d / 2, -e / 2
    rr = cx * cx + cy * cy - f
    if rr <= 0:
        return None
    R = math.sqrt(rr)
    rms = math.sqrt(sum((math.hypot(x - cx, y - cy) - R) ** 2 for x, y in pts) / n)
    return cx, cy, R, rms


def stats(vals):
    n = len(vals)
    if not n:
        return None
    m = sum(vals) / n
    sd = math.sqrt(sum((x - m) ** 2 for x in vals) / n) if n > 1 else 0.0
    return n, m, sd


def main(paths, vmin, vmax, steer_min, hold, bin_by, lag, use_circle, understeer):
    series = {}
    for path in paths:
        name = path.split('/')[-2] if '/' in path else path
        pts = load(path)
        j0 = next((j for j, p in enumerate(pts) if p['v'] * 3.6 >= vmin), None)
        if j0 is None:
            print(f"{name}: never reached {vmin:.0f} km/h")
            continue
        t0 = pts[j0]['et']
        sel = []
        for j, p in enumerate(pts):
            if p['et'] < t0 or p['et'] - t0 > hold or not p['dry']:
                continue
            if not (vmin <= p['v'] * 3.6 <= vmax) or abs(p['steer']) < steer_min:
                continue
            k = kin(pts, j)
            if k:
                sel.append({'et': p['et'], 'v': p['v'], 'steer': p['steer'], 'ax': p['ax'],
                            'path_g': k['path_g'], 'lat': k['lat_signed'], 'kappa': k['k'], 'slip': p['slip']})
        series[name] = sel
        st = stats([p['ax'] for p in sel])
        sp = stats([p['path_g'] for p in sel])
        if not st or not sp:
            print(f"{name}: no usable samples")
            continue
        print(f"{name}: n={st[0]} v={sum(p['v'] for p in sel) / len(sel) * 3.6:.1f} km/h "
              f"steer={sum(abs(p['steer']) for p in sel) / len(sel):.2f} "
              f"path_g={sp[1]:.3f} g  map_ax={st[1]:+.3f} g (sd {st[2]:.3f})  map/path={st[1] / sp[1] if sp[1] else 0:+.3f}")
        if use_circle:
            allpts = {p['et']: p for p in load(path)}
            arc = [(allpts[p['et']]['x'], allpts[p['et']]['z']) for p in sel if p['et'] in allpts]
            c = circle(arc)
            if c:
                v = sum(p['v'] for p in sel) / len(sel)
                print(f"  circle: n={len(arc)} R={c[2]:.2f} m (rms {c[3]:.4f}) path_g={v * v / c[2] / 9.81:.3f} g")
        if understeer:
            # delta/|kappa| = L + K v^2 (delta = |steer| x the logged rack 0.215 rad):
            # the slope K is the understeer gradient, the intercept L the wheelbase.
            q = [(abs(p['steer']) * 0.215 / abs(p['kappa']), p['v'] * p['v']) for p in sel
                 if abs(p['kappa']) > 1e-4 and 0.15 <= abs(p['steer']) <= 0.8]
            q = [(y, x) for y, x in q if y < 300]
            n = len(q)
            if n >= 5:
                sx = sum(x for _, x in q); sy = sum(y for y, _ in q)
                sxx = sum(x * x for _, x in q); sxy = sum(x * y for x, y in q)
                den = n * sxx - sx * sx
                if abs(den) > 1e-12:
                    K = (n * sxy - sx * sy) / den
                    print(f"  understeer: n={n} K={K:.4g} rad/(m/s2) L={(sy - K * sx) / n:.2f} m")
        sl = [p['slip'] for p in sel if p['slip'] is not None]
        if sl:
            print(f"  slip: mean {sum(sl) / len(sl):+.1f} deg (n={len(sl)}, {min(sl):+.1f}..{max(sl):+.1f})")
        if lag:
            best = None
            for tau10 in range(-30, 31):
                tau = tau10 / 100.0
                errs = []
                for p in sel:
                    q = min(sel, key=lambda q: abs(q['et'] - (p['et'] - tau)))
                    if abs(q['et'] - (p['et'] - tau)) < 0.03:
                        errs.append((abs(p['ax']) - q['path_g']) ** 2)
                if len(errs) > 5:
                    rmse = math.sqrt(sum(errs) / len(errs))
                    if best is None or rmse < best[1]:
                        best = (tau, rmse)
            if best:
                print(f"  lag: best tau {best[0]:+.2f} s (rmse {best[1]:.3f} g)")
    names = list(series)
    if len(names) >= 2 and bin_by:
        print(f"\n{bin_by} bins: mean km/h / mean path g / mean map ax per engine")
        print(f"{'bin':>10} " + " ".join(f"{n[:14]:>14}" for n in names))
        if bin_by == 'steer':
            edges = [i / 10.0 for i in range(0, 11)]
        else:
            edges = [lo / 1.0 for lo in range(20, 160, 10)]
        for lo, hi in zip(edges, edges[1:]):
            cells = []
            for n in names:
                if bin_by == 'steer':
                    s = [p for p in series[n] if lo <= abs(p['steer']) < hi]
                else:
                    s = [p for p in series[n] if lo <= p['v'] * 3.6 < hi]
                if s:
                    cells.append(f"{sum(p['v'] for p in s) / len(s) * 3.6:.0f}/"
                                 f"{sum(p['path_g'] for p in s) / len(s):.2f}/"
                                 f"{sum(p['ax'] for p in s) / len(s):+.2f}")
                else:
                    cells.append("-")
            lab = f"{lo:.1f}-{hi:.1f}" if bin_by == 'steer' else f"{lo:.0f}-{hi:.0f}"
            print(f"{lab:>10} " + " ".join(f"{c:>14}" for c in cells))


if __name__ == '__main__':
    vmin, vmax, steer_min, hold, bin_by, lag, use_circle, understeer = 55.0, 1000.0, 0.0, 3.0, 'speed', False, False, False
    args = sys.argv[1:]
    while args and args[0].startswith('--'):
        k, v = args[0][2:].split('=', 1) if '=' in args[0] else (args[0][2:], '1')
        if k == 'vmin':
            vmin = float(v)
        elif k == 'vmax':
            vmax = float(v)
        elif k == 'steer-min':
            steer_min = float(v)
        elif k == 'hold':
            hold = float(v)
        elif k == 'bin':
            bin_by = v
        elif k == 'lag':
            lag = True
        elif k == 'circle':
            use_circle = True
        elif k == 'understeer':
            understeer = True
        else:
            sys.exit(f"unknown option --{k}")
        args = args[1:]
    main(args, vmin, vmax, steer_min, hold, bin_by, lag, use_circle, understeer)
