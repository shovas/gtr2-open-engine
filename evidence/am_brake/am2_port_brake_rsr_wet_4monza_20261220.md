# AM2/AO4 port brake 100->0 in wet (GT3 RSR, wcond=1.0, 2026-12-20, 4Monza)

Port-only, fourth car for the wet brake measurement.

`scripts/am_brake.sh --engine port --n 3 --start 675 --mode brake --track 4Monza --veh 04066_NGT_PORSCHE_GT3RSR.car --wcond 1.0 --hold 12 --brake-at 20.5`

## Results (surf 0.0 clean in the brake window, 20 Hz)

| run | peak | t100 | t0 | 100->0 | surf bad/total |
|---|---:|---:|---:|---:|---:|
| 675 | 146.8 km/h | 22.458 | 25.492 | 3.034 s | 0/149 |
| 676 | 146.4 km/h | 22.353 | 25.416 | 3.063 s | 0/148 |
| 677 | 147.4 km/h | 22.499 | 25.518 | 3.019 s | 0/148 |

**n=3 mean=3.039 s spread=0.044 s**

## Wet vs dry summary (100->0, port-only)

| car | dry mean | wet mean | wet/dry |
|---|---:|---:|---:|
| GT3 (03064) | 2.757 s | 3.070 s | 1.114 |
| Ferrari 360 | 2.751 s | 3.058 s | 1.112 |
| TVR T400R | 2.691 s | 3.114 s | 1.157 |
| GT3 RSR | 2.778 s | 3.039 s | **1.094** |

Four cars: wet/dry in a 1.09-1.16 band, all clearly longer in wet; the magnitude is car-dependent (RSR lowest 1.094, TVR highest 1.157). Port-only; original-side comparison blocked.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run675-677/`.
