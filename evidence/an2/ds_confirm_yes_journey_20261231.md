# Driving School confirmation Yes follow-up (2026-12-31)

## Scope and pins

Card74 ran one guarded port O13 attempt after the offline confirmation-token guard accepted the
card73 confirmation image and rejected its school-monitor image. This run reused the pinned
current port executable; it made no code change and is not an original-GTR2 result.

The private bundle is `../open-gtr2-evidence/an2_ds_confirm_yes_20261231.FkVktw/`. Its verified
`RUN.SHA256SUMS` SHA-256 is
`610a28ba135014080a51ad03457a399232ba5ea4ed4f50437053619913dbe92f` (395 entries,
8,726,773 bytes). It pins source HEAD `11441ee77b37512b34c80ca14ffbf627d96b9420`, build source
`e2aaeed363d3fc52adb19b43eceaddd0db79ba32`, executable SHA-256
`c04ef8cc752e253023958d630b56804f6554cf885d2b05b5bd24635fde9fea13`, BUILD_INFO SHA-256
`064fe5d16ba6862d743958e29749d28c04c10c03d00c271b320563739029f020`, and the menu/profile/
options/O13 inputs in `pins.txt`. Runtime readiness logged NVIDIA Vulkan. The PREPARE manifest
and exact post-build documentation/evidence allowlist were verified before launch; runtime output
census found 50 destinations absent.

## Observed events

- O13 loaded and reached terminal `FAIL` at 71.57 s versus the 38.70 s reference (2.00 s
  tolerance). Terminal image time was `02:18:42.864636727 -0500`, SHA-256
  `a11bf2bf90e3eecf7f56619b0b756a4d33f9ef06c153765f415b2694e127f8bf`. The terminal edge occurred
  94,035 ms after process start, leaving 145,965 ms of the 240 s limit.
- At the three focus guards, numeric X11 readback decimal `18874375` equaled target window
  `0x1200007`. One held physical Escape measured 326 ms. A fresh school-monitor screenshot at
  `02:18:47.752911051 -0500`, SHA-256
  `497026f4aaf7d08d5d4dcf614459bf096c2b7690615e0a2adfd6f63fd8954d88`, visibly showed
  `MONITOR_SCHOOL` and `LEAVE TRACK`.
- One pointer/focus-guarded LEAVE TRACK press/release at `(132,976)` was followed by a fresh
  confirmation screenshot at `02:18:54.398039653 -0500`, SHA-256
  `d72be21ca14b4dd52334d8580bd84ccf87320fca963bfd8f80e3a352eefb62c3`. The offline-tested
  normalized OCR tokens `leave current event` passed; the literal `yes` requirement was removed.
- After another numeric focus check and exact pointer readback `(1056,512)`, exactly one held Yes
  click was sent. Its event log records press at `02:18:55.669755310 -0500` and release at
  `02:18:55.764386355 -0500` (about 94.6 ms between markers; helper hold target 80 ms).
- A new full-size screenshot named by the controller as `main_menu.png` was captured at
  `02:18:57.945997455 -0500`, 2.18 s after the release; SHA-256
  `6a614061766899928d1de57c1bec62f4415f8e18249b2fb4affce74f92b0dbc4`. Independent visual
  inspection shows a black transition backdrop with the centered “Leave Current Event?” modal and
  green check still present, not a visible Main Menu. OCR contained only a form-feed byte and the
  controller stopped at its Main Menu OCR guard. No further input, screenshot, or launch followed.

## Verdict and limits

This verifies that the guarded Yes input was issued after a fresh confirmation page, numeric focus
and pointer readback. It did **not** verify a visible Main Menu or live-lesson cleanup. The port log
then recorded `mem after leaving the session` and a `music:` entry naming `24hrs.mp3`; those log
lines are consistent with a transition but are not visual-page proof. The post-click teardown log and green check strongly support delivery of Yes; they do not establish
that Main Menu was selected. Independent source inspection found a concrete conditional gap: the
installed `CONFIRM_EXIT` Yes is `APP_BUTTON_BACKTOMAIN` with no Actions (`gtr2ui.mnu:15276–15319`),
while `game/main_menu.c:295–311` calls `leave_session()` for active non-championship play but
provides no subsequent navigation for that zero-action gizmo. `game/main_session.c:186–198`
unloads the race and stops an active lesson without changing the page; `game/nav.c` has no
implicit race-state page route. A focused test is needed before claiming this source path caused
the observed retained modal. Do not repeat this X11 sequence unchanged; the next useful discriminator is the
source-backed Yes/menu action route or a distinct bounded transition-observation method.

Before/after Driving School ini sentinel SHA-256 is unchanged at
`7925d3e9a9613a093e5eb4054b32aa39de910d2b03ba7e8046c3b4550b8de1e4`; the result file was absent.
The profile changed from SHA-256
`350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235` to
`3a184c7b03f304f97b8ee25115a09700eac5349df6f2bbd8840d322aa2a36083`. The only changed keys are
`CURNT/PRACT/QUICK Allowed Vehicles`. Grade persistence and score regression remain untested.

The runner returned 2 at the Main Menu OCR guard with empty `cleanup_issue`; wrapper cleanup
recorded runtime lock absent, display `:77` absent, and owned game PID absent. The run manifest
verified after cleanup. No retry occurred.
