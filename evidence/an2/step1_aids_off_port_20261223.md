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

## Arm 1B original low-speed aids-off (run 241) + port repeat — matched pair (speed confound noted)

Original: `ORIG_KEYBOARD_STEER=0.15 ORIG_CORNER_KMH=15 ORIG_CORNER_HOLD=1.5 ORIG_CORNER_COAST=1 ORIG_CORNER_KEY=right ORIG_AIDS_OFF=1 scripts/am_diff.sh --engine original --mode corner --n 1 --start 241 --hz 20 --veh 03064_NGT_PORSCHE_GT3.car` (exit 0). Aids 0 confirmed. Steer at 19.3 km/h (asked 15). Telem: `/tmp/open-gtr2/evidence/am_diff/original/run241/telem.csv`.

Port: `lowg_noaid1` / `lowg_noaid1_r2` (aids off, steer 1.0, 15 km/h entry, coast, hold 1.5s, ramp 0.15, offpath 6.5). Telem: `/tmp/open-gtr2/evidence/an2/lowg_noaid1/telem.csv`, `/tmp/open-gtr2/evidence/an2/lowg_noaid1_r2/telem.csv`.

Full-lock dry window (|steer|>=0.9, dry surf, speed>1 m/s), Kasa circle:
- orig241: n=20, t 76.48..77.43, v 6.59..8.59 m/s (mean 27.2 km/h), ay mean -0.072 m/s2 (-0.007g), az mean 2.561 m/s2, slip mean -3.821 deg, R=9.016 m (rms 0.003 m), path_g=v^2/R=0.645g.
- lowg_noaid1: n=25, t 12.33..13.52, v 5.30..7.29 m/s (mean 22.4 km/h), ay mean -0.062 m/s2 (-0.006g), az 2.054 m/s2, slip mean -5.665 deg, R=9.683 m (rms 0.002 m), path_g=0.408g.
- lowg_noaid1_r2: n=23, t 12.30..13.42, v 5.05..6.85 m/s (mean 21.1 km/h), ay -0.037 m/s2, az 1.932 m/s2, slip mean -5.726 deg, R=9.659 m (rms 0.003 m), path_g=0.364g.

Read:
- Radius gap persists aids-off: orig 9.02 m vs port 9.66-9.68 m (+7.1-7.4%, port wider), consistent with the earlier aids-on low-speed pair (~+8.3%). Port repeats tight (9.683 vs 9.659 m).
- Slip NOT directly comparable: original window is faster (mean 27.2 km/h, path_g 0.64g) than port (~21-22 km/h, path_g 0.36-0.41g); higher speed/load increases slip. A speed-matched comparison is still needed before attributing the slip delta.
- Both runs aids-off confirmed (tc0 abs0 sc0 ol0 sh0 bh0 on port; PLR 0 on original).

## Speed-matched Arm 1B comparison (orig241 vs port lowg_noaid1_v27)

Port speed-matched run: `lowg_noaid1_v27` (same as lowg_noaid1 but `cornerdrive=4,20,0.0,1.0,1.5,2,1,0.15,6.5`, entry 20 km/h asked) to overlap orig241's 24-30 km/h window. Telem: `/tmp/open-gtr2/evidence/an2/lowg_noaid1_v27/telem.csv`.

Kasa circle, |steer|>=0.9, dry:

| window | side | n | v mean | R (m, rms) | slip mean | path_g |
|---|---|---:|---:|---:|---:|---:|
| 24-28 km/h | orig241 | 11 | 25.84 km/h | 9.097 (0.002) | -4.044° | 0.578g |
| 24-28 km/h | port_v27 | 11 | 26.06 km/h | 9.557 (0.001) | -5.619° | 0.559g |
| 26-30 km/h | orig241 | 10 | 27.90 km/h | 8.919 (0.003) | -3.743° | 0.687g |
| 26-30 km/h | port_v27 | 10 | 27.70 km/h | 9.122 (0.003) | -5.565° | 0.662g |

Read (speed-matched, aids-off, low-speed, full-lock right, coast):
- Radius gap remains: port wider by +5.1% (24-28) / +2.3% (26-30). Consistent direction with earlier aids-on pair.
- Slip gap remains at matched speed: port ~1.58° (24-28) / 1.82° (26-30) more negative than original. This is not explained by speed/load (v matched within 0.2 km/h, path_g similar).
- Confounds still present: different entry/ramp history (orig steered at 19.3 km/h from 15 km/h ask; port at 20 km/h ask), n=1 each side, no force/circle force decomposition. But the speed confound from the previous comparison is removed.

## Arm 1A dry-window aids-off matched pair (run 242 vs cm46) — VALID

Maneuver (both): 4Imol, 03064_NGT_PORSCHE_GT3.car, aids off (tc0 abs0 sc0 ol0 sh0 bh0), 30 km/h entry, throttle 0 after entry (coast), full-lock right steer (ramp 0.15), hold 2s, offpath 20m (dry-only in effect: both stayed surf 0 and ended "hold done").

Original: run 242 `ORIG_KEYBOARD_STEER=0.15 ORIG_CORNER_KMH=30 ORIG_CORNER_HOLD=2 ORIG_CORNER_COAST=1 ORIG_CORNER_KEY=right ORIG_AIDS_OFF=1 ... --start 242` (exit 0). Steer at 32.4 km/h. Telem: `/tmp/open-gtr2/evidence/am_diff/original/run242/telem.csv` (276 rows, 26 full-lock dry).
Port: cm46 `cornerdrive=4,30,0.0,1.0,2.0,2,1,0.15,20.0`. Telem/log: `/tmp/open-gtr2/evidence/an2/cm46/`.

Kasa circle, |steer|>=0.9, dry:

| window | side | n | v mean | R (m, rms) | slip mean | path_g |
|---|---:|---:|---:|---:|---:|---:|
| 30-40 km/h | orig242 | 19 | 34.68 km/h | 8.642 (0.003) | -2.195° | 1.094g |
| 30-40 km/h | cm46 port | 17 | 34.16 km/h | 9.280 (0.002) | -5.118° | 0.989g |
| 35-42 km/h | orig242 | 13 | 38.38 km/h | 9.179 (0.006) | -1.384° | 1.262g |
| 35-42 km/h | cm46 port | 6 | 36.54 km/h | 9.716 (0.001) | -4.805° | 1.081g |

Read (matched speed 30-40 km/h, dry, aids-off, full lock, coast): port radius +7.4% wider (9.28 vs 8.64 m) and slip 2.92° more negative (-5.12° vs -2.20°), with near-identical speed (34.16 vs 34.68 km/h). Direction consistent with Arm 1B (port wider, more negative slip) and with aids-on low-speed pair. Confounds: n=1 per side, different entry history, no force decomposition. The full-run cm46 mean is polluted by end-of-hold coast-to-stop (speed->0); binned windows above avoid that.

## Arm 1A dry-window repeat (run 243 + cm47) — repeatability

Same maneuver as orig242/cm46 (30 km/h, coast, full lock right, hold 2s, offpath 20m, aids off).

Original run 243: steer at 30.3 km/h, exit 0. Telem: `/tmp/open-gtr2/evidence/am_diff/original/run243/telem.csv`.
Port cm47: `/tmp/open-gtr2/evidence/an2/cm47/telem.csv`.

30-40 km/h window, Kasa, |steer|>=0.9, dry:

| run | n | v mean | R (m, rms) | slip mean | path_g |
|---|---:|---:|---:|---:|---:|
| orig242 | 19 | 34.68 km/h | 8.642 (0.003) | -2.195° | 1.094g |
| orig243 | 20 | 34.81 km/h | 8.862 (0.006) | -2.400° | 1.076g |
| cm46 port | 17 | 34.16 km/h | 9.280 (0.002) | -5.118° | 0.989g |
| cm47 port | 17 | 34.22 km/h | 9.332 (0.002) | -5.174° | 0.987g |

Read: repeats tight (orig R 8.64–8.86 m, slip −2.20 to −2.40°; port R 9.28–9.33 m, slip −5.12 to −5.17°). Gap persists: port +5.3–7.8% wider radius, ~2.7–3.0° more negative slip at matched speed. This confirms the Arm 1A dry-window result is not a one-off.

## Arm 1A dry-window force decomposition (30-40 km/h bin, same runs)

Using telem lat/load fields (orig242/243, cm46/47), |steer|>=0.9, dry, 30-40 km/h:

| run | v | slip | latF (N) | latR (N) | loadF | loadR | latF/loadF | latR/loadR | Ffrac |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| orig242 | 34.68 | -2.195° | -5857 | -6992 | 5490 | 6591 | -1.067 | -1.061 | 0.454 |
| orig243 | 34.81 | -2.400° | -5849 | -6700 | 5434 | 6575 | -1.076 | -1.019 | 0.452 |
| cm46 | 34.16 | -5.118° | -5752 | -5802 | 5499 | 6545 | -1.046 | -0.886 | 0.457 |
| cm47 | 34.22 | -5.174° | -5507 | -5963 | 5519 | 6541 | -0.998 | -0.912 | 0.458 |

Read (cautious): load distribution similar. Front utilisation similar. Port rear lateral force per load lower (-0.89/-0.91 vs -1.02/-1.06) while port body slip is more negative (-5.1° vs -2.3°). This points toward rear-side force/slip behavior difference, but needs validation (ay column averaging looked inconsistent with Kasa path_g; force channels/units should be confirmed before strong claims).
