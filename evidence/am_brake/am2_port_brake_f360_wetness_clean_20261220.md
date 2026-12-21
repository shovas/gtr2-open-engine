# AM2/AO4 F360 brake wetness curve, surf-clean (2026-12-20, 4Monza)

Supersedes the not-promoted attempt (`am2_port_brake_f360_wetness_attempt_20261220.md`): lower entry
(`--hold 10 --brake-at 18.5`) keeps the whole brake window on the road.

`scripts/am_brake.sh --engine port --n 3 --mode brake --track 4Monza --veh 03058_NGT_FERRARI_360.car --hold 10 --brake-at 18.5 [--wcond C]`

## Like-for-like curve (all surf 0.0 in the brake window)

| condition | rain | runs | entry peak | mean 100->0 | spread | surf bad/total |
|---|---:|---|---:|---:|---:|---:|
| dry | 0 | 730-732 | 157.0 km/h | 2.557 s | 0.017 | 0/129-131 |
| wcond 0.85 | 0.5 | 735-737 | 144.8 km/h | 2.629 s | 0.011 | 0/148-150 |
| wcond 1.0 | 1.0 | 740-742 | 113.6 km/h | 3.088 s | 0.044 | 0/188-189 |

## Cross-car comparison with the GT3 (`am2_port_brake_wetness_scaling_gt3_20261220.md`)

| car | dry | half rain | full wet | steps |
|---|---:|---:|---:|---|
| GT3 (hold 12) | 2.402 s | 2.490 s | 3.070 s | +0.088, +0.580 |
| F360 (hold 10) | 2.557 s | 2.629 s | 3.088 s | +0.072, +0.459 |

Both cars show the same non-linear shape: the dry->half step is small (~0.07-0.09 s) and the half->full step
is large (~0.46-0.58 s). The wetness response curve's shape generalizes across the two cars; absolute times
differ (different car and entry recipe). Entry speed falls with rain (wet acceleration limit) - unavoidable
and noted; the 100->0 window itself is the same.

Port-only; original-side comparison blocked. Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run730-732,735-737,740-742/`.
