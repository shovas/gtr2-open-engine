# AM2 SafetyCar shift transient recheck — preregistration

Date: 2026-12-29. Status: planned before analysis; no game launch or physics edit.

## Question and scope

The earlier differential report described a port 94–96 km/h 1→2 plateau of about 0.25 s and no visible original plateau at 0.5 s sampling. That passage belongs to a mixed-car campaign explicitly superseded by the report’s later same-SafetyCar comparison; it is historical context, not a matched baseline. Later retained SafetyCar/Imola acceleration telemetry exists at roughly 0.05 s on both engines: original runs 452/454 and port runs 447/448/449 under `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/`. This task checks whether a matched, sample-resolved shift discrepancy remains before any gearbox tuning. The existing AM2 endpoint/tail audit concerns a different coast/acceleration question and is not repeated.

## Ordered offline method

1. Preserve each of the five `result.txt` and `telem.csv` files in a new external SHA-256 bundle. Verify car, track, mode, assist/throttle/shift control, setup provenance and capture version. If an effective setup mismatch cannot be excluded, make the verdict conditional rather than claiming a matched physics comparison.
2. Parse elapsed time, speed, gear, RPM, throttle and brake. Report duplicate/nonincreasing elapsed-time counts and whether first-versus-last duplicate choice alters a shift boundary. Select one deterministic dedup rule before comparing durations; do not interpolate a gear state through a missing sample.
3. For the first accelerating 1→0→2 transition in each run, tabulate bracketing row times, speeds, RPM and controls; derive a duration interval bounded by adjacent sample times, not a false millisecond point estimate. Also tabulate 80→100 km/h time and local speed slope around the transition. Disclose gearless/missing rows and any run without that transition.
4. Compare within-engine spread before between-engine differences. Reassess the old 0.25 s plateau claim at its original sampling resolution. Only if a persistent material discrepancy survives, inspect at most two targeted `game/physics_drivetrain.c`/same-car HDV pivots and propose a separately falsifiable code card. Otherwise record the corrected inference and stop.

Acceptance is a five-run hashed table and an explicit supported/unsupported/unknown shift-discrepancy verdict, with sample bounds and setup caveats. Budget: ≤60 minutes offline, five retained files, ≤2 source pivots; no game launch, build, code edit or broad physics sweep. Stop at mismatched identity, ambiguous duplicate handling or inadequate samples, preserving the smallest next discriminator. Analyzer owns this evidence and raw bundle; coordinator owns mission/ledger/knowledge. Continue through the ordered steps autonomously, as far as prerequisites, authorization, resource limits, and evidence allow. If an item is blocked, record the exact blocker and move to the next eligible item; do not wait for another planning run.

## Offline execution result: comparability stop

Date: 2026-12-29. Offline-only audit at `6cd0b75`; no game launch, build, physics edit or source pivot. The raw `result.txt`/`telem.csv` pairs for original runs 452/454 and port runs 447/448/449, plus deterministic metrics, are preserved in `../open-gtr2-evidence/am2_shift_transient_20261229/`. Its 11-file `SHA256SUMS` passed `sha256sum -c`; manifest SHA-256 is `d4e1034244a39f0e3fa35e5cb747fe7cbd8c0557775f145848c18f720a5bfc53`.

## Comparability gate

All five `result.txt` files name `SafetyCar.car`, `4Imol`, `mode=accel`, `Auto Clutch=1` and `Shift Mode=3`. The original result files independently identify the live player car as **2003 SafetyCar**. The shift-window shared-map rows have throttle 1.000 and brake 0.000 on each side. However, the input profiles are **not matched**: original 452 has `Race Start Hour=3`, original 454 has 15, and both have `FRACE Weather=0`; all three port runs have hour 13 and `FRACE Weather=1`. Shift-window ambient/track temperatures are respectively 16.0/25.1 °C, 19.4/28.4 °C, and 22.4/22.8 °C in each port run. No per-run effective fuel, tyre, default setup or reader-version record exists in these ten supplied files. This meets the card's stop condition for a causal drivetrain comparison. The table below is descriptive and cannot assign a GTR2-versus-port shift defect.

## Reproducible descriptive measurements

The external `metrics.json` records all row counts, input keys, crossing brackets, local slopes, and exact first/last gear samples. Rows are sorted by numeric elapsed time; for duplicate `et`, the **last** row is kept. Original 452 has 38 nonincreasing raw timestamp pairs (38 extra duplicate rows) and original 454 has 92 (92 extra duplicate rows); each also has one raw timestamp decrease at a session/startup boundary. Each has one conflicting duplicate at startup (`et=5.990` and 5.859), well outside the shift and 80–100 windows. The port has none. The repeated original samples within the measured window are identical, so keeping the first instead does not alter the reported shift values; there are no missing gear values in the five selected transitions. Speed is the shared-map m/s multiplied by 3.6. The first full-throttle 1→0→2 sequence between 75 and 100 km/h defines the shift; neutral duration is bracketed by the last gear-1, first/last gear-0 and first gear-2 samples. The 80/100 crossings are linearly interpolated between adjacent full-throttle, zero-brake rows. The broad bounds below use the outer crossing sample times, not a statistical confidence interval. Local acceleration is the least-squares speed slope over ≤0.25 s before the last gear-1 sample and ≤0.25 s after the first gear-2 sample.

| Side/run | First gear-0 → first gear-2 (s) | Sample-bounded neutral duration (s) | Entry/exit speed (km/h) | 80→100 time (s; sample bounds) | Pre/post slope (km/h/s) |
|---|---:|---:|---:|---:|---:|
| Original 452 | 0.077 | 0–0.140 | 83.92 / 83.84 | 0.752; 0.735–0.817 | 29.69 / 30.20 |
| Original 454 | 0.083 | 0.071–0.129 | 83.92 / 83.99 | 0.815; 0.698–0.858 | 26.88 / 18.13 |
| Port 447 | 0.116 | 0.050–0.150 | 86.44 / 87.62 | 0.787; 0.717–0.816 | 30.65 / 28.76 |
| Port 448 | 0.100 | 0.067–0.150 | 87.12 / 87.08 | 0.789; 0.733–0.883 | 30.80 / 29.00 |
| Port 449 | 0.084 | 0–0.117 | 87.59 / 87.91 | 0.791; 0.766–0.900 | 29.85 / 28.89 |

Last gear-1 → first gear-2 RPM values are original 452 **6188→5086**, original 454 **6180→4985**, port 447 **6351→4938**, port 448 **6348→5146**, and port 449 **6358→5092**. The corresponding four-sample RPM sequence (last gear 1, first/last gear 0, first gear 2) is in `metrics.json`; each selected transition has zero missing-gear rows. The pre/post slope windows contain 5/5, 4/3, 6/6, 6/6 and 6/6 unique samples respectively.

Observed gap means/spreads are original 0.080/0.006 s (n=2) and port 0.100/0.032 s (n=3); the sample-bounded intervals overlap. Interpolated 80→100 means/spreads are 0.784/0.063 s and 0.789/0.004 s. The two original runs also differ in their weather/time input and temperature, so the post-shift slope variation is not interpretable as engine variance. The historical `evidence/am_diff/REPORT.md` 0.25 s port plateau versus no visible original plateau came from an earlier **mixed-car, visually sampled** campaign and was superseded by the later same-car program; this table is a new question, not a refutation of a valid matched finding. No gearbox parameter is inferred or changed.

**Next exact discriminator:** separately preregister a matched-condition subset: retained original runs 443/444/445 and port runs 443/445/446 appear to share SafetyCar/Imola acceleration, hour 13, `FRACE Weather=1`, `CURNT Weather=1`, Auto Clutch 1 and Shift Mode 3 at about 0.05 s spacing. These candidates were identified by independent review, **not audited or analyzed in this card**. Verify their raw hashes, car/assists/effective temperature and setup first; only then repeat the sample-bounded shift comparison. If those fail comparability, seek a new controlled matched capture rather than tune from this five-run table.
