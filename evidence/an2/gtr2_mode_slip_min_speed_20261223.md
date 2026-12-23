# GTR2 mode unification + SLIP_MIN_SPEED=8.0 fix (2026-12-23)

Implemented the `planner_review_20261223c` / `WORKER_UNBLOCK_BLUEPRINTS` Blueprint 1 patch
(unified `g_gtr2_mode`, GTR2 tyre `MinSpeed=8.0`, TC UI/runtime fixes, CG position export) and
verified it. The fix is a genuine partial improvement, but **does not fully close** the Arm 1A
cornering gap as predicted.

## Code changes (all built and CI-checked)

- `game/physics_internal.h`: `extern int g_gtr2_mode`.
- `game/physics.h`: `void physics_set_gtr2_mode(int on); int physics_gtr2_mode(void);` (replaces
  `physics_set_gtr2_aids`).
- `game/physics_drivetrain.c`: `int g_gtr2_mode = 0;`, setter/getter; TC level 2 -> internal 3
  when `g_gtr2_mode` (both `aids_read` and Autopit pass).
- `game/physics_files.c` (`default_tyre`): `t->min_speed = g_gtr2_mode ? 8.0f : SLIP_MIN_SPEED;`
  and `t->pl_min_speed = g_gtr2_mode ? PR(8.0) : SLIP_MIN_SPEED;` (RF1 stays 13.0).
- `game/settings.c` / `game/settings.h`: mutable Throttle Control label list
  (`Off|Low|Medium|High` vs GTR2 `Off|Low|High`), `settings_set_gtr2_mode`.
- `game/main.c`: calls `physics_set_gtr2_mode(g_gtr2_install)` and
  `settings_set_gtr2_mode(g_gtr2_install)` after `game_root_find`.
- `game/race.c` (`aid_commands`): TC `top` is 2 in GTR2 mode (label `High` at v==2).
- `game/physrp.h` / `game/netreplay.c`: `rp_physics_set_gtr2_mode(physics_gtr2_mode())` before
  `rp_phys_load_body` so re-simulation matches the client.
- `game/rfmap.c`: `pos` (and player vehicle slot `pos`) now exported from `phys_cg_world()` rather
  than chassis `phys_body` origin, matching `localVel`'s reference point.
- `game/physrp_names.h`: regenerated with `python3 -I tools/gen_physrp.py` (never hand-edited);
  `python3 tools/gen_physrp.py --check` passes (734 names).
- CI cleanup: extracted `cornerdrive_pursuit()` out of `cornerdrive_step()` in
  `game/main_drive_tests.c` (long_functions 1 -> 0); removed quoted "UNDERSTANDING THE HUD"
  reference wording in two notes (doc_refs 2 broken -> 0).

## Verification

- `scripts/build_pc_linux.sh --mode normal`: passed (link OK).
- `./scripts/ci_preflight.sh --mode quick`: every step green (code_quality, doc_refs,
  compileall, gen_physrp --check, check_docs quick, check_tracked_assets, shellcheck).
- GTR2 mode active in runs: `tc2fix2` (new build, TC=2 standing start) logs `aid tc3` and matches
  `tc2fix1`/old TC3 (not old TC2) at v=1.1-2.4 m/s (e.g. v=1.11 rpm 8354 gR 0.990; same shape as
  tc2fix1), confirming `g_gtr2_mode=1` and TC remap.

## Arm 1A aids-off cornering (same maneuver as cm46/47 vs orig242/243)

Maneuver: 4Imol, 03064_NGT_PORSCHE_GT3.car, aids off (`tc0 abs0 sc0 ol0 sh0 bh0`), 30 km/h entry,
coast, full lock right, ramp 0.15, hold 2s, offpath 20 m; bin 30-40 km/h, |steer|>=0.9, dry, Kasa
circle fit. Telem: `/tmp/open-gtr2/evidence/an2/cm46b/telem.csv`,
`/tmp/open-gtr2/evidence/an2/cm46c/telem.csv`; old runs `cm46/47`.

| run | n | v mean | slip | R | path_g | latF/loadF | latR/loadR | latTot/loadTot |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| orig242 | 19 | 34.68 | -2.195° | 8.642 m | 1.094g | -1.067 | -1.061 | -1.064 |
| orig243 | 20 | 34.81 | -2.400° | 8.862 m | 1.076g | -1.076 | -1.019 | -1.045 |
| old port cm46 | 17 | 34.16 | -5.118° | 9.280 m | 0.989g | -1.046 | -0.886 | -0.959 |
| old port cm47 | 17 | 34.22 | -5.174° | 9.332 m | 0.987g | -0.998 | -0.912 | -0.951 |
| new cm46b | 14 | 33.21 | -3.948° | 9.190 m | 0.944g | -0.955 | -0.872 | -0.910 |
| new cm46c | 15 | 33.32 | -3.913° | 9.273 m | 0.942g | -0.958 | -0.870 | -0.910 |

Matched-speed point (~34.4 km/h, full lock): orig243 slip -2.38° / latR -7213 N / loadR 6596 N;
old cm46 at 34.13 km/h slip -5.33°; new cm46b at 34.45 km/h slip -3.74° / latR -6290 N /
loadR 6508 N.

### Read (honest deviation from the blueprint prediction)

- **Real improvements:** slip improves by ~1.2-1.3° (from -5.15 to -3.92..-3.95, repeatable);
  rear-force anchor chatter disappears: latR becomes smooth (old cm46 sequence jumped
  -4513..-8244 N; new cm46b -5542,-5809,-6059,-6275,-6290,-6169,-6068,-5842,-5724...), confirming
  the tyre `MinSpeed` default actually changed to <=9.4 m/s.
- **Does NOT fully close the gap:** predicted collapse to ~-2.3° slip and R~8.75 m did not happen.
  New slip remains ~1.5° more negative than original at matched speed, radius remains 9.19-9.27 m
  vs original 8.64-8.86 m, and rear lateral force per load remains ~0.87 vs original ~1.02-1.06.
- Note mean speed in the 30-40 bin is slightly lower for new runs (33.2-33.3 vs 34.7 km/h), but
  the matched-speed point confirms the residual gap is real.
- Therefore `SLIP_MIN_SPEED=8.0` + anchor removal explains only part of the Arm 1A slip gap; an
  additional GTR2-vs-port cornering difference remains (not isolated in this step).
- RF1 quick smoke was not re-run in this step (only GTR2 corner/launch verification; RF1 paths are
  compile-gated by `g_gtr2_mode=0` when the install is not GTR2).

## RF1 quick smoke (unchanged RF1 path)

`./scripts/smoke_rf1_wine.sh --mode quick --dist dist/rfpc --timeout 150` -> PASS
(rc=0, toban_form06, crash-track=0, crash_per_km=0.00, green=1; log
`/tmp/open-gtr2/evidence/an2/rf1_quick_after_gtr2mode.log`). RF1 keeps `g_gtr2_mode=0`, so its
3-level TC and `SLIP_MIN_SPEED=13.0` are unchanged.
