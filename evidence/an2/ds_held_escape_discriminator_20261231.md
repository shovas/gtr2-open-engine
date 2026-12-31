# Driving School held Escape discriminator (2026-12-31)

## Scope and pins

One authorized port-only run tested a single measured physical Escape hold after the O13
terminal page, then one held `LEAVE TRACK` click. The run stopped at the confirmation-page OCR
guard; no Yes click or Main Menu transition was attempted. This is not an original-runtime or
full player-journey result.

The sealed private bundle is `../open-gtr2-evidence/an2_ds_held_escape_20261231.FxmfYD/`.
Its `RUN.SHA256SUMS` SHA-256 is
`f7bbc23f8f1fc7c65df21cbbe79842839736626ff51e365d64054027a0099d43`. It sealed 367 files
(4,690,467 bytes). The prepared run used source HEAD `3d5ef26caeb6b833e92865e32426d7dbf752acb1`,
build source `e2aaeed363d3fc52adb19b43eceaddd0db79ba32`, executable SHA-256
`c04ef8cc752e253023958d630b56804f6554cf885d2b05b5bd24635fde9fea13`, BUILD_INFO SHA-256
`064fe5d16ba6862d743958e29749d28c04c10c03d00c271b320563739029f020`, and menu SHA-256
`7824e7f9ad44e90505fafe81f5dd5eacd9426f0c3246a5f259066f64f0973e17`, with no game-code or build
change. The exact lesson input was `drivingschool=O13`; the run log identifies the port's terminal
verdict as FAIL.

## Observed sequence

- A fresh terminal screenshot was captured at `01:59:37.249915635 -0500`; its SHA-256 is
  `b9a54fe4af72fddcbf2dd01310d7b6bfa2ad9f3477ca46ce51346671f7105406`. The game log records
  `ds: verdict FAIL (71.55s vs 38.70s, tol 2.00s)` at about `01:59:34`.
- X11 focus readback was decimal `18874375`, accepted as expected window ID `0x1200007`.
  At the terminal edge 92,051 ms had elapsed, leaving 147,949 ms of the process budget.
- Exactly one Escape keydown was held for a measured 325 ms and released. The subsequent fresh
  screenshot at `01:59:42.138612000 -0500` visibly showed the Driving School monitor with
  `LEAVE TRACK`; SHA-256
  `497026f4aaf7d08d5d4dcf614459bf096c2b7690615e0a2adfd6f63fd8954d88`. This is a successful
  observed terminal-to-monitor edge for this port run.
- After a fresh numeric focus check and pointer readback at `(132,976)`, one held mouse press/release
  targeted `LEAVE TRACK` (about 89 ms between logged down/up calls; the helper phase log records
  the press/release timestamps). A new screenshot at `01:59:48.805519007 -0500` showed the
  current-event confirmation modal and its check-icon/Yes control. SHA-256:
  `d72be21ca14b4dd52334d8580bd84ccf87320fca963bfd8f80e3a352eefb62c3`.

## First unmet edge and limits

The controller required literal `yes` in OCR. The captured OCR was garbled and omitted that word,
so it failed closed with `CONFIRM_EXIT OCR guard failed; do not click Yes`. Independent visual
inspection confirmed the modal and check control were visible; this is a controller OCR false
negative, not evidence that the UI failed to open. No Yes input was sent and no Main Menu image or
transition was recorded. Therefore the confirmed scope ends at the visible confirmation prompt;
Yes/Main Menu completion, normal player journey, and cleanup-after-Yes remain untested.

The pre-run and post-run Driving School ini absent sentinels have the same SHA-256
`7925d3e9a9613a093e5eb4054b32aa39de910d2b03ba7e8046c3b4550b8de1e4`: no lesson file was
present. The profile changed from SHA-256
`350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235` to
`3a184c7b03f304f97b8ee25115a09700eac5349df6f2bbd8840d322aa2a36083`; the recorded diff changes
only `CURNT/PRACT/QUICK Allowed Vehicles`. Grade/result persistence and any score regression are
not tested by this run. The O13 FAIL is a port test-driver result, not a judgment about original
scoring semantics.

Cleanup report: runner and wrapper returned 2 at the deliberate OCR stop; `cleanup_issue` was
empty, the owned game/Xvfb/display and runtime lock were absent afterward, and the bundle contains
the sealed cleanup/process readbacks. No retry or additional input occurred.

## Reconsideration

A follow-up is justified only with a corrected, independently reviewed confirmation discriminator
that accepts the visibly rendered prompt without relying on the missing literal OCR token, while
preserving fresh-page, focus, clean-output, resource, timing and cleanup guards. Then one bounded
Yes attempt can test the next edge. Do not repeat the held Escape or leave-track steps absent a
new hypothesis; this run already observed both transitions.
