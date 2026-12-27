# Runtime runs (Wine game runs)

2026-12-22. Shared checkout: another session may be running the game at the same time - do not
run two instances.

- **Lock:** write `docs/locks/runtime.lock` (`owner=<session>; purpose=...; acquired=<date>`)
  before a game run and remove it after. Check it first (`ls docs/locks`).
- **Pre-flight:** `scripts/check_limits.sh` (scratch space and process headroom).
- **Launch arm:** `scripts/am_diff.sh --engine original --mode accel --hz 20 --n 3 --start 220
  --veh 03064_NGT_PORSCHE_GT3.car` captures the original's standing start at 20 Hz (~7 min per
  run). Analyze both engines with `tools/launch_compare.py` (t0 = thr>=0.95 & speed>=0.3,
  t100 interpolated): original 3.653 s vs port 3.517 s = +0.136 s. Do not mix in the older
  T23 metric (+0.300 s) - it used a different method.
- **Original corner run** (~7 min per run, mostly load):
  `ORIG_KEYBOARD_STEER=0.15 ORIG_CORNER_KMH=60 ORIG_CORNER_HOLD=2 scripts/am_diff.sh
  --engine original --mode corner --n 2 --start 201 --hz 20 --veh 03064_NGT_PORSCHE_GT3.car`
  - the script edits `$ROOT/UserData/Shovas/Shovas.PLR` (writable install copy) for the car,
    `Keyboard Steering`, opponents; output in `evidence/am_diff/original/run<ID>/telem.csv`.
- **Port run** (~1 min): put `autotest.txt` in `dist/rfpc/run/<name>/` (track, veh,
  opponents=0, race, drive, rfmap, the test word), start `build/telemread.exe <csv>
  --seconds N --hz 20` under the same wineprefix, then `rfpc.exe --root Z:<install> --run
  run/<name>`; the CSV lands where telemread was pointed.
- Both use the same `wineprefix-gtr2` and an Xvfb display (`:99` here); the original run
  navigates its own menus, the port reads autotest words.
- **Forcing weather:** the original's PLR `Rain Amount` and `FRACE Weather` keys had NO effect
  on a brake run (2.718 / 2.659 s vs dry 2.694 +- 0.054; tested 2026-12-22, runs 214/215) - the
  race-weekend flow ignores or rewrites them (hypothesis: rewritten at save, unconfirmed). The
  port has `--wcond` (autotest `wcond=`). Original wet arms need the UI's conditions page or
  another mechanism; see `evidence/an2/wet_brake_clean_protocol_20261222.md`.

2026-12-27 (tested): The current port autotest reader parses `camfix=` with `atoi()` (`game/main_autotest_read.c`); use numeric IDs 0 Cockpit, 1 TV Cockpit, 2 Nose, 3 Swingman, 4 Trackside. `camfix=0` holds Cockpit even if a temporary `default.cam` contains Swingman settings. For a prompt outside view before green, `camfix=3 camfixnow` selected Swingman in logs at session clock 4.02 s. Driving School autotests also need the `drive` word: `drivingschool=O13 dsmode=attempt dsfollow=3` without it loaded the lesson but produced no attempt verdict. Exact evidence: `evidence/an2/blocker_report_20261227_ao5_alpha_runtime.md` and `evidence/an2/ds_b8_follower_experiment_20261225.md`.
