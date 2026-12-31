# Driving School terminal held-leave — PREPARE

Date: 2026-12-31 00:09 -0500
Scope: mission card68, one planned private Open-GTR2 run. This note records the source/build/controller preflight only. **No game launch or runtime result is claimed.**

## Pins and build

The controller pins HEAD `e2aaeed363d3fc52adb19b43eceaddd0db79ba32`, executable SHA-256 `c04ef8cc752e253023958d630b56804f6554cf885d2b05b5bd24635fde9fea13`, and BUILD_INFO SHA-256 `064fe5d16ba6862d743958e29749d28c04c10c03d00c271b320563739029f020`. The build used `./scripts/build_pc_linux.sh --mode release --jobs 4`, returned 0 in 7.7 seconds, and reported `source_commit=e2aaeed363d3fc52adb19b43eceaddd0db79ba32`, `dirty=false`, `exe_matches_head=true`, and the matching executable SHA. The preserved build log and before/after provenance readbacks are in the adjacent private build bundle `../open-gtr2-evidence/an2_ds_terminal_build_20261230.l6hjkF`.

The launch controller checks the clean repository, all build pins, the original GTR2 menu hash, PLR/options seed hashes, and the O13 `.ds`, `.txt`, and `.dsi` hashes before creating a private run. It requires the observed NVIDIA/Vulkan renderer, O13 load, and one visible 1280x1024 game window before sending any input. Its planned route is the card33-proven terminal lesson follower, followed by a real focused Escape, one 80ms held LEAVE TRACK click, one 80ms held Yes, and a guarded Main Menu readback. It does not claim a Race Weekend journey or original parity.

## Offline controller review

The retained card33 `after_escape.png` is 1280x1024. Full-frame Tesseract output includes `CHALLENGES` and `LEAVE TRACK`; the lower-left crop output includes `LEAVE TRACK`. The controller now uses full-frame OCR for the challenge-list marker and crop OCR for the button marker. An earlier version incorrectly required both markers from the lower-left crop, which cannot contain the upper `CHALLENGES` label. The leave-button guard uses extended-regex whitespace matching. Screenshot capture is bounded by `timeout 8s`.

For `CONFIRM_EXIT`, installed `gtr2ui.mnu` at line 15276 gives page origin `(188,277)`, Yes position `(442,-7)`, and `Button_Yes` size `(60,60)`. Under the observed 1280x1024 menu transform (1.6x scale and 32px vertical letterbox), the widget center calculates to `(1056,512)`. This is a source-backed coordinate calculation, not a runtime-confirmed click. The controller requires live OCR for `Leave Current Event?` and `Yes` before sending the one held click.

Cleanup records the spawned process PID, process-group ID, and Linux process start ticks. TERM/KILL is allowed only while the PID/PGID/start-token still match. It then checks the owned game window/process group and asks the private copied Wine prefix's wineserver to stop and quiesce. Any cleanup ambiguity retains the private work directory and records an issue. The current PREPARE manifest covers the controller scripts, input/profile pins, offline images, OCR, and prep record; its SHA-256 is `522bf39416163570d9e75420d891a9510051e9e40dd28e87e30d8b3174956bcc`.

A deliberate wrong-HEAD copy exercised the early EXIT path without starting Xvfb, Wine, or the game. It returned `rc=2`, wrote `stop_reason=HEAD pin mismatch`, and recorded empty game/Xvfb PID fields and an empty cleanup issue. This checks the formerly identified `set -u` trap hazard after initialization of the process state. The deliberately mismatched helper is named `early_failure_test.sh` in the private bundle and must not be used as a launch controller.

The copy budget conservatively includes the full 3.5 GiB `dist/rfpc` tree even though the 3.4 GiB `run/` subtree is excluded from rsync, plus the slot prefix, evidence allowance, and 1 GiB reserve. A fresh `check_limits` and free-space check remain mandatory immediately before any authorized launch.

## Current state and next acceptance

Private PREPARE bundle: `../open-gtr2-evidence/an2_ds_terminal_held_leave_20261230.j98WZ1`. Its `PREPARE.SHA256SUMS` verified successfully. At the last readback the repository was clean, `docs/locks/runtime.lock` was absent, and display `:77` was unoccupied. No game was launched and no runtime lock was taken after the current-source build; only bounded offline script/OCR and forced early-failure checks were performed.

The runner is ready for independent review, not execution. After independent GO and fresh pin, resource, renderer, lock, and display readback, the single-run acceptance remains: terminal verdict → visible school monitor → visible confirmation page after the held LEAVE TRACK input → Main Menu after held Yes, with exact process/window/display/lock cleanup. Record grade persistence as untested if the pre-run grade store is absent. Stop at the first ambiguous input/page/readback or unsafe cleanup; do not retry.
