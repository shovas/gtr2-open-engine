# AM2/AO4 port brake 100->0 in wet (TVR T400R, wcond=1.0, 2026-12-20, 4Monza)

Port-only, third car for the wet brake measurement.

## Valid attempt: earlier braking (runs 670-672)

`scripts/am_brake.sh --engine port --n 3 --start 670 --mode brake --track 4Monza --veh 04154_SP2_TVR_T400R.car --wcond 1.0 --hold 10 --brake-at 18.5`

| run | peak | t100 | t0 | 100->0 | surf bad/total |
|---|---:|---:|---:|---:|---:|
| 670 | 115.6 km/h | 19.502 | 22.617 | 3.115 s | 0/87 |
| 671 | 115.5 km/h | 19.501 | 22.614 | 3.113 s | 0/88 |
| 672 | 114.4 km/h | 19.454 | 22.567 | 3.113 s | 0/89 |

**n=3 mean=3.114 s spread=0.002 s**, surf 0.0 clean. Entry peak ~115 km/h matches the dry baseline's ~113 km/h.

## Invalid first attempt (runs 665-667, brake-at 20.5)

`... --hold 12 --brake-at 20.5`: the car reached ~140 km/h before braking and left the track during wet braking (surf2 from et 22.35-24.9), so the times 3.230/4.689/8.578 s are slides, not stops. Excluded.

## Wet vs dry summary (100->0, port-only)

| car | dry mean | wet mean | wet/dry |
|---|---:|---:|---:|
| GT3 (03064) | 2.757 s | 3.070 s | 1.114 |
| Ferrari 360 | 2.751 s | 3.058 s | 1.112 |
| TVR T400R | 2.691 s | 3.114 s | **1.157** |

The wet-brake factor is ~1.11-1.16 across three cars (not one universal number): all clearly longer in wet, magnitude car-dependent. Port-only; original-side comparison blocked.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run670-672/` (valid), `run665-667/` (invalid, kept as record).
