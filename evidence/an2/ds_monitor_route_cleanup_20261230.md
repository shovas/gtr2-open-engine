# AN2 Driving School monitor route and cleanup, bounded port run (2026-12-30)

## Scope and pins

One fresh test-copy run exercised the card-32 build at `2466bbc` with the uncommitted `game/nav.c` and `game/main_session.c` changes. The port executable SHA-256 was `5f2a80bc74fdfeb9b43495de1c703e86a717a7e9e768fee7e66f596dca3447dd`. The owned O13 lesson files, GTR2 menu, and private profile seed matched the hashes in the private runner. The one-run `timeout` limit was 240 seconds; `scripts/check_limits.sh`, at least 512 MiB scratch free, runtime lock, isolated Xvfb `:77`, and an actual NVIDIA Vulkan renderer were guarded before X11 input. Private raw bundle: `../open-gtr2-evidence/an2_ds_monitor_route_20261230.klKdeN/` (26/26 SHA-256 manifest entries verified, 6,544,845 bytes).

## Observations

- The fresh process reached the O13 attempt in a visible 1280×1024 game window. `ready.ok` required the NVIDIA GeForce GTX 1060 Vulkan log, the O13 load log, and a window-tree change. `log.txt:189` says `MONITORPAGE` resolved to `MONITOR_SCHOOL` at session entry. This proves the routing branch executed, not that the player could return to that page.
- The test-only follower reached a visible terminal **FAIL** (`71.55 s` against `38.70 s`, tolerance `2.00 s`); `log.txt:977` records the same verdict. `screens/terminal_fail.png` shows the verdict in the car. A passing grade or score persistence was not established. No `drivingschool.ini` appeared in this private run.
- X11 `Escape` was sent once, followed by screenshots at about 3 and 17 seconds; both remained in the car. A unique viewable 1280×1024 `rfpc.exe` window was identified as `0x1200007`. `windowfocus 0x1200007` made it the X focus, then a second `Escape` was sent; `screens/after_focused_escape.png` still showed the car. No monitor, confirmation, Main Menu, or normal weekend transition was observed.
- Source inspection after stopping explains this input failure: the private `autotest.txt` contained `log nopad`; `game/main_perf.c` describes `nopad` as removing keyboard input while driving, and `game/main.c:775,814,816` clears pad and UI key state while `race_driving()`. The X11 keys were therefore suppressed by the test harness. This does not test the two engine fixes' player exit behavior.
- The runner was stopped after this first input ambiguity; `runner_rc=143` reflects controlled process-group termination. `cleanup.txt`, `post_ps.txt`, the absent `:77` display and absent runtime lock confirmed shutdown. The private work directory was preserved for inspection. The after-run PLR differs from its seed in allowed-vehicle fields; no grade-preservation conclusion follows from that diff.

## Verdict and next bounded condition

**Partial, harness-limited.** Renderer, O13 load, routing log, and terminal FAIL are supported. Real player return, `ds_stop` cleanup, score persistence, and normal drive reentry remain unverified. The next card should remove `nopad` from a fresh private test seed while retaining the O13 follower only to the terminal, pin the same source/build inputs, and require a visible monitor transition after one focused X11 Escape before further UI actions. Stop without retry at the first ambiguous page or resource/cleanup guard failure. Do not reuse this consumed runner.
