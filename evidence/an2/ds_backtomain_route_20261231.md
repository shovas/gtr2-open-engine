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
