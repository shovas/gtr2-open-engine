# AM2/AO4 port brake 100->0 in wet (GT3, wcond=1.0, 2026-12-20, 4Monza)

Port-only, wet condition via new `--wcond` harness option (`3e584b1`):

`scripts/am_brake.sh --engine port --mode brake --track 4Monza --veh 03064_NGT_PORSCHE_GT3.car --wcond 1.0 --hold 12 --brake-at 20.5`

## Setup and deviations (recorded)
1. First attempt (default hold 7, runs 620-622): peak only ~81 km/h in wet (wet traction limits acceleration) -> no 100 km/h crossing, NO VALID RUNS. Lesson: wet needs longer accel.
2. Second attempt (hold 12, default brake-at 15.5, run 625): aborted before measurements - throttle (release at 20) would overlap braking (15.5-21.5). Harness killed; a leftover telemread was cleaned.
3. Third attempt (hold 12, brake-at 20.5, runs 630-632): run630 contaminated (two interleaved streams in telem.csv - a leftover rfpc from the aborted run625 still alive; same `et` with contradictory speed/brake, timeline jumps to 76 s). Runs 631/632 valid.
4. Fourth attempt (run 633): clean replacement for run630.

## Valid results (surf 0.0 clean, 20 Hz)

| run | peak | t100 | t0 | 100->0 | surf bad/total |
|---|---:|---:|---:|---:|---:|
| 631 | 149.8 km/h | 22.628 | 25.717 | 3.089 s | 0/148 |
| 632 | 149.8 km/h | 22.629 | 25.691 | 3.062 s | 0/150 |
| 633 | 149.2 km/h | 22.552 | 25.612 | 3.060 s | 0/149 |

**n=3 mean=3.070 s spread=0.029 s**

## Wet vs dry (same car/track, dry baseline `am2_port_brake_baseline_4monza_20261220.md`)

- dry: mean 2.757 s (spread 0.018)
- wet: mean 3.070 s (spread 0.029)
- ratio wet/dry = **1.114** (11% longer stopping time in full wet) - direction physically expected (less grip), port-only magnitude.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run631-633/` (+ contaminated run630 kept only as the anomaly record).
