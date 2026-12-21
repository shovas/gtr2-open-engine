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
