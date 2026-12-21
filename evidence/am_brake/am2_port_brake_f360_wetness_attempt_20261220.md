# AM2/AO4 F360 wetness scaling of brake: measured but not promoted (2026-12-20)

Goal: test whether the GT3's non-linear brake-vs-wetness curve generalizes to another car.

`scripts/am_brake.sh --engine port --n 3 --mode brake --track 4Monza --veh 03058_NGT_FERRARI_360.car --hold 12 --brake-at 20.5` with `--wcond 0.85` and without it (dry comparator).

| condition | runs | mean 100->0 | spread | surf bad/total in brake window |
|---|---|---:|---:|---|
| dry (hold 12) | 725-727 | 2.490 s | 0.008 | 72-77 / ~150 |
| wcond 0.85 (rain 0.5) | 720-722 | 2.964 s | 0.175 | 28-32 / 150 |
| wcond 1.0 (hold 12, earlier note) | 660-662 | 3.058 s | 0.030 | 0 / 148-150 |

**Not promoted:** the F360's brake window is not surf-clean at this entry speed (~170-182 km/h peak) - the car reaches 4Monza's track-exit region while still braking, so the stopping times mix in off-road deceleration. The half-rain spread (0.175 s) is also far larger than any other F360 brake set.

For contrast, the GT3's same-recipe points are surf-clean (685-687 dry 0 bad, 690-692 w0.85 0 bad), so `am2_port_brake_wetness_scaling_gt3_20261220.md` stands; the cross-car generalization of the curve shape is **not established** (both cars are monotonic in wetness, but the F360's only clean points are dry@default-hold 2.751 and full wet@hold12 3.058, which are not like-for-like).

Lesson: verify surf-0 per brake window before promoting; at high entry speeds some cars leave the road inside the window.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run720-722/`, `run725-727/`.
