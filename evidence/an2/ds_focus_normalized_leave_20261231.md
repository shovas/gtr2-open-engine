# Driving School normalized-focus follow-up — stopped at screenshot collision

Date: 2026-12-31 (America/Toronto)

## Scope and pins

Card70 authorized exactly one private Open-GTR2 run to test numeric X11 focus-ID normalization at the three pre-input edges: post-terminal Escape, LEAVE TRACK, and confirmation Yes. The controller used the pinned clean launch HEAD `bd2b6c03d4a2dd491dc1befe193b7b394e8d763e`, build source `e2aaeed363d3fc52adb19b43eceaddd0db79ba32`, and executable SHA-256 `c04ef8cc752e253023958d630b56804f6554cf885d2b05b5bd24635fde9fea13`. BUILD_INFO SHA-256 was `064fe5d16ba6862d743958e29749d28c04c10c03d00c271b320563739029f020`. The controller pinned the installed menu, profile/options seed, and O13 lesson files. The exact post-build allowlist remained the four paths `docs/MISSION.md`, `evidence/an2/ds_terminal_held_leave_20261230.md`, `evidence/an2/ds_terminal_window_20261231.md`, and `progress/ledger.json`.

The launch verified PREPARE SHA-256 `90ed9bc9fa977af97423ce6a272c117f2ebf1f02d03ec1a551abc05e71e3ea67` immediately before execution. No build or source/code edit occurred. This was a port-only run; no original GTR2 run or original-parity claim is involved.

## Runtime result and first failed edge

Private raw bundle: `../open-gtr2-evidence/an2_ds_focus_normalized_20261231.7ZWv6v`. The one launch reached the recorded NVIDIA Vulkan renderer and loaded O13 (`events.txt`, `log.txt`). The current run's terminal verdict was `ds: verdict FAIL (71.55s vs 38.70s, tol 2.00s)`.

The controller then attempted `shot.sh terminal`. That helper has an intentional no-overwrite guard, and the cloned bundle already contained `screens/terminal.png` from Card69. It exited with `shot exists: .../screens/terminal.png` and status 2. The runner's `set -e` exit trap ran, but the trap's `stop_reason` stayed `not started`; this is a misleading trap-stage value, not evidence that launch did not begin. Because the failure precedes `xwininfo`, this run produced neither a current window tree nor a terminal screenshot.

The pre-existing `screens/terminal.png` is the Card69 image: its timestamp is `2026-12-31 00:39:03 -0500`, and its SHA-256 is `3729867f7fda833155734b27b5ee6e9e1a3fd66e35a10351f83cc15129ffce80`, matching the Card69 evidence note. `screens.txt` and `window_tree_before_escape.txt` also retained their Card69 00:39:03 timestamps; the window-tree SHA-256 is `d4c9b410eca5034ca21fda19fbc3fb7fd302df27fecc984c2ee5a6542ee011c9`. These files are stale and are not current-run screenshot/window evidence. No runtime `focus_before_*_raw.txt`, status, stderr, or check files were produced at bundle root for this launch (offline mock cases are separately nested). Thus the numeric focus helper was never exercised against live X11 output; no Escape, LEAVE TRACK click, or confirmation Yes was sent. This result neither confirms nor refutes the decimal/hex mismatch hypothesis from Card69.

## Cleanup and manifests

The runner returned `rc=2` and the wrapper recorded `runtime_wrapper_rc=2`. `cleanup_issue` is empty. Owned game PID 43536 and Xvfb PID 43487 are absent; the private work path recorded as `${TMPDIR:-/tmp}/open-gtr2/an2-ds-terminal.VA5fIa` is absent; the runtime lock and display `:77` are absent. The post-cleanup process listing contains no `rfpc` or owned Xvfb process.

RUN manifest SHA-256 is `bc8cc0cfa5bcb4dbb3d73e29096c84b751ea023da4510aeea3dd76c300954888`; `sha256sum -c RUN.SHA256SUMS` passed. The manifest seals the current log, attempted-run stdout, cleanup evidence, and retained Card69 screenshot/window-tree artifacts (explicitly stale for this run). The failed launch consumed Card70's single-run budget; do not retry this card.

## Status and reconsideration condition

The outcome is a harness-preparation collision before the first normalized focus readback, not a focus result and not a Driving School leave journey. The run does verify the renderer/O13 path and terminal FAIL verdict. It does not verify player Escape, monitor return, LEAVE TRACK, confirmation, Main Menu return, or focus-ID normalization.

Any later run requires a separately reviewed card and budget. Before it can discriminate focus behavior, use a fresh private output root with no pre-existing shot names (or a unique per-run output directory), make screenshot errors record an explicit stage-specific stop reason, and retain raw focus stdout/stderr/status/check at each guard. Do not reinterpret this run's stale image or `stop_reason=not started` as current-run evidence.
