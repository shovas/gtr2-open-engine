# AM2 Row 2 (T6) — braking 100→0 protocol and triage record

Host clock 2026-12-17, `-0500`. Method (pre-registered on the board at declaration, then
refined twice with evidence — each change below is a triage, not a tuning of the numbers):

**Measurement (unchanged through all batches):** the rfmap shared-memory map (T3's writer)
read by `build/telemread.exe` at **20 Hz**, one parser for both engines
(`tools/am_brake_parse.py`, csv-module), both crossings linearly interpolated after the
speed trace's peak:

```
t100 = t(speed crosses 27.778 m/s downward)   t0 = t(speed crosses 0.3 m/s downward)
100->0 = t0 - t100        judgment: t100 >= the brake press time (clean run discriminator)
```

Car/track: `SafetyCar.car` @ `4Imol` (matched with AM2 row 1). Empty field both sides
(`opponents=0` / `QUICK Opponents="0"`) — braking is a single-car maneuver.

## Batch 1 (default 15-AI field) — discarded, contact with the field

```
run1: peak 169.9 @ t=17.87, t100=18.515 t0=19.480 -> 0.964 s
run2: peak 169.9 @ t=17.87, t100=18.494 t0=18.517 -> 0.023 s
run3: peak 162.3 @ t=18.40, t100=21.555 t0=23.820 -> 2.265 s
```
Runs 1–2: `t100` fires **before** the brake press (t=20) → the car was stopped by the
15-AI field, not the brakes. Parser bug also found here (naive `split(",")` dropped every
row on the quoted track field) → `tools/am_brake_parse.py`.

## Batch 2 (empty field) — discarded, the wall at 160 m

`nveh=['1']` confirmed the field fix, but run 1 still showed `t100=17.734 < press 20`.
The map trajectory decoded the cause:

```
t=16.47 (-381.9,-27.3,421.2) 143.7 km/h thr=1.0    still accelerating
t=17.72 (-428.7,-27.2,425.9) 125.9 km/h thr=1.0    IMPACT while throttled
t=20.15 (-422.7,...)         0.0 km/h              bounced back, rolled downhill to the grid
```
The grid→T1 straight is **~160 m** — a no-steering 170 km/h run cannot stop inside it.

## Batch 3 / protocol v3 (current) — release just past 100, stop at ~113 m

`Accelerate@8+7` (release at 15, ~105–110 km/h) → `Brake@15.5+6`:
accel ~62 m + coast ~14 m + brake ~37 m ≈ **113 m** (47 m margin before T1). The 100→0
physics is brake-limited (unchanged by the lower entry speed); `t100 ≥ 15.5` now cleanly
separates braking runs from wall contacts. Original side matched: `A 9 s → 1 s → Z 6 s`
(scan code 44 = 0x2C = **DIK_Z = Z** — see batches A/B below), its green delay absorbed by
the hold; judged per run from its own CSV.

**Port batch 3 (final):** runs 2.808 / 2.728 / 2.689 s → **mean 2.742, spread 0.119** —
all `t100` 16.63–16.66 ≥ press, `nveh=1`, stopped 38–44 m short of the wall.

## Original batches A/B — the brake key

- **Batch A (3 runs, discarded):** `CROSSINGS_MISSING peak≈148` on every run — the timed
  `orig_key x` reads `brk=0.000` in the map (the car coasts 148 → 39.6 km/h, never stops
  inside the capture) while the script's own engine-ensure `orig_key z` reads `brk=1.000`:
  the profile's `Control - Brake=(0, 44)` is **44 decimal = 0x2C = DIK_Z = Z** (the earlier
  "44 = X" was a decimal/hex confusion; `Accelerate (0,30)` = DIK_A confirms the DIK
  reading). Identity asserts passed on all three runs (SafetyCar) — only the key was wrong.
- **Batch B (final):** `A 9 s → 1 s → Z 6 s` → runs 2.989 / 2.998 / 3.008 s
  (**mean 2.998, spread 0.019**), peaks 148.4–148.7, identity asserted 3/3.

**Matched Δ = 2.742 − 2.998 = −0.256 s (port 8.5 % faster, 1.03 vs 0.94 g)** →
classification and the full report: `evidence/am_brake/REPORT.md`.

Runs land in `evidence/am_brake/port/run*/` (raw CSV + log + result.txt) and
`evidence/am_diff/original/run*/` (raw CSV + result.txt with identity); aggregates in each
side's result.txt.
