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

---

# AM2 Row 3 (T7) — coast-down 165→145 km/h, matched both sides (discriminator for Row 2)

Host clock 2026-12-17, `-0500`. Same harness family (`scripts/am_brake.sh --mode coast` port,
`scripts/am_diff.sh --mode coast` original), same parser (`tools/am_brake_parse.py --mode
coast`), Monza `4Monza`'s ~490 m main straight (Imola's grid→T1 is 160 m — a coast cannot
run there), empty field both sides, 20 Hz shared-map telemetry.

## Result

| Side | n | values (s) | mean | spread | passive decel in band |
|------|---|------------|------|--------|----------------------|
| **port** | 3 | 2.087, 2.080, 2.072 | **2.080 s** | 0.015 | 2.671 m/s² (2.662/2.671/2.681) |
| **original** | 3 | 1.976, 1.982, 1.967 | **1.975 s** | 0.015 | 2.813 m/s² (2.812/2.803/2.825) |

**Δ (port − original) = +0.105 s → the port coasts 5.3 % LONGER: its passive deceleration
(aero drag + rolling + engine braking, throttle closed) is 5.0 % LOWER** (2.671 vs
2.813 m/s² at the 165→145 band ≈ 43 m/s). Gates: peaks 171.3–171.4 both sides (target
165–180), `nveh=['1']`, track=Monza fresh mtimes, **no minidumps**, identity asserted 3/3.

## The discriminator verdict (against Row 2's braking Δ)

- **Braking (Row 2):** port 10.131 vs original 9.266 m/s² → the port **+9.3 %** brake deceleration.
- **Coast (Row 3):** port 2.671 vs original 2.813 m/s² → the port **−5.0 %** passive resistance.
- The passive stack's contribution inside the braking window (speeds ~0–100 km/h) is ~0.01–0.02 m/s²
  — **negligible**: the brake-specific gap ≈ **+0.85 m/s² (port ≈ +9 %)**.

**Judgment: Row 2's braking Δ is dominated by the BRAKE SYSTEM itself (physics-algorithm,
~9 %), not by a shared tyre-grip/rolling origin** — a shared grip origin would leave the coast
metric essentially unchanged, yet the coast differs in the *passive* stack instead, in the
opposite direction (the port has *less* passive resistance while braking *harder*). Two
distinct physics differences are now on record:

1. **Brake system** (dominant for Row 2): brake torque/pressure application — port ~9 % stronger.
2. **Passive resistance** (Row 3's own finding): aero/drivetrain coast losses — port ~5 % lower
   at 165→145.

Both remain physics-algorithm classification; the queued tyre/grip row (steady-state
cornering) is still the right next discriminator for the grip question specifically.

## Raw evidence

`evidence/am_brake/port/run{1..3}/` and `evidence/am_diff/original/run{1..3}/` (telem.csv,
result.txt with identity, logs), mirrored through `${TMPDIR}/open-gtr2/evidence/`.
The original-side triage arc (six validation runs) is in `PROTOCOL.md` below.
