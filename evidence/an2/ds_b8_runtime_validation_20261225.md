# Driving School Slice 1 runtime validation (B8) — 2026-12-25

## Corpus audit (writable GTR2 copy; read-only content files)
Independent scan of `GameData/DrivingSchool`:
- 20 `.dst` category descriptors, 142 `.ds` lessons, 142 unique paths.
- 0 lessons unmatched to a category `Filter` prefix; 0 multi-matches.
- All lessons have at least one `Pos` and matching `Time` samples; 0 non-monotonic sample-time sequences.
- Sample counts min/median/max 89/250/1346.
- Raw `TimeOfDay` range 46818.46–57897.25 (seconds since midnight); launch path divides by 60 into PLR's minute unit.

## Runtime test (port, autotest selection; not a full player UI journey)
Run `ds_b8_brno_pose_20261225` / `ds_b8_brno_feedback_visible2_20261225`:
`drivingschool=T41Sector`, Brno, `race drive rfmap`, Saleen S7-R, scripted throttle, 30 s.
Log confirms:
- `ds: scanned 20 categories, 142 lessons`
- `ds: loaded 'Circuit Coaching - Brno - T41Sector 1' mode=3 track=4Brno car=04005_GT_SALEEN_S7R.CAR samples=276 dur=26.22s tol=1.00s max_imp=3500`
- `ds: attempt start pose initialized at (-380.77 29.18 -22.18), yaw=-2.3528, speed=35.59`
- `track: 748/748 meshes ... programs 12 (failed 0)` and `perf drive` logged.

Visual capture `ds_b8_brno_feedback_visible2_20261225/shot_00.png` shows the lesson feedback overlay (title + elapsed/ghost/lateral/end distances) over the Brno scene. This confirms overlay wiring; no instructor ghost trajectory is drawn yet.

## Failure / limitation (do not mark supported)
The scripted throttle-only test is not a valid lesson completion arm: after 2.06 s lateral error was -3.70 m; by 4.07 s -9.91 m; by 6.10 s -15.01 m, with progress stalled near sample 11/275 and no pass/fail verdict before quit. Start pose is now exact, but player control must follow lesson steering; the test does not validate ATTEMPT's pass/fail, TRAIN, OBSERVE, original UI semantics, UI return, or collision/goal thresholds. Slice remains experimental/incomplete.

## Checks
After code changes: build normal PASS, `ci_preflight --mode quick` PASS, RF1 quick smoke PASS (Toban, `crash-track=0`, `nan-pose=0`).

## Follow-up fix: lesson elapsed uses simulation clock (2026-12-25)
The first attempt evaluator used platform wall-clock milliseconds (`plat_tick_ms()`), contrary
to B8's requirement that lesson timing be simulation-time. Switched `ds_frame_tick()` to
`race_clock()` and initialized the clock at the placed start pose. Repeated same autotest
(run `ds_b8_simclock_20261225`, quitafter=22): feedback logs `t=0.02s`, `2.03s`, `4.05s`,
`6.05s` at corresponding session-clock intervals; start pose remains exact. Lateral divergence
still occurs under throttle-only controls (not a valid pass/fail arm). Build + quick CI + RF1
smoke pass after this code change.
