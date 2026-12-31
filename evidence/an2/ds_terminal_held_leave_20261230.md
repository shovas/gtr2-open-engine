# Driving School terminal held-leave — partial run result

Date: 2026-12-31 00:21 -0500
Scope: mission card68, one authorized private Open-GTR2 run. This attempt did not reach the terminal lesson verdict, so no player-controlled leave/confirmation journey was exercised.

## Pins and provenance

The runner pinned current HEAD `8d8a3be65649f3f9a503978f60331338dc2155ff`, executable SHA-256 `c04ef8cc752e253023958d630b56804f6554cf885d2b05b5bd24635fde9fea13`, and BUILD_INFO SHA-256 `064fe5d16ba6862d743958e29749d28c04c10c03d00c271b320563739029f020`. The executable was built at `e2aaeed363d3fc52adb19b43eceaddd0db79ba32`; the only later paths were the exact documentation/evidence allowlist `docs/MISSION.md`, `evidence/an2/ds_terminal_held_leave_20261230.md`, and `progress/ledger.json`. The runner verifies that diff allowlist, `BUILD_INFO.source_commit=e2aaeed...`, `dirty=false`, `exe_matches_head=true`, and the matching executable hash. The build used `./scripts/build_pc_linux.sh --mode release --jobs 4`, returned 0 in 7.7 seconds, and its log/provenance readbacks are in `../open-gtr2-evidence/an2_ds_terminal_build_20261230.l6hjkF`.

The run also pinned the installed GTR2 menu, PLR/options seed, and O13 `.ds`, `.txt`, and `.dsi` hashes. It reached the required NVIDIA/Vulkan renderer, O13 load, and one visible 1280x1024 game window. It made no original-game run and supports no original-parity claim.

## Controller guards

Offline OCR of retained card33 `after_escape.png` (1280x1024) shows `CHALLENGES` and `LEAVE TRACK` in full-frame text; the lower-left crop contains `LEAVE TRACK`. The runner uses the full frame for the challenge marker and a crop for the leave button. Screenshot capture is bounded by `timeout 8s`.

Installed `gtr2ui.mnu` line 15276 gives `CONFIRM_EXIT` page origin `(188,277)`, Yes widget position `(442,-7)`, and a `(60,60)` `Button_Yes`. Under the observed 1280x1024 transform (1.6x plus 32px vertical letterbox), the widget center calculates to `(1056,512)`. This is a source-backed coordinate calculation, not an observed successful click; the controller requires live OCR for `Leave Current Event?` and `Yes` before clicking.

Before either held click, the runner moves the pointer and requires `getmouselocation --shell` X/Y readback to equal the target; event records distinguish target attempt, pointer readback, press, and release. Process cleanup records the game PID/PGID/start ticks and rechecks identity before TERM/KILL. Xvfb cleanup checks exact PID, PGID, start ticks, UID, and `Xvfb` comm before signaling its PID. The runner checks the owned game window/process group, waits on the private copied wineserver, verifies the exact work-tree removal, and records any ambiguity. Output over 100 MiB or manifest-generation failure returns `rc=3` and records a durable cleanup issue. Offline forced output-cap failure returned `rc=3` and wrote `run evidence cap/manifest failure` to cleanup evidence.

## Single-run result

The private run bundle is `../open-gtr2-evidence/an2_ds_terminal_held_leave_20261230.j98WZ1`. `PREPARE.SHA256SUMS` has SHA-256 `78fad6458a7bc6a52db41fa548f36d33e03c847f1c36ccb36cda75ba6fd62c09`; the completed run manifest has SHA-256 `6c76bdde9ba5fc82cb06cdb00e1098484e3f6926878e9e95b9d7c74af6ebc589`. Both manifests verified. The run returned `rc=2` with `stop_reason=terminal verdict missing by bounded follower deadline` after the 78-second follower window. The retained port log reached `ds: t=65.08s idx=274/303 ... to_end=142.5m`; no `ds: verdict PASS|FAIL` appeared. The renderer/window/O13-load gate passed, but no Escape or mouse input was sent. This is a controller deadline/partial journey result; it does not show whether the lesson would later pass or fail, nor whether leave/confirmation input works.

The profile hash changed from `350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235` to `3a184c7b03f304f97b8ee25115a09700eac5349df6f2bbd8840d322aa2a36083`; only the `CURNT`, `PRACT`, and `QUICK Allowed Vehicles` lines differed, each shortened from 585 to 279 characters. This was in the private test run and is retained as evidence, not interpreted as a leave-flow result. `drivingschool.ini` was absent both before and after, so grade persistence is untested.

Cleanup record has empty `cleanup_issue`; the exact work path is absent, the owned game PGID is absent, the runtime lock is absent, display `:77` is absent, and the wrapper recorded owned game PID `4133774` absent. The only runtime attempt was the O13 follower; **do not retry this card**. The single-run budget has been consumed, and the requested leave/confirmation/Main Menu acceptance remains unmet.

The copy preflight conservatively budgets the full 3.5 GiB `dist/rfpc` tree (including about 3.4 GiB of `run/` data excluded by rsync), the slot prefix, evidence allowance, and 1 GiB reserve. At the fresh check, scratch had 7.1 GiB free and `check_limits` passed with the shared mount noted as tight.

## Evidence status

The run proves the staged port reached O13 with the selected renderer and loaded its lesson data, then advanced the follower partway before the bounded deadline. It does not verify terminal status, player Escape, LEAVE TRACK, confirmation, score persistence, or Main Menu return. The private manifests preserve hashes and logs; no source change or original run was performed.
