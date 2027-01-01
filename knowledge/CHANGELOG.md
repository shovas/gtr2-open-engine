## 2027-01-01
- Model Driving School launch selection and pre-selection side effects; content identity and rollback policy remain open. See `../evidence/an2/ds_launch_selection_model_20270101.md`.
- Guard Driving School lesson track/car override truncation while preserving final-key and fallback behavior. See `../evidence/an2/ds_lesson_metadata_bounds_20270101.md`.
- Guard use of clipped Driving School category defaults while preserving lesson overrides; public entry layout changed and original policy remains unknown. See `../evidence/an2/ds_descriptor_default_guard_20270101.md`.
- Model Driving School category fallback clipping and per-lesson overrides; candidate ownership and original policy remain unresolved. See `../evidence/an2/ds_descriptor_default_model_20270101.md`.
- Guard Driving School category filter truncation; actual parser/scanner host seams demonstrate the prior clipped-prefix match. See `../evidence/an2/ds_descriptor_filter_bounds_20270101.md`.
- Guard Driving School discovery against truncated paths and titles; synthetic host evidence does not establish stock incidence or live parity. See `../evidence/an2/ds_discovery_bounds_20270101.md`.
- Retry only early failed Driving School root/open scans after a later mod generation; host fixtures cover the boundary, not live VFS. See `../evidence/an2/ds_initial_scan_generation_retry_20270101.md`.
- The no-rFm opponent fallback now excludes exact NO_AI in both tiers with accepted-count precedence; original no-rFm and NotAI semantics remain open. See `../evidence/an2/no_rfm_fallback_no_ai_20270101.md`.
- Fold the TRK text sniff byte using ASCII case rules; host selector/parser fixtures cover lowercase instances, with binary ambiguity and original/runtime behavior unverified. See `../evidence/an2/trk_case_insensitive_start_20270101.md`.
- Recognize initial space/tab before the existing text TRK whitelist; host selector→real-parser synthetic request passes, with binary ambiguity and real asset loading unverified. See `../evidence/an2/trk_indented_scene_integration_20270101.md`.

## 2026-12-31
- Guarded controller settings-hook writes on reported current-file read failure; first-use and other controller paths remain open. See `../evidence/an2/controller_settings_hook_read_guard_20261231.md`.
- Added per-tree failed season-read retry on a later mod generation; host seams verify successful-tree ownership, with same-generation and successful-tree refresh still open. See `../evidence/an2/season_failed_read_generation_retry_20261231.md`.
- Fixed season/event parser inline-brace terminator loss and verified synthetic lookups; original syntax and stock occurrence remain unknown. See `../evidence/an2/season_inline_brace_20261231.md`.
- Assessed a retained replay timeline for the mode-6 header snapshot; metadata timing is correlated but does not establish a writer or session kind. See `topics/gtr2-results-format.md` and `../evidence/an2/results_header_replay_timeline_20261231.md`.
- Independently verified a retained pre-run header-only results snapshot with RaceMode 6; its writer and session kind remain unknown. See `topics/gtr2-results-format.md` and `../evidence/an2/results_entry_artifact_provenance_20261231.md`.
- Closed Card86 as the final rolling-steer calibration after package import closure and 41 offline cases. One zero-AI port run read back gear, throttle/movement, steering/yaw and brake plus a bounded post-release low-speed window; the fixed steering pulse did not continuously enforce its 10 km/h precondition. No pit-entry or parity claim. See `topics/gtr2-pit-hud-lifecycle.md` and `../evidence/an2/player_rolling_steer_import_closure_20261231.md`.
- One capped size-accounting helper passed 7 offline cases and allowed a single Card85 port run to reach Race green and fill the telemetry map. The helper then stopped before keys because the sealed measurement bundle omitted `telemetry_parser.py`; no input/pose result follows. Growth stayed below 100 MiB, cleanup and both run manifests passed, and the one-launch allowance is spent. Future private launch bundles need explicit local-import closure. See `topics/gtr2-pit-hud-lifecycle.md` and `../evidence/an2/player_rolling_steer_census_repair_20261231.md`.

- One bounded Card84 port launch stopped before telemetry or input because a transient shader-cache disappearance made the live `du` size traversal fail under strict shell mode. Cleanup and both run manifests passed; no gameplay/input result follows. Card85 later added and tested capped complete-traversal retries, but its one run stopped before keys because `telemetry_parser.py` was missing from the sealed bundle. See `topics/gtr2-pit-hud-lifecycle.md`, `../evidence/an2/player_rolling_steer_20261231.md` and `../evidence/an2/player_rolling_steer_census_repair_20261231.md`.

- Added a strict private telemetry parser accepting LF/CRLF and a 16-case offline regression matrix, then one bounded port run measured Shift Up gear 0→1, throttle and brake readbacks. A did not produce measurable movement; steering was safely skipped below the speed threshold, and the post-brake-release motion transient means an in-pulse stop is not a stable stop. Cleanup and both manifests passed; no pit-entry claim. See `topics/gtr2-pit-hud-lifecycle.md` and `../evidence/an2/player_pose_crlf_correction_20261231.md`.

- One sealed, resource-safe Card82 port run reached zero-AI Imola Race green and filled the one-player map, then the measurement helper rejected the CSV header's trailing carriage return before any input pulse. Cleanup and both manifests passed; no physical input response was measured and Card82's one-launch/no-retry allowance is spent. See `topics/gtr2-pit-hud-lifecycle.md` and `../evidence/an2/player_input_pose_corrected_20261231.md`.

- One sealed Card82 controller invocation was stopped prelaunch because a staged Driving School autotest differed from its pinned direct-Race input; cleanup and final manifest passed, with no physical input result. See `topics/gtr2-pit-hud-lifecycle.md` and `../evidence/an2/player_input_pose_corrected_20261231.md`.

- A bounded copied-profile Race reached NVIDIA Vulkan, zero AI and a filled one-player telemetry map, but a controller guard compared its GDB display TrackName to the internal `4Imol` stem and stopped before physical input. The first sealed invocation had already stopped before launch on its own runtime lock. Both harness failures are distinguished from engine behavior; the launched bundle's final manifest and cleanup passed. See `topics/gtr2-pit-hud-lifecycle.md` and `../evidence/an2/player_input_pose_baseline_20261231.md`.

- Mapped the writable Imola AIW pit branch and decoded XPITIN/XPITOUT from two pinned GTR2 GMT members with source-backed identity scene pose. The branch chords intersect both triggers, while two long main-loop closing chords also intersect XPITIN; physical crossing and original event behavior remain untested. See `topics/gtr2-pit-hud-lifecycle.md`, `../evidence/an2/player_pit_entry_map_20261231.md` and `../evidence/an2/imola_pit_trigger_geometry_20261231.md`.

- A HUD-enabled private follow-up verified the native PITBOARD panel visibly appears and clears on a player’s physical Request Pit/cancel inputs. The sealed ROI OCR targeted unscaled source x coordinates and was discarded; full frames and a source-corrected screen region support the verdict. See `topics/gtr2-pit-hud-lifecycle.md` and `../evidence/an2/player_pitboard_visual_20261231.md`.

- Diagnosed the port’s long career-filter truncation at generic `str_unquote` and verified a source fix with focused cases, one Windows-target build and a copied-profile Race preserving the full 560-byte CCH value in three PLR fields. See `topics/gtr2-profile-filters.md` and `../evidence/an2/long_filter_roundtrip_20261231.md`.

- A guarded direct Race run verified the active copied controller's Request Pit S binding and one request/state-1 followed by one cancel/state-0 log transition. Three screenshots did not establish visible PITBOARD/baseline while `Allow HUD in cockpit="0"`; the copied PLR also lost most of three Allowed Vehicles values, which is recorded as a possible profile data-loss issue without a cause. No service or original-GTR2 parity claim. See `topics/gtr2-pit-hud-lifecycle.md` and `../evidence/an2/player_pit_request_input_20261231.md`.

- A guarded port-only physical-input O13 route now reached a visibly verified Main Menu: terminal test-driver FAIL, measured 325 ms Escape to the school monitor, guarded held LEAVE TRACK and Yes, then one fresh central-crop capture after a 12 s wait. The copied profile changed only three Allowed Vehicles entries and `drivingschool.ini` was absent before/after, so PASS/GOLD persistence and ordinary-player parity remain unverified. This is distinct from the scripted parsed-menu result and does not prove original-GTR2 behavior or re-entry. See `topics/gtr2-driving-school.md` and `../evidence/an2/ds_backtomain_route_20261231.md`.

- After the normalized confirmation-page guard passed, one held Yes click was sent in a guarded port O13 run. The screenshot 2.18 s later still showed the confirmation modal on a black transition backdrop; the port log recorded a post-session memory line and a `24hrs.mp3` music cue, but visible Main Menu and lesson cleanup remain unverified. No retry occurred. See `topics/gtr2-driving-school.md` and `../evidence/an2/ds_confirm_yes_journey_20261231.md`.

- A clean port O13 run tested one measured 325 ms focused Escape and one guarded held LEAVE TRACK pulse: fresh screenshots showed the school monitor and current-event confirmation. The confirmation OCR rejected the check-icon prompt for missing literal `yes`, so no Yes/Main Menu edge was tested; grade persistence remains untested because the grade file was absent. See `topics/gtr2-driving-school.md` and `../evidence/an2/ds_held_escape_discriminator_20261231.md`.

- Reconciled the Driving School player-input boundary: a clean terminal O13 run with numeric X11 focus sent a short Escape but remained in the cockpit; card33 had reached the school monitor on the same route. The platform samples keyboard state per frame under SDL focus, and neither the SDL focus state nor DIK1 sample was captured, so the cause remains unresolved. Recorded the earlier controller timing, focus-format and stale-output limits separately; see `topics/gtr2-driving-school.md` and `../evidence/an2/ds_clean_player_exit_20261231.md`.

## 2026-12-30

- Bounded the Time Trial candidate predicate on the pinned original PE: helper failure, ordered-zero floating return, and suffix mismatch all remain possible explanations for the one observed AL=0. The retained trace does not identify the failed branch; no file-eligibility rule follows. See `topics/gtr2-time-trial.md`, `topics/gtr2-binary-reverse.md` and `../evidence/an2/gtr2_timetrial_predicate_rejection_20261230.md`.

- A guarded original Time Trial list trace observed a nonzero Imola root, one owned GTT candidate, predicate AL=0, then normal iterator exhaustion; the fresh FILES list was empty and LOAD disabled. The failed predicate condition and general file eligibility remain unknown. See `topics/gtr2-time-trial.md`, `topics/gtr2-binary-reverse.md` and `../evidence/an2/gtr2_timetrial_list_final_discriminator_20261230.md`.

- Preflighted a one-launch Time Trial FILES-list readback without launching: install relocated root, iterator-return, predicate and stem breakpoints before the first Time Trial click; require first-return iterator EAX=0 before any candidate to claim no entries. Full rollback and bounded-output distinctions remain mandatory; card59 empty-list cause is still unknown. See `topics/gtr2-time-trial.md` and `../evidence/an2/gtr2_timetrial_list_runtime_preflight_20261230.md`.

- Followed the Time Trial enumerator root global through target-only direct references: nine reads, no direct writer, and no alias proof to the default `TimeTrial\` member. Its runtime producer remains unknown and the blank FILES cause is unresolved. See `topics/gtr2-time-trial.md` and `../evidence/an2/gtr2_timetrial_list_root_source_20261230.md`.

- Bounded the original Time Trial FILES-list path: three literal xrefs identify a default directory member/config formatter and a dynamic-root `*.GTT` enumeration call; one direct boolean path-suffix predicate is now indexed. Its runtime state and relation to the selector remain unknown, so it does not explain the observed empty list. See `topics/gtr2-time-trial.md`, `topics/gtr2-binary-reverse.md` and `../evidence/an2/gtr2_timetrial_filelist_predicate_20261230.md`.

- Observed the original Time Trial local selector route under Wine: the monitor TIMETRIAL tab opens a page with an empty FILES list and disabled LOAD in the pinned Imola/F550 case. The UI definition identifies the page, while the runtime image establishes only page visibility; ghost-list filtering and loading remain unknown. See `topics/gtr2-time-trial.md` and `../evidence/an2/gtr2_timetrial_select_page_20261230.md`.

- The targeted GTTF alias follow-up found selector-1 child pointers and a distinct selector-2 setter, but no identity between those children and the reader owner. At that stage a guarded original Time Trial route was the next discriminator; the newer selector-page observation above supersedes that plan. See `topics/gtr2-time-trial.md` and `../evidence/an2/gtr2_gtt_reader_alias_20261230.md`.

- Located two original selector-1 writes and one direct reader call, but the initialized objects were not proven identical to the reader owner or linked to SUMMARY_GHOST. This is the precise Time Trial route boundary. See `topics/gtr2-time-trial.md` and `../evidence/an2/gtr2_gtt_selector_producer_20261230.md`.

- Bounded the original `GTTF`/1.0 selector-1 gate and first two path reads plus following byte, corroborated at offsets 91 and 77 in two owned ghost files. The selector producer and playback remain open. See `topics/gtr2-binary-reverse.md` and `../evidence/an2/gtr2_gtt_loader_edge_20261230.md`.

- Audited all 29 shipped GTR2 Time Trial ghosts offline: valid gzip, `GTTF`/1.0 and two track paths, distinct from `.Vcr` `IRSR`/1.05. The original menu exposes `SUMMARY_GHOST`; session/ghost behavior and port support remain open. See `topics/gtr2-time-trial.md` and `../evidence/an2/gtr2_gtt_corpus_20261230.md`.

- Observed one original six-lap Race Weekend generate a new HOT LAP `.Vcr` and change the session `.Vcr`; both copied files passed gzip and the bounded 1.05 shape probe. Recorded exact Wine child-group and directory-atime restoration traps; port playback remains open. See `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_session_end_output_20261230.md`.

- Confirmed original replay element helper `0x00527800` reads a checked class-6 16-byte payload into output `+8` with base time-like value; the only extra timing byte is class 1/subtype 0, and its read count is unchecked. Payload fields remain unknown. See `topics/gtr2-binary-reverse.md` and `../evidence/an2/gtr2_vcr_element_read_assembly_20261230.md`.

- Verified the original replay reader's `+0x75c` linked-container append and a candidate consumer that branches class 1 versus other classes and generically copies the latter. The class-6 payload reader/consumer remains unresolved at `0x00527800`; no pose meaning is claimed. See `topics/gtr2-binary-reverse.md` and `../evidence/an2/gtr2_vcr_class6_consumer_edge_20261230.md`.

- Counted source-backed replay control groups across two owned files: class 6/subtypes 6 and 7 dominate at 88–95% with base skip 16, while the inherited port decoder ignores them. The original reader caller's record-storage call remains an uninspected inference, so payload semantics are open. See `topics/gtr2-replay.md`, `topics/gtr2-binary-reverse.md` and `../evidence/an2/gtr2_vcr_element_class_crosswalk_20261230.md`.

- Added a bounded, uncalled engine replay shape probe for decoded GTR2 1.05 files; two owned files match counts/EOF and malformed/truncated synthetic inputs reject. Existing RF1 replay code is unchanged, while playable import remains open. See `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_structural_probe_20261230.md`.

- Walked both owned replay files to their declared record/element totals and exact decoded EOF; the inherited playback scanner has a different timing-byte rule, so playable import remains open. See `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_declared_count_walk_20261230.md`.

- Walked exactly one source-backed replay record in each of two owned files and reached plausible successor headers at the predicted offsets; an independent reviewer reproduced the arithmetic. Declared totals and playback remain unverified. See `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_one_record_walk_20261230.md`.

- Traced the original replay element helper's control-word skip formula and mode-1 zero-delta cursor request, predicting one next-element position in each of two owned files. Whole records remain unverified. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_first_element_discriminator_20261230.md`.

- Identified the original replay first record's 4+2-byte header and caller element-count loop; mode-1 cursor side effects and element read width remain unverified. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_first_record_contract_20261230.md`.

- Located the original selector-0 replay reader's zero-item post-entry path and first per-record dispatch at E+13; it bypasses the earlier `__new.tmp` fixed-block helper. Record semantics remain unknown. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_postentry_reader_edge_20261230.md`.

- Matched the original replay entry parser's `139+L1+L2` counted-read envelope to two owned adjacent entries and bounded its 104-byte tail as 32+64+8; meanings and post-entry frames remain unknown. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_entry_envelope_20261230.md`.

- Matched the original replay reader's 1.05 pre-entry read widths (1+1+4+1+4+4) to three owned 15-byte B regions and the first car-entry boundary. Scalar names and entry tail remain open. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_preentry_reader_edge_20261230.md`.

- Crosswalked the original replay selector-0 gate with the port reader: original statically accepts `IRSR`/1.05, while the port rejects the owned GTR2 B word as a third RF1 string length. No gate return or playback observed. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_selector0_port_crosswalk_20261230.md`.

- Observed the selected owned Imola replay's original gate stream seek return, backend logical positions 45→49→53, two complete four-byte reads matching decoded `IRSR`/1.05, and reader selector 0. Gate return, frame parsing and port interchange remain open. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_live_gate_readback_20261230.md`.

- Traced the original replay button's probed `.Vcr` path assignment into the same manager field opened by mode-2 playback. The helper's last-list-element to selected-row meaning remains unresolved. Identified the reader's magic/version gate and preceding stream cursor reconciliation; its effective position and the first frame/index remain unproved. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_selected_stream_gate_20261230.md`.

- Mapped a distinct original mode-2 replay load path from Game::Init through an opened replay-manager path, 1024-byte copy loop, and conditional session reader that can read two length-prefixed paths. The menu-selected path assignment and reader's early gate/position remain unresolved, so no first-frame or GTR2 reader claim follows. See `topics/gtr2-binary-reverse.md`, `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_normal_playback_chain_20261230.md`.

## 2026-12-29

- Rechecked RF1 Variable-on `weather=4` override on the current staged executable: session 1 selected effective mode 6 without a generated file. The narrow selector check does not establish Race completion or original rain-physics parity. See `../evidence/ao4/rf1_c_current_selector_20261229.md`.

- Closed two high-rate SafetyCar shift audits: the first five-run subset failed weather/hour comparability; the corrected six-run nominal-profile subset has overlapping sample-bounded neutral and 80–100 intervals, different realized temperatures and unknown effective setup. Documented elapsed-time reset segmentation, raw bundle and no shift-timer inference in `topics/gtr2-shared-telemetry.md` and `../evidence/am_diff/am2_shift_matched_20261229.md`.

- Verified the opt-in port pit-exit control reaches actual XPITOUT with prior in-pits/state4 and then NONE, while fuel/tyre service remains present. Distinguish this trigger from the alternate branch-loss reset. The first none capture timed out and is truncated; a distinct FFmpeg follow-up recorded a complete none frame and independently verified PITMENU dismissal after actual XPITOUT. Original parity remains open. See `../evidence/ao5/pit_hud_exit_control.md`.

- Verified port-only native PITMENU visibility in a direct player Race pit test at service and leaving using log-triggered screenshots; the direct test remained leaving through its cap, so overlay exit and original parity are open. Source review found that the test holds brake while the normal state clears at XPITOUT; no post-service motion route was proven. See `../evidence/ao5/pit_hud_direct_race_20261229.md` and `../evidence/ao5/pit_hud_exit_route.md`.

- Audited the shipped shared map and retained original Wet/Dry runs for a numeric rain readback. No validated scalar exists in the bounded set; all four `surf_*` fields were zero across every row of runs 419–422. Preserved the physical-consumer gap instead of treating an internal curve as gameplay parity. See `../evidence/ao4/rain_numeric_readback_audit_20261229.md`.

- Followed the original selector-2 condition node through a time-stepped object and same-object curve. The physical rain/wetness consumer and Grand Prix restart identity remain unresolved; no port formula is inferred. See `topics/gtr2-binary-reverse.md` and `../evidence/ao4/rain_amount_consumer_trace_20261229.md`.

- Traced the original GTR2 selector-2 Rain Amount field through a computed condition input and node/converter on the successful allocation branch. Kept Race Weekend object identity and physical wetness output unresolved; queued a bounded consumer trace before a port physics change. See `topics/gtr2-binary-reverse.md` and `../evidence/ao4/rain_amount_runtime_trace_20261229.md`.

- Verified the scoped port stock Grand Prix Rainfall binding against held-menu screenshots, byte-identical pre-Continue profiles, exact middle/endpoint saved weather pairs and reached Race selectors. The original PE mapping remains in `topics/gtr2-binary-reverse.md`; the port UI evidence and limitations are in `../evidence/ao4/gtr2_stock_rainfall_binding_20261229.md`. Generic-tab cancellation and rain-intensity physics remain open.

- Reproduced the six existing AM2 T24 coast windows and audited the terminal samples: the pre-registered sample metric remains +0.24%, while end-only/both-crossing interpolation are +0.79%/+1.30% sensitivity values. Preserved the metric and historical conclusion; documented that the Dec. 18 port acceleration gate predates Dec. 22 `localVel`/`localAccel` changes, so later axis checks do not validate the old port `ay` semantics. No physics or analyzer change. See `../evidence/am_brake/am2_endpoint_tail_audit_20261229.md` and `topics/gtr2-shared-telemetry.md`.
- Reassessed CCGEP's documented `-cclsr` last-saved-race shortcut as an AM3 route lead. The plugin manual also lists an always-enabled changeable-weather patch, so this altered runtime cannot provide stock GTR2 weather-file evidence without an independently established equivalence. The plugin was absent from the checked game trees and was not installed or run; the mission blocker and queue remain unchanged. See `topics/gtr2-menu-profile-flow.md` and `../evidence/am3/ccgep_saved_race_route_reassessment_20261229.md`.

## 2026-12-28 23:49:44 -0500

- Added original GTR2 run 454 to the stock-time experiment. It persisted the same 15:00 selection as incomplete run 453 but read 19.4 °C ambient versus 10.4 °C; its valid interval is only 3.4 °C above valid run 452, below the registered 5 °C pair gate. No fuel sensitivity is claimed. Replaced the one-more-run plan with a bounded read-only weather/ambient provenance trace. Community weather descriptions are indexed as low-confidence leads only. See `../evidence/am3/fuel_burn_start_time_ui_20261228.md`.

## 2026-12-28 23:08:32 -0500

- Validated the stock Race Weekend start-time spinner as an effective-temperature discriminator: selected 03:00/15:00 runs showed 16.0/10.4 °C ambient and Dry/sun state. Only the low-time run produced a valid fuel interval; no temperature sensitivity is claimed. Preserved the incomplete high-time capture and queued bounded runner triage before one replacement session. See `../evidence/am3/fuel_burn_start_time_ui_20261228.md`.

## 2026-12-28

- Reached a candidate original-GTR2 fuel field chain from parsed `FuelConsumption` through a derived coefficient to the tank-update sequence; recorded exact addresses and the pointer-provenance/operand boundary. The next AM3 discriminator is a same-original temperature pair with live telemetry validation. See `topics/gtr2-binary-reverse.md` and `../evidence/am3/fuel_burn_runtime_trace_20261228.md`.
- Traced the port's direct player fuel decrement to its source operands and performed a two-pivot read-only trace of the original GTR2 `FuelConsumption` loader. The original runtime decrement is still not identified; temperature dependence is unresolved on that side. Recorded PE hash, string/file offset, function addresses, method and trace boundary in `topics/gtr2-binary-reverse.md` and `../evidence/am3/fuel_burn_formula_trace_20261228.md`.
- Measured the AM3 shared-telemetry fuel pilot: three original and three port traces met the interval, identity, minimum-loss and monotonicity checks. Updated the reader's fuel output precision to 0.001 L and documented that temperature mismatch and wider port variance mean parity is not established. The next planned discriminator is a bounded read-only formula-input trace. See `topics/gtr2-shared-telemetry.md` and `../evidence/am3/fuel_burn_pilot_20261228.md`.
- Indexed a public secondary GTR2 MoTeC guide that illustrates `Fuel Level [l]` and `Fuel Used per Lap [l]` channels. Its use is limited to a possible independent readback; it is not treated as an engine specification. The finding supports the new AM3 fuel-consumption measurement plan in `docs/MISSION.md`.

## 2026-12-27 20:40:00 -0500

- Recorded a completed A1 Level 1 Driving School TRAIN journey under Wine. The test-only follower now accepts TRAIN mode; the course emitted TRAIN COMPLETE at 13.98 s without a grade verdict or progress file. The run was host-timeout terminated after the completion log, and it does not establish original-engine parity or human-input quality.

## 2026-12-27 20:25:00 -0500

- Added the Wine/Linux `perf_bench` execution adapter and recorded a three-repeat bounded GTX 1060/Vulkan case (35.301 ms mean, 0.343 ms sample SD). The run establishes adapter operation and per-case repeat variability only; it does not alter the no-mandatory-performance-gate decision or certify native Windows performance.

## 2026-12-27 19:56:29 -0500

- Recorded the AL2 renderer matrix: verified hardware Vulkan and llvmpipe port backends, completed a matched 60-frame early-scene comparison (28.6 FPS vs 3.1 FPS), selected hardware Vulkan for AM rendering comparisons, and documented the original WineD3D zero-VRAM configuration gate. The evidence retains the non-completed spans and workload mismatch as limits.

## 2026-12-27 19:11:15 -0500

- Passed a bounded WineDbg GDB-proxy canary on built-in Notepad using the existing Wine prefix. Recorded successful remote-target startup/detach and the missing shared-library-symbol limitation; the canary does not prove GTR2 breakpoint reliability or menu mouse routing.

## 2026-12-27 18:26:14 -0500

- Traced three GTR2 input-frame calls into the shared DirectInput `GetDeviceState` reader and associated them with the previously identified joystick objects. Recorded this as joystick-only evidence; it does not identify menu mouse-state acquisition.

## 2026-12-27 18:24:34 -0500

- Recorded the GTR2 DirectInput initializer caller context: it invokes the known keyboard helper and the known joystick helper for stored devices, adding no separate mouse-device evidence. This does not establish the menu mouse-state source.

## 2026-12-27 18:22:28 -0500

- Added a full imported-API census for GTR2 mouse/input acquisition to the B8 reverse-engineering topic. It found no direct raw-input, cursor-read, or DirectInput polling imports; dynamic/COM/internal routes remain possible, so the result does not authorize another menu input probe.

## 2026-12-27 18:13:30 -0500

- Verified the O13 saved PASS in the port's fresh-process Driving School monitor: the selected row showed `[P 39.13s]`, `Status: PASS`, and `Best Time: 39.13s`; original scoring parity and GOLD remain unverified.

## 2026-12-27 18:08:00 -0500

- Tried the port lesson-list scrollbar and first-row click for O13 readback; the monitor remained on A1. The coordinates were not independently confirmed, so the UI result remains unresolved rather than a port defect.

## 2026-12-27 18:06:00 -0500

- Traced the O13 monitor-selection input path: the port list uses pad-direction bits, not the separately read PC keyboard arrow state. The prior simulated Down taps therefore do not test selection and leave visible O13 readback open.

## 2026-12-27 18:04:31 -0500

- Reopened the Driving School monitor in a fresh port process after the O13 PASS. The page defaulted to A1, so the stored O13 result is not yet verified in its selected UI row; recorded the selection limitation and next input-path discriminator.

## 2026-12-27 17:21:04 -0500

- Recorded successful exact-material alpha-diagnostic program selection at the Porsche cockpit bind; paired output did not expose a distinct visible grayscale region, so per-fragment alpha and original GTR2 parity remain unresolved.

## 2026-12-27 17:09:00 -0500

- Checked the candidate GTTF f32 at record offset +20 directly: it is finite and strictly increasing across 1,923 Imola and 860 Anderstorp frames. Recorded it as a supported time-field hypothesis, not proven semantics.

## 2026-12-27 17:05:00 -0500

- Recorded a bounded production trace that accepts the exact Porsche cockpit GMT from its Teams archive; the global survey remains unlinked to source GMT rows and is not rendering evidence.

## 2026-12-27 17:03:00 -0500

- Independently confirmed the GTTF frame-grid extent directly in two owned gzip payloads: the seven-byte marker repeats at 63-byte spacing for all 1,923 Imola and 860 Anderstorp records. No field semantics were inferred from this count/stride check.

## 2026-12-27 16:54:00 -0500

- Added original interface-spec counter-evidence to the Time Trial mapping blocker: Settings Type labels include Driving School and Replay Playback, not Time Trial; this does not map the GTR2 ghost page to an existing mode.

## 2026-12-27 16:48:00 -0500

- Confirmed the port Time Trial menu gap at source level: its installed gizmo has no handler, and the existing game-mode enum ends at Replay (6). Recorded that this is not evidence GTR2 requires a seventh mode.

## 2026-12-27 16:40:00 -0500

- Traced the Time Trial menu seam: the installed menu's mode-selection gizmo has no explicit port handler, though the shared circuit-continue gizmo is handled. Recorded the UI gap without assigning unverified GTT/session semantics.

## 2026-12-27 16:41:35 -0500

- Tested the existing GMT plaintext helper as a read-only data path: it rejected all 3,576 decompressed Teams GMT members at its version-marker check. Recorded this as a dispatch/path mismatch lead, not a runtime parser failure.

## 2026-12-27 16:43:40 -0500

- Traced the production archive-to-GMT source path: `load_request()` extracts a GMT then uses the same `gmtcrypt` dispatch as the standalone helper, leaving the mismatch unresolved. The next discriminator is a known successful packed GMT's exact extracted bytes and parse result.

## 2026-12-27 16:45:03 -0500

- Confirmed the owned Porsche CPIT archive and writable Wine test-copy archive are byte-identical by SHA-256. This rules out copy divergence, not the unresolved helper/production parse mismatch.

## 2026-12-27 16:47:04 -0500

- Found no loose copy of the Porsche cockpit GMT under either install; source search order therefore points to an archive for a production load, though the exact survey lookup and parse result remain uncaptured.

## 2026-12-27 16:48:07 -0500

- Matched the exact Porsche cockpit GMT basename to one member in the 537 owned Teams archives, narrowing the expected source archive without claiming a runtime lookup or successful parse.

## 2026-12-27 16:51:36 -0500

- Added an opt-in source trace at the production GMT load boundary to capture one named mesh's resolved archive source, pre-parse byte count/hash and parse outcome for the next authorized survey. The trace is not built or exercised.

## 2026-12-27 16:52:38 -0500

- Tightened the AO5 trace selector to compare the configured name against the requested GMT basename, so folder-qualified GEN references still match the documented setting.

## 2026-12-27 16:55:36 -0500

- Compile-checked the opt-in GMT load trace in a Windows x64 Zig debug build; it linked to a separate debug dist. No test or runtime survey was run.

## 2026-12-27 16:38:50 -0500

- Recorded that a one-off Python transcription of the GMT cipher failed the decoded version-marker check and produced no census; this is a method failure, not evidence against the source decoder.

## 2026-12-27 16:36:56 -0500

- Corrected two AO5 census claims after discovering that the archived GMT payloads were still encrypted after MAS decompression. Withdrew the false 24- and 134-partition counts and recorded the required clean-room decryption step.

## 2026-12-27 16:34:20 -0500

- **Withdrawn:** the reported 134-partition Teams census treated encrypted GMT bytes as records. The later 16:36 correction supersedes this result.

## 2026-12-27 16:32:00 -0500

- Narrowed the GTR2 Time Trial format lead with a read-only reference-parser result: sampled GTTF v1.0 files use 63-byte frame grids (1,923 Imola; 860 Anderstorp). Kept the external CC BY-NC tool as reference only and did not claim opaque/correlational frame fields as semantics.

## 2026-12-27 16:31:24 -0500

- **Withdrawn:** the reported 24-material Porsche census treated encrypted GMT bytes as records. The documented eight cockpit-chassis samples remain the valid range evidence.

## 2026-12-27 16:28:27 -0500

- Reviewed the AO5 port-side archive-to-shader source path: core GFX members reach definition parsing, and material level ranges reach stage resolution; actual archive opening, program selection, and texture binding remain unverified.

## 2026-12-27 16:27:21 -0500

- Corrected the GMT-format topic's stale AO5 interpretation: the Porsche cockpit evidence now supports candidate stage-range pairs for eight sampled materials, and guarded decoding is present in source; broader corpus coverage and runtime binding remain unverified.

## 2026-12-27 16:24:00 -0500

- Inspected GTR2's Time Trial menu and four owned `.GTT` samples read-only: the menu exposes three ghost controls and a monitor transition; samples share a `GTTF` marker and early track/AIW/driver/car/livery strings. Recorded this as a format lead, not a decoded contract or proof of a distinct session kind.

## 2026-12-27 16:18:00 -0500

- Corrected the Time Trial implementation premise with the local rFactor 1.255 session specification: Hotlap denotes a replay file/server setting, not a session kind. GTR2's added Time Trial mapping remains unverified; the queue now requires resolving it before session-kind changes.

## 2026-12-27 16:12:00 -0500

- Mapped the open Time Trial extension at source level: session kinds and name storage are fixed at eight, and result/career consumers branch on them; existing hotlap persistence does not establish Time Trial semantics. Added an inventory-first implementation route to the queue blocker report.

## 2026-12-27 16:05:32 -0500

- Corrected the AO5 loose-file-only shader inventory: the owned GTR2 root `gfx.gtr` contains the exact Porsche glass L1/L2 definitions and packaged PS11/PS20 shader text. Correlated the three GTR2 2.10 glass stage ranges with GFX sampler roles, then added guarded range decoding and root-archive loading to source; build/runtime behavior remains unverified.

## 2026-12-27 16:02:00 -0500

- Re-reviewed AO5 alpha diagnostic source: exact-name opt-in and distinct cache key are explicit; output is post shader/fog/tint/alpha-test and remains a pre-blend, runtime-unverified view. Updated mission resume steps to avoid repeating the completed build/source review.

## 2026-12-27 15:38:24 -0500

- Reconciled HUD capability row with existing Slice 2 evidence: native STEX/UIAssets loading and fallback captures already pass; remaining work is precise value placement, pit-branch visual coverage, and unwired assets.

## 2026-12-27 15:38:24 -0500

- Corrected the active HUD capability row: Mode-2 and its three-position visible-capture check were already implemented and evidenced; only native STEX/UIAssets runtime loading remains open.

## 2026-12-27 15:07:42 -0500

- Searched 703 installed GTR2 PLR/INI/TXT/CFG files for the exact B2 start-time names; no matches, closing the straightforward text/profile lead without changing profiles.
- Updated the queue blocker after confirming shared telemetry has no track time-of-day field; remaining AO5/B2/B8 work requires runtime evidence or new input-dataflow evidence.
- Checked the existing shared telemetry schema as a B2 time readback alternative: it exposes elapsed session time and temperatures, but no track time-of-day field.
- Refreshed the queue blocker report after the B2 UTF-16 scan and `RaceStart` string-context review; remaining resume conditions are runtime or new-dataflow gated.
- Scanned all 17 installed GTR2 PE files for UTF-16LE/BE start-time key strings; no exact matches, while packed/computed/generic registration remains open.
- Consolidated current AO5/B2/B8 evidence gates into a bounded queue blocker report with exact resume conditions; mission remains open.
- Inspected strings surrounding GTR2.exe `RaceStart` hits: nearby `DedicatedServer.ini`, `SeasonRaces`, session, lobby and reporting names make this a weak lead for the PLR start-time reader, not a resolved contract.
- Built the opt-in AO5 alpha diagnostic in the debug Windows-target build: 300 steps compiled and linked `dist/rfpc-debug/rfpc.exe`; runtime remains unverified. The build separately warned that the existing `dist/rfpc/rfpc.exe` artifact came from an older commit.
- Recorded a narrow AO5 runtime-verification blocker: the diagnostic compiled, but its required Wine capture was not run; original shader branch parity remains open.
- Added an AO5 matched-scene capture contract and ranked the Porsche windscreen band as the first visible gap. Kept it as an observed difference with explicit camera/timing/weather limits and recorded the material-boundary evidence needed before a renderer change.
- Traced the AO5 exact-glass watch boundary: it reports bind-time state before the fragment shader, while Vulkan's generated shader writes its computed colour to `outColor` with no existing per-fragment CPU readback. A follow-up alpha probe needs a scoped GPU capture mechanism.
- Checked Vulkan capture availability: this host has a discrete NVIDIA GPU/driver but no RenderDoc, apitrace or API-dump layer, separating the current evidence limit from a software-renderer limitation.
- Added opt-in `OPEN_GTR2_ALPHA_DIAG=<material>` Vulkan shader output, keyed separately in the program cache to visualize the named material's post-shader alpha. Build and runtime behavior remain unverified.

## 2026-12-27 15:02:37 -0500

- Traced the GTR2 `GetKeyboardState` consumer to virtual-key translation and character conversion;
  this call site does not explain menu mouse input.

## 2026-12-27 15:00:21 -0500

- Confirmed the held-open GTR2 main window has no child HWNDs and is owned by `GTR2.exe`;
  the menu mouse-state acquisition path remains unresolved.

## 2026-12-27 14:58:49 -0500

- Bounded the search for GTR2 menu mouse-state acquisition: the observed `GetKeyboardState`
  call is keyboard-only, and the inspected DirectInput setup covers keyboard/joystick without
  establishing a mouse source. The exact menu-frame source remains open.

## 2026-12-27 14:57:09 -0500

- Extended the GTR2 window trace through its queued-message loop and initial DirectInput setup.
  Keyboard and joystick enumeration are observed; the menu mouse-state source remains unresolved.

## 2026-12-27 14:52:59 -0500

- Added a GTR2-specific main-window procedure trace: the live `CUBERealtime` class maps to
  `0x617B90`, which handles private message `0x1A0A` and forwards other messages to
  `DefWindowProcA`; direct mouse-message equivalence remains unproven.

## 2026-12-27 10:35:01 -0500

- Recorded a conflict between the older GMT-level range description in `spec_modeles_voiture.md`
  and the measured owned GTR2 2.10 material blocks. Kept AO5's ten-stage grouping unresolved;
  parser offsets were not changed.

## 2026-12-27 10:30:22 -0500

- Cross-referenced AO5's run-404 Config.ini trace with the device-open ShaderLevel mapping in
  `spec_pc_video.md` §9.12 and shader-choice rule in `spec_shaders.md` §1.3. With the measured-valid
  `VIDEOMODE=0`, level 1 is source-predicted to select Porsche glass `L0CMAPT0`; runtime readback
  and the visual difference remain open.

## 2026-12-27 10:16:14 -0500

- Corrected the AO5 start-light asset lead: `STLITA`/`PTLITA` are actual material names in
  separate owned `STLITE*.GMT`/`PTLIT*.GMT` members. The composite Brno `OBJ_STARTLIGHTS.GMT`
  remains token-free; `3Brno.trk` maps separate light instances to those GMTs. Animation semantics
  are still unknown. Disassembly context confirms an inline `+4` name comparison inside a
  `0x1E4`-stride record walk, but does not identify the runtime type.

## 2026-12-27 08:01:18 -0500

- Tested clicking all five Race Weekend summary rows once from a fresh launch. Run 416 still
  reached Practice 1 and the guard stopped before telemetry; no brake result was collected.
  Evidence: `evidence/am_brake/b2_weather_method_20261224.md`.

## 2026-12-27 07:58:19 -0500

- Checked whether the B2 Race-next label persists across launch. Run 415 continued without toggles
  and returned to Qualifying 1 / Qualifying 2 next; no telemetry started. The session state must be
  verified on each run. Evidence: `evidence/am_brake/b2_weather_method_20261224.md`.

## 2026-12-27 07:55:36 -0500

- Continued B2 session probes: run 414 reached Qualifying 1 with Race next after the Warmup-row
  toggle. This is not a Race monitor or brake result; prior state still makes transitions vary.
  Captured at `../open-gtr2-evidence/b2_session_checkbox_20261227/run414/monitor.png`.

## 2026-12-27 07:50:53 -0500

- Added controlled Race Weekend session-toggle probes. Verified screen coordinates, observed Practice1→Practice2→Qualifying1 transitions, and reached Qualifying2 with Race next once; a repeat varied to Warmup, so selection is not yet deterministic. All probes stopped before telemetry. Evidence: `evidence/am_brake/b2_weather_method_20261224.md`.

## 2026-12-27 07:33:38 -0500

- Verified the revised B2 Practice/Race OCR guard live under Wine. Run 404 detected Practice and
  exited before telemetry; no brake result was collected. Session selection remains unresolved.
  Captures and details: `evidence/am_brake/b2_weather_method_20261224.md`.

## 2026-12-27 07:31:00 -0500

- Hardened B2 session validation after run 403's Practice monitor evaded full-screen OCR. An
  enlarged right-panel crop detects the Practice continuation text, and brake mode requires a
  positive Race heading before telemetry starts. Offline checks distinguish valid run 265 from
  Practice run 403; a fresh live run is still needed.

## 2026-12-27 07:26:00 -0500

- Mapped the original Race Weekend summary's actual session checkbox gizmos and corrected the
  B2 harness click list. One wet run still entered Practice; both the small label OCR and full
  monitor OCR missed the visible Practice marker, so no brake result was accepted. The visual
  checkbox color predicate also did not match the final observed colors. Details and preserved
  captures: `evidence/am_brake/b2_weather_method_20261224.md`.

## 2026-12-27 07:19:47 -0500

- Added an opt-in visual-only mode to the original AO5 capture flow. It allows a Practice monitor
  only for screenshots, disables telemetry/physics processing, and keeps the default session guard.
  A ShaderLevel=1-configured Imola Practice frame and monitor were captured; its black upper
  windscreen band resembles the earlier frame, but effective shader level and exact pose remain
  unverified.
  Config and runtime lock were restored. See `evidence/an2/ao5_windscreen_material_20261227.md`.

# Knowledge Changelog

- Bounded source-backed replay walks matched both owned 1.05 files' declared record and element totals and exact decoded EOF. Consumer review found that the inherited playback scanner handles element timing bytes differently; playable import remains unsupported. See `topics/gtr2-replay.md` and `../evidence/an2/gtr2_vcr_declared_count_walk_20261230.md`.

## 2026-12-27 07:09:28 -0500

- A ShaderLevel-1 original capture attempt aborted before driving because the harness detected
  `Continue to Practice`; no shader comparison was produced. The temporary config value was restored.

## 2026-12-27 07:03:26 -0500

- Corrected stale AR5/AP2 mission text: the linked AP1 evidence already proves a native Linux
  `mmap()` reader sees live changing telemetry from the Wine port. No additional AP2 run is needed.

## 2026-12-27 07:01:06 -0500

- Cross-checked the failed original Driving School click against `gtr2ui.mnu`: the Win32 client
  coordinate maps inside the defined button. Coordinate retries are ruled out; activation needs a
  different event route with a visible page-transition check.

## 2026-12-27 06:57:09 -0500

- Extended the AO5 shader-definition inventory from the empty Shared directory to the complete
  owned GTR2 install: no loose GFX/HLSL shader files were found. No local stock L1 source is
  available to derive or port.

## 2026-12-27 06:55:16 -0500

- Traced the port's generic unlit L0 output: `c * vCol` preserves base texture alpha. Alongside
  the verified `(5,6)` blend, this explains why the port can show through the alpha-bearing glass
  texture, while original L1 alpha behavior remains unknown.

## 2026-12-27 06:53:58 -0500

- Audited the Porsche glass blend path in the port: its material `(5,6)` factors remain D3D
  `SRCALPHA`/`INVSRCALPHA` through render preparation. The source does not settle fragment-alpha
  output or original active-level parity.

## 2026-12-27 06:51:14 -0500

- Cross-checked original run-300 camera selection: profile starts in Cockpit, the car has no
  camera-file override, and `defviews.cam` matches the port fixture's nominal FOV/pitch. This
  supports the active-camera inference but does not replace missing runtime camera telemetry.

## 2026-12-27 06:46:25 -0500

- Checked the shader-parser method reference: it occupies one slot in a dense `.rdata` code
  pointer table, but no nearby MSVC type name identifies its owning class. Porsche material use
  remains unproven.

## 2026-12-27 06:43:52 -0500

- Identified the P-token mapper's caller as a shader-related graphics-record parser: the normalized
  string is compared with `L2USEVERTEXPIXEL` before record-type-specific handler dispatch. The
  Porsche material linkage and selected runtime level remain open.

## 2026-12-27 06:42:23 -0500

- Followed the P123-to-L1-name mapper into its callers: the routine processes copied strings
  extracted from structured object fields, then the caller compares the normalized result. The
  record type and Porsche material linkage remain unresolved.

## 2026-12-27 06:39:09 -0500

- Corrected the GTR2 `.rdata` VA mapping and traced the code pair that maps P123 to the L1 glass
  name. Three earlier alleged references were to an unrelated query diagnostic. The mapped name
  still does not establish original Porsche material-path use or shader formula.

## 2026-12-27 06:33:42 -0500

- A bounded read-only GTR2.exe string scan found the exact L1 glass shader name once in `.rdata`
  and no ASCII/UTF-16LE occurrence of the GMT's L2 name. Recorded section/file offsets and SHA.
  Token presence does not prove runtime use; L1 fallback remains a hypothesis pending xref or
  original runtime evidence.

## 2026-12-27 06:31:03 -0500

- Reviewed the shader spec and local family audit for the unknown Porsche glass L1/L2 names. The
  spec gives fallback rules but no exact formula for this pair; the proposed related-family map
  explicitly loses the alpha-reflect mask. Recorded that no alias is justified without original
  behavior evidence or a clean-room derivation.

## 2026-12-27 06:29:34 -0500

- Confirmed the writable test install has an empty `GameData/Shared` and the port loads zero GFX
  shaders. Its fallback from unknown L1/L2 names matches the documented selection rule. Related
  compatibility research offers only approximate L2 family mappings; original built-in shader
  behavior remains unverified, so no alias or visual fix was applied.

## 2026-12-27 06:27:00 -0500

- Exact runtime trace shows Porsche glass L1/L2 names are present in the GMT but unknown to the
  loaded shader-definition set at `ShaderLevel=3`, so the port selects L0. The cause is established;
  original GTR2 shader-definition availability and clean-room implementation path remain to inspect.

## 2026-12-27 06:24:48 -0500

- Exact-name tracing now confirms the Porsche `WC_TEAM_WINDOWS_GL_A8` part reaches the car bind
  with stage-0 texture handle `0x268` and blend 5/6. It resolves at L0 despite GMT L1/L2 names;
  investigate shader-level selection before changing alpha behavior. The short capture was
  intentionally stopped before green and is not a gameplay verdict.

## 2026-12-27 06:19:10 -0500

- Traced the candidate car draw to `spin_draw.c:bind_part_material()`, where material index and
  texture handle are both available. `SpinMat` has no source material name, so exact attribution
  needs a name-to-index association during mesh adoption or a stable material tag.

## 2026-12-27 06:16:20 -0500

- Replaced the pointer-only shader-watch check with a stable car-draw signature. The Imola run
  matched the resolved glass program/level/stage/blend tuple in a car draw; because the signature
  omits texture identity, exact material binding remains unconfirmed. The targeted run was
  interrupted after recording this result; smoke criteria were pass, with no clean exit claimed.

## 2026-12-27 06:12:59 -0500

- Added an opt-in shader watch and verified a one-car Imola Wine run. Porsche glass resolves to
  L0/stage 0, the expected windows texture, and blend 5/6. The bind hook's pointer identity did
  not match the resolved `RMat`, so actual draw use is not established; follow up with a stable
  signature before renderer changes.

## 2026-12-27 06:07:13 -0500

- Traced Porsche style-1 `WC_TEAM_WINDOWS_GL_A8` in the port: L0 binds stage-0's alpha-bearing
  windows texture and maps material blend `(5,6)` to source-alpha/inverse-source-alpha. This
  rules out missing texture alpha and a default blend state in the inspected path; runtime draw
  resolution and original shader-level parity remain open.

## 2026-12-27 06:05:44 -0500

- Compared Imola cockpit frames after matching telemetry CG and heading. The original frame
  visibly uses cockpit view; its upper windscreen band is opaque black while the port shows sky
  through the corresponding region. Recorded this as an observed glass/material discriminator,
  separate from the darker port dashboard. The original runtime camera state is still unlogged.

## 2026-12-27 05:57:55 -0500

- Corrected `putpose` placement semantics: original telemetry supplies the player's CG, while
  `race_test_put()` accepts AIW point R. Added a conversion helper and generated resimulation
  symbol mapping. The same-CG Imola capture now aligns pit wall, grandstand, and garage-opening
  landmarks with original run 300. Source math maps the telemetry's 168.91-degree heading to
  port yaw 0.193557 rad, matching the capture argument within telemetry precision. The active
  original cockpit camera and material parity remain unproven.

## 2026-12-27 05:52:24 -0500

- Added `putpose=X,Y,Z,YAW_RAD[,T]` to the port autotest harness for exact capture placement.
  Build and two Imola trials confirmed placement, but neither candidate yaw reproduced the
  original pit-out view at the sampled XYZ; the coordinate/heading convention remains open.

## 2026-12-27 05:44:12 -0500

- Validated screenshot/telemetry sidecars in original Imola run 300: the in-drive pit-out frame
  pairs with session 1 at 16.122 s and a stopped pose. Preserved the frame, sidecar, and CSV;
  this does not retroactively time-link original run 260's screenshot.

## 2026-12-27 05:38:45 -0500

- Updated the original AM capture path to start telemetry before DRIVE and write an `.pose`
  sidecar for each in-drive screenshot with capture epoch, sample rate, and latest flushed row.
  Shell syntax passes; original-runtime validation is still pending.

## 2026-12-27 05:36:49 -0500

- Traced the original Imola screenshot loop in `scripts/am_diff.sh`: screenshots are retried after
  eight-second waits but no session-clock value is recorded per image. Kept the nearby stationary
  telemetry row explicitly unlinked; exact original pose needs synchronized image/telemetry capture.

## 2026-12-27 05:35:36 -0500

- Added an Imola start-area pose reference: an original stationary telemetry sample and the port
  `track_grid` position are 2.28 m apart. The original screenshot is not timestamp-linked to the
  sample, so the positions narrow alignment but do not establish a matched camera pose.

## 2026-12-27 05:33:47 -0500

- Added a port cockpit capture on Imola to pair with original run 260's Imola frame, using the
  nominal 62-degree FOV and -0.07-rad pitch. Shared fixed landmarks are now available, but exact
  grid pose and original active camera remain unverified; no material or renderer change follows.

## 2026-12-27 05:29:54 -0500

- Audited the AO5 camera-probe capture pair and found the original frame is from Imola while
  the port fixture frame is from Anderstorp. Removed any implied shared-landmark comparison;
  same-track, same-grid captures and active camera evidence are still required.

## 2026-12-27 05:25:35 -0500

- Traced the B8 track-query callback lifecycle: races install `track_feelers_game` and session
  teardown clears it. A future injected-contact fixture must restore the named callback before
  the next physics step; the synthetic path remains untested.

## 2026-12-27 05:23:49 -0500

- Identified `phys_set_track_query()` as a deterministic injection seam for B8's residual
  `PHYS_REC_IMMOVABLE` classifier. Recorded the positive-impulse and positive-dry control
  requirements for a future fixture; no runtime result or collision behavior change is claimed.

## 2026-12-27 05:20:48 -0500

- Traced the port runtime binding for the Porsche glass material: its survey parses ten ordered
  stage records, while the current GTR2 level-0 path binds only stage 0. Recorded that this does
  not identify original level grouping and kept renderer/parser behavior unchanged pending a
  matched view or independent mapping evidence.

## 2026-12-27 05:13:00 -0500

- Closed AO4 against its preregistered wet-session decision/effect criterion using T8/T10: both
  stop-cost outcomes, a completed tyre-caused stop with the Wet Compound fitted, and a measured
  wet-session lap effect. Kept tyre-only grip isolation and the cross-engine wet-brake match open
  under their existing evidence boundaries.

## 2026-12-27 05:09:23 -0500

- Recorded a port cockpit-camera fixture using the original nominal 62-degree FOV and -0.07-rad
  pitch. Runtime camera telemetry confirms the values applied; matched track pose and material
  comparison remain open. Also recorded one unsuccessful hardware-scancode menu activation probe
  and updated the original Driving School navigation boundary.

## 2026-12-27 03:41:05 -0500

- Audited the installed GTR2 location tree for a stock `PHYS_REC_IMMOVABLE` terrain candidate. Found 34 GDBs, no TDF files/references, and a no-TDF fallback whose mapped terrain entries all have positive dry values. Updated the B8 next-step boundary so repeated stock barrier scans are not scheduled without a concrete terrain-source lead.

## 2026-12-27 03:37:45 -0500

- Reviewed Driving School persistence control flow: stale temp files are ignored, replacement failures are checked and cleaned up, but old-target preservation and crash durability remain untested. Updated the mission and B8 evidence with the platform and runtime boundary.

## 2026-12-27 03:22:41 -0500

- Corrected AO5 cockpit brightness claims: original and port camera framing differs, so the same-coordinate crop means are not comparable surface measurements. The validated `DAY`-dome evidence is now linked as completed rather than a pending test.
- Audited stock Driving School persistence identity against all 142 `.ds` lesson files: 142 unique case-folded `category - lesson stem` keys; recorded the rename/custom-content limitation and updated the mission and topic index.
- Inspected the Porsche 996 GT3 RS cockpit window materials and team-prefixed DXT5 alpha from owned archives; resolved style 1 from the observed car's CAS/GenString and recorded stage-binding unknowns without changing rendering behavior.

## 2026-12-27 03:13:13 -0500

- Audited the original B2 wet-brake positive control against shared-map wheel fields: `surfaceType`
  stayed dry-coded through the stop window, and tread-temperature scales differ between the
  original and port captures without a verified conversion. Recorded three original harness
  attempts, adjusted session-radio/repeated-pointer handling, and added a full-monitor guard after
  a visible Practice 1 marker was missed by the small crop OCR
  (`evidence/am_brake/b2_weather_method_20261224.md`, `knowledge/topics/gtr2-shared-telemetry.md`,
  `scripts/am_diff.sh`, `docs/MISSION.md`).

## 2026-12-27 00:00:00 -0500

- Recorded a completed B1 Level 2 time-based FAIL at 19.27 s against a 17.78 s reference and
  1.00 s tolerance; the stored B1 Level 1 PASS was not overwritten. Recorded A1 Level 1's
  test-only follower improvement to 14.03 s (still 0.10 s slower than GOLD) and capped further
  tuning to one causal, pre-registered adjustment after score semantics are checked. Added the
  time-fail outcome and removed the stale claim that time FAIL was untested (`docs/MISSION.md`,
  `knowledge/topics/gtr2-driving-school.md`, `progress/ledger.json`).

## 2026-12-26 23:48:00 -0500

- Recorded B1 Level 1's earned PASS followed by a completed impact FAIL that left the saved
  PASS/time and timestamp unchanged. Added a separate goal outcome for runtime FAIL non-downgrade;
  kept time-based FAIL and GOLD retention distinct. Classified the wet A1 Level 7 run as
  inconclusive because the test follower spun out before a verdict, not as physics evidence.
  Directed the worker to continue the rolling B8 queue autonomously (`docs/MISSION.md`,
  `knowledge/topics/gtr2-driving-school.md`, `progress/ledger.json`).

## 2026-12-26 23:39:02 -0500

- Recorded the first completed ATTEMPT→PASS→save→fresh-process UI sequence (A1 Level 1,
  14.83 s) driven by test-only `dsfollow=3`. Reclassified the report outcome for earned PASS
  readback as port-verified and added separate tracking for earned GOLD/retention. Clarified that
  the neutral `dsfollow=2` run never completed and cannot count as a FAIL result; the follower
  result is engine-path evidence, not human driving evidence (`docs/MISSION.md`,
  `knowledge/topics/gtr2-driving-school.md`, `knowledge/INDEX.md`, `progress/ledger.json`).

## 2026-12-26 23:04:55 -0500

- Recorded fresh-process `MONITOR_SCHOOL` rendering of a pre-seeded PASS/best-time in both the
  lesson list and description pane, and the `ds_describe()` CRLF/font-token fix. Added a separate
  report outcome so stored-grade UI readback is not conflated with earning a result. Kept the static
  challenge/Gold Gear totals unresolved pending original counting semantics; the earned ATTEMPT to
  persistence to UI journey remains open (`docs/MISSION.md`, `knowledge/topics/gtr2-driving-school.md`,
  `knowledge/INDEX.md`, `progress/ledger.json`).

## 2026-12-26 22:52:13 -0500

- Recorded the new B8 evidence: direct O11 `DisableObserve` refusal with ATTEMPT/TRAIN
  availability, a 3/3 per-kind impact accumulator check, and a live Brno track-wall FAIL at
  3932 N s against the 3500 N s threshold. Added separate report outcomes for disabled-OBSERVE
  refusal and track-impact failure. Kept original collision semantics, other live collision kinds,
  earned PASS/GOLD, and the complete player journey open (`docs/MISSION.md`,
  `knowledge/topics/gtr2-driving-school.md`, `knowledge/INDEX.md`, `progress/ledger.json`).

## 2026-12-26 22:13:14 -0500

- Added goal-oriented report areas for startup, content, workflows, modes, simulation, player
  experience, and ecosystem/platform compatibility, with scenario stage and parity outcomes kept
  separate. Refreshed the Driving School report entry from `d0c6994`/`9588cc8`: the classifier
  matrix and list labels are now implemented, but successful PASS/GOLD persistence and original
  parity remain unverified (`progress/ledger.json`, `scripts/progress_report.py`,
  `docs/PROGRESS_REPORTING.md`, `docs/MISSION.md`).

## 2026-12-26 21:48:45 -0500

- Reassessed B8 after the new `GOLD`/`PASS`/`FAIL` classifier and per-lesson persistence code.
  Corrected the mission/topic records: implementation exists, but PASS/GOLD, successful save/reload,
  UI consumption, unlock behavior, and original comparison are not evidenced. Reordered the worker
  plan to isolate score boundaries from follower control, prove persistence, then close original
  semantic fixtures and the player journey (`docs/MISSION.md`, `docs/WORKER_UNBLOCK_BLUEPRINTS.md`,
  `knowledge/topics/gtr2-driving-school.md`).

## 2026-12-26 20:12:34 -0500

- Updated B8 from the latest runtime evidence. Closed the radar-sign concern as falsified by the
  Brno T1 screenshot; recorded port OBSERVE sample completion and coded lifecycle/stale-impact
  fixes while keeping their dedicated regressions open. Corrected the non-Brno fixture to A1 Level 3
  for its nonzero offset and preserved original ghost/grading/persistence gates (`docs/MISSION.md`,
  `docs/WORKER_UNBLOCK_BLUEPRINTS.md`, `knowledge/topics/gtr2-driving-school.md`).

## 2026-12-26 18:15:22 -0500

- Reassessed B8 Slice 2 against source, the 142-lesson corpus, the original manual and a
  contemporary review. Added radar/lifecycle/impact fixes; separated parsed fields from actual
  behavior; selected Anderstorp/Donington fixtures; and required distinct pass/gold/fail results,
  persistent golden-gear/unlock behavior, and original Observe/ghost/guide comparison. Kept Row 13
  PART until a real player journey and progression are verified (`docs/MISSION.md`,
  `docs/WORKER_UNBLOCK_BLUEPRINTS.md`, `knowledge/topics/gtr2-driving-school.md`,
  `knowledge/INDEX.md`, `knowledge/SOURCES.md`).

## 2026-12-26 18:05:00 -0500

- Planner code review of Driving School Slice 2 (`7da2bc7`, evidence `620c526`). Caught 3 code
  defects (radar left/right sign inversion in `game/hud.c:1987`, missing `ds_stop()` lifecycle
  cleanup on non-DS launches/exit, stale-impact `age <= g_status.elapsed` guard in
  `game/drivingschool.c:394`) and identified the `shots=` autotest typo (real word is `shotat=`
  at `game/main_autotest_read.c:720`). Issued autonomous multi-step closeout plan for B8
  followed by B2/AO5 (`docs/MISSION.md`, `knowledge/topics/gtr2-driving-school.md`).

## 2026-12-26 15:52:45 -0500

- Updated B8 from the controlled port-side 20°C/90°C lesson tire A/B. Warm initialization
  materially improves logged grip and line error but only improves evaluator time by 0.20 s,
  leaving 0.35 s beyond the pass boundary. The original game's use of the field remains open;
  cap-18 overshoot is no longer described as a hard tire limit. The plan now checks original
  wheel telemetry but does not gate player-facing ATTEMPT work on a test-only follower pass;
  it prioritizes real lesson behavior and UI completion after at most one useful timing diagnosis.
  Corrected the earlier handoff timestamp and the evidence note's unsupported hard-limit claim
  (`docs/MISSION.md`, `docs/WORKER_UNBLOCK_BLUEPRINTS.md`,
  `knowledge/topics/gtr2-driving-school.md`, `evidence/an2/ds_b8_follower_experiment_20261225.md`).

## 2026-12-26 15:26:41 -0500

- Updated B8 after the correct-car cap-15 and curvature-feedforward experiments. Feedforward
  improves path error but remains 0.55 s outside the evaluator's pass boundary; cap 18 overshoots
  with apparent acceleration saturation. Reframed the 90°C lesson tire setting as an unverified
  high-value hypothesis and planned original-vs-port telemetry followed by a single-variable
  lesson-scoped control, before any more cap/controller tuning. Kept player ATTEMPT/OBSERVE work
  as the next milestone once the test follower has pass/fail evidence (`docs/MISSION.md`,
  `docs/WORKER_UNBLOCK_BLUEPRINTS.md`, `knowledge/topics/gtr2-driving-school.md`).

## 2026-12-26 15:00:00 -0500

- Reclassified prior B8 pace runs after finding the autotest vehicle override loaded a Porsche
  instead of the lesson's Saleen. The correct-car data puts opening-straight pace near the
  instructor and brackets the test-only follower between a stable 12 m/s² cap and an unstable
  18 m/s² cap. Updated the worker plan to assert car identity, test the 15 m/s² midpoint, and
  distinguish vehicle lateral limit from pure-pursuit lag before further speed changes. Added a
  curvature feedforward/feedback alternative based on high-speed tracking literature, explicitly
  scoped as a test-harness experiment (`docs/MISSION.md`, `docs/WORKER_UNBLOCK_BLUEPRINTS.md`,
  `knowledge/topics/gtr2-driving-school.md`, `knowledge/SOURCES.md`).

## 2026-12-25 22:30:00 -0500

- Updated B8 from the MSVC math-prototype, lesson start-hold, and symmetric-chord/braking
  evidence. The earlier steering-basis uncertainty and 41.63 s run are superseded; correct
  settings now produce a stable 30.55 s run, still 4.33 s late. The next plan attributes the
  time debt by segment before one bounded lateral-cap discriminator, then checks straight
  gearing and standing-start regressions (`docs/MISSION.md`, `docs/WORKER_UNBLOCK_BLUEPRINTS.md`,
  `knowledge/topics/gtr2-driving-school.md`).

## 2026-12-25 22:24:00 -0500

- Reassessed B8 after target-geometry, 14 m lookahead, and steering-basis runs. Forward targets
  and greatly reduced line error move the bottleneck from target-behind selection to the
  mismatch between the follower's fixed steering inverse map and the player's speed-dependent
  setup/HDV steering response. The 14 m run is also 15.41 s late, with profile mismatch limiting
  gear/speed conclusions. Updated mission, worker plan, and Driving School topic with a
  same-profile steering calibration followed by isolated pace diagnosis.

## 2026-12-25 10:05:00 -0500

- Updated the B8 plan and Driving School topic from three reproducible fixed-step follower
  failures. The `steps=1` repeat removed frame-step scheduling as the leading cause, while the
  measurements still do not establish a fixed steering deficit. Corrected the interpretation
  that large path-heading error proves a target-behind error; the next diagnostic separates
  target geometry/progress from path heading, then changes one controller variable
  (`docs/MISSION.md`, `docs/WORKER_UNBLOCK_BLUEPRINTS.md`,
  `knowledge/topics/gtr2-driving-school.md`).

## 2026-12-25 09:16:09 -0500

- Indexed the existing `padline` pure-pursuit test driver and its measured wheel-lock method as
  relevant prior art for B8 controller diagnosis. It is not a Driving School implementation and
  has recorded line-speed limits (`knowledge/topics/autotest-log-forensics.md`, `SOURCES.md`,
  `INDEX.md`; source details in `docs/PORTING_PC.md` §55).
- Added a Driving School topic that separates the verified corpus/Brno entry behavior from the
  incomplete evaluator, the unversioned endpoint trace, and the current-source idx=201 stall.
  It records the offline yaw/path and braking-envelope probes plus the pending runtime diagnostic
  (`knowledge/topics/gtr2-driving-school.md`, `INDEX.md`, `SOURCES.md`).

## 2026-12-17 08:53:00 -0500

- **Unit T8 — M5 wet journey: PARTIAL 3/4, M5 not claimed (the blocker recorded as the card
  requires).** Four runs under a pre-registration committed before any result
  (`evidence/journey/t8_preregister.md`; verdict `t8_runs.md`). **Met:** (1) the rain-tyre
  decision with causality in BOTH directions — the veto (`stays out … 20.80 s a lap against
  the stop's 39.0 s`) and the execute (`asks for its stop … 4.0 laps left` → `at its stall:
  Wet Compound fitted`) — the cost model flipping exactly at the predicted ≥4-lap boundary;
  (3) the grip effect **+12.9 %** (AI field 132.1 wet vs 117.0 dry, race XMLs both sides);
  (4) the compound actually changed at the stall. **Missing:** one run carrying BOTH the
  tyre-decision stop and its `<Pitstops>` XML — Imola's stop cycle ends at session t≈438 and
  the remaining wet laps (~150 s each) exceed the 900 s budget; run 1's XML counter works
  but that stop was fuel-driven and unlinked. **New candidate engine finding (queued):**
  **the race never goes green at Monza** in run 4 (`t 5 laps lights 0 lit 0` at t=710, the
  field parked at the grid with idling rpm, zero laps, no `wxtyre:` at all) while every
  Imola run greened at t≈14–30 — the walkthrough/lights start procedure stalls there
  (wet + standing start + walkthrough 1) — out of M5's scope, needs its own triage.
  Harness facts worth keeping: `forcepit` gates the forced pit tests (T5 vs T8), the wet
  runs are deterministic via `wseed`+`timescale`, and a 5-lap wet race cannot finish a
  mid-race stop inside 900 s at Imola (~150 s laps).

## 2026-12-17 07:30:00 -0500

- **Unit T7 DONE — AM2 Row 3 (coast-down 165→145): matched, Δ +0.105 s, and the Row-2
  discriminator verdict.** Port **2.080 s** (n=3: 2.087/2.080/2.072, spread 0.015, passive
  decel 2.671 m/s²) vs original **1.975 s** (n=3: 1.976/1.982/1.967, spread 0.015, passive
  2.813) → the port coasts **5.3 % longer = its passive stack (aero+rolling+engine braking)
  is 5.0 % LOWER**. **Verdict:** Row 2's braking Δ (port +9.3 % decel) is **brake-system
  physics-algorithm (~9 %)** — the passive contribution inside the braking window is ~0.01
  m/s² (negligible), and a shared tyre-grip origin would leave the coast unchanged; instead
  the passive side differs in the OPPOSITE direction (less resistance yet harder braking).
  Two findings on record: brake torque/pressure ~9 % stronger (port), coast losses ~5 %
  lower (port). **Harness arc (six original-side runs, each triaged — `evidence/am_brake/
  PROTOCOL.md`):** (1) the PLR `[ TRACK ]` section has THREE keys — moving only Track File +
  Track Description (leaving AI Database File) **crashed `PlayerFile::Restart`** (minidumps,
  trace.txt stops at plrfile.cpp:3833 → a frozen session → no map/dead keys — one cause,
  three symptoms); (2) the reader's `--seconds 90` window expired before the release (→140);
  (3) the press block ends AT the release, so the coast parse + identity kill fired before
  the coast existed (→ `sleep 10`); (4) `A 11` reached 194 km/h and struck Monza's
  pit-entry wall at 341 m — the path comparison from the identical grid slot revealed a
  **~0.3° grid-placement yaw difference between the engines** (+0.05→+1.62 m over 300 m:
  the port's line cleared the wall by 2.3 m, the original's drifted in) → `A 9` (peak ~171,
  band ends 36 m short of the wall). **Portability facts:** `Control - Brake=(0,44)` is
  decimal DIK_Z (topic `gtr2-binary-reverse.md` §DIK); the mnu coordinate space scales ×1.798
  to the 1280×1024 screen (derived from am_diff's own working clicks) — recorded for future
  original-side UI work.

## 2026-12-17 05:55:00 -0500

- **Unit T6 DONE — AM2 Row 2 (braking 100→0): matched both sides, Δ −0.256 s.** Port
  **2.742 s** (n=3: 2.808/2.728/2.689, spread 0.119) vs original **2.998 s** (n=3:
  2.989/2.998/3.008, spread 0.019) → port 8.5 % faster (avg decel 10.13 vs 9.27 m/s²,
  1.03 vs 0.94 g). **Origin: physics-algorithm, moderate** (brake/tyre force model — to be
  isolated by the queued tyre/grip + coast-down rows); configuration defaults excluded (both
  profiles carry `Keyboard Brake=0.5`; a scaling mismatch would show ~2× — falsified), asset
  interpretation excluded (SafetyCar identity asserted 3/3 on the original via T2's
  `veh[0] control=0` check), measurement self-anchored (the original's ~1.2 s input latency
  shifts both crossings equally; entry-speed variance 124–126 vs 148–149 km/h is
  non-biasing — the 100→0 segment is brake-limited at full pressure both sides).
  **Harness lessons (evidence: `evidence/am_brake/PROTOCOL.md` + `REPORT.md`):** (1) three
  discarded batches, each triaged to a precise cause — a 15-AI field contact (t100 before
  the press), then the **grid→T1 straight is only ~160 m** (map trajectory: impact at
  (-428.7, 426), bounce, rollback — no-steering cannot run 170 and stop inside it → protocol
  v3 releases just past 100, stops at ~113 m), then the original's brake key: `Control -
  Brake=(0, 44)` is **44 decimal = DIK_Z = Z** (not X — proven by the script's own
  engine-ensure showing `brk=1.000` on `orig_key z` vs `0.000` on x); (2) a naive
  `split(",")` parser silently drops every row of the 47-column map CSV (the quoted track
  field contains a comma) — `tools/am_brake_parse.py` (csv module) is now the ONE parser
  both engines' scripts call; (3) `am_diff.sh --mode brake` keeps accel mode untouched
  (MODE-gated), delegating the port side to `scripts/am_brake.sh`. Rows queued next:
  fixed-gear rolling accel, coast-down, gearing/shift.

## 2026-12-17 04:54:00 -0500

- **Unit T5 DONE — M4/AN2's pit journey: the service's three outputs observed as numeric
  state in one stop.** AI 0's forced stop (`aipit`+`aihit` armed at the race's Drive):
  fuel **5.7 → 10.0 L**, tread **0.9974 → 1.0000** (`ai_pits.c:1188`: *"wheel's tyre made new
  (tread 1, cold), the repair … only the fuel flows"*), aero `dx` **0.34 → 0.17**, race XML
  `<Pitstops>1` ×6; T4's checker still PASS on the same run (journey unaffected). Evidence:
  `evidence/journey/t5_run1.md`, pre-registration `t5_preregister.md` (trigger `faf5046`
  before the run, detection `02198a7` before the result), raw mirrored to
  `${TMPDIR}/open-gtr2/evidence/journey/run_m4_1/`. **Two gates solved on the way** (both
  recorded in `faf5046`): (1) the stage machine is nav-held for a click-through load
  (`autotest_frame:1819` → `autotest_menus_held` only), so `autotest_loaded` never armed
  `stage==2` — the gate every pit/tyre/AI test word checks; the journey sets `stage=2` and
  clears `g_navtest` at its first Drive (NT_STOP is unreachable — the script freezes while
  driving). (2) `pittest`/`aiwear`/`aihit`/`aipit` start their clocks at the FIRST green —
  parse-armed they fire in practice; the journey arms them only when driving kind 7.
  **Limitations recorded:** the player's `pittest` doesn't service under AI control (the AI's
  per-tick `phys_state` sync clobbers `phys_set_fuel`/`phys_set_tyre_wear`, and the placement
  aborts — `stop 2 -> 0`, *"the lane left"*); the animated crew is content-absent on both
  sides (no `STARTBOX.GMT`/`PITS.MAS` in either install's `GameData/Scripts/`); spec_stands
  §5's **"Tyres at the pit: Missing"** verdict corrected with this run's evidence (its own
  note says verdicts were never re-checked) — what §5 still correctly flags is the decision
  side (natural thresholds) and the duration model. Milestones: **M4 [x]**, **AN2 [x]**,
  inventory row 8 → V-I, DoD M1–M4 reached.

## 2026-12-17 04:14:00 -0500

- **Unit T4 DONE — M3/AN2's full player journey: one regression test, five assertions, PASS.**
  `scripts/m3_journey_check.py` on run 5 (`c4565f7`): transitions `1→5→6→7`, four session XMLs
  × 7 drivers (contiguous positions, player P7, race grid from qualifying), `journey: DONE at the
  main menu` — `PASS (transitions, finish+menu, XMLs, positions, player)`, rc=0. Raw evidence:
  `${TMPDIR}/open-gtr2/evidence/journey/run5/` (log, 4 XMLs + BatchTemplates, checker output;
  mirrored), summaries in `evidence/journey/`. **Spec anchors used:** spec_seances 3.4 (No AI
  Control 1 keeps the player in the car — Escape→Exit To Monitor is the player's own way out),
  spec_menus_seance_options 3.1 (results written at Next Session / LEAVE TRACK) + 3.2 (file
  naming `-NN SR` etc.), race.c `build_sessions` (quick race = race-only: `w->run[]` gated on
  `nav_game_mode() != GAME_MODE_QUICKRACE`; ticks read from the PLR's `Run *` keys — the
  inherited install profile carries them 0), `mode_opponents` → `APP_SPINBOX_GAMEOPT_OPPONENTS`
  = **"QUICK Opponents"** (the one field-count setting for every mode; applied at parse time
  because `autotest_start` is held while a nav script runs). **Harness lessons (code-map
  findings):** `apps_button` is a BUTTON dispatcher — checkboxes and `APP_BUTTON_NEXTSESSION`
  fall through it silently (`session_button` = multiplayer only; `apps_button` returns at
  `if (!rs) return 0` outside a career) — the working press is `shown_gizmo + gizmo_box +
  apps_click` (where a tap lands; `apps_input.c:165` steps `SET_CHECK`, `:229` runs
  `race_next_session`); `autotest_monitor_frame` runs from `requests_frame` (menu path) while
  the in-car words live in `driving_tests` — a journey's in-car logic must go there; a nav
  script's steps pause while driving (`menus_pointer` not called) and resume at the next
  monitor visit. Five runs, four triages (all HARNESS/spec-faithful, **no engine deficiency**):
  full tables in `evidence/journey/t4_runs.md`; the `journey` word rides `k_gtr2nav` with a new
  `NT_STOP` step (plain `gtr2nav` unchanged) and has a stuck guard (same kind driven 3× → stop).

## 2026-12-17 01:32:00 -0500

- **Unit T3 DONE — the writer→reader round-trip: ONE reader, BOTH engines.** `game/rfmap.c`
  (test word `rfmap`, hooks beside carlog, registered in `RFV_SOURCES_COMMON` only — excluded
  from the net-identity hash list) fills the v2 map via `plat_telem_map` (`plat.h` + PC impl);
  `build/telemread.exe` captured a port run unmodified. **Assertions (review #5):**
  `sizeof=39647 / veh=304 / track@76 / speed@236 / gear@240 / vehicle@735 == spec` (printed by
  the reader at runtime; the header's static asserts pin them at build on BOTH targets) + all
  five pre-registered criteria (track anchor identical to the original's
  `Imola, 2004 FIA GT Championship Round 8`; baseline idle rpm 1289 / phase4 / grid pos /
  fuel 50; 168.5 km/h with gears 0–5; 47 cols × 799 rows; player vehicleName = documented
  gap). t0_100 by map = 3.53 vs carlog 3.55/3.54/3.57 for the same car — **two independent
  instruments agree within 0.02 s**. **Portability bug found by the host build:** the spec's
  `long` is Win32 4 B but Linux 8 B (the asserts caught `312 vs 304`) — all six fields are now
  `int32_t` (fixed-width rule), layouts identical on both targets. Also recorded: the reader's
  fill rate follows the frame rate (~13 fps → two reads can share one `currentET`), the port
  fills `vehicle[]` driver names via `ai_driver` but not vehicle names (coverage table in
  `rfmap.c`'s header), and the `-fsyntax-only` zig quirk (compile with `-c` instead; the full
  build is the real gate). Evidence: `evidence/telemetry/t3_roundtrip_*` + `t3_port_capture.csv`.

## 2026-12-17 00:59:00 -0500

- **AM2 row 1 / M2 resolved same-car (unit T2) — the mixed-car artifact.** Final: both sides
  on the **2003 SafetyCar** (the car the original's Race Weekend actually loads — its
  series-default "GrayMTR GT3 RS" exists only as an EXE string with no content anywhere: loose
  grep + zero MAS archives in the install), identity asserted per run (`--veh-name`, 3/3 pass),
  engine telemetry both sides: **port 3.55/3.54/3.57 (mean 3.55, spread 0.03) vs original
  3.71/3.70/3.69 (mean 3.70, spread 0.02) → Δ −0.15 s (−4.0 %)**; curves shape-matched
  (identical onset 10.2 km/h @+0.5 s, port +3–5 km/h mid-range, converging at the top).
  **Lessons recorded:** (1) the earlier "launch-phase/clutch structural difference" was a
  MIXED-CAR artifact (Porsche-vs-SafetyCar launches genuinely differ) — same-car curves match
  in shape; (2) the original's digit+AE method reads ~+0.25 s high (AE fires 0.3–0.4 s after
  the physical onset) — its shared-map telemetry is now the primary instrument (vision-free);
  (3) the profile's `[ DRIVER ]` block (Vehicle File + Driver Name) is an OUTPUT the game
  reverts, not the selection input — the selection is in-memory CAR-tab state; (4) GTR2's
  vehicledata.spt + the map + the profile all corroborate the loaded car (four sources).
  Harness: `am_diff.sh` gained `--veh`/`--veh-name`. **Vision outage noted:** the image-read
  pipeline began returning a stale menu for every request mid-session (even known-good files)
  — digit reads impossible until it recovers; telemetry-first removed the dependency.

## 2026-12-16 23:40:00 -0500

- **Telemetry PoC part 1 complete + M2 car identity settled (T2/T3 evidence).** New
  topic **`topics/gtr2-shared-telemetry.md`** (+ INDEX row): the shipped
  `Plugins/rFactorSharedMemoryMap.dll` = dallongo/rFactorSharedMemoryMap **v2.0.0.0** (PE
  TimeDateStamp 2016-05-12, commit `93f68e2`), mapping `$rFactorShared$`, pack(1),
  `rfShared`=39,647 B with **128×304-B vehicles** — **not** the repo master (which added
  `version[8]` on 2016-07-25 and dropped `vehicleName`/`plrFileName`, 64 vehicles; reading it
  against the shipped map yields garbage — forensic signature `track=` = `"etyCar"` =
  `vehicleName[8..]`, real `trackName` at offset 76). `game/rf_shared.h` is the contract
  (sizeof tripwires); layout facts from the published interface, **no GPL code copied** (AQ1
  note). **Wine cross-process read proven** (`tools/telemread.c` → `build/telemread.exe`):
  all five pre-registered criteria passed on `evidence/telemetry/telem_validated.csv`
  (796 rows; track anchor, stationary baseline, 148.6 km/h crossing 100, rpm/gear/throttle/
  nveh/fuel in range, 47 columns via CSV-aware parse — the earlier 48 was an unquoted track
  comma, fixed; `vehicleName` recorded). **M2 car identity: CONFIRMED SafetyCar from three
  sources** — `veh[0] control=0 isPlayer=1 vehicle='2003 SafetyCar'` (the `--vehicles` dump,
  `telemread_vehicles.stdout`), top-level `vehicleName`, and the profile's
  `Vehicle File="…SAFETYCAR\SAFETYCAR.CAR"` — so M2's same-content claim is retracted in the
  mission, AM2 row 1 and the REPORT until a same-car re-run (PLR force + per-run assertion).
  Method lessons kept: wait for map CONTENT not just existence (Startup creates it at game
  start, fills only with a session); `awk -F,` is CSV-naive on quoted fields.

## 2026-12-16 21:55:00 -0500

- **AM2 row 1 classified (accel, 0→100 standing start) — the stage's first discrepancy
  classification.** Corrected numbers: port **3.74 s** (n=3, spread 0.03) vs original
  **3.95 s** (n=4, spread 0.07), Δ −0.21 s; the earlier −0.46 s was 0.24 s of t0-estimator
  error (carlog's 15-frame gate → session-clock 0.25 s gate in `game/race_replay.c`, t0/t100
  both interpolated crossings — `race_test_carlog_frame` honours its documented quarter-second
  at any frame rate). **Classification:** content/top-end matched (curves coincide ≥110 km/h:
  111/110 at +4.3, 130/131 at +5.3); delta = launch-phase **clutch/launch model** (matched
  free-launch: port 3.39 vs original 3.95 — port delays motion until revs build, 0.52 s of
  pre-motion throttle then hard launch; original moves immediately from idle, dash arc idle at
  t0 and full by t0+0.5); port preload is *counter-productive* (3.74 at 2.5 s preload → 3.39
  with none — limiter-dump wheelspin). **Open RE sub-questions:** (a) the original's
  **~1.2 s throttle keydown-to-motion latency** under Wine (5 runs, 2 press offsets, ±0.05 s;
  Wine-input-path vs GTR2-processing split needs a non-throttle input timing test; it does not
  bias effect-anchored measurements); (b) the port's 1→2 shift plateau at 94–96 km/h vs the
  original's no-visible-plateau (next row: gearing). Controls that refuted hypotheses: the
  engine-survival re-probe (no stall effect — the brake-stall theory dropped) and press-timing
  invariance. Evidence: `evidence/am_diff/REPORT.md`; runner `scripts/am_diff.sh` gained
  `--press`/`--press-offset`/`--start` for condition variants.
- **AN1 journey inventory** (`evidence/an1_journeys.md`): results persistence = `game/results.c`
  (one XML/session, spec_menus_seance_options 3), finish/scoring = `ai_field.c:270/1442`,
  career save = `apps_career.c:829` (spec_championnat 7), FFB = `controls.c:741` +
  `apps.c:316` — all implemented-never-run-here (M3/M4 targets); **Driving School = MISS**
  (menu shells + `*.dst` content exist, zero engine references); Time Trial has menu buttons
  but no distinct session kind (`race.h:86`); no headlight symbol anywhere in `game/*.c`.

## 2026-12-16 20:05:00 -0500

- **Virgin-prefix validation of the Doctor/Setup/Run triple — three real gaps found and fixed.**
  (1) `wine reg add` + immediate verify **raced wineserver's async `user.reg` flush** — setup
  and doctor FAILed on a healthy fresh prefix; fixed with a bounded wait-and-retry. (2) The
  launcher only searched for *empty* display slots while 7 leftover Xvfb (all ours) exhausted
  the list → "no free display"; display selection is now shared (`scripts/lib_xdisplay.sh`:
  reuse our own displays first, start dead slots) by the launcher and the setup. (3) **`mfc100.dll`
  gap:** `Net.dll` imports MFC (no Wine builtin), so on a virgin prefix `GTR2.exe` never starts
  (`c0000135`) — the working prefix had it from the Dec-8 game setup, masking the requirement.
  The fix runs the game-shipped `vcredist_x86.exe /q` (VC++2010 SP1 x86 — the user's
  compatibility note vindicated for Wine too), which is **a GUI app even in quiet mode: without
  a display it aborts with "no driver could be loaded" and installs nothing** (the first attempt
  failed exactly this way; it needs an Xvfb like everything else here). Doctor now checks
  `mfc100.dll`, and the topic's note-verification was corrected (it had claimed neither
  installer was needed).

## 2026-12-16 19:40:00 -0500

- **Doctor/Setup/Run triple established (guidance §4).** `scripts/wine_doctor.sh` (read-only
  recipe validation, all critical checks green) + `scripts/gtr2_env_setup.sh` (idempotent
  initialize-or-repair: rootless xdotool, sha256-pinned native d3dx9 fetch+deploy+overrides,
  `~/.asoundrc` ALSA null, byte-preserving `Shovas.PLR` keyboard/grid-start edits; `--record`
  writes `evidence/gtr2_env/ENVIRONMENT.txt`) + the launcher/AM1 runners as "Run". Documented
  in `topics/wine-first-windows-testing.md` §Environment operations. Closes the AL1-era gap
  where the working config lived in manual steps and /tmp-only scripts.

## 2026-12-16 16:34:00 -0500

- **RE documentation policy + first cumulative topic (user, 2026-12-16).** All debugging /
  reverse-engineering / disassembly of binaries must be documented thoroughly and cumulatively —
  addresses, methods, evidence — so understanding compounds toward near-complete RE. Policy in
  `AGENTS.md` (Project documentation) + `WISDOM.md`; first topic:
  **`topics/gtr2-binary-reverse.md`** — the GTR2.exe crash catalog (three decoded offsets:
  `+0x19D46C` VIDEOMODE GetAt, `+0x207C8A` d3dx9/HLSL_IR_LOOP, `+0x148FB1` sound-session NULL), the
  sound-subsystem global/function map (`0xB6A2E4..0xB6A2F8`, guard `0x94F6A0`, Miles `AIL_*`
  imports), PE facts (ImageBase/sections/14 imports), dump+trace decode method, and the lesson that
  `trace.txt` shows last-success, not the crash. Indexed in `INDEX.md`.

## 2026-12-16 13:55:00 -0500

- **WISDOM.md added — the agent-level wisdom file.** New root-level `WISDOM.md` records durable
  principles, preferences, best practice, aspirations, and hard-won lessons (Wine registry views,
  VRAM-gate-is-a-renderer-gate, VIDEOMODE index validity, read-only `UserData` silencing evidence,
  X window-enumeration intent, orchestrators must pin shared resources). Linked from `AGENTS.md`'s
  "Read first" and this index's Knowledge-core row. Maintenance rule lives in the file itself:
  scan each prompt for wisdom candidates; promote to `AGENTS.md` when a candidate hardens into a
  binding rule.

## 2026-12-16 00:32:00 -0500

- **AA2 closed — the first two-instance race here (2026-12-16), and the engine bug it found.**
  Three attempts told the story and all of it is recorded in `docs/MISSION.md` AA2: (1) the host
  raced alone while the client timed out on a guessed port — the server's real port comes from its
  own log line `net: server "Open-rFactor" open on 127.0.0.1:34397` (MULTIPLAYER.md's `34417` was
  that author's example, not a default); (2) joining that port **succeeded**
  (`joined 1134 ms after JOIN, the server reached directly`) and the download protocol then refused
  at `Rhez.mas of Rd_02.veh cannot be sent by the server` — root cause: `masfiles_add`'s
  SearchPath join keeps `<VEHDIR>`'s leading/trailing slashes, producing
  `GameData/Vehicles//Rhez/...//Rhez.mas`, which `netdl_path_check`'s (correct) empty-segment rule
  holds → the client refuses; **fixed** in `game/netdl_host.c` by collapsing duplicate slashes
  (UNC lead preserved), commit `968b760`; (3) the fix build raced both sides green
  (`host_begins=1 client_begins=1`, host `1 client(s)` at 60 Hz / 0.00 % loss, client
  `Synchronizing game` + car states at ~207/s). Honest observation kept: the client reported
  `own slot -1` while receiving the world (never took a car in the window). **The standing
  "never session-verified" line in CAPABILITIES/MULTIPLAYER now needs its post-AA2 wording** —
  two-instance loopback is verified; two-PC/Internet trials stay the external tester's.
- **Round-3 tooling closures landed together:** AK2 (fresh-clone preflight fetches pinned zlib/Lua
  like CI; the `--lua` root-vs-src bug that silently skipped `theme.c`/`theme_api.c` locally —
  `check_build` now compiles 365 sources with only `bink.c` skipped; `gen_physrp --check` added to
  `build-check.yml`; actions SHA-pinned; acceptance `PREFLIGHT_NORMAL_RC=0`, every step green),
  AK3 (`--wineprefix` + the V6 concurrency rule in both smoke headers), AK6 (shellcheck gate in
  preflight + usage-on-misuse for the hand-argv tools), AK7 (raise-to-hard `ulimit` guard in all
  six heavy scripts), AI3 (`scripts/gmtsurvey_check.sh` wired into `sanity` normal/full — four
  structural invariants, baseline-free by design, live PASS at 45,859 census lines), AI4 (the
  distance floor's load-victim triage rule in both headers), AI5 (package staleness printed by
  `dist_info`), AI1 (the UI smoke's coverage inventory: 10 pages + the 24-step click-through; the
  gaps listed), AG1 (`scripts/sync_evidence_backup.sh` + the sanity check; the whole 8,043-file
  evidence tree mirrored and SHA-256-verified under `$HOME/open-gtr2-backups/evidence-2026-12-15/`).
- **Pushed the round-3 session: 17 commits, `0ecddf5..e1c67fd`** (fresh explicit request, 2026-12-16;
  hook gate `OPENGTR2_PUSH_OK=1`).

## 2026-12-15 23:20:00 -0500

- **AH2 closed — every knowledge round-3 finding dispositioned (all ten items):** beyond the
  earlier entries — the three **new topics**: **`gtr2-fidelity-gap-list.md`** (the master
  spec↔code record: what `evidence/y1_fidelity_gaps.md` holds, its A/B/C shape, the
  fixed/measured-zero/recorded dispositions, and where the durable mirror is),
  **`gtr2-texture-pipeline.md`** (B1's fixed `.DDS`-first search order, A1's live mip-filter
  flags, A2's `w68` cap census 19,572/5,304/1,107 → the end-to-end clamp with 106 live
  truncations, A3's measured-zero, the 4096/8192 limits), and
  **`roster-sweep-methodology.md`** (case selection incl. RF1's `-iname` gdb quirk, persistent
  verdicts + `--skip-done`, the clamped jobs, **the two-run rule**, and the closed verdicts:
  GTR2 145/145 + 34/34 + Zhuhai 144/145, RF1 271/272 with AC3's stocklist correction) — all
  three indexed, and INDEX row 19's roster keywords now resolve into the roster topic. Also:
  `local-test-installs.md`'s three open questions answered with measured numbers (6.0 G / 1.5 G,
  no `Mods/` directory, subset answered-by-practice); the **MVP historical-marked**
  (`codebase-strategy.md`'s four items each carry its "→ done" and `SUMMARY.md` calls it
  achieved); the two stale headings re-pointed (`gtr2-safety-car-and-traffic.md`'s "Still open
  (mechanism 2)" and `gtr2-grid-placement.md`'s "Open / next" now cite the inherited-gap
  verdicts); and the small cleanups (`wine-setup.md`'s split sentence repaired,
  `wtcc_bf.h`'s licence-header question **closed — the file carries none**,
  `open-rfactor-porting.md`'s open questions answered-by-pointer to the menu-flow topic and the
  gap list).

## 2026-12-15 22:35:00 -0500

- **AE1 verified and closed (2026-12-15):** the GTR2 GMT material decode passed its full chain at `e9a6f15` — build RC=0 → **GTR2 normal gate 3/3 PASS** (`programs 12 (failed 0)` every case, 0 texture-not-loaded) → **RF1 quick control 1/1 PASS** → a `gmtsurvey` race census (45,859 lines vs the pre-AE1 15,790) whose diff shows **569 materials changed, 0 added, 0 removed**: 13+ real shader families now reach program selection (`L0NOLIGHTING`, `L0SPECULART0`, `L0CMAPT0`, `L0DIFFUSET0T1/XT1`, `L01`…`L04`, …), stage `type` 0–21 (was all 1), `op`/`aref`/`flags` decoded (`evidence/ae1_verify/`). `topics/gtr2-gmt-format.md` re-triaged to post-AE1: "Port status today" → the implemented layout + the deliberate remaining heuristics, the AE1 scope list marked done, a Verification section added, and the open questions narrowed (**closed:** stage-record size, chroma/key location = the record's `0x80` bit; **kept open:** level-to-stage binding — why `levels[0].count` stays 1 —, the 4 UV sets' storage, the tail prelude, the parameter words beyond the decoded set). `INDEX.md`'s GMT row updated with it.
- **Round-3 plan + the four-sweep investigation (2026-12-15):** `docs/MISSION.md` rewritten around the live plan — carried-open AE1/Z8/AA2/AA3/AA5/Y4/AC6, new Y6 (GTR2 `.mnu` stub-menu fallback) and Y7 (parked-SC solidity on GTR2), workstreams **AF–AK** (upstream's 2 post-0.8.1 commits, evidence durability vs the 10-day reaper, sweep dispositions, verification-depth gaps, tooling/CI hardening, closeout); AGENTS/README repointed. The four sweep reports are persisted under `evidence/ah1_sweeps/` (docs, code, knowledge, verification-state). Knowledge fixes landed with it: **the false open question killed** (SUMMARY:24 + `gtr2-ground-hat.md`'s stale caveat/Remaining line — the f64 + SC-fix gate-protocol run *was* made and settled, table at the topic), **INDEX's broken table repaired** (blank lines at :30/:32/:34 had stopped rows multiplayer/ISI/mod-flow from rendering), INDEX keywords filled (gmtsurvey/census, mip/w68/DDS, gap list/fidelity, sanity/check_all/check_docs, gates/closeout) and a **stocklist/catalogue row** added.
- **Closures recorded here for the first time (they existed only in the mission):** **AC1 final** — `sanity.sh` quick and normal ALL GREEN (`evidence/sanity_ac1_quick4/`, `evidence/sanity_ac1_normal/`; three real defects found and fixed on the way); **AC2** — the `check_all` baseline recorded at `27dc3a3` and demonstrated with `--baseline` (32+32 identical outputs, same smoke verdict; refresh policy in ARCHITECTURE); **AC4** — the permanent `gmtsurvey` census on both installs (RF1 184,429 lines, GTR2 15,790) with `tools/gmtsurvey_diff.py`; **Y1 closed as a whole** — every A/B/C gap fixed-and-reverified or recorded (`evidence/y1_fidelity_gaps.md`).

## 2026-12-15 17:31:00 -0500

- **The shared, capped `/tmp` is now monitored and defended, not just documented** (`knowledge/topics/tmp-cleanup-and-limits.md` gains "Living with a shared, capped `/tmp`"): `scripts/check_limits.sh` prints the mount's used/free **and** the scratch root against the soft 32 / hard 64 GiB policy and fails at ≥90 % mount or the hard limit (≥75 % / ≥32 GiB warn); `open_gtr2_check_free` is a pre-flight wired into all three smokes, both MSVC builds and the SDK7 extractor — it refuses **before** writing, with need/free/capacity/what-to-clean, instead of an ENOSPC cascade, and treats an unreadable `df` as a warning rather than a blocker; `open_gtr2_gc` removes this uid's abandoned per-run dirs (uid-checked, never the state root, never another account's) and runs automatically in the MSVC builds, whose keep-N prune only fires after a *success*; `extract_sdk7` drops its ~1 GiB of cab intermediates on exit. **The rule that makes it necessary:** every temporary name is a random `mktemp` name because the filesystem is shared — the state root is the single fixed name (`0700`, owner-validated, citations must resolve), and `/tmp/opencode` belonging to another account is the proof.
- **Measured this session, recorded as evidence:** (a) a co-tenant pushed `/tmp` 40 % → 81 % in minutes mid-suite; (b) **the UI smoke was spending 36 GB of the shared mount per run** — `cp -a` of the whole 37 GB `dist/rfpc` (36 GB of it `run/` per-case caches from past sweeps) followed by `rm -rf "$WORK/run"` three lines later; fixed by excluding `run/` and seeding only the shipped SPIR-V cache (**37 GB → 154 MB**, `scripts/smoke_gtr2_ui_wine.sh`); (c) `gtr2_slots` **FAILED during that I/O storm on a distance gate** (`ai_path=1892/1897` vs ≥2000 m, 150 s timeout, `perf=11` — starved host, green=1, no crashes/NaN) and **did not reproduce**: PASS at 5278/5230, then a clean `result pass=2 fail=0` exit 0; (d) **editing a script while it runs corrupts it** — bash re-reads the file, so a 3-line insert mid-run shifted the offset and the script died at EOF with `unexpected EOF while looking for matching '"'` *after* writing correct verdicts. Never edit a running script; `bash -n` afterwards.

## 2026-12-15 17:05:00 -0500

- **Scratch-root rule inverted (2026-12-15, second move of the day):** `knowledge/topics/tmp-cleanup-and-limits.md` rewritten from "`$HOME/tmp` limits + the 192 GB incident" into the full record — **state → `${TMPDIR:-/tmp}/open-gtr2`, per-run → `mktemp -d "${TMPDIR:-/tmp}/<name>.XXXXXX"`, both from the new `scripts/lib_scratch.sh`** (why state *cannot* be `mktemp`: the next run and ~60 doc citations need a stable name), the migration numbers (34,399 files / 12,732,952,944 B, 32 symlinks rewritten, no compatibility alias), and the three host facts that now govern the root: a **shared 64 GB mount**, **`systemd-tmpfiles` 10-day reaping** with no root to exempt paths, and **`/tmp/opencode` belonging to another account**. `AGENTS.md` carries the rule (the old `$HOME/tmp` limits bullet is replaced), `DEPENDENCIES.md` inverts its "prefer `$HOME/tmp`, don't hard-wire `/tmp`" note, and `knowledge/INDEX.md`'s row is retitled with the new keywords (TMPDIR, mktemp, lib_scratch, open-gtr2, 10-day clean). All living topics' evidence citations were repointed; `CHANGES.md`, `MISSION_ARCHIVE.md` and older changelog entries keep their historical paths.

## 2026-12-15 11:00:00 -0500

- **AC3 root cause (2026-12-15):** the six 'series-bound' RF1 cars were never in the catalogue — `entry_left_out` (`modfs.c`) dropped them under `Mods folder only` because `stocklist_names.c` came from **upstream's author's different 1.255 copy** (proved by a three-layer probe: walk drops, raw Win32 enumeration perfect, `stocklist.py check` = 32 beyond/170 missing). Regenerated from `../isimotor/RF1Vanilla` → `check` 0/0, `catalog: 272/39`, the six race 6/6. **The diagnostic:** a short catalogue count → `stocklist.py check <root>` first (PORTING's stocklist section). Z6's 'series-bound' disposition corrected.
- **AC5 hole-check verdict (2026-12-15):** `gtr2-ground-hat.md` gains the 03099-cluster section — the shipped `4Zhuhai.hat` has **no ground** at 7 of 8 crash points (**inherited gap confirmed** for Z7's FAIL; road surfaces agree exactly where both exist) plus a new recorded observation: a port-only flat surface at y=22.068 the shipped file never carries (`evidence/ac5_zhuhai/hole_check.log`).
- **B2 milestone + B3 fix (2026-12-15):** new topic **`gtr2-gmt-format.md`** — the GTR2/GTL GMT material tail's verified layout (RF1-identical header, level blocks carrying the real shader names, the 100%-consistent shader-to-type map over 216 materials, ~172 B multi-stage stage records) against `gmt2_read_materials`' heuristics, with the open questions and the **AE1** implementation scope; **B3** fixed the same day (uv_set = the spec's rank rule — scan: 8,368 materials, base w112 always 0, fix byte-identical, smokes PASS). Also: `scripts/sanity.sh` (AC1 draft) and the wired orphan-doc check in `check_docs`.
- **A2 implemented + verified (2026-12-15, `b99a0d6`):** the `w68` mip-level cap is threaded end-to-end (API `max_levels`, `dds_make`/`rgba_make` choke points, car `TexUse`/`GmtStage.mip_levels`, track `g_tex_mip_levels`/`TexReq.max_levels`, estimates); gate smokes PASS with **106 live truncations across 38 files** (`evidence/a2_probe/`), final-state sanity in `evidence/a2_final/`. AD1-AD4 + AB1-AB4 also closed the same day (docs/knowledge/records sweeps; both port-TODO schedules inventoried in the gap list's AD4 section; `gen_physrp --check` fixed and wired into preflight — `4e2e097`).
- **Sweeps + Y1 dispositions (the knowledge half of 2026-12-15):** **Z6 closed** — RF1 roster 265/272, every FAIL dispositioned by the two-run rule (6 **series-bound** = RF1 vehicles needing a series context the autotest doesn't set; 1 reproduced RhezRC_06 player-crash content note; 4 one-offs passed the confirm). **Z7 closed** — Zhuhai 144/145; 03099's relocations classified as **V4's inherited-hole class**. **Y1:** A1 (stage mip-filter flags) verified RF1 2/2 + GTR2 3/3 — and the content census proved the flags live (`0x18` = MIPS|MIPFILTER1); **A3 closed measured-zero** (no installed stage carries `0x100`); **A2 content-confirmed** by the temporary Y1PROBE census (19,572 stages: 5,304 with `w68>0`, **1,107 need the unenforced cap**) — `evidence/y1_probe/`. The **crash post-mortem** (silent server death in a fork-heavy window; ulimit leading; thread-vs-process method corrected in discipline §13 item 7) and the **INDEX detail audit** (9 size-era trims restored) round out the day — `evidence/crash_postmortem_20261215.txt`.

## 2026-12-15 01:15:00 -0500

- **All size rules are now SOFT, warn-only (user, 2026-12-15 — the second change today).**
  AGENTS.md's target dropped **12 → 8 KiB**, and the knowledge master indexes' **16 KiB rule
  no longer FAILS** — it warns. `check_docs.py`: `SOFT_SIZE_LIMITS` now holds all four files,
  the hard `SIZE_LIMITS` tier is empty (kept for any rule made hard again). Proven both ways:
  AGENTS at 14439 B → `size target (soft, warn only)` + `status=OK`; a planted 17369 B INDEX
  → warning + `status=OK` (previously FAIL). **This supersedes the 00:40 entry's "indexes
  keep the HARD rule / planted FAILs" record.** Also: AGENTS's *Reference knowledge* section
  was replaced wholesale with the user's expanded version (per-file duties, the
  consult-then-origins workflow, indexing duties, examination-depth honesty, and the
  progressive-disclosure rules) — which is where the 8 KiB target now lives.

## 2026-12-15 01:05:00 -0500

- **`$HOME/tmp` cleanup documented in the knowledge base** (was mission+AGENTS only): new
  topic `topics/tmp-cleanup-and-limits.md` — the soft-32/hard-64 GB policy, the 192 GB /
  `/home`-100% incident and its cause (RF1 per-case wine prefixes, 280 × ~625 MB), the exact
  deleted/moved lists (incl. the three scrub backups now at `$HOME/open-gtr2-backups/`),
  what stays in tmp and why (game-installs, evidence, shared + per-slot prefixes), the
  review commands, and the do-not-delete list. INDEX: attached to the Wine setup row (with
  its stale `per-case display` keyword corrected to per-slot semantics); SOURCES gained the
  backups row; the mission's clean-out bullet cross-links the topic.

## 2026-12-15 00:40:00 -0500

- **AGENTS.md's 12 KiB cap is a SOFT limit (user, 2026-12-15)** - `check_docs.py` now has two size
  tiers: `SOFT_SIZE_LIMITS` (AGENTS.md: prints `size warning (soft limit)` and passes) vs `SIZE_LIMITS`
  (the three knowledge master indexes: still ERROR/FAIL at 16 KiB, re-proven with a planted 17307 B
  INDEX). Rationale: instruction detail must not compete with a byte cap. A review of the session's
  byte-fight trims found six losses and **restored every one** (realtime/per-channel/IO-throughput
  logging, smoke/changed-path + integration + comprehensive + documented + pre-push in the mode rule,
  data structures/layout + only proven net wins, priority/dependency + acceptance gate + explicitly in
  the mission bullet, repository settings + fresh in the R8 note, and the full `$HOME/tmp` rule
  wording) - AGENTS is 12726 B and warning-only.

## 2026-12-14 17:05:00 -0500

- **The X–AA plan's first half landed (14 tasks) — what is now true:** CI parity is **complete**
  (rootless clang via `scripts/fetch_fuzzclang.sh`; preflight normal with zero skips); `check_all.py`
  has `--mode`; the RF1 smoke has roster flags; the **GTR2 mod flow is proven end to end**
  (`topics/gtr2-mod-flow.md` — archive-only car raced, with the `brings 0 VEH` counter nuance);
  the **fidelity gap list exists** (`evidence/y1_fidelity_gaps.md`: A1–A13/B1–B12/C, spec↔code) and
  its first fixes are in (stale notes struck; the track texture search order corrected to the spec's
  `.DDS`-first; stage mip-filter flags 0x10/0x20 honoured); the **multiplayer state is recorded**
  (`topics/multiplayer-state.md` — built and fuzzed, never session-verified here); both ISI archives
  are indexed (`topics/isi-simwiki-archives.md`); binary-TRK decided **not needed locally** (380
  `.trk`, 0 binary); tagging stays shelved. Mission `docs/MISSION.md` is the X–AA plan (Q–W archived).

## 2026-12-14 16:45:00 -0500

- **Workstream W completed and the next plan (X–AA) written — what is now true.** The roster
  finished at **145/145 cars PASS** on 4Dubai (two re-run rounds; every non-PASS row explained as
  load/kill pollution or one transient crash-loop — **zero defects**) plus the **10/10 second-track
  sample** on 4Zhuhai; `CAPABILITIES.md` carries the roster-coverage statement; the gates were
  re-based on the final harness (RF1 2/2, GTR2 3/3, `check_docs --mode full` OK) and the release
  rebuilt at the final commit (`BUILD_INFO == HEAD`). The mission is now the **X–AA** plan (X docs/
  knowledge/code findings remediation, Y GTR2 fidelity & content, Z verification parity, AA
  multiplayer), Q–W history moved to `docs/MISSION_ARCHIVE.md`, and three decisions landed:
  **binary-TRK not needed locally** (380 `.trk` scanned, 0 binary), **tagging shelved** (no tag, no
  `VERSION` bump), `tools/check_all.py` gained `--mode quick|normal|full` (AGENTS' recurring-check
  rule). The knowledge fixes in this entry's session: stale INDEX rows (byte-8, NPROC, roster
  over-promise + the raw `|` that split its cell), the docs map gained the plan/instructions row and
  the translation/mechanics files, `SUMMARY` records the evidence-path prefix, and the
  licensing/ground-hat/grid/autotest topics lost their stale markers.

## 2026-12-14 11:30:00 -0500

- **The roster robustness work landed (W4/W5/W11/W13/W15) — what is now true:** verdicts
  **persist** in `$LOGDIR/results/<idx>` in both smokes, `--skip-done` resumes from them, and
  `--jobs` auto-clamps to the NPROC budget (`(ulimit −u − 150) ÷ 100`); the summarizer reads the
  durable directory with **INTERRUPTED classified first** (`rc != 124` or `dt < 0.9 × timeout`,
  so a killed run's `begin=0` is never a car verdict) — its own test caught two bugs (the `inf`
  regex gap and the `car_` prefix). Discipline §13 gained two traps from real incidents: **one
  quoting layer per shell** (a double-quoting bug put a quote-named directory inside the repo)
  and **never name-kill processes you do not own** (the RF1 test's `pgrep -x rfpc.exe` cleanup
  killed the roster sweep's cases — 25 INTERRUPTED rows). The sweep itself completed:
  **145/145 parsed, 77 PASS**, with the 68 non-PASS verdicts in W2's re-run batch
  (`evidence/roster/`).

## 2026-12-14 00:20:00 -0500

- **What is now true after the release (recorded 2026-12-14):**
  (1) **Every doc is discoverable through the index.** `knowledge/INDEX.md` gained a
  "Repository documentation" map — keyworded areas for the whole of `docs/`, the explicit list of
  all 80 spec filenames, the root files, the hooks and the knowledge core — so the strict chain
  `AGENTS.md → knowledge/INDEX.md → file` has **zero gaps** (two audits: reachability `f97d4aa`,
  strict `d16fd3d`). The size rules that protect those files are no longer prose: `check_docs`
  now fails when AGENTS.md exceeds 12 KiB or a master index exceeds 16 KiB (W6 — AGENTS had sat
  **one byte** under the limit).
  (2) **Resource limits are measured, not guessed.** The probe (`evidence/nproc_probe.c`) proved
  this kernel charges **threads** to `RLIMIT_NPROC`: a single-threaded program died at its 61st
  thread because the *user total* hit 500, and its `fork()` failed at the same wall — both
  incident signatures from one ceiling. `scripts/check_limits.sh` derives the safe `--jobs`
  (`(NPROC−150)÷100`); the smoke scripts **self-raise soft→hard** at startup; the user raised
  `limits.conf` to 1024/2048 (effective at the **next login** — `pam_limits` runs at session open,
  so running sessions keep the old values). Discipline **§13** now carries the whole waiting
  contract: the background-result notification *is* the wait, `state="cancelled"` means
  killed-not-finished, pause/continue must cover **all** process groups (`ps -g` selects by
  *name* — use `ps -eo pid,pgid,sid,stat`), keep pauses to seconds, never edit a running script,
  and never pipe a long producer into `head`/`grep` (SIGPIPE — hit twice).
  (3) **Roster-sweep tooling and its lesson:** `--cars` on the GTR2 smoke, per-slot wine prefixes,
  warm-cache seeding (rain-exposure bake ≈6.5 s/car at load 10), and the durable finding that an
  **emit-at-end run killed mid-way has zero verdicts** (three attempts, three times) — which is
  why the mission's W4 (persist per-case verdicts + `--skip-done`) exists.

## 2026-12-13 15:05:00 -0500

- **Workstream V (the objective-review session): what is now true and should not be re-derived.**
  (1) **AddressSanitizer runs locally without root and without clang** — `scripts/fetch_sanitizers.sh`
  (`dnf download` + `rpm2cpio` into gitignored `build/sanitizers`, SHA-256 manifest, a planted-overflow
  canary AddressSanitizer must catch), `--asan` on `tools/{netfuzz,filefuzz}/build.py`, and a
  `ci_preflight.sh` step; measured 30 s runs of both fuzzers rc=0 with 34/585 ASan symbols vs **0** in
  the zig build. The dead ends are now documented instead of retried: **zig ships no ASan runtime**, and
  `zig cc -fsanitize=fuzzer` links *zig's own* fuzzer (needs `runner_stop_input_poller` from
  `test_runner.zig`, provides no `LLVMFuzzerRunDriver`) — the exact failure the preflight already
  recorded. (2) **Concurrent smokes fixed (V6):** the three ways concurrent wine runs collide and their
  measured fixes are written up in `topics/wine-setup.md` ("Concurrent runs: one X display AND one wine
  prefix per case") — focus pause (S8), the dead-display cascade, and the shared-prefix `BadWindow` id-
  space race (1/3 crashed per iteration vs 0/9 with per-case prefixes). (3) **The proprietary/binary
  guard exists:** `scripts/check_tracked_assets.sh` (R9's game-asset extension list, artifact
  extensions, binary content outside `packs/`/`themes/`, `__pycache__`) wired into
  `.githooks/pre-commit` (refusal tested) and the preflight; its negative test caught a real bug in it
  (`file` pads batched output, so the match had to be `:[[:space:]]+binary$`). (4) **Gates 1/2/5/6 +
  the preflight were re-evidenced at `a5991fc`** (`evidence/v3_gates_at_final_head.txt`), and the
  classified stale-SHA scan over this project's docs reports `ours-invalid=0` (the only stale one was
  `4353407` → the commit now called `a5888ae`).

## 2026-12-13 01:50:00 -0500

- **R10 done — the git history was rewritten to remove the account name** (on the user's explicit instruction,
  which AGENTS.md requires for any history rewrite). Two `git filter-repo` passes over all 230 commits:
  `/home/<account>` → `$HOME` in every blob and in commit messages, the identity `<account>@localhost` →
  `agent@localhost`, **every `*.pyc` dropped from history** (42 blobs; a binary cannot be redacted, so it is
  removed), then the bare name (`<account>@localhost` in prose, the old `/tmp/<account>-xvfb.log`) → `agent`.
  **All five acceptance counts are 0**, including the bare name in *every* blob of the history, not just in
  diffs. Upstream's 14 cherry-picked commits kept their own identity and their own SHAs (nothing in them
  changed).
  **Three consequences worth remembering:** (1) **every commit SHA changed** — 211 references across 15
  tracked files were remapped, and one bytecode-only commit became empty and was dropped (230 → 229), so a
  push after this needs `--force`; (2) **commit messages written before the rewrite still cite pre-rewrite
  SHAs** — a message cannot reference its own descendants' final hashes, so there is no fixed point, and the
  old SHAs live only in the backup; (3) **a full un-redacted mirror sits at
  `$HOME/tmp/opencode/backup_pre_r10.git`** (119 MB) — it is the rollback path, it must not be published, and
  it should be deleted once the rewrite is confirmed.
  Also recorded by user decision the same day: **Q7 cancelled** (GitHub is a git remote only — nothing is to be
  run there) and **U1–U3 deferred** (no Windows environment for testing for now), so the mission's remaining
  genuinely-open task is **S6**, the 34-track sweep that AGENTS.md reserves for an explicit request.

## 2026-12-12 16:55:00 -0500

- **Workstream T (tooling/knowledge) and S1 — what is now true and should not be re-derived.**
  (1) **`tools/check_all.py` runs on this host** and its `--mode`-independent run is **green end to end**
  (`CHECK_ALL_RC=0`: `check_build` 363/0, `code_quality`, `compileall`, `doc_refs`, both bench precisions
  "32 identical, 0 different" against a baseline, and the RF1 smoke's verdict equal to the baseline's). Three
  separate defects had to be fixed to get there: it ran `doc_refs.py` under the host's Python 3.9 (which
  cannot parse that script's possessive-quantifier regex) — it now picks a Python ≥ 3.11; it **skipped the
  smoke entirely on a non-Windows host** — it now runs it under Wine through `scripts/smoke_rf1_wine.sh` and
  compares the PASS/FAIL verdict (only the verdict: that script stops at a wall-clock timeout, so the
  distances depend on the host's speed); and it invoked `check_build` with **no `--target`**, which on this
  host makes zig 0.16's clang frontend **segfault (exit 139) on the same three files every time**
  (`mbody_unrolled.c`, `physrp_mb.c`, the harness) while CI's exact command (`--lua` + `--target
  x86_64-linux-gnu`) compiles 365/0. **Match CI's invocation**; `check_build.py` also retries once on a
  frontend crash, since that is the compiler dying, not the code.
  (2) **`tools/minidump_bt.py`** is the crash-symbolisation technique as a command (T1), and
  `build_pc_msvc_full.sh` links with `/MAP` by default now. The trap it taught: **a map only symbolises
  dumps from its own link** — the saved dump's build never wrote one, and the only map here is an
  experimental relink whose `.text` differs in 3.4 MB of 6.4 MB, so it names `memset` where the fault is in
  `strchr`. Validate a map against the exe's hash before trusting a result.
  (3) **`scripts/ci_preflight.sh` now says what CI actually runs**: `build-check.yml` has **eight** steps
  (four fuzzer runs, no `check_docs`) and its two **libFuzzer** runs need a `clang` this host has not got
  (`zig cc -fsanitize=fuzzer` fails to link: undefined `runner_stop_input_poller`), so those two are
  **skipped with that reason** here (Q7 was later cancelled 2026-12-13 — GitHub is a git remote only —
  so a hosted run never happens; the ASan runs are what run locally). Earlier "seven steps of build-check.yml"
  wording in AGENTS/MISSION was wrong and has been corrected.
  (4) **T2** the upstream-sync routine is written down (`knowledge/SOURCES.md`, "Upstream sync routine", with
  Q1 as the worked example) and indexed; **T4** a version/tag plan (`v0.9.0`, `VERSION` moving only at
  that tag) — **shelved 2026-12-14 by user decision: no tag, no `VERSION` bump, no pending action**
  (recorded in `docs/MISSION.md`).
  (5) **T5, the independent review, is the most useful thing in this batch**: a fresh-context reviewer
  re-ran the claims itself and found that the shipped zips predate HEAD, that R10's acceptance test could not
  see the 204 `<account>@localhost` identities or the 5 commit messages carrying the path, that the tree had
  crept back to 9 occurrences of the account name *because the mission recorded the measurement*, and that
  gate 2's written text (`crash-track=0`) is not the criterion that has been executed. All accepted; the
  fixes are in the same commits.

## 2026-12-12 15:45:00 -0500

- **Workstream R (publication readiness) — R1–R7 and R9 `[x]`; R8 external, R10 new.** What is now true and
  should not be re-derived: (1) **`$HOME` is the only form of the machine-local root in the tree** — 125
  occurrences of the account name across 64 files became `$HOME/...` in 27 files, every one of them in an
  expandable context, so the scripts still run (`build_pc_linux.sh` resolves `VULKAN_SDK`, the RF1 smoke passes
  on its new defaults). `/home/agentshare` (53 in 19 files) and the `gtr2.1` mention are **kept on purpose**: the
  doc checker *requires* the former in `AGENTS.md`/`DEPENDENCIES.md`, and the latter is the clean-room rule
  itself. (2) `SECURITY.md`, both issue-template contact links and `FUNDING.yml` now name
  `shovas/gtr2-open-engine` (the slug is `git remote get-url origin`); `FUNDING.yml` was **repointed** at this
  project's own address (README's "Support My Work") rather than deleted, because one exists. (3)
  `docs/CONTRIBUTING.md` was rewritten for Open-GTR2 with an explicit policy — issues and pull requests welcome,
  behaviour changes discussed in an issue first — keeping the three section headings the code and workflows cite
  by name (`Required checks`, `The checks GitHub runs`, `Clean room (non-negotiable)`), and `docs/ROADMAP.md`'s
  preamble (which still claimed "no pull requests") was corrected with it. (4) The nine tools upstream keeps in
  its **private** repository are named as such everywhere they were cited (a blanket statement in
  `docs/PORTING.md`'s preamble, inline wording elsewhere), and `tools/check_all.py` already skipped `site_stats`
  with its reason. (5) **R9's finding, the one thing to remember:** redacting the tree does not redact the
  history — `/home/<account>` survives in **1226 occurrences over 53 commits** (plus 42 historical `.pyc`), so
  publishing as-is would expose the account name and machine layout; fixing it is **R10** and needs an explicit
  user request because it rewrites history (filter-repo, or publish a squashed history). Secrets: **0** in all
  2373 reachable blobs; game-asset extensions: **0** anywhere in the history's paths.

## 2026-12-12 15:15:00 -0500

- **Workstream Q (CI green) done — Q1–Q6 `[x]`; Q7 (Actions on the push) was later CANCELLED by user decision 2026-12-13 — GitHub is a git remote only.** What it took,
  recorded so it is not re-derived: (1) **our git history and upstream's are unrelated** — the 0.8.0
  baseline was imported as a snapshot, so `git merge upstream/main` refuses with *"refusing to merge
  unrelated histories"*; upstream's two CI fixes were **cherry-picked** (`34fd903`, `504921b`, author and
  message kept), and "caught up" is proven with `git diff HEAD upstream/main -- <files>`, never with
  `HEAD..upstream/main`, which lists every upstream commit. (2) `ec971ca` shipped a **syntactically broken
  `tools/code_quality.py`** (`if hidden:` with no body) and `filefuzz/whole_ai.c` without
  `ai_formwatch.c`; upstream fixed both right after the tag. (3) The three readability figures were ours:
  `missing_headers` (the SPDX sweep had added a licence line without the copyright/description the tool
  wants — `game/jca.c`, `game/jca.h`, `game/port.h`), `exe_addresses` (two `sub_…` landmarks in comments
  that `docs/specs/exe_map.md` already carries), and `long_functions` — fixed by **splitting the four
  functions the way upstream already had** (`main` 180→106 via `bootstrap_select`, `track_load` 194→138
  via `track_read_scene_text` + `track_scene_broken`, `track_unload` 161→120 via `track_unload_buffers`,
  `bot_make` 162→146 via `bot_pose_model`), no `EXCEPTIONS` needed, smokes green after each. (4) This host
  needs **two interpreters**: `python3` for everything importing `ziglang`, `python3.11`+ for `doc_refs.py`
  — one for both produced 366 fake compile failures. All of it is wrapped in the new
  **`scripts/ci_preflight.sh`** (`--mode quick|normal|full`, `--base origin/main`, cache outside the tree),
  whose `--mode normal` run is green end to end (`evidence/q5_ci_preflight.txt`). A one-line warning fix
  also landed: `game/mas.c`'s `GameData/*` inside a block comment, so a clean build is **0 warnings**.

## 2026-12-12 13:55:00 -0500

- **`docs/MISSION.md` rewritten as the current mission document; its history moved to `docs/MISSION_ARCHIVE.md`.**
  The live document now carries: the unchanged acceptance gates, the gate table re-evidenced at HEAD
  `32ae8c7`, the measured current state (rebase complete; **CI red**, publication blockers listed), and the
  **new detailed plan — workstreams Q–U**: **Q** make this repository's own CI green (merge upstream's two
  commits `63c6c25`/`18a0db3` that fix `code_quality.py`'s syntax and `filefuzz`'s missing
  `ai_formwatch.c` include; then `missing_headers` 3 → 0, `exe_addresses` 2 → 0, `long_functions` 4 → 0;
  one recorded preflight; a `ci_preflight.sh`; push-and-watch-Actions), **R** publication readiness (redact
  the 125 machine-local path occurrences in 64 files plus 50 more in 18, repoint `SECURITY.md`/issue
  templates/`FUNDING.yml`, rewrite `CONTRIBUTING.md`, untrack 38 `.pyc`, fix 9 docs pointing at absent
  tools, GitHub settings, re-scan), **S** verification depth (`check_all.py`, `make_release --mode full`, the `strtof` A/B,
  normalising gate 2 against timeout/load, K11 follow-ups), **T** tooling/knowledge (`tools/minidump_bt.py`
  for the crash-dmp + `/MAP` technique that found the `strtok_r` crash, upstream-sync policy, tag decision,
  independent review) and **U** the external Windows items (gate 4, PowerShell smoke, first `build-pc.yml`
  run). Everything from "Post-closeout maintenance (2026-12-11)" downwards — the handoffs, the 2026-12-10
  state/problems, the full H–P task text, A–G, the phases and the old evidence index — is preserved verbatim
  in `docs/MISSION_ARCHIVE.md`, so no audit trail is lost (discipline §10). `AGENTS.md` now points at the
  current mission document by name and describes Q–U.

## 2026-12-12 01:50:00 -0500

- **`topics/msvc-probe-build.md` — the merge re-opened the strtok_r trap, and it crashed the MSVC RF1
  smoke.** The topic's old entry said the fix was "manual in-place tokenization in `game/track.c` + a
  portable `strtok_r` shim"; taking upstream's `ter_commit` brought the calls back, and **no header
  declares `strtok_r`** (MSVC's `<string.h>` has `strtok_s` only) → implicit `int` return → truncated,
  sign-extended token pointer → `strchr(tok, '=')` faulted at `0xffffffffbcc3b481`. Found from the
  minidump the build writes (`run/crash.dmp`: exception address → module base, thread stack, addresses
  mapped through a `/MAP` link — **the script's object order matters**: a naive `find | sort` links in a
  different order, shifts every address and makes the symbols useless). Corroborated by the per-object
  log's `C4047` at `track_gdb.c:438/498` and `theme.c:266` — the only implicit declarations in 354
  objects. Fixed in `msvc_compat.h`; RF1 quick + GTR2 quick PASS on the MSVC package after. Also new in
  this topic's area: `PLAT_SRCS` must mirror `platforms/pc/CMakeLists.txt` (it had been left at the 0.8.0
  shape: 160 unresolved externals) and `build_pc_msvc_full.sh` now exits 1 on a failed link instead of
  logging `BLOCKER` and returning 0.

## 2026-12-12 00:20:00 -0500

- **`topics/upstream-licensing.md` — Option B executed: the tree is MPL-2.0, and the jca provenance is now
  verified against the sources it came from.** The rebase onto Open-rFactor 0.8.1 (`ec971ca`) is complete
  (workstream P1–P6), so the topic's "To do (pending the A/B/C decision)" is closed out with what actually
  happened and two corrections to its assumptions: (a) `game/jca.c`/`game/jca.h` are **MPL-2.0**, not
  GPL-3.0-or-later — they are our own reader, and P4 set MPL for our own code files; (b) the jca tables and
  tools are **GPL-2.0-or-later**, not plain "GPLv2": wtcced's `wtcced.c`/`utils.c` headers read "version 2 …
  or (at your option) any later version". Provenance, checked against the wtcced sources in
  `$HOME/tmp/opencode/wtcced/`: all three S-tables = `wtcc_bf.h`'s `wtcc_bf_key[3][4096]` (first
  1024 words each), all four version keys = `wtcced.c`'s `ver01/23/45/67_key` byte for byte, and the
  P-array = `bfp[]` **and** π's hex digits computed independently with Machin's formula (18/18 words match;
  `evidence/p4_jca_pi_verification.txt`). Also new: `THIRD_PARTY_NOTICES.md` had **no JCA row at all** — it
  does now. SPDX census after the sweep: 654 MPL-2.0 / 9 MIT / 4 GPL-3.0-or-later (upstream's own scripts) /
  4 GPL-2.0-or-later / 2 LicenseRef-Open-rFactor-Launcher.
- **P3's displaced-line audit closed** (`evidence/p3_displaced_final.txt`): of the 833 lines our side had
  changed before the merge, 0 behaviours are lost — the rest are renames (`g_sky.atlas`, `str_ends_ci`,
  `read_le32`, dynamic menu layers), upstream's own refactors (`lrintf`, `ebest >= e`,
  `pc_crash_install`) or our malloc→fixed-`[260]` choices, each group checked against the tree. The two
  worth remembering: the K11 safety-car condition in `set_traffic` had been dropped by the merge (Donington
  30 → 7 once re-homed), and `build_pc_msvc_full.sh`'s source list had been left at the 0.8.0 shape while
  the script **logged a failed link and exited 0** — a gate that could not fail (now exits 1).

## 2026-12-11 22:00:43 -0500

- **`topics/gtr2-ground-hat.md` — the session-handoff f64 patch was applied and REVERTED; byte 8 stays.**
  Applying `memcpy(&y, r + 4, 8)` in `ship_leaf()` during the 0.8.1 re-homing made the shipped file answer
  Barcelona's **stands/roofs** (relocations from y = 44–79 on the z = −195 straight) — geometry our scene
  ground does not build, which byte 8's near-zero heights had masked. A 3 m plausibility filter was tried
  and rejected (it cut real holes: Donington 15 → 68). Reverted to the gate-validated byte 8 with a KNOWN
  ISSUE comment in the code. Recorded honestly: the A/B is incomplete (the f64 run also lacked the
  safety-car fix and beat byte 8 on Donington 15 vs 48; f64+SC at `--timeout 150` never ran), the sky cars
  (y up to 474) are **not** byte-8 ship answers, and the open question is a hole-vs-coverage filter
  (candidate: AIW-corridor proximity) plus the K10 fourteen re-run. Also this session: `veh_ref`'s GTR2
  fallbacks and the `90b5511` safety-car fix were the two biggest re-homes (see the MISSION session
  handoff for the full run matrix).

## 2026-12-11 17:25:00 -0500

- **New topic `topics/upstream-licensing.md` — upstream relicensed to MPL-2.0; our baseline did not.**
  Open-rFactor 0.8.1 (`ec971ca`, tag `v0.8.1`) moved the engine to **MPL-2.0** with per-file
  `SPDX-License-Identifier: MPL-2.0` + copyright lines, but its NOTICE states versions **≤0.8.0 "stay"
  GPL-3.0-or-later with §7** — and our imported baseline is exactly 0.8.0 (`152bfc8`), so all
  **773 inherited files (728 identical + 45 we modified) remain GPL-3.0-or-later**; 60 files are our
  own, 48 upstream files removed (93 % of the tree is Open-rFactor-derived). The linked exe is
  therefore a GPL work: CC is apt for docs/knowledge only, and any "our license" for code must be
  GPL-compatible. **Audit finding:** `game/jca_tables_gpl2.c` (linked) claims plain "GPLv2", but its
  origin wtcced 0.3.5 is **GPL-2.0-or-later** (verified from the downloaded source headers) and the
  Blowfish tables come from Schneier's reference ("may be freely distributed") — compatible; header to
  be corrected. Options A (GPL code + CC docs, recommended) / B (rebase onto 0.8.1 for MPL, major) /
  C (dual-license our own files) recorded with a pending decision. Sources indexed in `SOURCES.md`
  (agentshare clone, public clone, wtcced archive).

## 2026-12-11 17:02:34 -0500

- **Modified-version marking applied; `NOTICE` rewritten (pre-publication fixes).**
  1. `game/project.h`'s `PROJECT_MODIFIED` was still empty, so every run's log opened with the unmodified
     upstream mention — presenting the build as the original Open-rFactor. It now carries `Open-GTR2`, and
     the line reads `Open-GTR2, modified from Open-rFactor, by retromodding90, https://... (GPL-3.0-or-later, ...)`,
     satisfying upstream Open-rFactor's NOTICE section 7(b) (mention + URL kept) and 7(c) (marked modified,
     not presented as a release) now that the engine source is imported. Mechanism: `main.c` prefixes the
     mention with `PROJECT_MODIFIED` + ", modified from "; upstream documents it in `docs/PORTING_PC.md`
     §69.2. Verified: zig rebuild + RF1 quick smoke PASS, mention at `run/log.txt:2`.
  2. `NOTICE` still described the repository as a documentation-only bootstrap that "does not yet import
     Open-rFactor source code"; rewritten to the imported 0.8.0 baseline (`152bfc8`), the third-party
     licences pointer (`THIRD_PARTY_NOTICES.md`, `licenses/`), the upstream section-7 terms, and how the
     repository meets them. `topics/codebase-strategy.md`'s compliance item marked done.

## 2026-12-11 16:15:00 -0500

- **`topics/gtr2-ground-hat.md` — two recorded findings corrected, one root cause found.**
  1. **The `HAT_Dedicated` record height is an `f64` at byte 4**, not `f32` at byte 8. A record is
     `f32 x` @0, **`f64 y` @4**, `f32 z` @12; `ship_leaf()` (`game/track.c`) copies byte 8 — the
     *high half of that `f64`* — as the triangle's height. Measured at Zhuhai against our built
     ground (147,846 corners, 1 cm): correct field **99.4 %**, byte 8 **0.6 %**. With the correct
     field our ground and the shipped file agree to **≤3 mm** (median 0.0000 m, max 0.003 m over
     1142 shared lattice cells), so the fallback differs in **coverage only** — making this the
     likely cause of K10's seam step and of `NBarcelona`/`3Enna`/`3Estoril` regressing when the
     fallback was enabled. Patch written, **not applied**.
  2. **"47–48 perfectly vertical input triangles; the floor is not in the HATTarget set" was wrong** —
     a degenerate-triangle artifact in the point-in-triangle probe (3,669 of 61,715 input triangles
     have zero XZ area, so the test returned *inside* for every point while `|n_y|/len == 0` read as
     "perfectly vertical"). Re-measured: 5 of the 8 grid points have **no** covering input triangle,
     3 have one floor triangle at y = 0.00, and the box holds **45 floor-like + 41 vertical**
     centroids.
  3. **"0.752 m at Zhuhai's AI grid" was the misread byte-8 value**; the true shipped height is
     **0.001 m**, the same as our ground. The "agrees with the AIW's 0.83 to 8 cm" reasoning was
     therefore measuring the wrong field.
  - Also settled the leaf semantics against a file **the game itself wrote**
    (`RF1Vanilla/UserData/LOG/HAT/TOBAN_LONG.hat`, 63,456 triangles): a leaf's three doubles are the
    **side-middle heights** (99.7 % within 1 cm, 100 % within 5 cm) — which is what
    `tools/hatcheck.py`'s `load_game()` compares, now verified rather than assumed.
  - Evidence: `evidence/handoff_shiphat_record_layout.txt`,
    `evidence/handoff_ground_query_corrected.txt`, `evidence/handoff_runtime_hat_semantics.txt`,
    `evidence/k11_zhuhai_leaf_ordering.txt`, `evidence/k11_zhuhai_corner_match.txt`.

## 2026-12-10 21:15:00 -0500

- Added topic **`gtr2-safety-car-and-traffic.md`**: root cause and fix for the last piece of K11's
  air ejections — a **stationary safety car (`PhysRival.id == -2`) parked on the racing line** at
  Donington (676.4, 3.7). **No GTR2 AIW defines `[AUX]` (34/34)**, so `g_lead.park_ok` is never
  true and `sc_park_home()` falls back to `lead_park_wp()`, leaving the body on the line where
  `Safety Car Collidable` (default 1) makes it immovable. The collision pass then applied
  `c->vel += q·e/m40` and the lead car went **35.3 → 2.5 m/s in one `coll_pass`** with
  `thr=1.00 brk=0.00`; the field queued behind it via `keep_gap()` lowering `cap_b` (the
  "traffic ceiling of the target speed") to 5/9/11 m. Fix `90b5511` restricts the rival to
  `g_lead.on || g_lead.park_ok`. RF1 defines `[AUX]`, so it is unaffected.
- Recorded the **diagnostic lesson** that mattered most: `impact_damage()` is a no-op for AI while
  `g_ai_spared` (spec_contact 11.1, phases 1/3), so `incident:`/`colbox` showed *nothing* while
  `coll_recs` still ticked — "no contact logged" proves nothing until you know which gate ate the
  log. Also: an AI's speed is applied in `ai_call_end → coll_pass`, not in `ai_call_passes`, so a
  probe placed after the passes alone never sees a collapse.
- Corrected a **factual error**: the field jam was at **(675, z≈3) on Donington, not Barcelona**
  (that log is `686/686 meshes`). `gtr2-ground-hat.md` now says so and points at the new topic
  instead of calling it an open AI/routing question.
- Recorded that Barcelona's remaining failures are still mechanism 2, including a **new scene gap
  at (−390, −196)** where the player loops (0 input and 0 output HAT triangles).

## 2026-12-10 19:55:07 -0500

- Extended `topics/autotest-log-forensics.md` with a **"Running a smoke against a package
  extract"** section carrying five traps found while closing I9/K1/K2: `DIST_OVERRIDE` is wiped by
  the scripts (only the `--dist` flag works — two tasks nearly recorded evidence from the wrong
  dist); a cold extract needs ~2x the warm `--timeout` (150 s gave `perf=6 ai_path=416` FAIL,
  300 s gave `perf=55 ai_path=5611` PASS); a run dir without `run/cache/spirv` dies at
  `Vulkan could not be initialised` and reports `begin=0` as if the game failed; the **zig exe can
  compile shaders at runtime but the MSVC exe cannot**, so the UI smoke rendered a blank menu on
  the package while passing on `dist/rfpc`; and field size (9 vs 15 AI, from the profile's
  `APP_SPINBOX_GAMEOPT_OPPONENTS`) makes crash counts non-comparable — always record the
  `Race begins (type 7, N AI)` line next to a crash number.
- Recorded the three **smoke/packaging tooling fixes** these traps produced (staging self-copy
  abort, missing RF1 cache seeding, UI smoke discarding the cache) as I9/K1/K2 evidence in
  `docs/MISSION.md`, plus the I9 result (both zips verify PASS from `3b23340`, `dirty=false`).

## 2026-12-10 18:34:38 -0500

- **K11 mechanism 1 fixed and recorded** in `topics/gtr2-grid-placement.md` (new "Fix" section):
  `expand_gen_line()` did not know the `<EXPO>` GEN condition, so all 874 exhibition lines in 56
  car definitions loaded into race models; an `*_EXPO_FLOOR` plane listed under the root
  `Instance=SLOT<ID>` became the model's placement front (`front_z` -8.750/-8.800 vs -2.25..-2.68),
  the car was posed 3.33 m from its neighbour inside a r≈2.5 m collision sphere, and the solver
  released that overlap at the green. Discriminator per model recorded (Porsche's floor is under
  `Instance=DEBRIS6` and stays clean), plus the safety check that all 73 EXPO-only mesh names are
  showroom variants. Fix `23f6a2d` (`GenCtx.race` cuts `<EXPO>` for `VARIANT_RACE`).
- Recorded the **verification matrix**: GTR2 normal `pass=3 fail=0` (Donington 32→8, Barcelona
  46→23, Dubai player-crash 1→0), GTR2 quick PASS ×4 (10/3/11 + one 30 outlier vs 13 before),
  RF1 normal 2/2 PASS (`crash-track=0`), UI smoke PASS — and the residual mechanism-2 defects
  that keep the count variable (Donington hole at (721.4, 83.4) with 0 HAT triangles; field jam
  at (675, z≈3); `ai_lap_max=0`).
- Added the `hatdump`/probe **operational lesson** already in `topics/autotest-log-forensics.md`:
  the smoke's default `--timeout 90` is too short (baseline runs use 150), which produced a
  misleading all-zero result (`begin=0 green=0`) on the first verification attempt.

## 2026-12-10 17:32:32 -0500

- Added topic `gtr2-grid-placement.md`: the full starting-pose pipeline (binary AIW `[GRID]`
  -> `aiw_grid()`/`track_grid()` -> `ai_set_grid()`/`bot_make()` -> `snap()` ->
  `phys_place_aiw()`), all four `grid_of_slot` builders reconciled against the
  "index 0 = player, 1+d = entry d, value = place" convention (`ai_slot()` returns `1 + d`),
  and the proof that **slot assignment is correct**. Records the K11 green-launch root cause:
  `04004_GT_SALEEN_S7R.car` reports `front_z = -8.750` against `-2.254..-2.515` for the other
  eight cars, so `phys_aiw_q()`'s `q[1] = front_z + aiw_cgz - go[2]` is ~6.4 m out, the car is
  posed 3.33 m from its neighbour inside that car's r≈2.5 m collision sphere, and the solver
  releases the overlap as a ~60 m/s impulse at green. Also explains the uniform "+2.3 m x"
  offset as the AIW `Pos` being the body's front point R, not the CG. Facts and hypothesis are
  labelled separately. Commit `38433ff`.
- Added topic `autotest-log-forensics.md`: headless run recipe, the `autotest.txt` word table,
  the **`drive`/`fxdrive` requirement** (with `race` alone cars stay `ST_GARAGE` and grid
  probes never fire — cost two wasted runs), the `fs_rotate(..., 3)` **log-destruction trap**
  (a 5 MB sim log was lost), the log-line dictionary (`st`/`g`/`wp`/`carlog` id -1/reloc/
  incident/sphere radii/`ord=`), where to put a probe (`ai.c` needs `glview.h`), and the
  stage-by-stage method that isolated `plant()`.
- Extended `gtr2-ground-hat.md` with the HAT **negative result**: `list_flags()`/`tris_overlap()`
  semantics, Barcelona 30.0 % vs RF1 17.5 % flagged, RF1's grid flagged too, the 0.32 m²
  cut-stage slivers that legitimately flag the road, and uniform negative-y winding (sign was a
  convention). HAT is exonerated as the cause of the launches.
- Added the **`hatdump.bin` binary layout** to `gtr2-ground-hat.md` (header `0x31544148`/`n_in`/
  `n_ter`/`n`, `HatIn` 40 B, `dry[]`/`sink[]`, then 124-byte records = `HatCheck` 72 B +
  `HatTri.c` 48 B + `ter/flag/pit/0`), cross-checked against `game/hat.h` and a parse of a real
  Barcelona dump (`n_in=28844, n_ter=1, n=43276`).
- Evidence: `evidence/k11_gridplace3.stdout`, `k11_gridstage.stdout`, `k11_frontz.stdout`,
  `k11_hatdump_barcelona2.stdout`, `k11_hatdump_rf1.stdout`; `dist/rfpc/run/{log.txt,hatdump.bin}`.

## 2026-12-10 16:20:00 -0500

- Added topic `gtr2-car-physics-files.md`: the `.car`->`.hdc` chain, the per-game extensions (GTR2 `.eng`/`.tyr` vs rFactor `.ini`/`.tbc`, `.grb` gears), the K12 no-torque/no-movement symptoms and fix (`f3a64fb`), and GTR2's no-rFm layout. Evidence: `evidence/k12_*`.

## 2026-12-10 14:05:00 -0500

- Extended `gtr2-menu-profile-flow.md` with the H4 click-through (`gtr2nav`), the two port fixes it drove (mode buttons set the game mode; `nav_open("MONITORPAGE")` resolves to GTR2's monitor pages) and the first-start `Log_Dedicated` copy skip. Evidence: `evidence/h4_ui_smoke_full3.txt`, `gtr2_ui_full_steps/step_01..24.png`.

## 2026-12-10 12:30:00 -0500

- Added topics `gtr2-mas-gmotormas10.md` (GTR2 UIData archive layout/raw ownership), `gtr2-menu-profile-flow.md` (51-layer menu, first-start/profile flow, navtest machinery) and `release-provenance-tooling.md` (BUILD_INFO, dirty guard, zip verifier, orchestrator, exe-embedded commit).
- Extended `gtr2-ground-hat.md` with the K3 ground-hole findings on 3Monza/3Spa/4Zhuhai (7 fall-through points on Zhuhai, AI relocation loop) and the located diagnostic assets (`tools/hatcheck.py` formats, `HAT_Dedicated/*.hat` prebuilt files).
- Fixed `SUMMARY.md`'s stale "bootstrap scaffold / no build scripts" project state.
- Evidence: `evidence/k3_missing_tracks/`, `evidence/j1_jobs{1,8}.log`, `evidence/j4_ui_smoke_after_edits.txt`.

## 2026-12-09 20:05:00 -0500

- Added topics `gtr2-ground-hat.md` (GTR2 no-TDF degenerate ground root cause + fix) and `msvc-probe-build.md` (pure-MSVC build under Wine: shims, parity defines, packaging, reproducibility).
- Evidence: GTR2 Donington HAT now 29447 kept / 40458 triangles (was 1); RF1+GTR2 Wine smokes `Race begins`+`perf drive`, player-crash=0, nan-pose=0 on the clean-parity MSVC build.

## 2026-12-08 12:45:00 -0500

- Recorded GTR2 runtime progress: text `.trk` (CUBEASF/SCN-like) scenes now loaded as real track geometry; GTR2 GMT parser sets `file_tris` so collision check completes.
- Evidence (Wine autotest, 3Donington): 686/686 meshes, 167687 collision triangles kept, grid 104/pits 52, `session: Race begins (type 7, 9 AI)`, repeated `perf drive` with track batches drawn.
- RF1 regression evidence (Wine autotest, Toban_Long/form06_01.veh): race begins and repeated `perf drive` frames.
- Remaining: binary-TRK support (if encountered), GTR2 GMT UV/material/texture fidelity, GTR2 UI/mod flow, broader coverage, Windows-native validation.

## 2026-12-08 11:28:51 -0500

- Added topics: `open-rfactor-porting.md`, `local-test-installs.md`, `authoritative-copies.md`, `codebase-strategy.md`.
- Recorded codebase/license/MVP decision and local test-copy workflow (GTR2Steam/RF1Vanilla).
- Recorded baseline import: Open-rFactor `0.8.0` (`152bfc8`) snapshot imported into repo (Open-GTR2-owned files preserved).

## 2026-12-08 11:16:50 -0500

- Indexed `../isimotor` (`/sb4tbusb/agent-assets/isimotor`) as a local ISI-motor asset corpus; added `../docs/ISIMOTOR.md` catalog and updated index/sources/summary.

## 2026-12-08 11:08:10 -0500

- Created initial knowledge base skeleton (`INDEX.md`, `SUMMARY.md`, `SOURCES.md`, `topics/`).
- Indexed high-level findings for `../Open-rFactor` (see `../docs/OPEN_RFACTOR.md`) and `/home/agentshare` (see `../docs/AGENTSHARE.md`).
- Recorded bootstrap project state, constraints, and open questions.
## 2026-12-27 09:02:44 -0500

- Corrected the B2 Race Weekend row detector from controlled before/after center pixels and added a fail-closed post-check. Invalidated seeded Weather=4 and Weather=0 assumptions with live monitor/readback: the mode-4 dry-seed run still showed Wet, while the local rainy mode-0 file was rewritten to Conditions=0 and showed Dry/Sunny. Compared original Weather=2 Wet (spec-backed 0.40) to port Weather=2 + `wcond=.82` (runtime 0.400): port runs437/438 averaged 2.938 s at 19.5/20.4 °C versus original wet runs265/419/421 at 3.207 s and 20.0/20.6 °C. Port same-mode dry run439 read zero wetness and stopped in 2.713 s at 19.5/21.4 °C. The original dry and direct original wetness readback remain open; updated mission, B2 evidence, telemetry/menu topics and weather-forcing memory.
- Extended the B2 start-time-key search across all installed GTR2 `.exe` and `.dll` files; no exact ASCII key literals were found. This narrows but does not resolve the serialized PLR reader contract.
## 2026-12-27 17:34:11 -0500

- Completed the focused AO5 port-side alpha diagnostic view: a controlled Swingman pair now shows a visible grayscale change on the Porsche rear-window material, with exact shader bind and camera logs. Distinguished the visual diagnostic from raw alpha readback and original-engine parity; documented the `camfix=0` test-word trap, corrected the `camfix=3 camfixnow` route, and fixed the camera-index comments in the autotest help. Updated mission and AO5 evidence reports.
## 2026-12-27 17:50:42 -0500

- Recorded the O13 test-driver ATTEMPT at 39.133 s vs its 38.70 s reference: current port behavior saved PASS, not GOLD. Kept original scoring semantics explicitly unresolved; noted the required `drive` autotest word after excluding a no-verdict invocation. Updated mission and Driving School evidence.


## 2026-12-27 19:29:27 -0500

- Verified the relocated GTR2 window procedure under WineDbg/GDB, captured an initial `WM_GETMINMAXINFO`, and ran one OCR-gated blank-client pointer/down/up trace. No `WM_MOUSE*` breakpoint fired at that procedure; bounded the result to this Wine/XTest route and stopped B8 input attempts per the mission rule. Recorded the debugger cleanup timeout separately from the no-leftover-process result. Queued AL2's rendering-path matrix as the next dependency-free mission item.
## 2026-12-29

- Added a read-only GTR2 PE weather-source trace: internal selector 0 can generate/write a dynamic `weather.txt` during initialization and separately load a `Weather` block during session restart. Kept FRACE-to-selector and run-specific read provenance unresolved. Corrected run217 seed-read attribution in weather memory and the historical AM2 review; queued one non-editing runtime I/O observation.
