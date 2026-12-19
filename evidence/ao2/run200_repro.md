# AO2 #40 step 4 repro (run200) — CORRECTED / INVALID FOR CONTROL

**Correction (#41):** this run is **not** valid evidence that normal driving reproduced dry terrain.
- Command used: `scripts/am_brake.sh --engine port --n 1 --start 200 --mode ingear` — **unsupported mode**. `am_brake.sh` accepts `--mode brake|coast`; in-gear is `--coast-gear ingear` (and `coast` selects the 4Monza coast sequence). The parse failed (`invalid choice: 'ingear'`), and the run's own stdout shows `accel 8+7, brake 15.5+6` (brake sequence), not a coast/ingear coast.
- The 1197 samples are stationary at grid (x -268.14, all surf 0, no motion, no gear, no coast band). It does **not** exercise the intended coast/ingear driving surface transition.

Raw data preserved for audit: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run200/` (log/telem/stdout). Log line observed: `tdf: no TerrainDataFile found; using default terrain for ground (ter_count=1 match_count=0)` (from temp diagnostic build). Telemetry: surf 0 only, position stable. No AO2_TERRAIN transition line.

Status: **mode/setup failure; removed from "normal driving reproduced dry terrain" evidence.** See run201 for corrected control.
