# B8 TRAIN journey without a grade (2026-12-27)

## Result

The Windows x64 port completed stock `Basics - Acceleration - A1_Level 1` in `dsmode=train`
under Wine. The runtime emitted `ds: verdict TRAIN COMPLETE (13.98s)` and did not emit PASS,
GOLD, or FAIL. No `drivingschool.ini` was present in the run directory afterward. This is
port-side TRAIN completion/no-grade evidence only, not original GTR2 parity or human-input
quality evidence.

## Method

- Built with `scripts/build_pc_linux.sh --mode release --jobs 4 --nice 10 --ionice 3` and ran
  the Windows x64 executable from `dist/rfpc`.
- Test-only autotest words, in order: `log nopad`, `track=3Anderstorp`,
  `drivingschool=A1_Level_1`, `dsmode=train`, `dsfollow=3`, `race`, `drive`.
- Used the writable GTR2 test-install copy and existing Wine prefix on X display `:99`. The final
  run used a 640x480 window, `VSync=0`, and the same run directory as the prior timeout attempt so
  its shader cache was warm.
- The source change only permits the existing test follower to supply input in `DS_MODE_TRAIN`;
  normal TRAIN input remains unaffected because `g_test_follow_mode` must be enabled.

## Evidence and limits

The final journal showed the lesson loaded with `mode=2`, the test follower enabled as mode 3,
progress through samples 0, 2, 10, 21, 36, 53, and 71 of 90, then TRAIN COMPLETE. The command's
29-second host timeout ended the process after that verdict, so a clean shutdown was not observed.
Raw stdout is retained at
`../open-gtr2-evidence/ds_train_complete_20261227/ds_train_a1_20261227e-reuse.stdout`.

Several fresh-run attempts hit the same host time budget before course completion; reusing the
same run directory and its shader cache let the full route finish. A headless attempt did not
reach lesson loading because startup entered the missing-`UIData/UI.OSC` message path. No
proprietary game files were modified or copied into the repository.
