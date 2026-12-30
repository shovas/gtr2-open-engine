# AM2 SafetyCar nominal-profile shift subset — preregistration

Date: 2026-12-29. Status: planned before six-run analysis. This is distinct from the stopped five-run comparison in `am2_shift_transient_20261229.md`.

## Question and expected benefit

Does a reproducible 1→0→2 shift-duration or speed discontinuity remain between the original GTR2 and the port in retained same-car, nominally same-weather acceleration traces? A supported mismatch could justify a small, source-backed drivetrain correction; a negative or inconclusive result prevents tuning against the historical mixed-car plateau.

## Inputs and comparability gate

Use only existing `am_diff` original runs 443/444/445 and successful port runs 447/448/449, each `result.txt` plus `telem.csv` under `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/`. The candidate metadata names SafetyCar/Imola acceleration, hour 13, FRACE/CURNT Weather 1, Auto Clutch 1 and Shift Mode 3. The initially considered port 443/445/446 set was rejected before this analysis: 443 peaked at 8.6 km/h, 445 at 94.7 km/h, and 446 reached 100 only after 8.59 s. These metadata observations are not proof of effective setup or weather parity. Copy the 12 raw files to a new external `../open-gtr2-evidence/am2_shift_matched_20261229/` bundle with a SHA-256 manifest before analysis. Verify actual player car, track, controls, temperatures, throttle/brake and available effective setup/fuel/tyre/reader-version provenance. Record unknowns. A material identity, setup or input mismatch stops the causal comparison; descriptive metrics may still be reported with that caveat.

## Ordered analysis

1. Read the six raw metadata and CSV headers; tabulate identity, input, temperature and sample spacing, plus duplicate/nonincreasing elapsed times and missing gear rows. Preserve the raw hashes.
2. Preserve raw row order and segment at any elapsed-time decrease before deduplicating equal times **within** a segment, keeping the last row. Compare first-versus-last choice around the shift and speed crossings. Require each shift and 80/100 bracket to lie in one continuous segment; do not interpolate missing gear states or merge reset epochs.
3. For the first full-throttle 1→0→2 between 75 and 100 km/h, report last gear-1, first/last gear-0 and first gear-2 sample time, RPM, speed and controls. Bound duration by adjacent samples. Report the raw adjacent-row 80/100 crossing brackets and their throttle/brake controls; calculate a conditioned WOT interval only when the bracketing rows support it. Report local speed slopes over ≤0.25 s before/after the shift with actual sample count/span as diagnostics, not independent proof.
4. Compare within-original and within-port spread before between-side differences. An independent review during preliminary analysis identified that nominal Weather=1 and `SafetyCar.car` do not establish realized weather or identical effective HDV/engine/gearbox/upgrades. Use at most two narrow read-only source/content pivots to bound effective input identity. Treat a mechanism/code hypothesis as justified only if all three paired interval contrasts separate in the same direction by more than two sample periods (≥0.10 s), beyond within-side spread, with verified controls and effective inputs. This threshold was added **after preliminary point metrics but before source pivots or verdict**; it cannot be represented as pre-analysis registration. If intervals overlap or provenance remains inadequate, state the limited verdict and stop without physics edits.

## Budget, stop and acceptance

Offline only, ≤60 minutes, exactly six retained run pairs and ≤2 narrow read-only effective-input pivots; shift-mechanism pivots require the step-4 trigger. No game launch, build, conversion, broad sweep or code edit. Stop at missing/corrupt input, identity/setup/input mismatch, ambiguous duplicate handling or inadequate transition samples; preserve the smallest next discriminator. Acceptance is a six-run hashed table, transparent sample-bounded metrics and a supported/unsupported/unknown shift-defect verdict proportional to comparability. Analyzer owns this evidence and external raw bundle; coordinator owns mission, ledger and knowledge updates. Continue through the ordered steps autonomously, as far as prerequisites, authorization, resource limits, and evidence allow. If blocked, record the exact boundary and move to another eligible engine task.

## Offline result (2026-12-29)

**Verdict: shift-duration defect unknown; no physics change supported.** The six selected traces resolve a 1→0→2 event and 80/100 crossings, but the gear-0 duration bounds overlap across engines, and effective per-run setup/fuel/tyre identity is not recorded. Nominal Weather=1 is shared while realized ambient/track temperatures differ. The post-preliminary-analysis code-task trigger in the mission is not met. The older 0.25 s plateau quote came from a mixed-car visual comparison already superseded by same-SafetyCar evidence; this analysis does not refute a valid matched finding.

The twelve copied files match the current scratch originals byte for byte. The permanent bundle `../open-gtr2-evidence/am2_shift_matched_20261229/` contains all six raw `result.txt`/`telem.csv` pairs, `analyze.py`, `metrics.json` (including every selected row, crossing control and slope row), and `SHA256SUMS`. The raw copies were made before calculations; their SHA-256 values were verified against scratch after the first calculation, not falsely represented as a prior gate. `sha256sum -c SHA256SUMS` passes for all 14 payload files; the manifest SHA-256 is `ab6194e2c4d320c6b7f53946a1261291e8ec99269525f4f5b8da30f8ea31f4ea`.

### Comparability and row-order audit

All six `result.txt` profiles have the same 32 assist and 78 race-condition key/value pairs: SafetyCar.car, 4Imol, acceleration, Auto Clutch=1, Shift Mode=3, FRACE/CURNT/QUICK Weather=1, Race Start Hour=13. The original result independently identifies the live player vehicle as `2003 SafetyCar`; the port result has the selected vehicle metadata but no equivalent independent live identity. All selected shift and crossing rows have throttle 1.000 and brake 0.000. Original shift-zone ambient/track temperatures are 20.0/27.1 °C; port temperatures are 22.4/22.8 °C. Both result formats explicitly say initial fuel and tyres are defaults; they do not give effective values. Neither records a per-run effective setup, HDV/engine/gearbox/upgrade hash or reader version. These gaps and the realized-temperature difference prevent causal drivetrain parity or defect attribution.

Original runs 443/444/445 have a startup elapsed-time reset after 23/22/23 raw rows; port runs have one epoch each. Analysis retained acquisition order, split at each decrease, and deduplicated equal ET only inside an epoch. All original shift and crossing measurements lie in epoch 1 after the reset; port measurements lie in epoch 0. Original duplicate extra rows number 40/47/36; port has zero. There is one conflicting duplicate in original 445, at startup ET 6.915 in epoch 0, outside the measured epoch. First-versus-last duplicate selection gives identical selected gear samples and 80/100 brackets for every run. No selected shift has a missing gear row. Median positive sample steps are 0.052/0.050/0.051 s original and 0.050 s in each port run. The raw acquisition-order and selected-row details remain in `metrics.json`.

Two narrow effective-input pivots: `scripts/am_diff.sh` around the SafetyCar gallery handling explains that the acceleration route retains a class-specific autoload setup; it does not record the setup actually loaded in these six runs. The current original install and writable test copy have byte-identical `SafetyCar.car`, `.hdc`, `.eng`, and `.grb` files by SHA-256, and the `.car` names that HDC/engine. These present-day bytes cannot prove the effective original-versus-port runtime inputs, historic run-time file state or autoload/upgrades. No shift-threshold or timer code was inspected.

Current-byte check (independently repeated): source `../isimotor/GTR2Steam/GameData/Teams/TrackVehicles/Safetycar/SafetyCar.{car,hdc,eng,grb}`; test copy `${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/GameData/Teams/TrackVehicles/Safetycar/SafetyCar.{car,hdc,eng,grb}`. Matching SHA-256 by extension: `.car` `8bb1b2800b9d47f45223777f1d649ec8f1f5f538533674f034be4ca9083a039a`, `.hdc` `be38f7b66d34eebdfb6978365b986ecf427bcf26f22734ae4c311c6df982073a`, `.eng` `647c129096603db5f2d7d71230f4618bf94cfa36ceff2315eb726916139f7ff9`, `.grb` `a404f3c9790af6106a0398f0ebf0466c58c9d35476c990afdd0fee189d18450b`. This is a present-day content check, not historical runtime identity.

### Six-run, sample-bounded results

Gear sample cells list `ET s / km/h / RPM` for last gear 1, first gear 0, last gear 0 and first gear 2 respectively. Every listed gear sample has throttle 1.000 and brake 0.000. Neutral observed time is first gear 0 → first gear 2; its conservative lower bound is last gear 0 → first gear 0 (zero if only one neutral sample), and its upper bound is last gear 1 → first gear 2. The bounds reflect sampling, not a continuous gear signal.

| Run | Last 1 | First 0 | Last 0 | First 2 | Observed neutral s | Neutral bound s | 80→100 interpolated s | 80→100 sample bound s |
| --- | --- | --- | --- | --- | ---: | --- | ---: | --- |
| Original 443 | 82.411 / 83.12 / 6204 | 82.451 / 83.88 / 6029 | 82.451 / 83.88 / 6029 | 82.501 / 83.77 / 5198 | 0.050 | 0.000–0.090 | 0.779 | 0.764–0.859 |
| Original 444 | 82.690 / 83.05 / 6200 | 82.779 / 83.74 / 5634 | 82.779 / 83.74 / 5634 | 82.859 / 84.85 / 4816 | 0.080 | 0.000–0.169 | 0.799 | 0.797–0.925 |
| Original 445 | 82.303 / 82.91 / 6190 | 82.350 / 83.88 / 6099 | 82.389 / 83.77 / 5718 | 82.486 / 84.53 / 4860 | 0.136 | 0.039–0.183 | 0.808 | 0.786–0.879 |
| Port 447 | 15.033 / 86.36 / 6351 | 15.067 / 86.44 / 6059 | 15.117 / 86.22 / 5617 | 15.183 / 87.62 / 4938 | 0.116 | 0.050–0.150 | 0.787 | 0.717–0.816 |
| Port 448 | 15.000 / 85.90 / 6348 | 15.050 / 87.12 / 6273 | 15.117 / 86.83 / 5667 | 15.150 / 87.08 / 5146 | 0.100 | 0.067–0.150 | 0.789 | 0.733–0.883 |
| Port 449 | 15.050 / 87.62 / 6358 | 15.083 / 87.59 / 6040 | 15.083 / 87.59 / 6040 | 15.167 / 87.91 / 5092 | 0.084 | 0.000–0.117 | 0.791 | 0.766–0.900 |

Raw adjacent-row crossing brackets below give `ET s (km/h)` at each endpoint. Both endpoints of **every** bracket have throttle 1.000/brake 0.000. They occur in the same uninterrupted epoch as each run's shift; the 80→100 sample bounds above use latest possible 80 to earliest possible 100 for the lower bound, and the opposite endpoints for the upper bound.

| Run | 80 km/h adjacent bracket | 100 km/h adjacent bracket | Pre-shift slope km/h/s (rows, span s) | Post-shift slope km/h/s (rows, span s) |
| --- | --- | --- | --- | --- |
| Original 443 | 82.241 (79.06) → 82.294 (80.35) | 83.058 (99.97) → 83.100 (101.09) | 26.59 (5, 0.246) | 27.58 (5, 0.201) |
| Original 444 | 82.505 (77.18) → 82.579 (80.03) | 83.376 (99.97) → 83.430 (101.23) | 34.90 (4, 0.196) | 26.59 (6, 0.249) |
| Original 445 | 82.189 (78.66) → 82.230 (80.57) | 83.016 (99.76) → 83.068 (101.02) | 30.25 (5, 0.227) | 25.65 (3, 0.169) |
| Port 447 | 14.817 (79.74) → 14.850 (80.78) | 15.567 (98.71) → 15.633 (100.58) | 30.65 (6, 0.250) | 28.76 (6, 0.234) |
| Port 448 | 14.750 (78.19) → 14.817 (80.28) | 15.550 (98.64) → 15.633 (101.02) | 30.80 (6, 0.250) | 29.00 (6, 0.233) |
| Port 449 | 14.733 (78.12) → 14.817 (80.71) | 15.583 (99.94) → 15.633 (101.34) | 29.85 (6, 0.233) | 28.89 (6, 0.233) |

Slope rows are the deduplicated full-throttle points within 0.25 s of the last gear-1/first gear-2 sample. Their ET, speed and controls are in `metrics.json`; slopes are local diagnostics, and original 444's short-interval adjacent derivative reaches 121 km/h/s, demonstrating that the least-squares point estimate is sensitive to noisy samples. No regression decision rests on it.

Within-side observed neutral-time ranges are 0.050–0.136 s original and 0.084–0.116 s port; interpolated 80→100 ranges are 0.779–0.808 s and 0.787–0.791 s. All three neutral sample bounds overlap counterparts; none separates by ≥0.10 s. The onset samples differ descriptively: last gear-1 RPM 6190–6204 original versus 6348–6358 port, and first gear-0 speed 83.74–83.88 versus 86.44–87.59 km/h. That repeatable observed difference could arise from shift request timing, gearing, setup or sampled vehicle behavior; the present inputs cannot choose a cause. There is no basis here to change a shift timer or threshold.

**Smallest next discriminator:** obtain a paired, independently verified effective setup/HDV/engine/gearbox/upgrades and fuel/tyre state for the same SafetyCar, track and realized ambient/track temperature, then capture synchronized full-throttle shift-state telemetry at finer than 0.05 s or enough repetitions to distinguish the interval bounds. Predefine a causal trigger and inspect only the implicated drivetrain path if a separation survives the controls. Until then, retain this as an unresolved descriptive onset observation, not a fidelity defect.
