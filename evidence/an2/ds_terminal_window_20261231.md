# Driving School terminal window — partial card69 result

Date: 2026-12-31 00:40 -0500

## Scope and pins

One authorized private Open-GTR2 run followed card69's extended O13 terminal window. It reached a terminal FAIL verdict, then stopped at the focused-window readback guard before sending Escape. No leave/confirmation/Main Menu action occurred; the journey acceptance is unmet.

Launch HEAD was `01d135e9cbbb8c0514ee603caf2ba13ed4162b4d`, clean tree, with the exact post-build path allowlist `docs/MISSION.md`, `evidence/an2/ds_terminal_held_leave_20261230.md`, and `progress/ledger.json`. BUILD_INFO pinned clean build source `e2aaeed363d3fc52adb19b43eceaddd0db79ba32`, `dirty=false`, `exe_matches_head=true`, and executable SHA-256 `c04ef8cc752e253023958d630b56804f6554cf885d2b05b5bd24635fde9fea13`. BUILD_INFO SHA-256 was `064fe5d16ba6862d743958e29749d28c04c10c03d00c271b320563739029f020`. Menu, profile/options, and O13 hashes are retained in the private bundle's `pins.txt`.

## Runtime result

Private raw bundle: `../open-gtr2-evidence/an2_ds_terminal_window_20261231.ADR4JE`. PREPARE manifest SHA-256 `57262a6dd4ac515017cc0b7da5c41e38b337548924b1fa5219c70af38f73b8bf`; RUN manifest SHA-256 `350d9eb3e03f101a2c9ecbeaf598aa66ce5a0c91081860d56fe2d959f55bf364`. Both verify. The log confirms the NVIDIA Vulkan renderer and loaded O13 lesson. It later records `ds: verdict FAIL (71.60s vs 38.70s, tol 2.00s)`.

At `2026-12-31T00:39:03.839450877-0500` the controller attempted `xdotool windowfocus 0x1200007`. It then invoked `getwindowfocus` at `00:39:03.848306903-0500`, but the command's stdout was not captured. The runner compared the readback string to the hexadecimal XID and stopped with `focus readback mismatch before Escape`. Thus this is the first evidenced failed edge after terminal; it does **not** prove that focus was actually absent. In prior card33, the same XID was recorded in decimal as `18874375`, which equals hexadecimal `0x1200007`; a decimal-versus-hex representation mismatch is a likely explanation, not a demonstrated current-run readback value.

The terminal screenshot is `screens/terminal.png`, SHA-256 `3729867f7fda833155734b27b5ee6e9e1a3fd66e35a10351f83cc15129ffce80`. The events contain renderer/window/O13 readiness, terminal verdict, focus request and getwindowfocus invocation; no Escape or mouse input follows. The monotonic elapsed/remaining guard was placed immediately after focus verification, so this run stopped before it and recorded no `terminal_elapsed_ms` value. The 60-second remaining-time guard was therefore not evaluated.

The private PLR changed from SHA-256 `350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235` to `3a184c7b03f304f97b8ee25115a09700eac5349df6f2bbd8840d322aa2a36083`; only `CURNT`, `PRACT`, and `QUICK Allowed Vehicles` lines changed (585 to 279 characters each). `drivingschool.ini` was absent both before and after, so score persistence is untested. No inference is made about the profile truncation's cause or relationship to this stop.

Cleanup passed: `cleanup_issue` is empty, owned game PID `26479` and its process group are absent, the private work tree is absent, runtime lock is absent, and display `:77` is absent. No second launch is authorized by this result. Preserve the first failed edge and the raw hashes; any new attempt needs a separately reviewed change to retain the raw `getwindowfocus` value and normalize the XID representation before comparing it.

The timing change itself was narrow: relative to card68, the controller raised the terminal polling bound from 780 to 1200 polls (0.1 seconds each), raised the owned-process cap from 170 to 240 seconds, and added a monotonic elapsed-time readback requiring at least 60 seconds remaining before Escape. The first two changes allowed the follower to reach its terminal FAIL; the third was not exercised because the focus guard failed first. No engine source change or original-game launch was performed.
