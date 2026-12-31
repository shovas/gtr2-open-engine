# Driving School clean player-exit observation (Card 72)

Status: **one authorized port launch completed; first post-terminal visible-page edge failed.** This is a partial player-input observation, not a completed exit journey or a demonstrated source defect. No retry was made.

## Pins, scope, and preflight

- Launch HEAD: `3d11e07cdf0806273d1c0a318b0681aa6c79dc39`; repository was clean before and after the run.
- The exact `e2aaeed` build-source → launch-HEAD diff had six documentation/evidence/ledger paths: `docs/MISSION.md`, `evidence/an2/ds_clean_output_preflight_20261231.md`, `evidence/an2/ds_focus_normalized_leave_20261231.md`, `evidence/an2/ds_terminal_held_leave_20261230.md`, `evidence/an2/ds_terminal_window_20261231.md`, and `progress/ledger.json`.
- Executable SHA-256: `c04ef8cc752e253023958d630b56804f6554cf885d2b05b5bd24635fde9fea13`; BUILD_INFO SHA-256: `064fe5d16ba6862d743958e29749d28c04c10c03d00c271b320563739029f020`; the pinned menu, input-enabled profile/options, and three O13 route-file hashes matched.
- The sealed private PREPARE manifest SHA-256 was `00cd98a10d757049fb8d25653ce327f01c52bd37e0c7e4f1c18480397ce070d2`. Its clean-output census reported 50 absent runtime destinations before lock acquisition.
- Fresh resource preflight passed: shared scratch had 7.61 GB free, compared with 5.54 GB required by the controller’s conservative copy-plus-1-GiB-reserve calculation. The runtime lock was absent, display `:77` was free, and no owned candidate game/Xvfb process was present.
- `nvidia-smi` identified the GTX 1060 6 GB with driver 580.196.11; `vulkaninfo --summary` listed NVIDIA Vulkan 1.4.312 and llvmpipe. During this run the port log independently reported `render: PC, Vulkan 1.4 (NVIDIA GeForce GTX 1060)`.
- Run scope was one private port launch, one O13 attempt, terminal wait ≤120 s after readiness, process cap 240 s, and no Escape unless at least 60 s remained. No source/build change or original-game launch occurred.

## Run and first failed edge

The controller recorded a clean census and `renderer/window/O13 loaded` at 01:34:46. The run loaded the O13 attempt and reached `ds: verdict FAIL (71.57s vs 38.70s, tol 2.00s)`. A fresh terminal screenshot was captured at 01:36:14.922.

Before Escape, `getwindowfocus` returned the raw decimal value `18874375`; the numeric checker accepted it as equal to expected hex `0x1200007`. The controller recorded 91,934 ms elapsed since process start, leaving 148,066 ms before the 240-second process cap, then sent exactly one Escape at 01:36:14.994.

The new `school_monitor.png`, captured at 01:36:19.775, visibly still shows the cockpit and red O13 FAIL overlay, not a visible `MONITOR_SCHOOL` page. Its OCR contains the O13 attempt title but no LEAVE TRACK; the controller stopped at `MONITOR_SCHOOL LEAVE TRACK OCR guard failed`. Therefore it sent no LEAVE TRACK click or confirmation Yes. `held_events.txt`, `confirm_exit.png`, and `main_menu.png` are absent.

The log contains `nav: MONITORPAGE is not in this menu: opened MONITOR_SCHOOL` at line 189, before the terminal verdict at line 975. That earlier line is not evidence that the post-terminal Escape produced a visible monitor page. The cause of the observed mismatch remains unknown: the focus check and Escape invocation are recorded, but the captured page did not satisfy the required visible-page guard. Do not infer that input was accepted by the game or that the navigation code itself is defective.

The DrivingSchool state file was absent both before and after (the before/after absent sentinels have the same SHA-256). The copied profile changed only its `CURNT`, `PRACT`, and `QUICK` Allowed Vehicles entries; no grade record was available, so score persistence and grade regression are untested.

## Cleanup and retained evidence

The runner stopped with rc=2 at the school-monitor screenshot/OCR stage and `cleanup_issue` was empty. `runtime.lock` was absent afterward; display `:77` and its lock were absent; the owned game PID was absent; no candidate game/Xvfb process remained.

The private current-run bundle is `../open-gtr2-evidence/an2_ds_clean_player_exit_20261231.pbYzlQ`. `RUN.SHA256SUMS` verifies 321 files totaling 3,481,269 bytes; manifest SHA-256 is `5c5037e5df83f4965890756ca44ce47f931227afe4d10e7de7f0fc8f1b3b1acf`. The fresh terminal screenshot SHA-256 is `3bfc70572eed130329c419b2f8bd8c99124f620d0a912789d1ee56ccae13f0f4`; the post-Escape school-monitor screenshot SHA-256 is `bc987d31a6479fb9104740a8ad03e6f2d58582b17f9774b92f2e8a24d27b7f9c`. The raw focus output and checker result are preserved in the private bundle.

Card 72’s full acceptance is not met. Its first failed edge is the absence of a visible school monitor after the guarded Escape; the single-run allowance is consumed. Do not repeat this route with only parameter changes. Further work requires a materially different source-backed method or a separate replan; no engine implementation conclusion follows from this run.
