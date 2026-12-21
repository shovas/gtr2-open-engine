# Planner analysis: the 4Monza surf==2 "lower-window anomaly" is the car leaving the road at the first chicane (2026-12-20)

Author: Planner (read-only analysis, no run launched). Sources: port run545 telemetry
`${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run545/telem.csv`; runs 500/501/502/503/530 in the same
tree; `../isimotor/GTR2Steam/GameData/Locations/Monza/4Monza.AIW` (`[Waypoint]` main path);
`game/track.h:168` (TERRAIN_SOUND_*); `game/rfmap.c:242` (what the port writes into `surf_*`);
`game/physics.h:1241` (PhysTelem `surface[4]`).

## 1. What the `surf_*` column is

The shared-map `surf_*` columns of a **port** run are the per-wheel ground class
(`TERRAIN_SOUND_*`): `0` DRY, `1` WET, `2` GRASS, `3` DIRT, `4` GRAVEL, `5` RUMBLE (kerb).
`game/rfmap.c:242` writes `pr.surface[i]` there, and `pr.surface[i]` is "TERRAIN_SOUND_* under the tyre,
-1 in the air" (`game/physics.h:1241`). So in port runs `surf` directly attributes the surface class
under each wheel (the caution recorded in G001 was about the *original*-side shared-map channel, not
this port enum).

## 2. Where and when the transient happens

In run545 (neutral-coast, 4Monza, 03064_NGT_PORSCHE_GT3, `steer = 0` for the whole run):

| t (s) | speed (km/h) | x, z | lapDist (m) | FL FR RL RR surf |
|---:|---:|---|---:|---|
| 24.52 | 155.9 | -147.2, -314.1 | 466.4 | 0 0 0 0 |
| 25.98 | 149.3 | -209.1, -307.8 | 534.6 | **0 2 0 2** |
| 27.85 | 129.0 | -282.2, -301.2 | 608.8 | 0 0 0 2 |
| 28.00 | 123.7 | -287.4, -301.1 | 614.3 | 0 0 0 0 |
| 33.0-46.0 | 79→37 | x to -660 | — | 2 2 2 2 |
| 52.5-61.0 | 23→1 | x to -727 | — | 4 4 4 4 (stopped) |

The nearest `[Waypoint]` of `4Monza.AIW`'s main path to the t = 25.98 point is (-211.0, -311.9) at
lap distance 533 m; its road half-widths are 5.0 m on one side and 3.2 m on the other, and the car's
perpendicular offset from the centreline is 4.3 m — **outside the 3.2 m road edge**. The header data is a
main straight: the path heading is 175.0° at lap 533 m, then 157.2° at 614 m and 86.2° at 634 m (a
chicane). The run held `steer = 0`, so it travelled straight on its 175° heading through the chicane,
crossed the tarmac run-off (all wheels back to `0`), then came to rest on the grass (`2`) and finally
on the gravel (`4`). It is track geometry — the coast harness leaves the road on the straight if it
holds `steer = 0` longer than ~25 s on 4Monza. **No port defect is implied**; the lower-speed
neutral-coast windows cannot be used on 4Monza. The surf-clean higher windows already used
(175→155, 170→150, 154→145 for SafetyCar, 165→145 F360) are all before t ≈ 25 s and remain valid.

## 3. The G001 §3.4 A/B "matched-state" windows were off-road in the road arm

Same cause: the runs started from the grid, held `steer = 0`, and left the road at the chicane
around t = 25.0-26.0 s (from t = 25.5 s at 120 km/h in run500 to 25.67 s in run502). Sample counts
by `surf` state per window (deduped 20 Hz rows; `0` = DRY, `2` = GRASS):

| run (arm) | reported decel 130→110 | 130→110 km/h samples | 120→100 km/h samples | 100→80 km/h samples |
|---|---|---|---|---|
| 500 (road) | road 2.695 m/s² | 19 road, **23 grass** (of 42) | 10 road, 2 mixed, **34 grass** (46) | 45/45 surf 0 but off-track on the tarmac run-off |
| 502 (road) | road 2.712 m/s² | 11 road, **31 grass** (42) | 23 road, 1 mixed, **23 grass** (47) | 38/38 surf 0 run-off |
| 530 (road) | — | 5 road, 2 mixed, 34 grass (41) | 25 road, 21 grass/mixed (46) | run-off |
| 501 / 503 (grass-forced build) | grass 3.531 / 2.685 m/s² | 33/33 and 42/42 surf 2 | all surf 2 | all surf 2 |

So the "road" arm's primary windows were partly grass (and 120→100 mostly grass); the 100→80
window was on the tarmac run-off, not the road — hence the reversal. The §3.4 wording "confounded by
different acceleration phase" was only part of the story: **the windows themselves were not on the
road the pre-registration assumed.** The A/B could not isolate grass-vs-road in those windows in
either direction.

## 4. What the live excursion shows about the AO2 mechanism

Deceleration from `-Δ(speed)/Δt` over multi-second samples (deduped rows), against the surface
state the telemetry reports at those same samples:

| state (surf FL FR RL RR) | speed window | mean decel |
|---|---|---:|
| road (0000), t 22.6-24.4 | 165.2→156.6 km/h | 1.34 m/s² |
| road (0000), t 24.6-25.9 | 155.4→149.9 km/h | 1.27 m/s² |
| right wheels GRASS (**0202**), t 26.62-27.58 | 145.9→133.7 km/h | **4.06 m/s²** (3.2× the road rate at the same speed) |
| right wheels GRASS (0002/0202), t 27.6-27.98 | 131.0→125.5 km/h | 5.81 m/s² |
| tarmac run-off (0000) right after the grass, t 28.0-28.4 | 123.7→116.0 km/h | 5.40 m/s² (sliding/transition — exclude ±0.5 s around any surface change from a measurement) |
| all wheels GRASS (2222), t 33-40 | 78.7→58.7 km/h | 0.80 m/s² (speed-dependent, lower at low speed) |
| all wheels GRAVEL (4444), t 52.5-60 | 22.9→7.1 km/h | 0.59 m/s² |

The surface class changes at exactly the road edge and the decel jumps at the same instant, in the
standard (no-TDF) build, on the car the AM rows use. That is direct live evidence that the
name-classified grass terrain reaches the tyre contact on 4Monza — the outcome §3e's pre-registered
strict-separation check was introduced to establish. (Values are the §3.3 assumptions; this is
port-internal mechanism evidence, not original parity — keep the PARTIAL label.)

## 5. Axis convention (fixes the G002 measurement line)

The shared-map `localAccel` components are vehicle-local: **x = lateral, y = vertical, z = longitudinal**
(the original's 0.769 g corner reads `ax` mean 13.45 and `ax ≈ 0` on the straight, `evidence/journey/t18_run1.md:209`;
port run545: `az` +9.76 m/s² at a +9.3 m/s² launch and −1.27 m/s² during a 1.27 m/s² coast, while `ay` ≈ 0).
So read lateral g from `|ax|` and longitudinal from `|az|` (or `dv/dt` from `speed`). Sign caution:
the two blocks report opposite `az` signs on the same launch (port +9.76, original run13/16/17/18 −8.5…−8.9
for +9…10 m/s²), so compare magnitudes for `az` (or use `speed`) across engines — a small shared-map
sign-convention check to note, not a blocker.
