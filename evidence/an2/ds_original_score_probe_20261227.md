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

### Menu-definition target cross-check (2026-12-27)

Read-only inspection of the owned `UIData/gtr2ui.mnu` shows the exact main-menu
item is `APP_BUTTON_GAMEMODESELECT_DRIVINGSCHOOL`, at `(50,270)` with size
`340x30` in the 800x600 menu, with `Actions="Release"` and
`Do_Page="DRIVERSTANDING_SCHOOL"`. The recorded Win32 click `(360,485)` in the
1280x1024 client scales to approximately `(225,284)`, inside that button. Thus
the failed activation was not a coordinate miss: the app button received focus,
but its release did not produce the documented page transition. Do not repeat
the same route with adjusted coordinates; a new attempt needs a different
event-delivery or UI-navigation mechanism and a visible transition check.

## Third input-activation path: Win32 `SendInput` hardware scancode (2026-12-27)

- The corrected launcher again reached a main menu, verified by both OCR markers
  (`SINGLE PLAYER` and `RACE WEEKEND`). The GTR2 window was focused.
- Sent one Enter press/release through Win32 `SendInput` with `wVk=0`, scan code
  `0x1c`, and `KEYEVENTF_SCANCODE` / `KEYEVENTF_KEYUP`. This is the hardware-
  scancode route recommended by the local GTR2 navigation notes; it is distinct
  from the earlier virtual-key `keybd_event` call.
- OCR before and two seconds after still showed the Single Player main-menu
  labels. No page transition, Driving School page, challenge list, attempt,
  timing, verdict, or stored grade was observed.
- The owned GTR2 process was stopped by its exact PID. `runtime_with_lock.sh`
  returned 0 and released the shared lock; no crash was observed. Screenshots
  and OCR captures remain in `${TMPDIR:-/tmp}/open-gtr2/evidence/al_refenv/`
  (`sendinput_scancode_before/after`).

This closes the remaining documented single-input activation route. Do not
repeat Enter, mouse-click, or Space activation cycles. Resume original scoring
only after a materially different, evidence-backed page-activation path is
identified.

## Focused reversible-menu check (same date)

- Attached launch again reached `VERDICT=MENU` (00:53:31 local). The game window
  was `0x1000001`, geometry `1280x1024+0+0`. Before setting focus, xdotool
  reported X focus as root window `1`; after `windowfocus --sync 0x1000001`, it
  reported the game window ID.
- Clicked the visible Options button at window-relative `(415,920)`. The first
  click changed the button highlight to red. A second click and a focused
  Return did not visibly open an Options page. Captures after each action
  remained on the main menu. The PLR has no distinct menu-activation mapping in
  the inspected control strings; it does contain `Menu Mouse Sounds="1"`.
- Stopped exact owned PID `2854579`; the launcher exited `rc=1` from intentional
  termination and the wrapper exited `rc=0` with the lock released.

This rules out a missing launch or a completely wrong window target. The
activation path is still unproven: hover/highlight is visible, but these input
events did not cause a page transition. Stop cycling the same mouse/Return
inputs. Keep lesson scoring gated on a proven transition, and continue
independent port-side B8 work while this remains unresolved.

## Corrected menu detection and alternate input path (2026-12-27)

- A later launch exposed a false positive in `original_gtr2_launch.sh`: its old
  `gtr2.exe` + `colors > 2000` test classified the SimBin intro movie as `MENU`
  about 8–9 s after launch. That captured frame had the intro logo, not menu
  controls. After 18 more seconds, the actual main menu appeared; OCR found
  `SINGLE PLAYER` and `RACE WEEKEND`.
- Updated the launch gate to require both OCR markers. A follow-up launch returned
  `VERDICT=MENU` with `main_menu_markers=1` at 19 s, and its capture contained both
  labels. `tesseract` is now an explicit launcher requirement. This keeps intro
  frames out of input-activation and score observations.
- With that verified gate, one `user32.keybd_event` Return was sent through a
  small Wine-run Win32 helper after focusing the GTR2 window. OCR before and after
  still showed the main-menu labels; no page transition was confirmed. This was a
  materially different input API from the earlier XTest attempt, but it did not
  unblock navigation. Do not repeat Return, mouse-click or Space cycles. No
  scoring observation was collected.
- **Win32 mouse API follow-up:** the local GTR2 navigator uses `user32.mouse_event`
  with measured hover/press/release timing. A separate Wine-run helper used that
  API once at the visible Driving School row (`(360,485)` in the 1280×1024 client)
  after the corrected launch gate and explicit window focus. Before/after captures
  both show the Single Player panel; no page transition occurred. This is the
  evidence-backed mouse path tried once; do not repeat the same menu activation
  inputs. The screen returned no scoring evidence.
- Local captures and logs: `${TMPDIR:-/tmp}/open-gtr2/evidence/al_refenv/`
  (`menu_marker_check_20261227/`, `sendinput_mainmenu_20261227/`, and
  `win32_mouse_school_20261227/`).

## Candidate activation route review (2026-12-27)

The local `gtr2-agent-tools/docs/launcher-and-config.md` documents that the first
click on the main-menu RACE WEEKEND item only hovers and that a second click
activates it. This is not a new event-delivery mechanism. The focused B8 probe
already tested a hover followed by a second click on the visible Options item;
the page did not transition. Applying the same two-click sequence to Driving
School would therefore be a weak discriminator and would repeat the input
family the mission says to stop cycling. No new original run was made, no score
observation was collected, and the menu activation gate remains open. A next
attempt needs a distinct, evidence-backed navigation mechanism, not just a
second click on another main-menu item.
