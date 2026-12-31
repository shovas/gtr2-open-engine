# AN2-DS-BACKTOMAIN-ROUTE — scripted parsed-menu result (2026-12-31)

## Scope and result

One authorized **port-only, scripted** sessiontest launch exercised the GTR2 parsed-menu assertions. It did not use a drive word, send physical input, capture a screenshot, or launch the original game. The required in-process state assertions all emitted PASS in the retained log. This is a useful scripted regression result for the current build; it does **not** demonstrate a player-visible Main Menu, a physical-input journey, or original-game parity.

The controller itself exited 2 at its final log-validation stage because it decoded the Windows log as UTF-8. The retained bytes contain 0xb0 at byte offset 38719, which is not valid UTF-8. Re-decoding that same immutable log as Windows-1252 and running the same validator offline passed all exact marker counts. The controller rejection behavior for scoped FAIL/hidden-or-absent markers was separately exercised by the offline negative fixtures in the PREPARE bundle. Record the two outcomes separately: **scripted sessiontest assertions: PASS from offline adjudication; controller: FAIL at encoding/validator boundary**. No second launch was made.

## Pins and route

- Repository HEAD: 1dfd558f7643cc553e0bdb45130fd3dd6f1bff9d; clean before launch.
- dist/rfpc/BUILD_INFO SHA-256: 735550459416f448d174b07c73099a718a3b685f1d62cdf0a702d687eb47cec8; it records source_commit=1dfd558f7643cc553e0bdb45130fd3dd6f1bff9d, dirty=false, and exe_matches_head=true.
- Executable SHA-256: ce00ba9c765c37d1de77b360e977abe9396d8687b6b91dbad732e8aeb4731a98.
- Installed menu, seed profile, options, and O13 lesson asset hashes are in the sealed bundle's pins.txt.
- Exact input lines: log, sessiontest, drivingschool=O13, testday, testpriv, opponents=0. No drive word was present.
- Command: bash ../open-gtr2-evidence/an2_ds_backtomain_route_20261231.8yj5dW/run_locked.sh.
- Preflight required the observed NVIDIA Vulkan renderer, O13 load, clean output census, free scratch reserve, and isolated display/prefix. At readiness the runner recorded unique visible window ID 0x1200007; it sent no input.

## Marker evidence

The CP1252-decoded raw log.txt has the required exact counts:

| Marker | Count |
|---|---:|
| sessiontest GTR2 parsed CONFIRM_EXIT zero-action Yes: PASS | 1 |
| sessiontest GTR2 retained zero-action confirmation: PASS | 1 |
| sessiontest GTR2 explicit BACKTOMAIN Release SUMMARY_MPLIST action dispatched: PASS | 1 |
| sessiontest GTR2 explicit action destination: PASS | 1 |
| sessiontest GTR2 confirmation main/branch0/no modal/no session/no lesson: PASS | 2 |
| sessiontest done | 1 |

No required-marker FAIL or sessiontest <n>: … hidden or absent line was present. The log's decoding exception is the first controller failure; there was no later input edge. The original immediate validator command was python3 sessiontest_validate.py "$WORK/run/log.txt" and raised UnicodeDecodeError: 'utf-8' codec can't decode byte 0xb0 in position 38719. Offline adjudication used the same validator over Path(...).read_bytes().decode('cp1252'); it returned True with scoped markers pass; unrelated driving-school verdicts are not part of this validator.

These markers are produced by the port's scripted test in game/main_menu_tests.c:1316–1329,1396–1460,1504. The code itself explains the scope:

- The first zero-action Yes assertion calls nav_open("CONFIRM_EXIT"), locates APP_BUTTON_BACKTOMAIN, and checks zero actions/modal state (1410–1418).
- The subsequent state checks assert PAGE_MAIN, branch 0, no modal, no race and no lesson (1421–1426).
- The retained step calls nav_open("CONFIRM_EXIT") **after** checking that the race is inactive (1430–1435); it opens a new confirmation in the test and does not prove that a popup persisted through session teardown.
- The explicit-action test calls nav_open("CLIENT TEAM SELECT"), verifies Release→Do_Page SUMMARY_MPLIST, then sets the test cursor/tap (1438–1460). This is a scripted action dispatch, not a user click.
- sessiontest done is emitted when the scripted sequence is exhausted (1504).

Thus the run verifies the port's current parsed-menu/sessiontest assertions and their log outcomes. It does not verify that the installed original GTR2 menu behaves the same, that a player can navigate the route, or that the visible rendered page was Main Menu.

## Profile, grade and cleanup

- Profile before: 52,806 bytes, SHA-256 350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235.
- Profile after: 51,888 bytes, SHA-256 3a184c7b03f304f97b8ee25115a09700eac5349df6f2bbd8840d322aa2a36083.
- Key-name comparison found changes only to CURNT Allowed Vehicles, PRACT Allowed Vehicles, and QUICK Allowed Vehicles. No values are reproduced here.
- drivingschool.ini was absent both before and after; therefore grade persistence was not tested.
- Runner result: runner_rc=2, stage=parsed-menu marker verification, stop_reason=parsed-menu sessiontest marker/count validation failed, cleanup_issue= (empty). The wrapper recorded runtime_lock=absent, display_77=absent, and owned game PID 272091 absent. Xvfb PID 272044 was absent after cleanup; the X lock for display :77 and display :77 were absent.
- RUN.SHA256SUMS verifies all 40 sealed run files (416,186 bytes); manifest SHA-256: f4d77e842c894d0fc32e3bcb6ee77891c9df12cc2306a6771bb54d1507bf8f30. Raw log SHA-256: cbc61f4b96107b511dff65a9340d11642274e52e1fe638a75bd0fbccea0d3f04.

The private bundle is ../open-gtr2-evidence/an2_ds_backtomain_route_20261231.8yj5dW/. Its PREPARE manifest was independently reviewed before the one launch. There was no retry, no code change, no original-game launch, and no mission/ledger update in this evidence pass. Future controllers should decode/copy the Windows log with a defined encoding or validate marker bytes safely. This scoped scripted result is adjudicated; do not rerun it unchanged.

## 2026-12-31 physical player-input follow-up

**Observed on the port, with the final page visually verified:** one guarded fresh O13 route was run against the pinned executable below. This is separate from the scripted parsed-menu markers above: the controller sent physical X11 input only after page/focus checks and captured a fresh screenshot after Yes. It does not establish original-GTR2 parity, lesson PASS/GOLD, saved-grade behavior, or re-entry.

### Pins and route

- Clean launch HEAD: `a165a0a1a9a3b17ec5bb8e386df02163ed4a8d86`; the only post-build tracked differences from source commit `1dfd558f7643cc553e0bdb45130fd3dd6f1bff9d` were `docs/MISSION.md`, this evidence note, and `progress/ledger.json`.
- `dist/rfpc/BUILD_INFO` SHA-256 `735550459416f448d174b07c73099a718a3b685f1d62cdf0a702d687eb47cec8`; it records clean source `1dfd558f7643cc553e0bdb45130fd3dd6f1bff9d` and `exe_matches_head=true`.
- Executable SHA-256: `ce00ba9c765c37d1de77b360e977abe9396d8687b6b91dbad732e8aeb4731a98`.
- Installed menu SHA-256: `7824e7f9ad44e90505fafe81f5dd5eacd9426f0c3246a5f259066f64f0973e17`; pinned profile, options and O13 `.ds`/`.txt`/`.dsi` hashes are in the private `pins.txt`.
- The autotest input was `log`, `drivingschool=O13`, `dsmode=attempt`, `dsfollow=3`, `testday testpriv`, `drive`, `opponents=0`. This is a test-driver O13 attempt followed by player-input exit controls, not an ordinary uninstrumented lesson.
- The sealed PREPARE manifest hash was `6e72914ee14f2810fa17db914c7411ead2bcff860cbe87d54a87d06993601598`. One run only; no retry, rebuild, or code edit.

### Observed route and limits

1. The run reached O13 terminal FAIL at 71.58 s against 38.70 s with 2.00 s tolerance. At 91.990 s elapsed, numeric X11 focus readback `18874375` matched window `0x1200007`; one Escape down/hold/up measured 325 ms. The next fresh capture showed the school monitor and LEAVE TRACK.
2. With focus and pointer readbacks, LEAVE TRACK at `(132,976)` was pressed and released once (about 94 ms between event timestamps). A fresh capture showed the current-event confirmation modal.
3. With another fresh focus/pointer readback, Yes at `(1056,512)` was pressed/released once (about 96 ms). The controller then waited 12.000 s before a fresh full-screen capture; capture timestamp was 03:25:00.458-05:00, after the 03:24:58 wait-complete event. The central crop (`1280x410+0+330`, Tesseract PSM 11) contained `SINGLE PLAYER` and `RACE WEEKEND`; both the crop OCR and independent visual inspection show the port Main Menu. There was no input after Yes.
4. After Yes, the port log emitted `mem after leaving the session` and later `mem 180 menu frames after leaving the session`. These corroborate session teardown/menu-loop progress; the fresh visible Main Menu is the page evidence. This run does not demonstrate a subsequent lesson or race re-entry.

### Profile, grade, cleanup and raw evidence

- The copied profile changed from 52,806 bytes / SHA-256 `350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235` to 51,888 bytes / SHA-256 `3a184c7b03f304f97b8ee25115a09700eac5349df6f2bbd8840d322aa2a36083`. Line-level comparison found changes only in the `CURNT Allowed Vehicles`, `PRACT Allowed Vehicles`, and `QUICK Allowed Vehicles` entries. `drivingschool.ini` was absent both before and after; no grade was persisted or evaluated here. Do not treat this FAIL attempt as score or grade parity evidence.
- Runner rc and wrapper rc were both 0; `cleanup_issue` was empty. The cleanup record says the owned game PID was stopped intentionally after Main Menu verification; the wrapper confirms the runtime lock, display `:77`, and owned game PID were absent afterward.
- Four full screenshots were captured: terminal SHA-256 `3fa12bb59b7a095ba50cd79eb4e95dfb3c4f5c3feb9e9b186d36a68e0dd728c9`, school monitor `497026f4aaf7d08d5d4dcf614459bf096c2b7690615e0a2adfd6f63fd8954d88`, confirmation `d72be21ca14b4dd52334d8580bd84ccf87320fca963bfd8f80e3a352eefb62c3`, and Main Menu `2cdad2150da27921637ad4f6492306b6743af8379dc7386e89a3414de0097e9b`. The Main Menu central crop SHA-256 is `2591ca0b3086bd4003e62ecae685d9309e90c0a0703bd043520f5cdc22db8fa7`; OCR SHA-256 `f2cbb2386acf265657e0dc1445634b9155c862e418665828eaadc59dfaf4b7cd`.
- The private bundle is `../open-gtr2-evidence/an2_ds_backtomain_physical_20261231.bkED4t/`. Its `RUN.SHA256SUMS` verifies all 401 listed files; manifest SHA-256 is `bbb1b545eae06e088baf2d5843897aa2cc90cec95b1d2d600f9cbccea4ff6ec3`; raw `log.txt` SHA-256 is `9cf8bd43bf81bca2aed2db771c774fcd4c99839e40311489038665863c1e4ba3`.

This closes the visible port route edge from a test-driver O13 terminal result through a physical Escape, LEAVE TRACK, Yes and back to the Main Menu. The separate test-only lifecycle cleanup was already evidenced; this run does **not** establish lesson-result persistence, complete player-driven grading/progression, full gameplay parity, or original-GTR2 comparison. The earlier scripted parsed-menu PASS remains a separate result and must not be conflated with this physical-input evidence.
