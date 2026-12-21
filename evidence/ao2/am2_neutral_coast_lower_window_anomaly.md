# Neutral-coast lower-window anomaly (AM2/4Monza, 2026-12-20)

Observed while selecting surf-clean AM2 neutral-coast windows (runs 545-547, 4Monza, 03064_NGT_PORSCHE_GT3, neutral gear0).

## Telemetry (run545, representative)
- 149.9->149.6 km/h: surf 0/0/0/0, ax ~+0.27 m/s², ay small (normal coast).
- 149.3 km/h onward: surf becomes 0.0/2.0/0.0/2.0 (right-side surf==2); ax/ay become transient (ax peaks to -6.8 m/s², ay swings -3.2..+2.95) while speed drops rapidly (149->124 km/h in ~2s).
- 123.7 km/h: surf returns 0/0/0/0; decel decays back toward normal (~-0.1 m/s² by ~100 km/h).

## Effect
- Neutral 165->145 (higher up, but surf-mixed later in window) gave 1.31 m/s².
- Neutral 130->110 and 120->100 windows overlap this transient and show anomalously high decel (~5.5 m/s²) — physically inconsistent with neutral coast and inconsistent with ingear clean windows.

## Interpretation (bounded)
- The transient coincides with surf==2 on right wheels and large lateral/longitudinal oscillations. This is evidence of a surface/boundary interaction or instability during that segment.
- Per G001, surf==2 is **not** material attribution and can occur on-track; therefore this is **not** labeled grass/off-road. Cause unresolved.
- Action: do not use lower-speed 4Monza coast windows for AM2 baselines unless surf-0-clean (use 175->155/170->150 for GT3, 154->145 for SafetyCar).

## Update 2026-12-20: it is the end of the straight, not a speed threshold

Position telemetry (`x`,`z` in telem.csv) for the first surf2 sample after the peak, across ingear (dry) and neutral (dry) runs:

| run | condition | peak km/h | first surf2: et | speed at it | position |
|---|---|---:|---:|---:|---|
| 500 | ingear | 181.4 | 25.500 | 119.7 | -164.4, -311.8 |
| 502 | ingear | 182.6 | 25.250 | 123.6 | -161.5, -312.0 |
| 530 | ingear | 183.0 | 25.000 | 126.9 | -155.8, -312.6 |
| 545 | neutral | 178.5 | 25.983 | 149.3 | -209.1, -307.8 |
| 546 | neutral | 178.3 | 26.067 | 148.7 | -211.7, -307.6 |
| 547 | neutral | 178.5 | 26.033 | 149.2 | -210.6, -307.7 |

The surf2 region begins at essentially the same place in every run (z ~ -308..-312, x ~ -155..-211) at nearly the same time - independent of gear and of speed (120-149 km/h there). The car runs to the end of the straight and leaves the track surface there; the neutral runs arrive faster, so their decel transients are larger. It is track-geometry driven, not a vehicle instability at a speed threshold.

Consequences (same bounded reading as before - per G001 surf==2 is not material attribution):
- Lower-speed 4Monza coast windows are unusable for AM2 baselines in any car/condition: every run eventually crosses this region.
- The wet runs hit it even sooner in the speed band (wet decel is low): the `--hold 18` wet probe (run 640) had the impact spike already at 171 km/h.
- Wet/dry comparisons restricted to windows verified surf-0 before the region (145->135 etc.) remain valid.

## Planner correction (2026-12-21, G001 §3g/§3h)

The first bullet list above ("Per G001, surf==2 is **not** material attribution ...") predates the §3g analysis and is wrong for **port** runs: the port's shared-map `surf_*` columns are the per-wheel `TERRAIN_SOUND_*` class written from `PhysProbe.surface[]` (`game/rfmap.c:242`, `game/physics.h:1241`) — `2` = GRASS, `4` = GRAVEL, `5` = RUMBLE/kerb. The G001 caution about material attribution concerns the *original*-side shared-map channel only. The position evidence in the Update matches the Planner's `4Monza.AIW` check (main-path waypoint at lap 533 m, (-211.0, -311.9); road half-widths 5.0/3.2 m; car offset 4.3 m — past the edge), and run545's decel jump while the right wheels read GRASS is the grass terrain reaching the tyres (G001 §3g). Not a defect; lower-speed 4Monza coast windows are off-road and unusable.
