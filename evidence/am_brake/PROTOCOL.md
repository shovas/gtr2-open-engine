# AM2 Row 2 (T6) — braking 100→0 protocol and triage record

Host clock 2026-12-17, `-0500`. Method (pre-registered in the run note at declaration, then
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

## The original side's validation arc (six runs, 06:17–07:25) — each to a precise cause

1. **Runs 1–2 (coast attempts): the game CRASHED** — minidumps `GTR2_1.1000-…061808/062418`,
   `trace.txt` stops at `plrfile.cpp:3833 PlayerFile::Restart()` → crash-recovery → a frozen
   session (screenshots AE=0 over 2 s) → no telemetry map (the reader waits in its poll loop),
   dead keys, no motion. Cause: the `[ TRACK ]` section has **three** keys —
   `Track File` / `Track Description` / `AI Database File` — and only the first two were moved
   to Monza: an **inconsistent triplet** (batch B, at consistent-Imola, was 3/3). Fix: move all
   three together (`1cbcafe`); the UI-pick detour (mnu coords ×1.798, CIRCUIT tab) was built
   and abandoned once the real cause surfaced.
2. **Run 3: `NO_COAST seg=0`** — the reader's `--seconds 90` window (started at DRIVE) expired
   before the release (the nav phases eat ~30 s). Fix: 140 s (`8deb5a1`).
3. **Run 4: `NO_COAST seg=0` again** — the csv froze *at* the release (`thr=1.000`, 193 km/h,
   no `wrote` line): the press block ends at the release, then the parse ran (too early — the
   coast happens *after*) and the identity block **killed the reader**. Fix: `sleep 10` before
   the coast parse (`56b520f`).
4. **Run 5: `BAND_MISSING peak=194.0 coast=18`** — the throttle released cleanly
   (`0.400→0.100→0.000`), the coast decayed at −3.1 m/s², then a **−54 m/s² strike at
   (−18.4,−321.4) = Monza's pit-entry wall at ~341 m** (`nveh=1` — not a collision). Path
   comparison from the identical grid slot: **the engines' grid placement differs by ~0.3°**
   (z-diff +0.05 → +1.62 m over 300 m) — the port's line cleared the wall by 2.3 m, the
   original's drifted into it. Fix: `A 11 → A 9` (peak ~171 instead of 194 → the band
   completes ~36 m before the wall; `31f5361`). **The 0.3° placement-yaw difference is a
   port-vs-original fidelity finding in its own right** (grid placement).
5. **Run 6 (validation): PASS** — peak 171.8, band 1.983 s, all gates green.
6. **Batch (n=3): 1.976 / 1.982 / 1.967 → mean 1.975, spread 0.015** — gates green 3/3.

Also on record: `Control - Brake=(0,44)` is decimal DIK_Z (not X) — batch A's three
`CROSSINGS_MISSING` runs (see the knowledge topic `gtr2-binary-reverse.md` §DIK).
