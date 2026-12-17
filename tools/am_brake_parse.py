#!/usr/bin/env python3
"""AM2 braking (T6 / row 2): 100->0 km/h from a telemread CSV — one parser for both engines.

  am_brake_parse.py <evidence-dir> [--n N] [--start I] [--engine port|original]

Reads <evidence-dir>/run<i>/telem.csv (the 47-column shared-map schema, quoted fields —
parsed with the csv module, NOT split(',') — the track name contains a comma) and, per run,
interpolates both crossings of the speed trace after its peak:

  t100 = t(speed crosses 27.778 m/s downward)   t0 = t(speed crosses 0.3 m/s downward)
  100->0 = t0 - t100

Writes run<i>/result.txt and <evidence-dir>/result.txt (per-run lines + mean/spread).
Exit 0 = at least one valid run; 1 = none (each failure named).
"""
import argparse
import csv
import pathlib
import statistics
import sys


def crossings(path: pathlib.Path):
    speed = []
    with open(path, newline="") as fh:
        rd = csv.reader(fh)
        hdr = next(rd, None)
        if not hdr or "speed" not in hdr or "et" not in hdr:
            return None, f"BAD_COLUMNS {hdr}"
        si, ei = hdr.index("speed"), hdr.index("et")
        for row in rd:
            if len(row) == len(hdr):
                try:
                    speed.append((float(row[ei]), float(row[si])))
                except ValueError:
                    pass
    if len(speed) < 10:
        return None, f"TOO_FEW {len(speed)}"
    pk = max(speed, key=lambda r: r[1])
    down = [r for r in speed if r[0] >= pk[0] and r[1] <= pk[1]]

    def cross(v):
        for (t1, s1), (t2, s2) in zip(down, down[1:]):
            if s1 >= v > s2:
                return t1 + (t2 - t1) * (s1 - v) / (s1 - s2)
        return None

    t100, t0 = cross(27.778), cross(0.3)
    if t100 is None or t0 is None:
        return None, f"CROSSINGS_MISSING peak={pk[1] * 3.6:.1f}"
    return (t100, t0, pk, len(speed)), None


def coast_metric(path: pathlib.Path):
    """T7/AM2 row 3: the coast deceleration 150->130 km/h after the throttle release.

    The coast segment = samples after the speed peak with thr == 0. The segment is truncated
    at an impact (|dv/dt| > 8 m/s^2 — T1's barrier shows as a spike: run 1 struck at
    141.6 km/h, 418 m from the grid). The metric band is 165 -> 145 km/h (45.833 ->
    40.278 m/s): it completes BEFORE that barrier (the port's run 1 crossed it ~1.4 s
    before the impact) and sits higher where the aero-drag signal (v^2) is strongest.
    """
    import csv as _csv
    with open(path, newline="") as fh:
        rd = _csv.reader(fh)
        hdr = next(rd, None)
        if not hdr or not {"et", "speed", "thr"} <= set(hdr):
            return None, f"BAD_COLUMNS {hdr}"
        ix = {n: i for i, n in enumerate(hdr)}
        rows = []
        for row in rd:
            if len(row) == len(hdr):
                try:
                    rows.append((float(row[ix["et"]]), float(row[ix["speed"]]), float(row[ix["thr"]])))
                except ValueError:
                    pass
    if len(rows) < 20:
        return None, f"TOO_FEW {len(rows)}"
    pk_i = max(range(len(rows)), key=lambda i: rows[i][1])
    seg = [r for r in rows[pk_i:] if r[2] == 0.0]  # throttle released
    if len(seg) < 10:
        return None, f"NO_COAST seg={len(seg)}"
    # truncate at an impact
    clean = [seg[0]]
    for (t1, s1, _), (t2, s2, thr) in zip(seg, seg[1:]):
        dt = t2 - t1
        if dt <= 0:
            continue
        if abs(s2 - s1) / dt > 8.0:
            break
        clean.append((t2, s2, thr))
    def cross(v):
        for (t1, s1, _), (t2, s2, _) in zip(clean, clean[1:]):
            if s1 >= v > s2:
                return t1 + (t2 - t1) * (s1 - v) / (s1 - s2)
        return None
    t_a, t_b = cross(45.8333), cross(40.2778)
    if t_a is None or t_b is None:
        return None, f"BAND_MISSING peak={rows[pk_i][1]*3.6:.1f} coast={len(clean)}"
    dt = t_b - t_a
    decel = (45.8333 - 40.2778) / dt
    return (dt, decel, rows[pk_i], len(clean)), None


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("evidence_dir", type=pathlib.Path)
    ap.add_argument("--n", type=int, default=3)
    ap.add_argument("--start", type=int, default=1)
    ap.add_argument("--engine", default="port", choices=("port", "original"))
    ap.add_argument("--mode", default="brake", choices=("brake", "coast"),
                    help="brake: 100->0 crossings; coast: 165->145 km/h after the throttle release (T7/AM2 row 3)")
    a = ap.parse_args()
    vals, rows = [], []
    if a.mode == "coast":
        for i in range(a.start, a.start + a.n):
            d = a.evidence_dir / f"run{i}"
            res, err = coast_metric(d / "telem.csv")
            if err:
                (d / "result.txt").write_text(err + "\n")
                print(f"run{i}: {err}")
                continue
            dt, decel, pk, nsamp = res
            vals.append(dt)
            line = (f"run{i}: peak {pk[1]*3.6:.1f} km/h @ t={pk[0]:.2f}s, coast 165->145 = {dt:.3f} s "
                    f"(decel {decel:.3f} m/s2, {nsamp} clean coast samples)")
            rows.append(line)
            print(line)
            (d / "result.txt").write_text(
                f"t165_145={dt:.3f}\ndecel_band={decel:.3f}\npeak_kmh={pk[1]*3.6:.1f}\n")
        if not vals:
            print("NO VALID RUNS")
            return 1
        m = statistics.mean(vals)
        sp = max(vals) - min(vals)
        out = (f"{a.engine} coast 165->145: n={len(vals)} mean={m:.3f} s spread={sp:.3f} s "
               f"values={[round(v, 3) for v in vals]}")
        print(out)
        (a.evidence_dir / "result.txt").write_text("\n".join(rows) + "\n" + out + "\n")
        return 0
    for i in range(a.start, a.start + a.n):
        d = a.evidence_dir / f"run{i}"
        res, err = crossings(d / "telem.csv")
        if err:
            (d / "result.txt").write_text(err + "\n")
            print(f"run{i}: {err}")
            continue
        t100, t0, pk, nsamp = res
        dt = t0 - t100
        vals.append(dt)
        line = (f"run{i}: peak {pk[1]*3.6:.1f} km/h @ t={pk[0]:.2f}s, t100={t100:.3f} "
                f"t0={t0:.3f} -> 100->0 = {dt:.3f} s ({nsamp} samples)")
        rows.append(line)
        print(line)
        (d / "result.txt").write_text(
            f"t0_100_brake={dt:.3f}\npeak_kmh={pk[1]*3.6:.1f}\nt100={t100:.3f} t0={t0:.3f}\n")
    if not vals:
        print("NO VALID RUNS")
        return 1
    m = statistics.mean(vals)
    sp = max(vals) - min(vals)
    out = (f"{a.engine} 100->0: n={len(vals)} mean={m:.3f} s spread={sp:.3f} s "
           f"values={[round(v, 3) for v in vals]}")
    print(out)
    (a.evidence_dir / "result.txt").write_text("\n".join(rows) + "\n" + out + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
