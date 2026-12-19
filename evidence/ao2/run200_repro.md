# AO2 #40 step 4 repro (4Monza port, ingear, run200)

- Command: `scripts/am_brake.sh --engine port --n 1 --start 200 --mode ingear` (known-good 4Monza setup)
- Build: temp diagnostic (reverted after capture) logging tdf ter/match count and first wheel surface transition.
- Result: rfpc rc=124 (normal timeout), 1197 telem samples.
- Log evidence (`${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run200/log.txt`):
  - `tdf: no TerrainDataFile found; using default terrain for ground (ter_count=1 match_count=0)`
  - no `AO2_TERRAIN_*` transition/initial-non-dry line emitted.
- Telemetry: surf codes {0: 4788} (all wheels DRY, all samples), position stable at grid (-268.14,-26.55,-363.64 approx, no oscillation).
- Reproduction: run7's position-oscillation + surf==2 artifact **did NOT reproduce** on this clean run. 
- Meaning: the surf==2 observation in run7 is not a normal 4Monza on-track behavior; it is specific to run7's contaminated/oscillating trace (see run7_position_diagnosis.md). Static code path still predicts DRY for no-TDF ground (ter 0). No physics defect evidenced. 
- Remaining gap: the fixed off-track point (-44.07,-24.51,-334.11) was not re-probed in this clean run (no off-track excursion). A targeted probe at that coordinate would need a harness that places the car there or a standalone ground query; not attempted.
