# Current worker blocker report — 2026-12-27

## Scope

The current top queue is B8 Driving School scoring/progression followed by AO4/AO5 fidelity
comparisons. The port-side Brno material-to-instance correlation and a bounded port race-view
capture are complete. The remaining immediate comparisons require navigating the original GTR2
main menu into Driving School or Race Weekend.

## Blocker classification

**WINE-EXTEND — original GTR2 page activation through the current Wine/X11 automation route.**
This is not a native-Windows requirement. The original game reaches its verified main menu under
Wine, and separate work has already run it through Race Weekend to a race monitor. The blocked
step is activating a selected main-menu item in the current automation environment.

## Evidence and attempted routes

- The menu is verified with OCR markers `SINGLE PLAYER` and `RACE WEEKEND`; prior presence/color
  checks were invalid because they could accept the intro movie.
- XTest selection, Win32 `keybd_event` Return, Win32 `mouse_event` click, a `SendInput` Enter
  scancode, and a separate Race Weekend selection plus Return did not confirm a page transition.
- The mission explicitly says not to repeat these input cycles. `gtr2-nav.py` fails under host
  Python on Windows-only `creationflags`; that is an automation compatibility issue, not proof
  native Windows is needed.
- One materially different, source-coordinate-based staged click was tried once after reviewing
  the owned `MAIN MENU` definition and measured 30 ms hover/hold/release timing. It used the exact
  Driving School button center `(512,486)` at 1280×1024. No destination marker appeared; two
  seconds later the screen was black and the GTR2 window was absent. Cause is unresolved. Do not
  repeat this click. Details and captures: `evidence/an2/menu_activation_staged_click_20261227.md`.
- Follow-up inspection of the external `gtr2-agent-tools/scripts/gtr2-nav.py` found no distinct
  activation route behind its `goto` command: it locates the `GTR2` window, focuses it, scales the
  client point, then calls `SetCursorPos` and `mouse_event` with the same 30 ms staged click timing.
  Its event path is Windows-only (`ctypes.windll.user32`), so trying that command under this Wine
  host would repeat the failed route. This closes that proposed alternative, not menu navigation.
- B8's read-only original-binary trace now establishes separate zero/nonzero `GhostRelativeTime`
  timing arithmetic, but visible/persisted grade mapping still needs a runtime outcome.
- AO5's targeted Brno survey now links each of four instances to the exact GMT/material/stage.
- A separate controlled port fixture now exercises the residual static-contact classifier with nonzero impulses: zero-dry terrain records kind 4 / 3256 N s; positive-dry control records kind 3 / 6202 N s. This closes the controlled port classifier path, but not stock-content or original-engine collision semantics. Details: `evidence/an2/ds_b8_follower_experiment_20261225.md` §28 and `knowledge/topics/gtr2-driving-school.md`.
  The port race capture reports zero animated batches and zero lit signal lamps; no original
  red-countdown/green comparison was captured.

Detailed records: `evidence/an2/ds_original_score_probe_20261227.md`,
`evidence/an2/ao5_original_menu_input_probe_20261227.md`,
`evidence/an2/ds_b8_original_score_static_trace_20261227.md`, and
`evidence/an2/ao5_startlight_stage_readback_20261227.md`.

## Next discriminators

1. Find a materially different, evidence-backed page activation route (for example, establish
   the actual game window/client message target and its menu command contract from source or
   observable UI behavior before sending a new event). The inspected navigator's `goto` command
   is not such a route. Do not replay the listed key/click cycles or the failed staged click.
2. Once a page transition is positively identified, resume B8's specified score matrix and AO5's
   original/port red-countdown and green capture. Keep runtime outcome, stored grade and text
   hypothesis separate.
3. Continue independent engine work when a concrete, dependency-free item is selected. This
   report does not close B8, AO4, AO5, Time Trial, the mission, or any acceptance gate.

## Resource note

At report time the scratch state is about 30 GiB against the 32 GiB soft review threshold and the
shared `/tmp` mount is about 82% full. `open_gtr2_gc` removed no stale per-run directories. Keep
future raw captures outside scratch as they are produced and review removable scratch content
before another substantial run.

## Queue reassessment after navigator-source review

The current mission queue has not changed since the previous worker update. B8's first item
still requires the original scoring matrix, which cannot proceed without a materially different
menu activation route. The inspected external navigator's `goto` implementation was the same
staged mouse-event route already tried, so it supplied no new discriminator. AO4 remains queued
after B8 and its direct PLR time-key experiments remain paused by the documented unresolved
serialization mismatch. A bounded reference-RE search found `RaceStart` only in a launch/session
token parser alongside lobby and formation tokens, not in the per-mode PLR contract; this lead
does not justify another PLR edit. No other dependency-free item in the current priority queue
has a concrete next experiment that avoids these dependencies or repeats a ruled-out route. This is a
scoped workstream blocker, not mission completion; resume when new evidence identifies an
activation or start-time contract discriminator, or the Planner changes the queue.

## AO4 artifact recheck

The retained run 443 README confirms the attempted input was exactly
`[Race Conditions] QUICK RaceStartingTime="600"`, with a pre-run profile hash; after the run the
game-saved profile had no `RaceStartingTime` key. The measured time/temperature outcome does not
establish whether the game read the setting before its startup save. This verifies the earlier
report's account but adds no discriminator. Do not repeat this PLR edit; the reader/serialization
contract remains unresolved.

## Menu activation contract review

A targeted review of the existing PC UI specification found that a generic main-menu button's
class action and `Actions="Release"` execute on button release, provided the pointer is still
inside the button; release elsewhere does nothing. The source is `docs/specs/spec_pc_video.md`
§9.8.2. Therefore the failed staged click already included the UI's documented activation phase.
This does not establish which Win32 window received the event or the game's client-message target,
so it does not justify replaying the click through `mouse_event` or guessing another coordinate.
The blocker remains WINE-EXTEND. A materially different next route would need evidence for the
actual client HWND and a direct message contract before sending input; no such target evidence was
found in this review.

## Live window and input-dispatch observation

The launcher was held open at the OCR-verified main menu and a small 32-bit read-only Win32 probe
queried `FindWindowW(NULL, L"GTR2")`, `GetClassNameW`, `GetWindowThreadProcessId`, and the window/client
rectangles. It observed HWND `0x1005A`, class `CUBERealtime`, title `GTR2`, Win32 PID 216, thread
220, window `(0,0)-(1280,1024)`, and client size `1280x1024`. The first probe ran after a prior
launcher had closed and correctly found no window; the held-open probe found the live target. No
input was sent by either probe. The external navigator uses the same exact-title `FindWindowW`
lookup and obtains the client origin with `ClientToScreen`, but does not validate process/thread
ownership before its physical cursor route.

`docs/specs/spec_pc_video.md` §§9.8.1–9.8.2 describes the rFactor 1 reference behavior: its menu
manager reads mouse-button state left by window messages each frame, derives press/held/release,
captures the pressed widget, and dispatches a button's release action only when release occurs over
that widget. It does not name the exact Win32 message IDs. This is useful context but is not direct
evidence of GTR2's window procedure or proof that direct posting is equivalent. The subsequent
GTR2-specific trace and updated owner query are recorded below.

## GTR2 window-procedure trace

The owned 1.1000 `GTR2.exe` (SHA-256 recorded in
`knowledge/topics/gtr2-binary-reverse.md`) was examined read-only with `objdump`. The class
registration routine at link VA `0x6181B0` stores procedure pointer `0x617B90` in a `WNDCLASS`,
calls `RegisterClassA`, then `CreateWindowExA`. A held-open Win32 ownership query independently
identified the live `GTR2.exe` window as class `CUBERealtime`, tying that registration to the
observed main window. At `0x617B90`, the procedure handles only message `0x1A0A` specially by
returning zero; other message IDs are forwarded to `DefWindowProcA` with their original arguments.
There is no visible custom mouse-message branch in this procedure.

This is GTR2-specific and improves on the RF1-only behavioral spec, but it does not reveal whether
mouse state is acquired through default behavior, a polling path, or another internal route. The
bounded import check found `GetMessageA`, `DispatchMessageA`, `PeekMessageA`, and
`GetKeyboardState`, but no direct imports of `GetAsyncKeyState`, `GetKeyState`, or `GetCursorPos`;
indirect calls and internal polling remain possible. No input was sent. The exact prerequisite is
now the GTR2 call path that updates menu mouse state from the message loop; direct-post probes stay
unjustified until that path is established. Full method and limitations are in
`knowledge/topics/gtr2-binary-reverse.md`.


### Message-loop/input setup follow-up

Further disassembly shows the class-creation routine at `0x618130` peeks the stored main-window
HWND, then gets, translates, and dispatches queued messages without examining their contents in
that block. The only `DirectInput8Create` call found in the bounded import pass is at `0x469104`;
the nearby device setup enumerates DirectInput type `0x13` (keyboard) and type `0x14` (joystick).
No mouse device was established, and this partial setup trace does not rule one out elsewhere.
The menu mouse-state source therefore remains unresolved. No input was sent; direct posting still
has no demonstrated equivalence to the original input path.


### Bounded mouse-state source search

The GTR2 PE import/call-site review found `GetKeyboardState` called at link VA `0x460AA3`, which
only establishes a keyboard-state read. `SetCursorPos` is imported, with two call sites, but is
not a mouse-position read. No direct imports of `GetCursorPos`, `GetKeyState`, or
`GetAsyncKeyState` were found. The inspected DirectInput setup enumerates keyboard and joystick
types; it did not establish a mouse device. This is a bounded negative result, not proof that no
other/internal mouse-state path exists. The menu-frame source remains unresolved; no input was
sent.


### Child-window ownership check

With the verified main menu held open, a read-only `EnumChildWindows` probe found no child HWNDs
under the top-level `CUBERealtime` window. `QueryFullProcessImageNameW` again identified its owner
image as `GTR2.exe`. This rules out a child window as the event target for this observed launch,
but does not identify the internal mouse-state source. No input was sent.


### `GetKeyboardState` consumer check

Disassembly of the call site at `0x460AA3` shows its keyboard-state buffer is consumed with
`MapVirtualKeyExA` and `ToAsciiEx` using a key-code argument and the keyboard layout. This routine
translates key input to a character; it does not establish menu mouse-state collection. The bounded
mouse-source search therefore remains unresolved, and no input was sent.


### Route reassessment after keyboard-consumer trace

The current GTR2-specific source pass did not identify a menu mouse-state dataflow. The one
`GetKeyboardState` consumer translates key codes to characters; the identified DirectInput setup
paths enumerate keyboard and joystick devices; and the live top-level window has no child HWNDs.
The custom window procedure forwards ordinary messages to `DefWindowProcA`. These bounded findings
do not prove that no internal mouse path exists, but they leave no supported direct-message probe
or new input target to try. The B8 route is blocked pending new GTR2-specific dataflow evidence.
The remaining active queue items require the original page route or unresolved AO4 serialization
evidence; no dependency-free implementation task with a concrete measurable acceptance result was
identified in this review. This is a scoped workstream blocker, not mission completion.
