# G001 §3.4 drive-check pre-registration (port-side mechanism)

Pre-registered before runs.

- Track: 4Monza (no-TDF, am_brake coast harness). Vehicle: 03064_NGT_PORSCHE_GT3.car. Same grid/start position (4Monza grid) for both runs. 4Monza has no TDF; TRACK* material names fall to default road (ter 0) under the name classifier.
- Method (controlled A/B): use existing coast capture (`scripts/am_brake.sh`-style port run / manual am_diff coast) on 4Imol road. 
  - Run A (ROAD): normal build (name-classified no-TDF: road names -> ter 0 road coefficients dry=1.0 res=0).
  - Run B (GRASS): temp rebuild with road/default fallback coefficients set to grass (dry=0.6 res=2.0 bump_amp=0.02 sound=GRASS) for no-TDF default terrain index 0, keeping same position/car. Temp build reverted after.
- Metric: 165->145 km/h coast time window (same analyzer as AM2/T7) or, if speed window not reached identically, mean decel over 100->80 km/h coast window.
- Expected direction (from §3.3 coefficients): GRASS (lower dry, higher resistance) => shorter coast time / larger mean decel than ROAD.
- Pass: grass decel > road decel by >= 20% (or coast time shorter by >= 15%). 
- Scope: port-side mechanism check only (not original parity). Isolates terrain coefficient effect at same location.

## Amendment (matched-state rerun, pre-registered before rerun)
- Primary window: **130->110 km/h** coast (both runs reached it; gear 3, thr=0, brk=0; RPM bands 4770-5675 road / 4770-5599 grass in run500/501). 
- Secondary: 120->100. 100->80 reported but treated as exploratory (anomalous in n=1).
- Rerun: n=2 per condition (runs 502 road, 503 grass) same procedure. 
- Pass (primary): grass mean decel > road mean decel by >=20% in 130->110, and no reversal in 120->100.
