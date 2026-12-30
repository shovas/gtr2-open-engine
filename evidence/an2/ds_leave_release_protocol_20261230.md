# AN2 Driving School leave release protocol, bounded run (2026-12-30)

## Scope

One fresh card-34 test-copy launch used committed engine HEAD `8d198a7` with executable SHA-256 `5f2a80bc74fdfeb9b43495de1c703e86a717a7e9e768fee7e66f596dca3447dd`. The input-enabled `log` seed and known menu, O13 lesson, PLR, and options pins were retained. The runner differed from card 33 only in its fresh scratch name and 180-second cap. Its planned menu input was one XTest mousedown, 80 ms hold, and mouseup on each visibly guarded button. Raw private bundle: `../open-gtr2-evidence/an2_ds_leave_release_20261230.rkzdFw/` (28/28 SHA-256 manifest entries verified; 5,047,000 bytes).

The runner checked the runtime lock, isolated Xvfb `:77`, `scripts/check_limits.sh`, at least 512 MiB free, and actual NVIDIA GeForce GTX 1060 Vulkan rendering, O13 lesson load, and game window before input. `screens/ready_state.png` still shows the loading Main Menu; `screens/car_pre_escape.png` shows the active O13 in-car attempt at about 10 seconds of session time. The unique 1280×1024 `rfpc.exe` window was `0x1200007`.

## First failed edge

At `15:30:19` local time, the controller focused `0x1200007` and sent one real X11 `Escape` (`events.txt`); `focus_id.txt` reads decimal `18874375`, the same window. `screens/school_monitor.png` and `screens/school_monitor_settled.png`, taken about 4 and 14 seconds after the key, both still show a moving car with active lesson HUD at about 21 and 31 seconds of session time. The school monitor was not reached. The run stopped at this first failed edge, so **no LEAVE TRACK press, held click, confirmation, Yes, Main Menu, or cleanup of the live lesson was attempted**. No terminal lesson verdict occurred in this short run.

Read-only source check found no evidence that the test follower suppresses Escape: `game/drivingschool.c:880+` changes `RaceInput`, whereas `game/main.c:814-816` clears UI keys only for `nopad`, absent in this seed. `game/main.c:995-1022` maps `GK_ESCAPE` to Start and calls `race_exit_request`; `game/race.c:1141+` would return from a non-race session when the default confirmation rule applies. A short synthetic tap missed by frame sampling, or another input-path issue, remains a hypothesis. Card 33 had demonstrated a focused Escape after the terminal, so its successful return should not be generalized to earlier lesson time.

The process group was terminated intentionally (runner return 143); `cleanup.txt`, `post_ps.txt`, absent launched process, absent `:77`, and absent runtime lock verified cleanup. Private scratch work was preserved at closeout, then removed after the 28-file external manifest verified and an exact process/display check was clear. The LEAVE TRACK release protocol remains untested. Reconsider only with an independently justified input delivery method or a non-repeating local task; do not rerun this consumed controller.
