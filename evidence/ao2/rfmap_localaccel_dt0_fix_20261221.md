# Fix: the shared map's localAccel was always 0 at high frame cadence (2026-12-21)

## Symptom

In cornerdrive runs with `rfmap`, `telemread`'s `ax`/`ay`/`az` were 0 (698 of 699 rows), while am_brake runs populated them.

## Cause (measured, not guessed)

A temporary diagnostic in `rfmap_accel_step` (`game/rfmap.c`) printed every ring reset. Every reset had **`dt 0.00000`** (ring 2-4):
`main_drive.c` calls `race_test_rfmap_frame()` from two places, so the second call in a frame has the same clock as the first, and the `dt <= 0` branch wiped the sample ring. With the ring never growing past a few samples, no sample was ever 0.15-0.4 s old and `localAccel` stayed 0 for the whole run. At am_brake's lower map-write cadence the two calls are farther apart, so a reset did not happen every frame.

## Fix

`dt == 0` (a second call in the same frame) now returns without touching the ring. `dt < 0` (a rewind) and `dt >= 1.0` (a pause or relocation) still restart it.

## Verification (same cornerdrive run, before/after)

| | rows with nonzero ax/az | max abs(ax) |
|---|---:|---:|
| before | 1 / 699 | 0.56 m/s2 |
| after | 230 / 419 | 9.31 m/s2 |

Corner samples after the fix: ax -3.39 -> -0.27, az 11.38 -> 13.23 m/s2 while steering 0.35 at 64-69 km/h.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/g002/rfmapdiag{1,2}.stdout` and `rfmapfix1.{csv,stdout}`.
