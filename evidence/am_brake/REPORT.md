# AM2 Row 2 (T6) — braking 100→0, matched both sides — REPORT

Host clock 2026-12-17, `-0500`. Method and batch triage: `evidence/am_brake/PROTOCOL.md`.
Harness: `scripts/am_brake.sh` (port), `scripts/am_diff.sh --mode brake` (original),
one parser `tools/am_brake_parse.py` (20 Hz shared-map CSV, both crossings interpolated).

## Result

| Side | n | values (s) | mean | spread |
|------|---|------------|------|--------|
| **port** | 3 | 2.808, 2.728, 2.689 | **2.742 s** | 0.119 s |
| **original** | 3 | 2.989, 2.998, 3.008 | **2.998 s** | 0.019 s |

**Δ (port − original) = −0.256 s → the port brakes 8.5 % FASTER** (avg deceleration
10.13 vs 9.27 m/s², ~1.03 g vs 0.95 g).

## Matched conditions (evidence per run)

- **Same car, identity asserted on every original run**: `veh[0] control=0 … vehicle='2003
  SafetyCar'` (T2's assert); the port's map reports `vehicle=SafetyCar`.
- Same track (4Imol grid straight), **empty field both sides** (`opponents=0` /
  `QUICK Opponents="0"`), same profile values (`Keyboard Brake=0.5` — the port's run profile
  is a copy of the original's).
- Same instrument: the rFactor-compatible shared map (v2 schema, byte-asserted) at 20 Hz,
  read by `build/telemread.exe`, one parser, crossings `27.778 → 0.3 m/s` after the peak.
- Judgment: `t100` after the brake press on every run (port 16.63–16.66 ≥ 15.5; original
  braking segment inside the Z hold), stops verified short of T1's wall on the port
  (final x −385…−390 vs wall −428.7).

## Protocol notes (documented variances, argued non-biasing)

- **Entry speed differs**: port peaks 124.3–125.8 km/h (fixed release at t=15) vs original
  148.4–148.7 km/h (fixed 9 s hold, earlier green). The measured segment is **brake-limited**:
  both cars are at full brake pressure through the whole 100→0 window (each braked from
  above 100), so the arrival speed does not bias the metric.
- The original's ~1.2 s input latency (open RE sub-question) shifts **both** crossings
  equally — self-anchored, non-biasing (same reason the accel t0 anchors to motion).
- `Keyboard Brake=0.5` is read by both sides (port `main_drive.c:343` `f.k_brake`; the
  original's PLR) — a configuration mismatch would show ~2×, not 8.5 %; falsified.

## Origin classification (AM2's scheme)

**physics-algorithm, moderate magnitude (−8.5 %)** — with content/asset interpretation and
configuration defaults excluded (same car asserted, same profile values, input paths
equivalent), and AI/presentation not involved (single car, map measurement). The residual
lives in the brake/tyre force model: brake torque/pressure application, ABS/deceleration
curve, or tyre grip under braking — to be isolated by the queued AM2 rows (tyre/grip,
fixed-gear and coast-down share the grip model).

## Raw evidence

`evidence/am_brake/port/run{1..3}/` (telem.csv, log, result.txt) and
`evidence/am_diff/original/run{1..3}/` (telem.csv, result.txt with identity, stdout),
mirrored through `${TMPDIR}/open-gtr2/evidence/` (the sync's scratch root).
