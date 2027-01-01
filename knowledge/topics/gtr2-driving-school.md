# GTR2 Driving School lessons (B8)

Status: **PART, experimental and incomplete**. The port parses stock lessons, has earned and
persisted a PASS through a test-driver ATTEMPT, and has exercised completed FAIL/non-downgrade
paths. Original score parity, earned GOLD, and a complete player-facing journey remain open. Do
not claim Driving School support as a finished player mode.

## 2027-01-01 initial scan recovery

Synthetic actual-launch/selector seams show missing/ambiguous content can retain prior selections while requesting a load; profile/settings effects begin before selection. A test-only exact/unique preflight is not an established identity or rollback policy. See `evidence/an2/ds_launch_selection_model_20270101.md`.

Lesson-supplied final TrackName/CarFile overrides are checked against their destination byte limits before category fallback; later short or empty keys reset the check. Synthetic host evidence does not establish content selection or original parity. See `evidence/an2/ds_lesson_metadata_bounds_20270101.md`.

Per-entry markers now reject use of clipped category Track/Car defaults after lesson parsing, without rejecting independent nonempty overrides. Whole entries carry the flags through sorting; host fixtures do not establish external ABI or original behavior. See `evidence/an2/ds_descriptor_default_guard_20270101.md`.

Category Track/Car defaults can clip; individual lesson overrides may make those defaults irrelevant. A single-entry synthetic candidate tests per-field rejection only when a clipped fallback is used; per-entry ownership across sorting and original policy remain unresolved. See `evidence/an2/ds_descriptor_default_model_20270101.md`.

Category filters exceeding 31 bytes after parser trimming are rejected if they are the last recognized filter; host fixtures demonstrate the prior clipped-prefix misassignment. See `evidence/an2/ds_descriptor_filter_bounds_20270101.md`.

Discovery checks representability of category and lesson stems, required paths and progress titles before lookup or publication; optional description overflow falls back or stays empty. Exact-fit and prefix-decoy results use synthetic host I/O, not stock or live evidence. See `evidence/an2/ds_discovery_bounds_20270101.md`.

The scanner retries reported root-resolution or first directory-open failures after a later mod generation in a production-body host fixture. A successfully opened empty or partial scan stays cached; same-generation recovery, arbitrary physical edits and live VFS behavior remain unverified. See `evidence/an2/ds_initial_scan_generation_retry_20270101.md`.

## 2026-12-31 unrecognized progress fragments

A host fixture reproduced discarded nonblank no-`=` or no-comma fragments on a later save. The loader now marks that cache unsafe while still reading later valid rows; blank lines remain benign. Comment-like text with both delimiters can still be treated as a row, and input-open failures remain ambiguous. See `evidence/an2/ds_progress_unrecognized_guard_20261231.md`; live behavior remains unverified.

## 2026-12-31 custom progress-title delimiter

The progress writer appends numeric grade/time after the final `=`; the loader now uses that delimiter so engine-written custom lesson titles containing `=` round-trip in a synthetic writer/fresh-cache fixture. Some malformed hand-edited rows change interpretation; no stock or live failure was established. See `evidence/an2/ds_progress_equals_title_20261231.md`.

## 2026-12-31 progress capacity guard

A production-body host fixture reproduces omitted tail data when a loaded progress file exceeds the cache capacity. The loader now suppresses saves after observing any extra line, including blank or malformed lines; exact-capacity EOF remains eligible. This is synthetic evidence, not live persistence or original parity. An input-open failure remains ambiguous, and below-cap malformed or clipped content remains outside the guard. See `evidence/an2/ds_progress_capacity_guard_20261231.md`.

## 2026-12-30 school monitor routing and input boundary

**Source/build observed, player return untested:** `game/nav.c` now resolves a GTR2 `MONITORPAGE` request to the installed `MONITOR_SCHOOL` when `ds_current()` is active, before the generic `MONITOR_SINGLE` fallback; RF1 menus with a real `MONITORPAGE` and multiplayer keep their previous paths. `game/main_session.c` now calls `ds_stop()` after `race_unload()` when a lesson is active. `ds_stop()` clears live lesson/status/follower state but does not erase the saved `drivingschool.ini` result or selected row; `ds_prog_record()` runs at terminal classification. The Windows-target release build passed. One rebuilt-port run on NVIDIA Vulkan logged `MONITORPAGE`→`MONITOR_SCHOOL` at session entry and displayed O13 terminal FAIL. Its test input included `log nopad`, which `game/main.c:775,814,816` uses to discard keyboard input while driving, so two actual X11 Escape actions could not test return. No grade was earned in that run. Preserve the distinction between executed fallback, source-backed leave cleanup, and unverified player exit. Evidence: `evidence/an2/ds_monitor_route_cleanup_20261230.md` and its 26-file private bundle.

## 2026-12-30 player Escape to school monitor

**Tested in the rebuilt port:** A fresh O13 attempt without the `nopad` test word reached a terminal FAIL (71.57 s versus 38.70 s). After X11 focus on the unique game window, one real Escape changed the car view to a visible `MONITOR_SCHOOL`: the selected O13 row, “Not completed”, lesson text, LEAVE TRACK, DRIVE, ATTEMPT, TRAIN and OBSERVE rendered. This validates player-controlled car→school monitor return for a failed lesson; it does not validate a saved PASS/GOLD, original scoring parity or full journey. A single immediate mouse click highlighted LEAVE TRACK but did not open `CONFIRM_EXIT`, so the first release edge remains unverified. The installed button uses `Release→Do_Page CONFIRM_EXIT` and the port samples one mouse event per frame (`game/main_menu.c:356–363,553–582`; `game/menumouse.c:18–38`); a frame-visible down/80 ms/up pulse is the next discriminator, not a demonstrated fix. Evidence: `evidence/an2/ds_input_enabled_return_20261230.md` and its 28-file private bundle.

A later fresh attempt at an earlier active-lesson time did **not** reproduce card33's Escape: after focus and one short X11 key tap, two screenshots remained in the moving car. The test seed had no `nopad`; source does not show the test follower masking UI keys. No LEAVE TRACK pulse was sent. Do not infer that the monitor route regressed or that the follower caused the missed input; require a distinct input-delivery observation before another live trial. Evidence: `evidence/an2/ds_leave_release_protocol_20261230.md`.

## 2026-12-31 terminal input boundary

**Observed port results:** three bounded attempts after card33 stopped before the planned player exit input: card68's controller timed out at O13 index 274/303 before terminal; card69 reached terminal FAIL at 71.60 s but compared decimal `getwindowfocus` to hexadecimal `0x1200007` as raw strings; card70 reached terminal FAIL at 71.55 s but a cloned old `terminal.png` blocked its new screenshot. A separate offline card71 preflight now inventories 50 controller output destinations and rejects stale output before launching. Card72's fresh run reached terminal FAIL at 71.57 s, confirmed X11 focus `18874375 == 0x1200007`, and sent one `xdotool key --clearmodifiers Escape`. The fresh image 4.78 s later still showed the moving cockpit and FAIL overlay; no LEAVE TRACK or Yes input occurred. All four runs preserved owned cleanup and did not demonstrate a game-code defect. See `evidence/an2/ds_terminal_held_leave_20261230.md`, `evidence/an2/ds_terminal_window_20261231.md`, `evidence/an2/ds_focus_normalized_leave_20261231.md`, `evidence/an2/ds_clean_output_preflight_20261231.md`, and `evidence/an2/ds_clean_player_exit_20261231.md`.

## 2026-12-31 held Escape and leave-track follow-up

**Tested in one fresh port run:** O13 reached terminal FAIL (71.55 s vs 38.70 s, 2.00 s tolerance). After the numeric X11 focus check accepted decimal `18874375` as `0x1200007`, one unwindowed `xdotool keydown Escape` / measured hold / `keyup Escape` waveform held for 325 ms. A fresh screenshot and OCR then showed the visible school monitor, challenge list and LEAVE TRACK. One focus/pointer-guarded LEAVE TRACK press/release (about 89 ms between xdotool mousedown/mouseup log timestamps) produced a fresh screenshot visibly showing the “Leave Current Event?” confirmation and check icon. This confirms those two visible navigation edges in this run; it does not establish why the earlier short Escape remained in the cockpit.

The controller stopped before Yes because its confirmation OCR required literal text `yes`, which the prompt's check-icon image did not expose to OCR. No Yes input or Main Menu screenshot occurred. The raw/OCR discrepancy is a controller guard false negative, not evidence that LEAVE TRACK failed. `drivingschool.ini` was absent before and after; the copied profile changed only `CURNT`, `PRACT`, and `QUICK` Allowed Vehicles entries, so grade persistence and score regression are untested. No source change or original-GTR2 result follows. Evidence: `evidence/an2/ds_held_escape_discriminator_20261231.md` and the private bundle referenced there.

**Source-backed uncertainty:** `platforms/pc/src/platform/plat_pc_input.c:827–841` samples the keyboard only while its SDL focus gates hold, then `game/uikeys.c:61–100` queues a down transition; `game/main_menu.c:649–663` maps Escape to `GK_ESCAPE`, and `game/main.c:995–1022` requests race exit. The X11 focus readbacks prove neither SDL's internal focus state nor a sampled DIK1 transition. `git diff e355567..e2aaeed -- game platforms scripts` changes only replay-probe files/tests, so a regression in these input files is unsupported. The installed xdotool is 3.20211022.1; [upstream `cmd_key.c`](https://github.com/jordansissel/xdotool/blob/main/cmd_key.c) initializes `key_delay` to 12,000 µs, but the local key-down interval was not measured. Card72 logged roughly 72 rendered frames per 5 s and its short key did not change the visible cockpit; Card73's 325 ms held waveform did reach the school monitor, then the held LEAVE TRACK click reached the visible confirmation. That contrast supports but does not prove a pulse-duration explanation; internal SDL/DI sampling remains unobserved. `window.txt key 1 N` bypasses X11/DirectInput and cannot prove player input delivery. Existing `padwatch` observes pad/aggregate state, not the DIK1 → `GK_ESCAPE` edge.

## 2026-12-31 confirmation Yes transition

**Observed port input, final page unverified:** Card74 reused the same pinned O13 terminal FAIL route. A 326 ms held Escape again reached the school monitor; one focus/pointer-guarded LEAVE TRACK press/release opened the fresh `CONFIRM_EXIT` modal. The revised normalized OCR guard accepted contiguous ordered `leave current event` tokens from the modal crop and rejected the school-monitor control offline. After numeric focus and pointer readback, one 80 ms-targeted Yes click at `(1056,512)` was sent. The full screenshot captured 2.18 s later still showed the centered confirmation modal against a black transition backdrop; its Main Menu crop OCR was empty and the controller stopped at that guard. The port log then recorded `mem after leaving the session` and a `music:` entry for `24hrs.mp3`, which is consistent with a transition but does not prove a visible Main Menu or clean lesson teardown. The post-click teardown log and green check strongly support Yes delivery, but do not establish a visible Main Menu. Independent source review found a likely port gap: installed `gtr2ui.mnu:15276–15319` gives `CONFIRM_EXIT` Yes the `APP_BUTTON_BACKTOMAIN` kind with no Actions; `game/main_menu.c:295–311,563–582` calls `leave_session()` on a valid release, then has no zero-action non-championship page fallback. `game/main_session.c:186–198` unloads the race and stops an active lesson without navigation; `game/nav.c` has no implicit race-state page route. This is conditional on the handler path until a focused parsed-menu test proves it. Do not repeat the same runtime click sequence without that test/fix. The result file remained absent, and the profile changed only `CURNT/PRACT/QUICK Allowed Vehicles`; grade persistence and score regression are untested. Evidence: `evidence/an2/ds_confirm_yes_journey_20261231.md` and its private bundle.

## 2026-12-31 physical return to Main Menu

**Observed on the port:** one guarded O13 test-driver ATTEMPT reached terminal FAIL (71.58 s versus 38.70 s). After numeric focus readback, one Escape hold measured 325 ms and a fresh screenshot showed the school monitor. A focus/pointer-guarded held LEAVE TRACK press/release opened the visible current-event confirmation; another guarded held click sent Yes. After a 12.000 s wait, a fresh full-screen capture and its central crop visibly and OCR-read `SINGLE PLAYER` and `RACE WEEKEND` on the port Main Menu. The port log also emitted `mem after leaving the session` and `mem 180 menu frames after leaving the session`. This verifies the port's visible route from a test-driver terminal result through Main Menu, not original parity, ordinary uninstrumented gameplay, re-entry or lesson-result persistence.

The profile changed only `CURNT/PRACT/QUICK Allowed Vehicles` entries. `drivingschool.ini` was absent before and after; the O13 FAIL did not test PASS/GOLD persistence. Keep this physical-input page evidence distinct from the scripted parsed-menu assertions above. Screenshots, OCR, raw log, focused input events, cleanup and manifests are recorded in `evidence/an2/ds_backtomain_route_20261231.md` and `../open-gtr2-evidence/an2_ds_backtomain_physical_20261231.bkED4t/`.

## Source map

- Original read-only corpus: `../isimotor/GTR2Steam/GameData/DrivingSchool/` (`.dst` category
  descriptors and `.ds` lesson samples).
- Port implementation: `game/drivingschool.c`, `game/drivingschool.h`; UI/session wiring:
  `game/main_drive.c`, `game/main_autotest_read.c`, `game/hud.c`.
- Existing test-only lap driver: `game/inputtest.c:664–804` (`padline_drive()`); see
  `knowledge/topics/autotest-log-forensics.md` and `docs/PORTING_PC.md` §55. It is not a lesson
  controller.
- Current work plan: `docs/MISSION.md` B8 and `docs/WORKER_UNBLOCK_BLUEPRINTS.md` B8.

## Verified behavior

- **2026-12-28, `AN2-DS-LIFECYCLE` (tested):** a test-only phase transition now uses the
  existing menu navigation actions after a Driving School ATTEMPT reaches a terminal verdict.
  One source-built PC executable under Wine/Vulkan cleared the lesson controller, transitioned
  through monitor and Main Menu, then ran Practice, Qualifying, Warmup and Race Weekend. The Race
  logged `session: Race begins`, `journey: driving session kind 7`, and `perf drive`, then exited
  with status 0. No `ds:` or `dsfollow:` records followed the cleanup marker; this is the port-side
  session-cleanup result, not original scoring parity. The attempt's terminal score was FAIL and
  is irrelevant to this lifecycle check. Full acceptance summary and exact invocation:
  [`evidence/an2/ds_lifecycle_race_reentry_20261228.md`](../../evidence/an2/ds_lifecycle_race_reentry_20261228.md).

- **2026-12-28, combined-word runtime discriminator (invalid for source acceptance):** launched
  one Wine/Xvfb process with `drivingschool=A1_Level 1`, `dsmode=attempt`, `dsfollow=3`,
  `race drive gtr2nav journey`, and `quitafter=60`. The run log shows `navtest` entering
  `SUMMARY_GRANDPRIX`, then `journey: driving session kind 1` and `perf drive`; it contains no
  `ds:` or lesson-verdict marker. The executable identifies itself as `rfpc 0.8.1 (62b1f43)`,
  while the tested source HEAD was `3199e38`, so this run cannot determine current-source behavior
  or count toward lifecycle acceptance. It does confirm that the combined startup words do not
  provide valid evidence here. Next discriminator: implement the assigned test-only phase switch,
  rebuild from the current source revision, and rerun with isolated per-phase logs. Raw local log:
  `dist/rfpc/run/ds_lifecycle_probe.gzf3Yr/log.txt` (temporary run output; not durable evidence).

- Corpus audit: 20 `.dst` categories and 142 `.ds` lessons matched once; sample times are
  monotonic and the expected pose/velocity/pedal fields parse. Evidence:
  `evidence/an2/ds_b8_runtime_validation_20261225.md`.
- Port Brno ATTEMPT initializes the first recorded pose/speed, displays feedback, and uses the
  simulation clock. Original UI shows the Brno Sector 1 pass rule (≤1 s behind instructor),
  TRAIN's timed cockpit countdown, and ATTEMPT's `Hold down Accelerator` cue.
- Original OBSERVE is **not verified**. Several navigations did not confirm the challenge-list
  page before further input; a blue-line cockpit screenshot is not attributed to OBSERVE.
  Pause-menu Return to Garage also did not respond in the ATTEMPT probe. Evidence:
  `evidence/an2/ds_b8_original_ui_observations_20261225.md`.
- A corrected original launcher now verifies the actual menu by OCR. XTest selection, one
  `keybd_event` Return, one `mouse_event` click, and one VK-neutral `SendInput` Enter scancode
  (`wVk=0`, scan `0x1c`) each failed to establish a page transition. Do not repeat those input
  cycles; scoring and original OBSERVE remain gated on a visible school-page/challenge-list
  transition. Evidence: `evidence/an2/ds_original_score_probe_20261227.md`.

## Controller experiments and limits

- Target geometry from source `839872d` showed target-long > 0 through the turn. The 22→14 m
  lookahead change improved tracking, but prior Porsche runs are not valid B8 pace evidence:
  `autotest.txt veh=03064_NGT_PORSCHE_GT3.car` overrode the lesson-selected Saleen.
- Two engine/test defects were fixed on 2026-12-26: missing MSVC C99 math prototypes caused
  `rintf`-based setting/gear parsing to collapse, and standing-start clutch hold was incorrectly
  applied to the rolling lesson pose. RF1 and GTR2 quick regression smokes pass after these fixes.
- Correct-car evidence (`veh=` omitted; loaded `04005_GT_SALEEN_S7R.CAR`) matches instructor
  straight pace (68.07 vs 68.5 m/s at idx=101). At a 12 m/s² cap the follower completes with no
  spin/stall, max lateral error 2.35 m, but fails at 28.85 s vs 26.22 s; corner/braking adds
  2.02 s while opening straight adds 0.21 s. At 18 m/s² it overshoots T1 and stalls at idx=181.
  This brackets a follower-stable point and an unstable point; it does not prove a 1.83 g vehicle
  limit because controller lag remains possible. Evidence: `evidence/an2/ds_b8_follower_experiment_20261225.md`.
- Correct-car follower follow-up (2026-12-26): cap 15 + curvature feedforward completed at 27.77 s with 20°C tire starts. A controlled lesson-scoped `TiresSurfaceTemp=90` port arm improved grip (peak summed wheel lateral force +9.3%), reduced max line error to 1.65 m, and finished at 27.57 s. This confirms a port-side thermal effect but leaves 0.35 s beyond the 27.22 s pass boundary; original GTR2 application of the field is still unverified.
- Warm cap 18 drifted wide with observed acceleration around 17.26 m/s². This is a follower/profile failure under that demand, not proof of a hard physical tire ceiling. The 55%-speed mode-2 control timed out partway, so it does not establish full-course tracking capability.
- **Slice 2 implementation/runtime evidence (`7da2bc7`, `4367de4`, `049f1e5`, `a5e7616`):** parses and applies goal offsets, live relative-time display, track-impact checks, OBSERVE sample playback, cues, and HUD/radar. `shotat=` confirms Brno T1 radar orientation and feedback. Brno OBSERVE playback completes at 26.22 s; A1 Level 1 completes at 13.95 vs 13.93 s. A TRAIN run drifted out without a false FAIL. O11 confirms `GhostRelativeTime=+0.300` in live delta. These are port behavior checks, not original OBSERVE/player parity.
- **New score/progression implementation, still incomplete as a player feature:** source has a `GOLD`/`PASS`/`FAIL` classifier with a 5/5 deterministic boundary matrix, lesson-list `[G]`/`[P]` labels, and per-lesson best grade/time storage (`d0c6994`, `9588cc8`). `plat_rename()` replaced the prior remove-then-rename sequence (`bc12a08`), and a recorded two-process test covers FAIL non-downgrade, PASS reload, fastest-time retention and GOLD upgrade (`d576f3c`). The first actual ATTEMPT completion-to-save-to-fresh-UI path now earns A1 Level 1 PASS at 14.83 s with the test-only `dsfollow=3` input driver (`1d9f7c6`, `81761d9`). This validates the engine's ATTEMPT result path, not human driving quality or original score semantics. Brno remains a full-course FAIL (27.57 vs 26.22 s, tolerance 1.00); no earned GOLD or completed runtime FAIL-after-PASS is evidenced. No aggregate gear/unlock flow is evidenced.
- **Score semantics still open (142/142 corpus rule discovered 2026-12-27):** cross-tabulating all 142 `.ds`/`.txt` pairs yields an exact **142/142 (0 mismatch)** partition: when `GhostRelativeTime == 0.0` (101 lessons), `Pass` is `<= ref + tol` and `Gold` is `< ref`; when `GhostRelativeTime != 0.0` (41 lessons: 33 with `-0.000001` sentinel, `A1_Level 3` with `-0.1001`, and `O11..O17` with `+0.3`/`+0.5`), `Pass` is *"Beat the instructor"* (`<= ref`) and `Gold` is *"by `LineTimeTolerance` seconds"* (`< ref - tol`). The `-0.000001` float sentinel appears to toggle hard/beat-the-ghost scoring. `ds_classify_attempt()` has **not** been changed yet pending original GTR2 runtime verification (per `docs/MISSION.md` `2026-12-26q`).
- **Collision and mode guard evidence (`621b549`, `19d9dbc`, `ca73446`):** `DisableObserve=1` on O11 is refused by `ds_start()` through the direct OBSERVE request; ATTEMPT and TRAIN still start. Per-kind peak accumulators pass a 3/3 component test (independent simultaneous kinds, clear-on-read, stale clear). A live Brno wall contact records `PHYS_REC_TRACK=3932 N s` and trips the 3500 N s threshold; the clean follower has no false impact verdict and retains its prior 27.57 s score. Imola probes confirm kind-2 object contacts (12 N s in an ordinary race and 8 N s in a stock ATTEMPT); neither reached the lesson's 3500 N s object threshold. A controlled `carprobe` on Imola placed the player 2 m ahead of AI 0 and observed kind-1 (`PHYS_REC_CAR`) impacts (-909 N s, then -111 N s from the signed latest-impact accessor). Exact pose was too transient and produced track-kind impacts only; the 2 m-ahead placement made the moving AI contact reproducible. This establishes live car-kind classification, not accumulator exclusion or mixed-contact retention. Imola `Barrier01` has `CollTarget=True` and `HATTarget=False`, making it an immovable-contact candidate, but those flags do not establish its runtime terrain pointer or impact kind. The named-instance origin `(0,0,0)` was not useful. An all-vertex transformed AABB covered `(-118.203,-28.453,329.149)` to `(306.421,-24.952,410.526)`; placing at its center produced no impact. Transformed face approaches at Barrier01, Barrier08A and hidden collision-only Barrier30 all produced fresh kind-3 (`PHYS_REC_TRACK`) impacts. A corrected 857-row Imola collision-material census found no unmapped or dry-zero terrain; the installed GTR2 has no TDF and uses the name-classified fallback. No live immovable classification is established. Collision source tracing shows kind 4 is the residual static-track case with absent or dry-nonpositive `q->ter`; cars and free objects are separately tagged. The installed no-TDF fallback gives observed positive-dry mappings, and Imola has no surveyed candidate. Continue the mixed-contact accumulator sequence, then find an owned track/material with a dry-zero or unmapped collision terrain. See `evidence/an2/ds_b8_follower_experiment_20261225.md` sections 12–22.
- **Persisted-grade UI fixture (`703fa13`, `61cefd5`):** a fresh `MONITOR_SCHOOL` process with a pre-seeded PASS/14.50 s record renders `[P 14.50s]` in the lesson list and `Status: PASS` / `Best Time: 14.50s` in the detail pane. This proves stored-state UI readback and fixed a CRLF parsing leak of raw font tokens. It does not prove the game earned or wrote that grade through ATTEMPT. The same screenshot shows static `Challenges Completed: 0 / 7` and Gold Gear `0`; their original counting unit/rules are unresolved and must be identified before wiring.
- **Earned result retention across circuits (`874e1ef`):** B1 Level 1 at Magny-Cours earned PASS at 19.267 s vs 17.78 s with 2.00 s tolerance. A subsequent completed track-impact FAIL at 5366 N s left the stored PASS/time and original file timestamp unchanged. This proves an impact FAIL does not downgrade an earned PASS, not the time-based fail path or original collision semantics. The A1 Level 7 wet run tracked to +0.12 s at 8.05 s before spinning out; no verdict was reached, so this is an inconclusive follower-control run and not a wet-grip parity result.
- **O13 known-margin ATTEMPT (2026-12-27):** stock O13 loaded `rel=+0.500`, `tol=2.00s`; the existing test-only `dsfollow=3` completed at 39.133 s vs the 38.70 s reference and the current port classifier saved PASS. This is 0.433 s slower than the reference, so it did not earn GOLD. The 142/142 description-derived hypothesis predicts a different original rule for nonzero offsets, but original GTR2 runtime validation is still blocked; do not treat this port run as parity evidence or change the classifier. Evidence: `evidence/an2/ds_b8_follower_experiment_20261225.md` and `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_o13_gold_attempt_20261227/`.
- **Time-based FAIL and near-GOLD (`09c29c6`, `5b3e63d`; updated 2026-12-27):** B1 Level 2 completed at 19.27 s vs 17.78 s with 1.00 s tolerance, emitted a time FAIL, and did not create/overwrite the existing B1 Level 1 PASS record. This is a port-side tolerance contrast, not original scoring parity. A test-only first-gear hold improved A1 Level 1 from 14.83 to 14.03 s; a follow-up full-throttle floor when the follower is at least 1.5 m/s behind target improved it to **13.967 s**, still PASS and 0.037 s slower than the 13.93 s GOLD boundary. The run saved `1,13.967`; a fresh process on the same run directory rendered `[P 13.97s]`, `Status: PASS`, `Best Time: 13.97s`, category total `1 / 7`, Gold Gear `0`, then exited cleanly. This confirms faster-PASS persistence/readback, not GOLD. The host timeout ended the attempt process before clean `quitafter` shutdown. This was the one concrete single-variable probe; stop follower tuning here and keep earned GOLD/post-GOLD retention open. No production physics defect was demonstrated. Details: `evidence/an2/ds_b8_follower_experiment_20261225.md` §7.
- **First earned grade and UI reload (`1d9f7c6`, `81761d9`):** A1 Level 1 starts in neutral (`Gear=(0)`). `dsfollow=1` stayed neutral; the earlier `dsfollow=3` hardcoded speed-to-gear schedule started in second and bounced at 36.15 m/s. The revised **test-only** `dsfollow=3` selects first gear and upshifts at 93% of the loaded rev limit. It completed the real ATTEMPT evaluator at 14.83 s against 13.93 s with 2.00 s tolerance, wrote grade 1 / best time 14.833 s to the per-lesson file, then a fresh process on the same run directory showed PASS/14.83 s in both list and details. This is the first completed ATTEMPT→classification→save→reload→UI sequence. The earlier `dsfollow=2` attempt stayed in neutral without a verdict and is not a FAIL result.
- **Corpus-backed fields:** `SuggestedStats=1` is present in 99/142 lessons and is parsed/logged without a consumer. `MaxGhostCollisionImpulse=3500` occurs in 7 lessons (O11–O17), all `DisableObserve=1`, but is parsed/logged without enforcement; identify the ghost collision source before claiming support. Per-kind accumulation avoids the single strongest recent `phys_last_impact()` record masking a smaller track hit, but `MaxTrackCollisionImpulse` parity remains unverified: determine whether original GTR2 applies it to track only or also objects/immovable contacts.
- **Mixed runtime accumulator sequence (2026-12-27):** a test-only Imola race with one AI recorded `car=10463` and `track=4310 N s` at t=5.50 s, after a reported player/AI contact. The test then placed the player at a normal-guided approach to hidden collidable `Barrier30`; at t=9.00 s it read `car=0`, `object=0`, and `track=16960 N s`. The first phase's car maximum exceeded the 3500 N s lesson threshold; the later track maximum remained independently visible after the car accumulator's clear/read. This verifies port-side mixed-kind accumulation with a race harness, not a Driving School verdict or original-engine semantics. The previous 2 m placement peaked at only 3385 N s in its extended run; reducing the test-only offset to 1 m produced a clear above-threshold car maximum. Exact evidence and run: `evidence/an2/ds_b8_follower_experiment_20261225.md` §23 and `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-mixprobe-near.2tdsnr/stdout.txt`.
- **Remaining player journeys:** selector normalization now targets exact A1 Level 3; A1 Level 3 and O13 metadata are logged at runtime, but final score semantics are not tested. Capture original Brno faster-than-instructor, within-tolerance, and outside-tolerance outcomes, then test whether nonzero `GhostRelativeTime` affects final scoring or only the live display. A1 and B1 now prove earned PASS/readback, and B1 proves completed impact and time FAIL do not downgrade it. Next earn GOLD through ATTEMPT, then test a slower PASS, a completed FAIL, and a FAIL after GOLD to verify grade/time retention. The test-only follower is valid for exercising engine classification and persistence but proves nothing about human control quality. Resolve original category totals/Gold Gear semantics with a discriminating fail/PASS/GOLD sequence before wiring counters; derive them from canonical lesson records once the rule is known. **Persistence identity audit (2026-12-27):** the generated `category - lesson stem` title key has 142 case-folded unique values for 142 stock lessons (longest 61 bytes in the 128-byte field); no stock collision motivates a stable-ID migration. Renames, category moves, and custom lessons remain untested. The DS→monitor→Main Menu→normal Race Weekend cleanup phase is now tested in one process; its exact log evidence is recorded above. Positively identify the original OBSERVE challenge page before comparing its actor/ghost, camera, guides, controls/audio, duration and return; port `ds_observe_step()` repositions the player car. Keep Row 13 PART until a complete original-comparable player journey and visible progression are evidenced.
The classical Pure Pursuit report describes the lookahead tradeoff and notes that its geometric
tracker does not model actuator capability ([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
The lesson mode stays experimental until an original-comparable player ATTEMPT produces a
validated result and returns to the UI.

## Persistence file review (2026-12-27)

Source review of `game/drivingschool.c:439–481` confirms that `ds_prog_load()` reads only
`drivingschool.ini`, not its `.tmp` sibling. `ds_prog_save()` checks `fclose()` and the result of
`plat_rename()`, removing the temp file on either reported failure without explicitly deleting the
destination first. The Windows PC implementation at `platforms/pc/src/platform/plat_pc_fs.c:476`
uses `MoveFileExW` with replace-existing and copy-allowed flags. This does not prove that a failed
replacement preserves the old destination on every supported filesystem; no failure was injected.
The successful two-process persistence fixture ran the Windows PC executable under Wine. No
power-loss or filesystem-crash guarantee is claimed, and no separate POSIX PC implementation was
found in this source path. Full evidence and limits: `evidence/an2/ds_b8_follower_experiment_20261225.md` §25.

## Immovable collision candidate audit (2026-12-27)

`game/physics_collision.c` assigns `PHYS_REC_TRACK` to a static track impact when its terrain
pointer has positive `dry`; absent or nonpositive-dry terrain falls through to
`PHYS_REC_IMMOVABLE`. Rival cars and free objects have separate classifications. The installed
GTR2 `GameData/Locations` inventory has 34 GDB files, no TDF files, and no TDF declarations in
GDB/TRK/SCN files. Its no-TDF fallback in `game/track_gdb.c` maps every material name, including
unknown/empty names, to four positive-dry terrain entries. So the stock-location static audit did
not identify a candidate for live kind-4 contact. This is limited to the inspected location tree;
it does not prove the residual branch unreachable at runtime or on other content. Do not repeat
track barrier scans without a concrete terrain-source lead. Evidence and next-step bounds:
`evidence/an2/ds_b8_follower_experiment_20261225.md` §26; mission queue B8.

## Residual immovable source route (2026-12-27)

The static track-feeler path resolves accepted hit tags through `terrain_of()`, which returns a
non-null positive-dry default for invalid tags. A null terrain pointer is therefore not the normal
track-query outcome. A valid zero-dry terrain is reachable in the port source: `ter_commit()`
zero-initializes TDF `[FEEDBACK]` records and only changes `dry` when it parses `Dry=`; a matching
`Materials=` prefix is retained through `terrain_for()`, `tri_append_one()` and the feeler hit.
Such a collision material would classify as `PHYS_REC_IMMOVABLE` in the residual predicate.
This is source evidence about the port, not a live collision result or original-runtime parity.
The installed GTR2 has no TDF, and a read-only scan of available RF1Vanilla location TDFs found no
literal `Dry=0`. A test-only `walldrive immfixture=zero` / `immfixture=dry` mode now injects one
plane-feeler hit with zero-dry or positive-dry terrain, restores `track_feelers_game` after contact
(or at the report deadline), and logs per-kind maxima. The Linux-hosted Windows-target build
compiled it. Two Wine race runs on 2026-12-27 reached green and exited with status 0. The zero-dry
run reported `hit=1`, expected kind 4, and an immovable max of 3256 N s; its track max was 874 N s
after the one-shot query restored normal feelers. The positive-dry control reported `hit=1`,
expected kind 3, track max 6202 N s, and immovable max 0. This exercises both controlled port
classification paths with nonzero contact impulse, not stock content or original-runtime parity.
The port logged NVIDIA GeForce GTX 1060, Vulkan 1.4.312, driver 580.196.11; separate Wine wined3d
startup messages guessed llvmpipe, but the game selected and logged Vulkan/NVIDIA. Local run output
is under `${TMPDIR:-/tmp}/open-gtr2/immfixture-run/`.
Details and exact source path: `evidence/an2/ds_b8_follower_experiment_20261225.md` §28.

## Original score branch trace (2026-12-27)

Read-only inspection of original GTR2's local reference decompilation shows that the lesson loader
reads both `LineTimeTolerance` and `GhostRelativeTime`; lesson start uses the latter in replay
setup; and the frame processor applies different arithmetic for zero and nonzero relative-time
before choosing internal result codes `2`, `3`, or `4`. This is direct binary-behavior evidence,
but it does not establish the sign convention or the visible/persisted grade mapping. The 142/142
description-derived formulas remain hypotheses pending original runtime results. Do not change
`ds_classify_attempt()` based on the source trace alone. Details: `knowledge/topics/gtr2-binary-reverse.md`
§Driving School timing verdict path and `evidence/an2/ds_b8_original_score_static_trace_20261227.md`.

## O13 saved-result monitor probe (2026-12-27)

The port's O13 ATTEMPT store contains grade 1 / 39.133 s. A fresh process initially opened
`MONITOR_SCHOOL` with the default A1 Level 1 row (`Status: Not completed`, category total `0 / 7`).
`page=MONITOR_SCHOOL` opens the page; `drivingschool=O13` is consumed by the direct lesson-start
test path and does not select the monitor row. The O13 row is index 43 in the sorted 142-lesson
list. Source review shows list movement consumes pad-direction bits in `game/main.c:1427–1434`;
the PC keyboard path in `platforms/pc/src/platform/plat_pc_input.c:832–840` is separate, so
simulated keyboard Down taps were not a valid d-pad selection attempt. A corrected XTest mouse
sequence scrolled the lesson list to O13 and selected it in a fresh process. The monitor visibly
showed `[P 39.13s]`, `Status: PASS`, `Best Time: 39.13s`, category total `1 / 7`, and Gold Gear
`0`. This verifies port persistence/UI readback, not original parity or GOLD. Capture and raw
outputs:
`../open-gtr2-evidence/ds_b8_o13_pass_ui_probe_20261227/`.


## TRAIN completion without a grade (2026-12-27)

The test-only `dsfollow=3` input path now accepts `DS_MODE_TRAIN` as well as ATTEMPT. Its guard
still requires `g_test_follow_mode`, so normal TRAIN input is unchanged. Under Wine, reusing a
run-directory shader cache let the stock A1 Level 1 route complete at 13.98 s and emit
`TRAIN COMPLETE`; the run wrote no PASS/GOLD/FAIL verdict and no `drivingschool.ini`. Source
inspection confirms the completion branch classifies and calls `ds_prog_record()` only for
ATTEMPT. This verifies a port-side test-driver flow, not original-engine parity or human-input
quality. The process was host-timeout terminated after the completion log, without clean shutdown.
Evidence and method: [`evidence/an2/ds_train_no_grade_20261227.md`](../../evidence/an2/ds_train_no_grade_20261227.md).
