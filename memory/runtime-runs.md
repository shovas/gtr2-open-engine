# Runtime runs (Wine game runs)

2026-12-22. Shared checkout: another session may be running the game at the same time - do not
run two instances.

- **Lock:** write `docs/locks/runtime.lock` (`owner=<session>; purpose=...; acquired=<date>`)
  before a game run and remove it after. Check it first (`ls docs/locks`).
- **Pre-flight:** `scripts/check_limits.sh` (scratch space and process headroom).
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
