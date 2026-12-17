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


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("evidence_dir", type=pathlib.Path)
    ap.add_argument("--n", type=int, default=3)
    ap.add_argument("--start", type=int, default=1)
    ap.add_argument("--engine", default="port", choices=("port", "original"))
    a = ap.parse_args()
    vals, rows = [], []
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
