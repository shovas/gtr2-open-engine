# AM2 port neutral-coast baseline (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

Port-only. Neutral coast to separate drivetrain drag vs rolling/aero (AM2/T7/T24 context).

- Harness: `scripts/am_brake.sh --engine port --n 3 --mode coast --coast-gear neutral --track 4Monza --veh 03064_NGT_PORSCHE_GT3.car`
- Accel 8+12s, auto-shift OFF at 17.0s, neutral at 19.5s, release at 20s. Shift_Up taps 10.0/12.5/15.0 for accel phase (fix 3e14c0f).
- Runs: 545, 546, 547 (n=3)

## 165->145 km/h window (script interpolated)

| run | peak | 165->145 dt | decel 165->145 | surf clean? |
|---|---:|---:|---:|---|
| 545 | 178.5 km/h @20.03s | 4.230 s | 1.313 m/s² | mixed (19/85 samples surf 2 on right side) |
| 546 | 178.3 km/h @20.03s | 4.255 s | 1.306 m/s² | mixed (17/85) |
| 547 | 178.5 km/h @20.07s | 4.215 s | 1.318 m/s² | mixed (19/86) |
| **mean** | 178.4 | **4.233 s** | **1.312 m/s²** | mixed |
| **spread** | 0.2 | **0.040 s** | **0.012 m/s²** | |

Gear=0, thr=0, brk=0, rpm drops to idle during window (confirmed run545).

## Caveat
Surf is mixed (right-side surf==2) in this window. Per G001, surf==2 is not material attribution and can occur on-track; therefore this is not labeled off-road contamination, but the window is **not clean-surface-confirmed**. The result is still directionally informative.

## Comparison (directional)
- Ingear 165->145 (same car/track, n=3, surf-clean): mean 1.523s / 3.649 m/s².
- Neutral 165->145 (this): mean 4.233s / 1.312 m/s².
- Neutral is much slower decel (0.36x) => large drivetrain-drag component in ingear coast. Consistent with T24 finding.

Lower windows (130->110/120->100) omitted: surf-mixed and also show anomalously high decel (5.4-5.5 m/s²) inconsistent with neutral-coast physics - not a valid road measurement (cause unresolved; could be surface/track edge, but not attributed).

Original-side comparison blocked.
Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run545-547/`.
