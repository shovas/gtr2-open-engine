# Original Driving School score probe attempt (2026-12-27)

## Purpose

Start the mission's first original-runtime scoring probe while holding the shared
runtime lock, then reach Brno T41 Sector 1 and collect a verdict. Do not change
the port classifier based on lesson prose alone.

## Run

- Command: `scripts/runtime_with_lock.sh worker ds-original-score -- scripts/original_gtr2_launch.sh --keep --wait-exit --timeout 180`
- Original writable test copy, fresh project X display `:90`, existing GTR2 Wine
  prefix, and game-local DXVK were used. The original install remained read-only.
- Launcher reported `VERDICT=MENU` at 00:44:14 local time, with no crash or config
  dialog. This is a successful launch check, not a scoring observation.
- Captured main menu showed Driving School in the Single Player list. A click at
  the visible Driving School row moved the selection there. Return and a later
  repeated click did not establish entry into the school flow. No challenge,
  attempt, timing, verdict, or stored grade was observed.
- The exact owned `GTR2.exe` PID was sent SIGTERM after the bounded interaction
  attempt. The attached launcher exited and the runtime wrapper released
  `docs/locks/runtime.lock`. Its `rc=1` reflects the intentional process stop,
  not a game crash; the earlier launcher verdict was MENU.
- The vendored xdotool binary needs `LD_LIBRARY_PATH="$XD/lib64"` to load its
  local `libxdo.so.3`. The first invocation omitted this and failed before
  sending input. Subsequent input commands returned success, but menu activation
  was not observed; input-to-screen behavior remains unresolved.

## Result and next step

This attempt confirms the current launch recipe still reaches the original main
menu, but contributes no score-rule evidence. Do not repeat the same blind row
click. Before another scoring run, verify focus and input activation on a
low-impact menu transition, then wait for an OCR/screenshot marker proving the
Driving School page and Brno challenge list before attempting any lesson. The
mission's T41, A1 Level 3, and positive-offset probes remain open.

Raw launcher output and the menu capture are in machine-local
`${TMPDIR:-/tmp}/open-gtr2/evidence/al_refenv/`; they are not acceptance evidence
for scoring.

## Second input-activation attempt (same date)

- Repeated the attached launch and again obtained `VERDICT=MENU` (00:49:42 local).
- Corrected xdotool invocation with `LD_LIBRARY_PATH="$XD/lib64"`. Mouse events
  changed the visible selection to Driving School, so XTest input reached the
  game. Repeating the click, pressing Return, and pressing Space did not produce
  a confirmed submenu transition. The captured screen remained the main menu.
- Stopped exact owned PID `2843527`; the attached launcher exited `rc=1` from
  that intentional stop and `runtime_with_lock.sh` exited `rc=0` after releasing
  the lock. No crash was observed.

This narrows the problem from missing XTest delivery to menu activation/focus or
control semantics. The next attempt should inspect the original control mapping
and test a known clickable button/transition with a screenshot after each input;
do not proceed into lesson scoring until the page transition is visibly proven.
