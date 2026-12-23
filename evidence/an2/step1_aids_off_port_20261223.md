# Step 1 (planner_review_20261223a) — Aids-OFF port runs (2026-12-23)

Port side only (original not run this session). Fresh IDs. All runs: 4Imol, 03064_NGT_PORSCHE_GT3.car, opponents=0, setup_orig.svm, `race/drive/rfmap`, aids forced to 0 in PLR (`Throttle Control=0 Stability Control=0 Antilock Brakes=0 Opposite Lock=0 Brake Help=0 Steering Help=0 Spin Recovery=0`, Auto Clutch left as profile). Log confirms `aid tc0 abs0 sc0 ol0 sh0 bh0` on every sampled row.

## Code change (this step)
- `cornerdrive` gained a 9th param `OFFPATH_M` (default 3.0, backward compatible): `cornerdrive=K,ENTRY_KMH,THROTTLE,STEER,HOLD[,T[,GEAR[,RAMP_K[,OFFPATH_M]]]]`. Files: `game/main_drive_tests.c`, `game/main_autotest_read.c`, `game/main_internal.h`. Purpose: allow a wider off-path window per planner Step 1 Arm 1A.

## Arm 1A — right-turn full lock, throttle held (port)
Run `cm40` (`cornerdrive=4,60,1.0,1.0,2.5,2,1,0.15,6.5`, offpath 6.5 m). Log: `/tmp/open-gtr2/evidence/an2/cm40/log.txt`.
- Aids confirmed: `tc0 abs0 sc0 ol0 sh0 bh0` (all rows).
- Entry 61.6 km/h at t=12.97 (asked 60). Full lock (steer 1.00, wheel 0.23/0.25 rad) reached by t=13.77.
- Full-lock on-dry samples (surf 0/0/0/0): t=13.77 80.0 km/h lat 2.32 g lon 0.16 g off 2.35 m; t=13.97 79.7 km/h lat 2.08 g lon -0.05 g off 4.37 m; t=14.17 78.8 km/h lat 1.83 g lon -0.13 g off 6.24 m; t=14.37 54.4 km/h lat -0.35 g lon -3.45 g off 6.46 m (decelerating off-line); stop at t=14.57 off the path (7.25 m).
- Window: ~0.6 s of full lock on dry surface before going off the path (hold target 2.5 s not reached). Wider offpath (6.5) helped vs 3.0 but the car still left the path before hold ended.

## Arm 1B — low-speed coast, aids off (port)
`lowg_noaid1` steer=+1.0 (`cornerdrive=4,15,0.0,1.0,1.5,2,1,0.15,6.5`): full-lock samples 22.3->17.8 km/h, lat 0.41->0.26 g, lon -0.20->-0.14 g, wheel 0.24/0.25 rad, off 1.46->4.60 m, surf 0/0/0/0, aids tc0..bh0.
`lowg_noaid2` steer=+0.5 (`cornerdrive=4,15,0.0,0.5,1.5,2,1,0.15,6.5`): steer 0.50, wheel 0.12/0.12 rad, 25.1->19.6 km/h, lat 0.23->0.16 g, lon ~ -0.16 g, off 1.74->2.86 m, aids tc0..bh0.

## Not done / blocked
- Original-engine Arm 1A/1B (runs 240-244) not executed (requires original GTR2 Wine run via am_diff; not started this session; needs aids-off PLR on original side and fresh IDs). 
- n=1 port run per case only (planner asked n=3/n=2); more repeats needed for confidence.
- No telem CSV / circle-fit / force comparison done in this note (log only). 
- Arm 1A off-path still truncates before hold end; may need dry-only stop or a different line/entry.

## Original Arm 1A attempt (run 240, aids-off) — NOT a usable matched pair

Run: `scripts/am_diff.sh --engine original --mode corner --n 1 --start 240 --hz 20 --veh 03064_NGT_PORSCHE_GT3.car` with `ORIG_KEYBOARD_STEER=0.15 ORIG_CORNER_KMH=60 ORIG_CORNER_HOLD=2 ORIG_AIDS_OFF=1` (env). Fresh ID 240.
PLR confirmed: `Throttle Control=0 Stability Control=0 Antilock Brakes=0 Opposite Lock=0 Brake Help=0 Steering Help=0 Spin Recovery=0` (Keyboard Steering=0.15). Steer at 61.1 km/h. Telem: `/tmp/open-gtr2/evidence/am_diff/original/run240/telem.csv`.

Result: original went off the dry surface at full lock (all full-lock samples surf 2.0/2.0/2.0/2.0 = off-track; speed 16.3→10.8 m/s, slip -54→-118 deg, ax spikes). `corner_compare.py --steer-min=0.95` => "no usable samples" (no dry full-lock rows). So no comparable dry window.

## Port cm42 (left, aids-off, telem) — direction-matched to run 240
`cornerdrive=4,60,1.0,-1.0,2.5,2,1,0.15,6.5` (left). Log: `/tmp/open-gtr2/evidence/an2/cm42/log.txt`, telem: `/tmp/open-gtr2/evidence/an2/cm42/telem.csv`. Aids `tc0..bh0`. Full-lock dry samples exist early (steer -1.0, surf 0, ~21.3 m/s, slip -15 to -30 deg) but car left dry surface later (surf -1/-1/0/0 at t=14.42, stop "wheel off the dry surface"). `corner_compare.py` (steer>=0.95, dry) gives n=9 v=75.4 km/h path_g=1.263 g map_ax=+1.232 g (map/path 0.976) but slip mean -23.5 deg over that small window — reflects the aids-off slide, not a clean steady-state corner.

## Port cm41 (right, aids-off, telem)
`cornerdrive=4,60,1.0,1.0,2.5,2,1,0.15,6.5` (right). Log/telem: `/tmp/open-gtr2/evidence/an2/cm41/`. Aids-off confirmed. Also off-path truncated.

## Conclusion (this step)
- Aids-off + 60 km/h full-lock throttle-hold is too aggressive for a clean dry matched pair on both engines (original goes fully off-surface; port also slides/escapes). Step 1 Arm 1A needs either a lower entry speed / smaller steer / no-throttle coast, or a different line, to keep a dry window. Arm 1B (low-speed) is the safer aids-off geometry comparison; port lowg_noaid1/2 done (logs+telem for lowg_noaid1) but original low-speed aids-off pair still not run.
