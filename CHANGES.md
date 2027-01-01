# Changes

Newest-first change log. Entries are timestamped to support release-note generation.

## 2027-01-01 00:51:38 -0500

- **Driving School rejects clipped lesson track and car overrides.** Later valid or empty overrides retain their existing behavior; verification uses synthetic host fixtures (`evidence/an2/ds_lesson_metadata_bounds_20270101.md`).

## 2027-01-01 00:49:12 -0500

- **Driving School avoids starting a lesson with a clipped category track or car default.** A lesson’s own nonempty override remains usable; synthetic host fixtures verify the guard (`evidence/an2/ds_descriptor_default_guard_20270101.md`).

## 2027-01-01 00:42:36 -0500

- **Driving School skips categories whose filters cannot be represented.** This prevents a clipped filter from matching the wrong lesson; verification uses synthetic host fixtures (`evidence/an2/ds_descriptor_filter_bounds_20270101.md`).

## 2027-01-01 00:33:00 -0500

- **Driving School discovery avoids using truncated lesson paths and titles.** Overlong required names are skipped and optional descriptions fall back; behavior is verified with synthetic host fixtures (`evidence/an2/ds_discovery_bounds_20270101.md`).

## 2027-01-01 00:25:43 -0500

- **Driving School can retry an initially failed root scan after mod sources change.** Successful and partially completed scans remain cached; live VFS recovery has not been verified (`evidence/an2/ds_initial_scan_generation_retry_20270101.md`).

## 2027-01-01 00:16:08 -0500

- **The no-rFm opponent fallback excludes cars marked `NO_AI`.** If accepted cars are all marked `NO_AI`, the opponent pool is empty; this bootstrap policy has not been compared with the original game (`evidence/an2/no_rfm_fallback_no_ai_20270101.md`).

## 2027-01-01 00:10:18 -0500

- **Lowercase text TRK scene starts can reach the case-insensitive scene parser.** Host integration covers synthetic instances; real asset loading remains unverified, and binary-looking prefixes can still be misclassified (`evidence/an2/trk_case_insensitive_start_20270101.md`).

## 2027-01-01 00:06:59 -0500

- **Indented text TRK scenes can reach the scene parser.** A host integration fixture verifies a synthetic mesh request; real asset loading remains unverified and the existing text/binary heuristic is not a reliable binary detector (`evidence/an2/trk_indented_scene_integration_20270101.md`).

## 2026-12-31 23:54:59 -0500

- **Controller settings no longer overwrite the current file through the settings hook after a reported read failure.** Missing or empty files also use the existing fallback; other controller save paths and fallback persistence remain unverified (`evidence/an2/controller_settings_hook_read_guard_20261231.md`).

## 2026-12-31 23:36:24 -0500

- **Failed season or event rule reads can be retried after mod content changes.** The retry occurs on a later lookup after a mod-generation change; successful cached rules are unchanged and live VFS behavior remains unverified (`evidence/an2/season_failed_read_generation_retry_20261231.md`).

## 2026-12-31 23:03:42 -0500

- **Driving School avoids overwriting observed unrecognized progress fragments.** The loaded cache suppresses saving for the scoped malformed rows; the UI can still show unsaved results (`evidence/an2/ds_progress_unrecognized_guard_20261231.md`).

## 2026-12-31 23:00:49 -0500

- **Season and event tree lookups retain names and values adjacent to inline braces.** Host parser fixtures pass; stock-content occurrence and live compatibility remain unverified (`evidence/an2/season_inline_brace_20261231.md`).

## 2026-12-31 22:56:07 -0500

- **Custom Driving School lesson titles containing `=` retain their progress in host round-trip tests.** Live persistence and ambiguous hand-edited files remain unverified (`evidence/an2/ds_progress_equals_title_20261231.md`).

## 2026-12-31 22:52:20 -0500

- **Driving School avoids overwriting progress when extra data is observed beyond its cache capacity.** Saving is suppressed for that loaded cache; the UI can still show an unsaved result, and live behavior remains unverified (`evidence/an2/ds_progress_capacity_guard_20261231.md`).

## 2026-12-31 22:24:29 -0500

- **Opponent selection retains a final class when the filter exactly fills its supported buffer.** Profile round-trip passed in a host fixture; live UI and PC file replacement remain unverified (`evidence/an2/opponent_filter_exact_fit_20261231.md`).

## 2026-12-31 21:35:12 -0500

- **First vehicle-class selection no longer stops after 255 input bytes.** Downstream class fields retain their existing length limit; live standings remain unverified (`evidence/an2/first_class_full_source_20261231.md`).

## 2026-12-31 21:26:17 -0500

- **Normal opponent pool selection honors a `NO_AI` class beyond the matcher’s 48-term limit.** The existing no-rFm fallback may still admit those vehicles (`evidence/an2/opponent_pool_noai_limit_20261231.md`).

## 2026-12-31 21:22:54 -0500

- **Long supported opponent filters now reach pool selection without the prior 599-byte cutoff.** Existing 48-term matcher limits and fallback behavior remain (`evidence/an2/opponent_pool_filter_length_20261231.md`).

## 2026-12-31 21:17:46 -0500

- **GTR2-style result headers now include the twelve NUL bytes seen in the captured original file.** The exporter fixture verifies byte layout; live session output and full format parity remain unverified (`evidence/an2/gtr2_results_header_nul_20261231.md`).

## 2026-12-31 21:13:23 -0500

- **Driving School stops saving a progress cache after an observed input read error.** In-memory results may appear without being saved; input-open and other incomplete-read cases remain unresolved (`evidence/an2/ds_partial_read_guard_20261231.md`).

## 2026-12-31 20:58:05 -0500

- **Driving School progress no longer publishes a snapshot after a reported write or flush error.** Incomplete reads, fixed temporary-file ownership and retry remain unresolved (`evidence/an2/ds_reported_write_failure_20261231.md`).

## 2026-12-31 20:44:49 -0500

- **Vehicle physics loading rejects ambiguous clipped HDV references.** Some valid cars with unrelated long VEH lines may now fail to load; the existing message can report an ambiguous input as HDV not found (`evidence/an2/hdv_reference_bounds_20261231.md`).

## 2026-12-31 20:41:53 -0500

- **Cockpit head-physics lookup avoids clipped vehicle references.** Ambiguous VEH input conservatively disables that lookup; runtime head motion remains unverified (`evidence/an2/headphysics_reference_bounds_20261231.md`).

## 2026-12-31 20:39:12 -0500

- **Physics upgrade lookup also avoids vehicle data hidden by an embedded NUL.** In-file NUL terminators conservatively skip lookup; runtime fidelity remains unverified (`evidence/an2/physics_veh_embedded_nul_20261231.md`).

## 2026-12-31 20:36:46 -0500

- **Physics loading avoids resolving an upgrade file from a clipped vehicle reference.** Ambiguous long lines or entry-limit tails conservatively skip upgrade lookup; runtime fidelity remains unverified (`evidence/an2/physics_upgrade_reference_truncation_20261231.md`).

## 2026-12-31 17:35:00 -0500

- **Camera numeric settings now accept mixed-case keys consistently.** Focused parser tests passed; original-game parity and runtime appearance remain unverified (`evidence/an2/camera_numeric_key_case_20261231.md`).

## 2026-12-31 17:31:00 -0500

- **Fixed setup lookup ignores vehicle fields that merely begin with `Classes`.** Focused host tests passed; original-game parsing and hosted runtime behavior remain unverified (`evidence/an2/fixed_setup_class_key_20261231.md`).

## 2026-12-31 17:18:37 -0500

- **Generated weather stays in memory when its configured publication path is observed truncated.** Seed retry no longer uses clipped or stale track inputs; host tests passed, while live multiplayer and filesystem identity remain unverified (`evidence/an2/weather_publication_path_bounds_20261231.md`).

## 2026-12-31 17:07:49 -0500

- **Track sibling lookup rejects oversized derived names without using a clipped basename.** Host path-boundary tests passed; live track loading remains unverified (`evidence/an2/track_sibling_name_bounds_20261231.md`).

## 2026-12-31 17:05:12 -0500

- **Catalog walks skip child paths that cannot fit in full.** Host recursion and reused-listing tests passed; physical filesystem behavior remains unverified (`evidence/an2/catalog_walk_child_bounds_20261231.md`).

## 2026-12-31 17:02:25 -0500

- **Garage preview scanning rejects overlong paths before listing or reading.** Host bounds and selection-reset tests passed; physical identity remains unverified (`evidence/an2/garage_preview_path_bounds_20261231.md`).
- **Vehicle references reject truncated names and accept exactly fitting extensions.** Host resolver tests passed; live content and directory identity remain unverified (`evidence/an2/veh_reference_name_bounds_20261231.md`).

## 2026-12-31 16:58:19 -0500

- **Garage actions reject ambiguous saturated folder entries.** Preview, selection, copy, delete and default actions avoid a possible truncated-folder prefix; exactly 95-byte folder names are conservatively rejected (`evidence/an2/garage_folder_identity_consumers_20261231.md`).

## 2026-12-31 16:54:58 -0500

- **Garage setup scans reject filenames that cannot be stored in full.** Host tests cover prefix decoys; filenames of 96 bytes or more remain unsupported (`evidence/an2/garage_scan_filename_identity_20261231.md`).

## 2026-12-31 16:52:11 -0500

- **AI telemetry stops when all numbered slots are reported occupied.** The final slot is no longer intentionally truncated on exhaustion; stale or failed filesystem stamps remain a separate risk (`evidence/an2/ai_telemetry_slot_exhaustion_20261231.md`).

## 2026-12-31 16:49:10 -0500

- **Opponent class caps retain complete class names.** Host tests cover shared-prefix names and GDB reload during drawing; live behavior and external `OppCap` ABI compatibility remain unverified (`evidence/an2/opponent_class_cap_identity_20261231.md`).

## 2026-12-31 16:46:08 -0500

- **Garage save dialogs stay open when a save reports failure.** Unsaved state is retained in host tests; ambiguous 95-byte folder entries are rejected, and no new error message is shown (`evidence/an2/garage_save_failure_20261231.md`).

## 2026-12-31 16:40:07 -0500

- **Opponent class tables scan complete class lists.** Boundary fragments no longer appear as classes and later fitting names can appear. Host tests passed; table names of 48 bytes or more remain unsupported (`evidence/an2/opponent_class_table_truncation_20261231.md`).

## 2026-12-31 16:36:17 -0500

- **Automatic opponent selection considers complete class words.** Long class-list boundary fragments are skipped; host tests passed, with live persistence unverified (`evidence/an2/auto_opponent_class_truncation_20261231.md`).
- **Track sorting compares full venue-and-event keys.** Host ordering tests passed; live catalog and original parity remain unverified (`evidence/an2/track_sort_key_truncation_20261231.md`).

## 2026-12-31 16:31:49 -0500

- **rFm filters distinguish full class tokens.** Host tests cover long shared-prefix terms and existing operator behavior; live content and original parity remain unverified (`evidence/an2/rfm_filter_token_identity_20261231.md`).
- **Content trees retain full category identity.** Host tests show long shared-prefix categories and differing team ranges remain selectable; live catalog behavior remains unverified (`evidence/an2/content_category_identity_20261231.md`).

## 2026-12-31 16:25:25 -0500

- **Truncated starting-vehicle fields discard an incomplete final word.** Complete earlier words remain eligible in host tests; live career behavior remains unverified (`evidence/an2/starting_vehicle_field_truncation_20261231.md`).
- **AI learning reports a failed save instead of a stale success.** Learning still stops; the failure message is English and no retry is added. Host tests passed (`evidence/an2/ai_learn_write_report_20261231.md`).

## 2026-12-31 16:20:32 -0500

- **Starting-vehicle selection no longer treats pieces of an oversized word as separate vehicles.** Host selection tests passed; tokens over 47 bytes remain unsupported and live career behavior is unverified (`evidence/an2/starting_vehicle_token_bound_20261231.md`).

## 2026-12-31 16:16:50 -0500

- **AI learning files reject overlong formatted output.** Host tests show failed formatting does not publish a partial buffer; live AI behavior remains unverified (`evidence/an2/ai_learn_serialization_bounds_20261231.md`).
- **rFm scanning skips filenames that cannot fit its identity fields.** Host boundary tests passed; filenames of 64 bytes or more remain unsupported (`evidence/an2/rfm_scan_filename_bound_20261231.md`).

## 2026-12-31 16:11:14 -0500

- **Remembered-player updates remain pending after a reported save failure.** A later eligible save can retry. Host serialization tests passed; reload and live networking remain unverified (`evidence/an2/met_players_save_failure_20261231.md`).

## 2026-12-31 16:07:05 -0500

- **A failed known-series list update no longer triggers automatic series selection.** Host failure and retry tests passed; live startup and later profile-save behavior remain unverified (`evidence/an2/known_rfm_write_failure_20261231.md`).

## 2026-12-31 15:59:11 -0500

- **Path resolution rejects overlong intermediate paths instead of silently truncating them.** Fitting terminal paths remain supported; failed resolution now leaves output unchanged. Host tests passed; caller fallback and runtime behavior remain unverified (`evidence/an2/resolve_from_truncation_20261231.md`).

## 2026-12-31 15:54:04 -0500

- **Legacy series data survives a reported profile-save failure.** Migration retains ambiguous legacy files and retries a recognized value on a later load. Host tests passed; live persistence remains unverified (`evidence/an2/profile_series_migration_failure_20261231.md`).

## 2026-12-31 15:48:58 -0500

- **Case-insensitive file lookup accepts an exactly sized output buffer.** Cached and uncached host fixtures pass; live platform behavior remains unverified (`evidence/an2/find_ci_exact_fit_20261231.md`).

## 2026-12-31 15:46:52 -0500

- **Seeded weather retains its freshly generated data when publication fails.** A stale readable file no longer replaces it after a reported write failure. Host tests passed; live session behavior remains unverified (`evidence/an2/weather_generation_write_failure_20261231.md`).

## 2026-12-31 15:41:16 -0500

- **A failed controller backup no longer triggers a default write over the original.** The profile can retry migration on a later load. Host fault tests passed; live runtime remains unverified (`evidence/an2/controller_migration_failure_20261231.md`).

## 2026-12-31 15:31:13 -0500

- **Oversized profile settings paths are rejected before lookup or saving.** Host boundary and migration failure tests passed; live runtime and filesystem identity behavior remain unverified (`evidence/an2/settings_path_truncation_20261231.md`).

## 2026-12-31 15:27:14 -0500

- **Received setups preserve occupied slots and reject oversized paths.** A full set of 99 slots now reports failure instead of overwriting slot 99; cleanup skips oversized child paths. Host tests passed; live multiplayer and concurrent file access remain unverified (`evidence/an2/received_setup_safety_20261231.md`).

## 2026-12-31 15:22:21 -0500

- **Failed garage setup deletion preserves its association and selection.** The confirmation stays open if removal fails; no new error message is shown. Host tests passed; game behavior remains unverified (`evidence/an2/garage_delete_failure_20261231.md`).
- **Oversized profile paths are rejected before affected lookups or mutations.** Host boundary tests passed; other profile identity and filesystem safety limits remain (`evidence/an2/profile_path_truncation_20261231.md`).

## 2026-12-31 15:14:29 -0500

- **Garage setup drag-copy preserves the destination on reported failure.** A failed source read or save no longer explicitly deletes the previous setup or reports a successful refresh. Host tests passed; PC runtime replacement remains unverified (`evidence/an2/garage_drop_save_failure_20261231.md`).

## 2026-12-31 15:05:20 -0500

- **Archive directory merges reject reported physical read errors.** A hard PC listing failure no longer silently becomes an archive-only listing; unresolved paths retain the existing fallback. Host tests passed; live platform behavior remains unverified (`evidence/an2/vfs_physical_listing_error_20261231.md`).

## 2026-12-31 15:05:19 -0500

- **Qualifying standings retain disqualifications.** Disqualified player and AI entries now appear as DQ and sort behind eligible entries when the standings refresh, including the qualifying grid. Host tests passed; in-game and multiplayer behavior remain unverified (`evidence/an2/qualifying_dq_standings_20261231.md`).

## 2026-12-31 14:55:44 -0500

- **PC directory reads reject incomplete listings on reported errors.** Enumeration and conversion failures no longer silently return partial physical lists. An unrepresentable filename can cause the listing to fail; host fault tests passed, with Wine behavior unverified (`evidence/an2/pc_directory_enumeration_error_20261231.md`).

## 2026-12-31 14:54:54 -0500

- **Standings and career statistics carry time at minute and hour boundaries.** Near-boundary times no longer show a `60.000` seconds field. Host row tests passed; in-game display remains unverified (`evidence/ao5/standings_time_carry_20261231.md`).

## 2026-12-31 14:33:07 -0500

- **HUD lap times and gaps carry correctly at minute boundaries.** Values rounding to a full minute no longer display a `60.000` seconds field. Focused host tests passed; in-game presentation remains unverified (`evidence/ao5/hud_time_carry_20261231.md`).

## 2026-12-31 14:26:13 -0500

- **Legacy options survive a failed profile save.** Migration now retains the old options file until the player profile save reports success; host failure and retry tests passed, while runtime replacement remains unverified (`evidence/an2/options_migration_failure_20261231.md`).

## 2026-12-31 14:22:35 -0500

- **New-profile controller setup preserves existing files on failed saves.** Fresh defaults are written without deleting or merging an existing controller file first. Host failure tests passed; runtime replacement remains unverified (`evidence/an2/new_profile_controller_save_20261231.md`).

## 2026-12-31 14:18:30 -0500

- **Server-copy note saves preserve earlier notes on reported failures.** The shared checked writer replaces the previous delete-before-rename path. Target paths above 302 bytes are rejected; host fault tests passed, while runtime replacement behavior remains unverified (`evidence/an2/server_copy_note_save_20261231.md`).

## 2026-12-31 14:11:59 -0500

- **Supported long profile names reach app path consumers intact.** Settings, controls, garage, career and deletion call sites now receive the full active identity rather than its 47-byte prefix. Focused host seams passed; in-game behavior and other long-name fields remain unverified (`evidence/an2/active_profile_name_capacity_20261231.md`).

## 2026-12-31 14:08:36 -0500

- **Profile scanning preserves long supported names.** Player filenames with 60–63 byte stems are no longer shortened during scanning. Longer names are skipped or rejected instead of creating a truncated identity; other long-name UI limitations remain (`evidence/an2/profile_scan_long_stems_20261231.md`).

## 2026-12-31 14:04:50 -0500

- **Profile dropdown arrows use the active profile identity.** Recognized names longer than the app display buffer now navigate from the selected profile rather than jumping to the first entry. Focused host tests passed; the in-game UI remains unverified (`evidence/an2/profile_dropdown_identity_20261231.md`).

## 2026-12-31 13:45:00 -0500

- **Clearing a profile selection clears the active player identity.** Empty or null selections no longer leave the prior player profile active. Focused host tests and the Windows-target build passed; in-game behavior remains unverified (`evidence/an2/clear_empty_profile_20261231.md`).

## 2026-12-31 13:09:45 -0500

- **Shared file saves use separately created temporary files.** The PC writer now requests exclusive creation of a randomized sibling and retries collisions, avoiding the former fixed `.tmp` name. Host fault-injection and profile integration tests and the Windows-target build passed; runtime replacement and crash durability remain unverified (`evidence/an2/writer_exclusive_temp_20261231.md`).

## 2026-12-31 13:04:45 -0500

- **Failed save replacement no longer triggers a destructive fallback.** Shared file saves now report failed temporary writes, closes or replacement without first deleting the destination or directly overwriting it. Fault-injection and a host profile save/retry test passed; platform replacement failure behavior and concurrent saves remain unverified (`evidence/an2/write_file_failure_20261231.md`).

## 2026-12-31 12:46:26 -0500

- **Results exports preserve dotted track paths.** GTR2 Scene and AIDB paths now retain dots in directories and basenames when replacing the GDB extension. Focused host tests cover the exporter and output bounds; real-mod runtime behavior remains unverified (`evidence/an2/results_dotted_path_20261231.md`).

## 2026-12-31 12:35:18 -0500

- **Zero-capacity profile reads are safe.** Looking up an existing key with no output capacity now reports whether it exists without writing to the output. Isolated host tests reproduced the old crash and verified the guard; no player-facing occurrence was observed (`evidence/an2/profile_zero_capacity_20261231.md`).

## 2026-12-31 12:31:13 -0500

- **Unchecked opponent classes no longer prematurely end filter reconstruction.** A near-capacity synthetic profile now retains a later selected class when the intervening unchecked class would not fit. Host tests cover saving and reopening all four profile keys; the in-game UI remains unverified (`evidence/an2/opponent_filter_capacity_20261231.md`).

## 2026-12-31 12:27:09 -0500

- **Long opponent class filters retain late selections.** Class ticks now examine the complete filter before selections are saved. A focused host test exercises boundary-crossing and late tokens through profile save and reload; the in-game screen remains unverified (`evidence/an2/opponent_filter_ticks_20261231.md`).

## 2026-12-31 12:02:05 -0500

- **GTR2 replay action now targets the stock replay list page.** The no-session action previously requested an RF1 page absent from the stock GTR2 menu. Targeted branch tests cover both game modes and active-session paths; live navigation and original replay import remain unverified (`evidence/an2/gtr2_replay_navigation_20261231.md`).

## 2026-12-31 04:45:19 -0500

- **Long GTR2 career vehicle filters now survive profile saves.** The parser previously shortened a 560-byte filter to 254 bytes, cutting a class name. The fixed parser preserves the full value; a focused regression, Windows-target build and one copied-profile Race verified all three saved Allowed Vehicles fields byte-for-byte (`evidence/an2/long_filter_roundtrip_20261231.md`).

## 2026-12-31 03:27:20 -0500

- **Driving School's confirmation Yes now returns a non-championship player to Main Menu.** The installed GTR2 menu gives that button no separate navigation action; the engine now selects Main Menu after leaving the session. A scoped parsed-menu test verified session and lesson cleanup and preserved the explicit-action route; a fresh physical-input O13 run visibly completed terminal result → school monitor → LEAVE TRACK confirmation → Main Menu. Championship behavior is source-guarded but lacks a compatible season runtime check here. Grade persistence, original scoring parity and later Race Weekend reentry remain unverified (`evidence/an2/ds_backtomain_route_20261231.md`).

## 2026-12-30 15:31:00 -0500

- **Driving School attempts now return to the school monitor with player Escape.** A rebuilt port showed a terminal O13 result followed by the lesson list and school controls. LEAVE TRACK and later Race Weekend reentry are still under verification.

## 2026-12-29 17:33:00 -0500

- **The stock GTR2 Race Weekend Rainfall slider now controls the saved weather choice.** Its NONE, percentage and CHANGEABLE positions preview the original 0..11 mapping, then save the FRACE weather selector and Rain Amount on valid Continue. Held-menu Wine checks verified 50% and CHANGEABLE selection, delayed profile writes, and reached Race sessions using modes 2 and 5. Tab/Back cancellation and original rain-intensity/physics parity still need runtime comparison (`evidence/ao4/gtr2_stock_rainfall_binding_20261229.md`).

## 2026-12-29 16:05:44 -0500

- **GTR2 Race Weekend sessions now read the saved FRACE weather choice.** A bounded port Practice 1 pair confirmed generated, file-backed weather for FRACE0 and fixed dry weather for FRACE1 despite conflicting QUICK values. The stock Grand Prix page uses a Rainfall slider that this change does not yet bind, so player selection through that control and original temperature parity remain open (`evidence/ao4/gtr2_weather_mode_binding_20261229.md`).

## 2026-12-25 09:11:30 -0500

- **Driving School lesson loading and Brno ATTEMPT are now available as an experimental slice.** The engine parses the stock `.dst`/`.ds` lesson corpus, initializes the Brno challenge at its recorded pose, and displays timing feedback. The current test follower loses the first high-speed turn and stalls without an evaluator verdict; complete pass/fail behavior, ghost guidance, OBSERVE semantics, and return-to-school remain unverified. Driving School is not yet a supported complete mode (`evidence/an2/ds_b8_runtime_validation_20261225.md`, `evidence/an2/ds_b8_follower_experiment_20261225.md`).

## 2026-12-24 22:16:00 -05:00

- **GTR2 dynamic sky now activates on GTR2 tracks (`DAY` dome binding), fixing midnight-dark daytime skies and pitch-black rain skies.** GTR2 tracks omit rFactor's `SKY` child under `SKYBOXI`, leaving `~Dynamic Sky` off (`0 dome batches of SKY`) and rendering dark navy skies by day and near-black `#020202` skies in rain. Binding GTR2's `DAY` hemisphere when `~Dynamic Sky` is enabled (and hiding static domes while dynamic sky owns it) restores sunlit blue skies with volumetric clouds in dry weather, realistic storm clouds in rain (with wet-asphalt SSR reflections of barriers, gantries, grandstands and cars), and clean moonlit night skies across Imola and Monza (`evidence/an2/ao5_dynsky_day_dome_visual_proof_20261224.md`; RF1 untouched and quick smoke PASS).
- **Optional file-backed shared-memory telemetry (`OPENGTR2_TELEMAP_FILE`) for native Linux readers alongside Wine `$rFactorShared$`.** Setting `OPENGTR2_TELEMAP_FILE` backs the same 39,647-byte `v2.0.0.0` `$rFactorShared$` named section with a file so Wine readers (`tools/telemread.exe`) and native Linux `mmap()` tools observe live changing telemetry simultaneously; unset or invalid paths fall back cleanly to a pagefile-backed named mapping with cached single-view lifetime and teardown at exit (`evidence/telemetry/ap1_file_backed_telemap_20261224.md`).
- **MSVC runtime shader compilation closed end-to-end (M6) and default pure-MPL-2.0 binaries across both toolchains (AQ1).** `scripts/build_pc_msvc_full.sh` now enforces real `glslang 16.7.0` headers (verified via `/showIncludes` + SHA-256 provenance in `BUILD_INFO`), mirrors CMake's `RFV_ENABLE_JCA=OFF` default (0/3,985 retail `GTR2Steam` files use JCA; zero JCA symbols in the MSVC binary), and compiles all shaders from a completely empty SPIR-V cache at runtime with zero failures (80 `.spv` files generated on cold 4Monza run; `evidence/ao3/m6_closeout.md`).
- **MSVC builds now play GTR2 Bink (`.bik`) videos via FFmpeg 7.1.5 (AO6).** `scripts/build_pc_msvc_full.sh` generates MSVC x64 import libraries from the LGPL-2.1 FFmpeg DLLs (`avformat-61.dll`, `avcodec-61.dll`, `avutil-59.dll`), compiles `game/bink.c` directly, stages the DLLs and LGPL notices, and records `ffmpeg_bink=1` in `BUILD_INFO` (verified live under Wine on `dist/rfpc_msvc/rfpc.exe`: `main.bik` 800×140 @ 25 fps, 481 frames decoded at ~0.7 ms/frame).
- **Drop-in compatibility matrix & 4-tier 32-bit plugin strategy published (M7 / AP1–AP2).** Added [`docs/DROP_IN_COMPATIBILITY.md`](docs/DROP_IN_COMPATIBILITY.md) documenting verified GTR2 compatibility across retail assets, mods, profiles, telemetry, 32-bit DLL plugin limits, CCGEP/memory-patcher boundaries, replays, gameplay modes, and multiplayer.

## 2026-12-18 04:06:16 -05:00

- **AI-driven cars now leave the grid properly in practice, qualifying and warm-up (the player's-car green fix).** In sessions that are not races (the Race Weekend's journey, or a session where the AI drives the player's car via Toggle AI Control), the player's car was never released from its grid slot at the start: it sat in the grid state with a stale start-waypoint while the AI drove it anyway — weaving off the line at full throttle (no upshifts) and vaulting **100–500 m off the catch fence beside the grid** (the launches measured up to 594 m; the mechanism: the base contact pitches the nose up and the car rides the 8.4 m face, its speed converting almost exactly to height). The start release now includes the AI-driven player's car (a human-driven car is still never taken over). Verified on the pinned comparison runs: the player's launches **1 → 0** (peak altitude 131.8 m → 0), the field's 8 → 3, and the car's state moves `ST_GRID` → `ST_TRACK` with its waypoint advancing around the lap.

## 2026-12-17 11:09:17 -05:00

- **Races at Monza now count laps (timing-trigger fix).** The port dropped the five named timing-trigger meshes (start/finish and sector lines, pit in/out) on any track whose scene marks them `CollTarget=False` — which retail `4Monza.trk` does — so at Monza the trigger grid was empty: no line or sector could ever be crossed, **no lap could ever be counted**, and the field's race pace degraded (cars launched, then parked; zero laps in any run). Triggers are now admitted by their name and gated by their `Response` (as the original identifies them), verified: the trigger grid goes 0 → 52 triangles, line/sector positions resolve (`line at 1.3, sector 1 1924.8, sector 2 3855.9`, matching the track's own sector lengths), three trigger cuts register, and cars complete laps. This also corrects the earlier entry below: the race at Monza **did** go green (17.67 s) — the "never goes green / lights never lit" reading of that entry's follow-up was a misread of the post-green state; the real defect was that laps never counted.
- **The wet-tyre decision's cost model now reads Monza's operands in the log** (the `wxtyre:` journal lines were already present; no behavior change) — recorded because the M5 weather checks depend on it: at Monza a stop costs 78.1 s (longer pit lane) versus Imola's 39 s, so the stop pays only with ≥5 laps remaining.

## 2026-12-17 08:53:00 -0500

- **The wet-tyre decision machinery verified end-to-end (3 of 4 pre-registered checks), with the grip effect measured: wet laps are 12.9 % slower.** In a Monsoon race the game's rain-tyre decision was observed with its full cost model — both outcomes: **vetoing** a stop it cannot afford (`2.0 laps left, 20.80 s a lap at most against the stop's 39.0 s`) and **executing** one when the maths flips (`asks for its stop` → `at its stall: Wet Compound fitted for Medium Compound`), plus the measured grip penalty (**132.1 s wet vs 117.0 s dry** per lap, matched race XMLs). The fourth check — a tyre-decision stop persisted in the same run's results file — is blocked by a recorded budget limit (the stop completes too late in a short race) and by a newly found **candidate engine issue: at one track the race never goes green** (start lights never lit, field parked, zero laps — while other tracks green normally); both are logged with follow-ups in `evidence/journey/t8_runs.md`.

## 2026-12-17 07:30:00 -0500

- **Coast-down measured against the original — and it identifies WHERE the braking difference lives.** Releasing the throttle at ~172 km/h on Monza's long straight and timing the 165→145 km/h decay (same car, empty field, identical telemetry): the port coasts **2.080 s vs the original's 1.975 s — 5.3 % longer, i.e. ~5 % LESS passive resistance** (aero/drivetrain/engine braking). Combined with the braking result (the port stops 8.5 % *faster*), the discriminator verdict is that **the braking gap is the brake system itself (~9 % stronger in the port), not shared tyre grip** — two distinct, separately-measured physics differences are now on record, and the queued steady-state-cornering row remains the grip-specific test. The original-side harness gained six more precisely-triaged fixes along the way (a profile triplet crash, a telemetry-window expiry, a parse-then-kill race, and a pit-wall strike that exposed a **~0.3° grid-placement yaw difference between the two engines** — a fidelity finding in its own right), all in `evidence/am_brake/PROTOCOL.md`.

## 2026-12-17 05:55:00 -0500

- **Braking fidelity measured against the original: 100→0 km/h in 2.742 s (port) vs 2.998 s (original) — the port stops 8.5 % shorter (Δ −0.256 s, 1.03 vs 0.94 g).** A matched braking experiment (same car identity-asserted on every original run, same track, empty field, identical 20 Hz shared-memory telemetry and parser, both profiles' `Keyboard Brake` equal) classified the difference as a **physics-algorithm** gap in the brake/tyre force model — content and configuration were excluded with evidence (a keyboard-scaling mismatch would show ~2×, not 8.5 %). The run also hardened the differential harness itself: three discarded batches were each triaged to a precise cause (contact with a 15-car field → the grid's 160 m run to T1 without steering → the original's brake key being DIK_Z, not X), all recorded in `evidence/am_brake/PROTOCOL.md` with the raw traces.

## 2026-12-17 04:54:00 -0500

- **Pit stops verified end-to-end in a real race session — refuel, tyre change and repair in one observed stop.** In a full race weekend run, a pitting car's service was measured as state (not messages): fuel **5.7 → 10.0 L**, tyre tread **0.9974 → 1.0000** (four new tyres), aero damage **0.34 → 0.17** repaired, and the result persisted as **`<Pitstops>1` for six cars** in the race results file — the milestone's acceptance (M4) with the journey regression test still passing. The run also documents two honest limits: the animated pit crew cannot be built from the shipped content (**the original's install ships no `STARTBOX.GMT` either** — inherited, both sides), and a scripted player-car stop doesn't service while the AI drives that car (the AI's state sync overwrites the test writes; recorded as a follow-up).

## 2026-12-17 04:14:00 -0500

- **A complete GTR2 race weekend now runs end-to-end and persists its results — proven by a new regression test.** A scripted player journey drives **practice → qualifying → warm-up → race** through the game's actual menus (Race Weekend click-through, session ticks pressed as a player would, abbreviated sessions, a limited 6-car field), with every session transition, the race finish, and the return to the main menu asserted — and **four results files written in the game's own format** (one per session, `…-NN{S1,SQ,SW,SR}.xml` + the `BatchTemplate` grids, positions contiguous, the player classified, the race grid taken from the qualifying). The single-command check (`scripts/m3_journey_check.py`) passes all five pre-registered assertions. This closes the long-standing "implemented but never run here" gap for race finish + results (the capability inventory's rows 10–11 move to verified): four earlier attempts failed only on harness faults — each triaged against the game's specifications, **no engine defect found**.

## 2026-12-17 01:32:00 -0500

- **Open-GTR2 can now export the same shared-memory telemetry the original GTR2 uses — one reader works on both engines (telemetry PoC part 2).** The port gained an `rfmap` test mode that fills the rFactor-compatible shared-memory block (the exact layout of GTR2's shipped plugin, byte-asserted at build time), so the win64 reader that already captures the original now captures a port run **unmodified**: the round-trip passed every check — struct size and field offsets exactly per spec (39,647 bytes / 304-byte vehicle records), the same track-name anchor, sane baseline (idle revs, countdown phase, grid position, fuel), a full 0→100 run, 47 columns on all 799 rows, and AI driver names filled from the port's own state. Both engines' speed measurements now come from their own telemetry with the identical method, which is what makes the differential numbers trustworthy — and any external tool built for rFactor/GTR2 shared memory can read the port the same way. Coverage gaps (vehicle names, tyre wear, grip fraction) are documented in the source rather than faked.

## 2026-12-17 00:59:00 -0500

- **The first differential comparison now measures the SAME car on both sides — final number: Open-GTR2 reaches 100 km/h 0.15 s (4 %) sooner than the original.** The comparison was re-done with both engines racing GTR2's own **2003 SafetyCar** — the car the original's Race Weekend actually loads (its default series car has no shipped content, so the game substitutes the SafetyCar; established from four independent sources after the first comparison accidentally used different cars). Port: 3.55 s mean over three runs (spread 0.03); original: 3.70 s mean (spread 0.02); both sides measured directly from engine telemetry (no screenshot reading), with the original's car identity asserted on every run. The speed curves now match in shape — identical launch onset, the port a consistent 3–5 km/h ahead through the mid-range — so the remaining difference is a small physics-parameter gap that the next comparisons (fixed-gear acceleration, coast-down) will isolate. Two measurement lessons are recorded with the result: the earlier "different launch behavior" finding was an artifact of comparing two different cars, and the original's screenshot-based timing read ~0.25 s slow (its motion detector fires slightly after the car actually starts moving).

## 2026-12-16 23:40:00 -0500

- **The first comparison's "same car" claim is retracted — the original side drove the SafetyCar.** The new shared-telemetry reader (`tools/telemread.exe`, working end-to-end under Wine) settled a question the screenshots could not: the player's own telemetry slot reads `control=0, vehicle='2003 SafetyCar'`, the top-level map agrees, and the active profile confirms it (`Vehicle File="…SAFETYCAR\SAFETYCAR.CAR"`). The original-vs-port 0→100 km/h numbers (port 3.74 s vs original 3.95 s) remain valid **as measurements**, but the two runs used different cars — both 996-based, which is why the speed curves looked convincingly close. Every "content matched" statement in `evidence/am_diff/REPORT.md`, the M2 milestone and AM2's first row now carries a retraction flag; the delta must not be cited until the original side is re-run with the same car forced (`03064_NGT_PORSCHE_GT3`), asserted per run through the telemetry.
- **Structured telemetry from the original GTR2 now works under Wine (telemetry PoC part 1).** A win64 reader opens the game's shipped rFactorSharedMemoryMap block **from a second process** and streams 47-column CSV rows — time, position, velocity/acceleration, steering/throttle/brake, RPM/gear, wheel speeds/loads/tyre temps, fuel, session state — at up to 20 Hz (`evidence/telemetry/telem_validated.csv`, 796 rows, all pre-registered validation criteria passed). The shipped plugin's layout (v2.0.0.0, built 2016-05-12) differs from the upstream project's current master and was identified by raw-hex forensics; the byte contract now lives in `game/rf_shared.h` with size assertions so the reader and the port's upcoming writer cannot drift apart. This replaces speedo-screenshot reading for the differential tests ahead.

## 2026-12-16 21:55:00 -0500

- **The first differential comparison is corrected, completed and classified (M2 / AM2 row 1).** The headline 0→100 km/h delta was **halved on correction**: the port's launch timer sat up to one sample late on a ~1.1 s log grid (the test logger sampled every 15 *frames*, which only means 0.25 s at 60 fps — the Wine runs render ~13 fps), so **Open-GTR2 3.74 s vs original GTR2 3.95 s, Δ −0.21 s (5.2 %)**, not the first report's −0.46 s; with the logger fixed to the session clock the port's run-to-run spread collapsed from 0.23 s to 0.03 s — the old "variation" was the measurement, not the physics. The discrepancy is now **classified by origin**: the two engines' torque/gearing/aero **match** (their speed curves coincide from 110 km/h up), and the entire remaining difference is the **launch phase — a clutch/launch-model difference** (under matched free-launch conditions −0.56 s: the port holds the car until its revs are built and then launches hard, the original starts moving immediately from idle revs with the clutch slipping). Three protocol experiments and two harness controls back it (engine-survival check: no effect; key-press timing: the original is invariant to it, though its throttle key has a recorded ~1.2 s input-to-motion latency under Wine that does not bias the measurement). Full report: `evidence/am_diff/REPORT.md`.
- **The player journeys are now inventoried against the code (AN1).** Every journey — first launch, Time Trial, practice/qualifying/race weekend, race→finish→results, pit stops, championship, Driving School, replay, weather/night/endurance, controls/FFB/sound/cameras, mods, multiplayer — has a file:line citation and a status. Two findings users care about: **race results persistence is implemented** (one XML file per session, in the game's format, per the ISI spec — but never yet raced to the flag here, which is exactly what milestone M3 will assert), and **Driving School is confirmed missing** (the original's menu buttons and 41 lesson files load, but the engine has no lesson parser — the one journey needing new feature work rather than verification). Table: `evidence/an1_journeys.md`.

## 2026-12-16 19:50:00 -0500

- **The first original-vs-port differential comparison is done and the port is measurably faster (AM1/M2).** A reusable harness (`scripts/am_diff.sh`) runs the same isolated behaviour — a 0→100 km/h standing start at Imola in the Porsche 996 GT3 RS — on both engines with matched content, setup and inputs, N repeats each. Result: **Open-GTR2 3.51 s mean (3.61/3.53/3.38, spread 0.23) vs the original GTR2 3.96 s mean (3.97/3.98/3.94, spread 0.04) → the port reaches 100 km/h 0.46 s (11.5 %) sooner**, both sides verified on-track at the crossing and crash-free. The full method (including how the original's stylized dash font was read from native-resolution video crops), validity checks, iteration log and caveats are in `evidence/am_diff/REPORT.md`. This is the milestone the mission's gameplay-fidelity stage was built for: engine differences are now measurable with variance accounted for instead of judged by eye.
- **The original GTR2 now runs under Wine from a reproducible, scriptable recipe (AL1→AM1).** `scripts/gtr2_env_setup.sh` (idempotent initialize-or-repair: rootless xdotool, sha256-pinned native `d3dx9_41/31` deploy + overrides, ALSA-null audio, byte-preserving profile edits), `scripts/wine_doctor.sh` (read-only validation) and `scripts/original_gtr2_launch.sh` (menu detection + window automation) form a Doctor/Setup/Run triple validated end-to-end — including on a **virgin Wine prefix**. The environment record (`evidence/gtr2_env/ENVIRONMENT.txt`) captures versions and hashes of every piece. The original is used as a read-only behavioral reference; no original assets enter this repository.

## 2026-12-16 00:30:00 -0500

- **Two instances now race together on one PC — the first two-instance multiplayer session ever run in this repository (AA2).** A host (`mphost`) and a client (`mpjoin=127.0.0.1:<port>`), each with its own display and Wine prefix, connect over loopback: the client joins in ~1.1 s, downloads the server's series/track/cars through the download protocol, synchronises, and **both logs reach `session: Race begins`** while the host streams car states at 60 Hz with 0 % loss (`rtt ~50 ms`). The PoC script is repeatable (three runs). Getting there uncovered and fixed a **real download-protocol bug**: the server built its MAS-file candidates from the car's GEN `SearchPath` with `<VEHDIR>`'s slashes intact (`GameData/Vehicles//Rhez/...//Rhez.mas`), and although Windows-style paths read through the doubled separator, the path checker correctly rejected the empty segment — so the file was "held" and the client refused the join ("Rhez.mas of Rd_02.veh cannot be sent by the server"). The candidate paths are now normalised (duplicate slashes collapsed, a UNC root's leading `//` preserved). The loss/latency relay (`tools/netsim.py`) trial between the two instances runs next (AA3).
- **The verification suite gained four checks this session.** `sanity.sh` now: verifies the **evidence mirror** out of the reaped `/tmp` (SHA-256, `sync_evidence_backup.sh`), asserts the **staged dist's `BUILD_INFO` equals HEAD** (and prints each package's staleness informationally), and — in normal/full — runs a **structural tripwire on the GTR2 material decode** (`gmtsurvey_check.sh`: ≥5 shader families, ≥5 stage types, ≥2 stages per material — a regression to the old one-shader/one-stage heuristics cannot pass, and there is no baseline file to re-baseline). `ci_preflight.sh` gained a **shellcheck gate** (the tree is clean) and now **fetches the pinned zlib/Lua itself** on a fresh clone exactly as CI does (same URLs, SHA-256) instead of failing.
- **Contributor-facing tooling fixes:** preflight passed `--lua` the wrong folder, so `check_build` silently skipped `theme.c`/`theme_api.c` locally while CI compiles them — fixed (365 sources compile, only the documented `bink.c` skip); every heavy script now raises the thread ceiling at start (`ulimit -u` to hard — the crash post-mortem's durable fix); both race smokes gained a documented `--wineprefix` flag with the honest concurrency rule (split displays **and** prefixes — V6 measured shared-prefix runs crashing 1/3 of cases); the distance floor's load-victim triage rule is written into the smoke headers; the hand-argv tools print usage on misuse (`hatcheck`, `gen_physrp`, `gen_mbody_unrolled`); `build-check.yml` pins its actions by commit SHA and runs `gen_physrp --check`.

## 2026-12-15 22:50:00 -0500

- **Video playback (Bink/FFmpeg) is corrected in the docs: it IS supported in the zig-cross-built package.** The old "no FFmpeg/Bink by design" line (the 0.8.0-era decision) was silently overturned when the Open-rFactor 0.8.1 merge brought `cmake/ffmpeg.cmake`, and four user-facing documents kept repeating it. The truth, now verified first-hand: `open-gtr2-win64.zip` ships `avcodec-61.dll`/`avformat-61.dll`/`avutil-59.dll` (+ FFmpeg-NOTICE), the exe imports them, and under Wine the engine decodes GTR2's Bink files — the menu background `main.bik` plays at 800x140, 25 fps (1,208 frames, 18 decoded in the test window; `evidence/ah4_ffmpeg/introvideos.log`). `open-gtr2-win64-msvc.zip` still plays no video (`bink_none` — no MSVC-built FFmpeg), and this install ships only `MovieFiles/SimBin.bik`, so the ISILogo/PreGame intros report "no such file" (absent content, not a failure). Fixed in `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md` (the zig zip's runtime DLL list now includes the three av DLLs — deleting them breaks that build's video) and `docs/WINDOWS_RELEASE.md`; the missing `CHANGES.md` entry for the merge itself is this entry.

## 2026-12-15 22:40:00 -0500

- **GTR2 materials now decode their real shader families and multi-stage records (AE1).** The GTR2/GTL GMT material parser worked heuristically — every material drawn as one forced `L0DIFFUSET0` stage, the colour key guessed from the material name, the header's blend flags ignored. It now reads the layout the bytes actually carry: deterministic material boundaries (the `152 + 3×264 + N×172 + 28` rule, with the old guess kept only as a last resort), the **real shader names** from the level blocks (13+ families now reach program selection — `L0NOLIGHTING`, `L0SPECULART0`, `L0CMAPT0`, `L0DIFFUSET0T1`/`XT1`, …), full **stage records** (texture, flags, mip cap, type, op, factor — stage types 0–21 where every stage used to read as type 1), the colour key from the record's own key bit, and the material header's flags/blend/power. Verified end-to-end: the GTR2 normal gate **3/3 PASS** with every shader program compiling (`programs 12 (failed 0)` on all three tracks), zero texture-loading regressions, an RF1 control PASS, and a structural census diff showing **569 materials re-decoded with zero content drift** (nothing added or removed). Pixel-level parity against the real game still needs a capture host — recorded as a limitation, not claimed.

## 2026-12-15 17:31:00 -0500

- **Temporary storage now respects the size of the filesystem it lives on** (`/tmp` here is a fixed-size mount **shared with other accounts**): `scripts/check_limits.sh` reports it before any heavy launch — the mount's used/free **and** the scratch root against the soft 32 / hard 64 GiB policy — and fails when the mount is ≥90 % full or the root is over the hard limit. The tools that write a lot (all three Wine smokes, both MSVC builds, the SDK7 extractor) now check that their work will fit **before** starting and refuse with an actionable message (need, free, capacity, what to clean) instead of dying mid-run with `No space left on device`. They also clean up as they go: `open_gtr2_gc` deletes this account's abandoned per-run directories (uid-checked — never another user's files), the MSVC builds run it automatically (their keep-N prune only ever fires after a *success*, so crashed runs used to accumulate — 100 dirs / 14 GB once), and the SDK7 extractor drops its ~1 GiB of cab intermediates on exit. Running out of space is treated as a normal, recoverable condition — stop, delete your own stale files, resume. Since the filesystem is shared, every temporary name is a random `mktemp` name; the scratch root is the only fixed name, and it is `0700` and ownership-validated.
- **The GTR2 UI smoke no longer spends 36 GB of the shared `/tmp` on every run.** It copied the whole distribution — 37 GB, of which `dist/rfpc/run` is 36 GB of per-case caches left behind by earlier sweeps — into its work directory and then deleted `run/` three lines later. The copy now excludes `run/` and seeds only the shipped SPIR-V cache: **37 GB → 154 MB**, and the UI step went from 365 s to **47 s** (quick smoke still PASS: 47 658 colours, all archives loaded).
- **A sanity-suite smoke failure during a neighbour's disk fill-up is dispositioned:** `gtr2_slots` hit its ≥2000 m distance gate at 1892/1897 m while a co-tenant pushed `/tmp` from 40 % to 81 % (150 s timeout, `perf=11` — a starved host, with green=1, no crashes and no NaN poses). It did not reproduce: two later runs passed (5278/5230 m, then a clean `result pass=2 fail=0`, exit 0). Evidence: `evidence/sanity/sanity_gtr2_slots.log` vs `evidence/sanity_rerun2/`.

## 2026-12-15 17:05:00 -0500

- **Temporary files and scratch storage now follow the standard `TMPDIR`, empty or unset → `/tmp`** (reversing the earlier move into `$HOME/tmp`): all machine-local state — the writable GTR2/RF1 test copies, evidence logs, Wine prefixes and kept build inputs — lives in **`${TMPDIR:-/tmp}/open-gtr2`**, and per-run work directories are created with **`mktemp -d "${TMPDIR:-/tmp}/<name>.XXXXXX"`**. The new `scripts/lib_scratch.sh` is the single place that derives both: it creates the state root `0700` and refuses to use a path that is a symlink, not a directory, or owned by another account (the reason the root is project-specific — `/tmp/opencode` on this host already belongs to somebody else). The existing 12.7 GB was migrated and verified file-for-file (34,399 files / 12,732,952,944 B, 259 symlinks, the 32 absolute links in the no-UserData test copy rewritten), then the old location was removed — no compatibility alias, so current-state documentation was repointed at the same time. Verified by a GTR2 quick smoke run from the new root (`pass=1 fail=0`). **Note for long-lived records:** `/tmp` here is a shared 64 GB mount that is automatically cleared after 10 days, so evidence that must survive longer than that is copied into the repository or the project's parent directory in the same task.

## 2026-12-15 11:00:00 -0500

- **Six official RF1 cars and two bonus tracks are back in the catalogue** (15 December 2026): `GTS_84`, `GTS_85`, `ALMS_80`, `GTR1_22`, `GTR1_52`, `GTR1_66` (Panoz) never loaded — the port's stock-content list came from a different rFactor copy and `Mods folder only` read them as loose mods (`catalog: 266` of 272 cars). The list is regenerated from the project's reference install: the catalogue now reads **272 vehicles / 39 tracks** (BamaSuperspeedway and EuroRing restored too) and all six race 6/6. `tools/stocklist.py check <root>` names any such mismatch in one command.
- **Per-stage mip-level caps (GMT `w68`) are enforced** (spec_modeles_voiture 5.3): a texture stage that asks for fewer mip levels than its file stores now gets exactly that chain, on both the car and the track path. 1,107 installed stages asked for a cap the port ignored; the gate runs show 106 live truncations across 38 files, with both smoke suites passing.
- **Commit-time guard rule 5: machine-absolute paths fail the tracked-assets check.** `scripts/check_tracked_assets.sh` now fails any tracked file whose content holds `/home/<name>` except the documented `agentshare` exception — prevention for the class the history scrubs had to cure.
- **The RF1 smoke gained the roster tooling's per-slot wine prefixes** (GTR2's `bcd2c62` design): with `--jobs N>1` each slot's cases share one slot prefix instead of one prefix per car — a 272-case roster no longer generates ~178 GB of prefixes (the 2026-12-15 disk clean-out's root cause).
- **All size rules are warn-only:** `check_docs` prints `size target (soft, warn only)` instead of failing — AGENTS.md target 8 KiB, the knowledge master indexes 16 KiB; AGENTS's Reference-knowledge section was rewritten with the full per-file duties and indexing workflow.
- **The repository history was scrubbed before publication (user-directed):** four `git filter-repo` passes removed machine/account path names from every commit, the scrubbed line was force-pushed and fresh-clone-verified, and `knowledge/SOURCES.md` records where the recovery mirrors live.

## 2026-12-14 17:05:00 -0500

- **CI parity is complete on a Linux host: all eight `build-check.yml` steps run locally, libFuzzer
  included.** `scripts/fetch_fuzzclang.sh` (new) fetches clang + its libFuzzer runtime **without
  root** (`dnf download` → rpm2cpio into `build/clang`, SHA-256 manifest, a canary that must build and
  run a fuzzer target; re-fetch proof: 10 s), and `ci_preflight.sh` picks it up automatically —
  measured: netfuzz 348k and filefuzz 847k libFuzzer runs per 61 s, preflight `mode=normal` with
  **zero skips**.
- **`tools/check_all.py` gained `--mode quick|normal|full`** (quick = the no-build checks, ≤60 s —
  measured 25.9 s), so the "everything in one command" tool follows the project's mode rule.
- **The RF1 smoke can sweep its roster:** `scripts/smoke_rf1_wine.sh --tracks/--cars` (GTR2's flags,
  RF1's `.veh`/`.gdb` reality — 272 cars enumerated), enabling the RF1 roster sweep.
- **The GTR2 mod flow works end to end:** a mod zip in `Mods/` is mounted and a car that exists only
  in the archive races (PASS) — steps and log lines in `knowledge/topics/gtr2-mod-flow.md`.
- **Track textures follow the spec's lookup order** (`base_file`: `.DDS` first, then the name's own
  extension — it used to disagree with the spec and with the car path); and a stage's own mip-filter
  flags (0x10/0x20) now override the texture filter when set (spec 4.4).

## 2026-12-14 11:30:00 -0500

- **Smoke runs now survive being killed — `--skip-done` and persistent verdicts.**
  `scripts/smoke_{gtr2,rf1}_wine.sh` write each case's verdict to `$LOGDIR/results/<idx>` the
  moment it completes (kept on exit), and **`--skip-done`** re-runs only the cases without one —
  an interrupted run keeps its results and a relaunch resumes instead of starting over (three
  roster attempts had lost *every* verdict to a temp-dir cleanup plus emit-at-end before this).
  The GTR2 smoke also **clamps `--jobs` to the task budget** — `(ulimit −u − 150) ÷ 100`,
  printed when it bites — because `--jobs` is parallelism against `RLIMIT_NPROC`, which charges
  *threads*; `--jobs 1` (the gate) is never clamped.

## 2026-12-14 00:15:00 -0500

- **The doc checks now enforce the project's own size rules, and the preflight shows the
  host's limits.** `scripts/check_docs.py` then failed when `AGENTS.md` exceeded **12 KiB** or a
  knowledge master index (`INDEX`/`SOURCES`/`SUMMARY`) exceeds **16 KiB**, with the byte counts **(superseded 2026-12-15: all size rules are now soft warn-only — see the 2026-12-15 entry)**
  — the rules were prose only while AGENTS sat one byte under. `scripts/ci_preflight.sh` prints
  an **informational** limits block before its heavy steps (current thread count vs the ceiling
  and the safe `--jobs`); it never fails the preflight, because limits are environmental.

## 2026-12-13 23:15:00 -0500

- **Resource-limit tooling for heavy runs: `scripts/check_limits.sh`.** Run it before a build,
  sweep or anything that forks a lot: it prints every ceiling with current usage, **exits 1 below
  10% headroom**, and prints the **safe `--jobs`** for racing smokes (`(NPROC − 150) ÷ 100`).
  This host needed it — the whole session runs under `RLIMIT_NPROC` (soft 500 / hard 1000 from
  `/etc/security/limits.conf`; raised to 1024/2048 on 2026-12-13, effective at the next login)
  and **Linux charges *threads*** against it, so a 3-way Wine sweep sits near ~450/500 (one racing
  `rfpc.exe` ≈100 tasks). The smoke scripts now **raise soft → hard themselves** at startup (no
  root needed), `ci_preflight` shows the numbers as an informational line that never fails it, and
  the failure signatures it prevents are `can't start new thread` /
  `fork: Resource temporarily unavailable`.

## 2026-12-13 20:45:00 -0500

- **The GTR2 smoke can sweep the whole car roster: `--cars <csv|all>`** on
  `scripts/smoke_gtr2_wine.sh` rebuilds the case list as `--tracks` × every `.car` under the game
  root (exact filename case preserved — 14 files are uppercase `.CAR`), cases named
  `car_<file stem>`, normal verdicts. Two fixes the validation run forced: fresh run dirs now
  **seed the whole warm cache** (SPIR-V *and* the rain-exposure maps — baking one costs ~6.5 s per
  car at load 10 and was blowing fresh dirs' timeouts before the race even began), and concurrent
  runs use **one wine prefix per slot** instead of per case (a 145-car sweep warms 3 prefixes, not
  145; the cross-display `BadWindow` argument from V6 is unchanged).

## 2026-12-13 14:55:00 -0500

- **Concurrent smoke runs no longer freeze or crash.** `scripts/smoke_{rf1,gtr2}_wine.sh --jobs N`
  (`N>1`) used to put every case on one X display, so the game's default focus pause could freeze a
  case for its whole timeout (S8: one case in two runs) — and while that was being fixed, two more
  causes surfaced: a case whose X display was unreachable took the **whole run** down (the other
  cases failed window creation too), and wine's shared prefix made concurrent cases on different
  displays abort with an X `BadWindow`. Each concurrent case now gets **its own X display** (claimed
  and verified after start, skipping numbers another user holds) **and its own wine prefix**, with
  staggered starts; serial runs — the documented gate protocol — are unchanged. Measured: GTR2
  `--mode normal --timeout 150 --jobs 3` → **3/3 PASS twice in a row**, RF1 `--jobs 2` → 2/2 PASS;
  the prefix experiment (shared vs separate) gave 1/3 cases crashing on every iteration vs 0/9.

## 2026-12-13 14:54:00 -0500

- **The local CI preflight gained AddressSanitizer and a proprietary/binary guard.**
  `scripts/fetch_sanitizers.sh` fetches gcc's ASan/UBSan runtimes **without root** (`dnf download` +
  `rpm2cpio`, proven by a planted-overflow canary that AddressSanitizer must catch), and
  `tools/{netfuzz,filefuzz}/build.py --asan` builds both fuzzers with them — AddressSanitizer now
  runs on a host with no `clang`, where it had never run before (only LLVM's libFuzzer driver still
  needs clang). `scripts/check_tracked_assets.sh` refuses to track game assets, build artifacts, or
  any binary outside the project's own `packs/` + `themes/` content roots — wired into
  `.githooks/pre-commit` (tested: a commit with a stray binary is refused) and into
  `ci_preflight.sh`, which stays green with both additions (`PREFLIGHT_RC=0`).

## 2026-12-13 03:10:00 -0500

- **Pushing is now gated, not merely discouraged.** `.githooks/pre-push` still prints how many commits a push
  would move, but it now **refuses the push** unless `OPENGTR2_PUSH_OK=1` is in the environment — a value only
  set in response to a *new, explicit* instruction to push. Committing after each change is unaffected and
  expected. For a contributor that means a plain `git push` stops at the hook with the reason printed; push
  deliberately with `OPENGTR2_PUSH_OK=1 git push`. The rule itself is unchanged, only enforced: `AGENTS.md`
  "Git policy", `docs/MISSION.md` and `docs/AGENT_EXECUTION_DISCIPLINE.md` §12 all now say the same thing —
  a prompt that does not ask for a push does not authorise one, and approval never carries over.

## 2026-12-12 23:10:00 -0500

- **The fallback ground now uses the shipped file's real heights.** When a GTR2 track's own ground has no
  triangle at a point, the port falls back to the game's `HAT_Dedicated/<track>.hat` — but it was reading the
  wrong four bytes: a record there is `f32 x, f64 y, f32 z`, and the code took the `f32` at byte 8, which is
  the *high half* of that double (measured 0.6 % agreement with the port's own ground, against 99.4 % for the
  correct field). It now reads the double. What that changed, measured at the gate protocol and at the
  protocol the 34-track sweep used:
  - **gate 2 (three tracks): 3/3 PASS**, Barcelona *better* than before (10 → 7 relocations);
  - **the three tracks that had regressed: 3/3 PASS** (15/2/17 → 16/2/8);
  - **the fourteen tracks that failed in the 34-track sweep: 12 PASS / 2 FAIL** (was 0/14), including
    **`4Zhuhai` 2029 → 0 relocations** with the AI field finally circulating (`ai_path` 590 → 12289);
  - a control built at the same commit with the old byte-8 read still gives Zhuhai **160 FAIL**, so that one
    is this change alone; the two tracks that still fail (NBarcelona, SHHockenheim) fail either way.
  This had been tried once before and reverted because it looked like it regressed the gate; the missing
  experiment — with the safety-car fix in, at the gate's own timeout — is what this records.

## 2026-12-12 20:05:00 -0500

- **The `strtof` question on the MSVC build is answered: the shim stays.** The build had been shimming
  `strtof` → `(float)strtod` by default with an off switch (`OPENGTR2_MSVC_NO_STRTOD_SHIM=1`) and an
  unresolved note in this file. Racing both variants settled it — **without the shim the simulation does not
  survive a race**: RF1 `crash-track=7412`, `player-crash=1961`, the player never moves, and the AI's
  recorded path is 3.2 billion metres; GTR2 behaves the same way. **With the shim both races pass**
  (RF1 `crash-track=0`, GTR2 `crash-track=35` under its distance-scaled gate). Getting that comparison took a
  fix: the off switch was an environment variable, but the shim is a `#ifndef` in a generated header, so the
  variable reached the shell and never the compiler — the first "A/B" produced two byte-identical binaries.
  The build now passes the macro to `cl.exe` and logs `strtof shim OFF` when it does.

## 2026-12-12 18:45:00 -0500

- **Every acceptance gate was re-run against the current tree.** RF1's race smoke passes 2/2, both release
  packages were rebuilt from the commit they claim and verify (`verify: PASS`, `BUILD_INFO` naming the commit,
  `dirty=false`, and the menu smoke passing on a **clean extract of each package**), the documentation checks
  are green, and the MSVC package's race smokes pass. GTR2's three-track gate passes **3/3 when the cases run
  one at a time**.
- **Running several race smokes at once can leave one of them with its simulation never starting** — the frame
  loop runs for the whole timeout, `log.txt` shows `session: Race begins` and a healthy `perf drive` count, but
  the simulation clock never leaves zero: every `carlog` line reads `t 0.00`, no `green:` line, no movement.
  It happened in two runs of two, and a **different track each time** (Donington, then Barcelona), so it is not
  track-specific. The gate now runs one case at a time (`--jobs 1`, recorded in `AGENTS.md` and the scripts'
  headers) and the underlying issue is tracked as task S8.
- **The "did the cars actually move" floor depends on how fast the host is**, for the same reason the relocation
  count did: the run stops at a wall-clock timeout, so a slower or busier machine covers less distance in it.
  The same MSVC rFactor smoke gave `ai_path=2611` (pass) on an idle machine and `ai_path=1667` (fail, floor
  2000) during a loaded gate run. Check `uptime` before believing a failure of that kind.

## 2026-12-12 17:45:00 -0500

- **The release chain's full mode has now actually run.** `scripts/make_release.sh --mode full --root <GTR2>`
  builds both toolchains, packages both zips, verifies them, **and runs the menu smoke on a clean extract of
  each package** — it completed in 380 s with `MAKE_RC=0`, both zips `verify: PASS`, `BUILD_INFO` naming the
  commit they were built from with `dirty=false`. The chain also **refused to package a tree that had been
  edited during the run** (`MAKE_RC=3`, "commit first or pass --allow-dirty"), which is the provenance guard
  behaving as intended.
- **The race smokes no longer hang on a multi-case run.** `scripts/smoke_rf1_wine.sh --mode normal` and the
  GTR2 equivalent launch their cases in parallel when `--jobs > 1`, and that branch ended in a bare `wait` —
  which also waits for the **Xvfb the script starts itself**, so a run whose display server started cleanly
  never returned. It had gone unnoticed because a leftover Xvfb on the display made the new one exit at once.
  The branch now waits for the case processes only: RF1 `--mode normal` went from *never returning* to
  `result pass=2 fail=0 total=2 elapsed_s=151`.
- **The MSVC build now writes a link map with every build** (`/MAP` by default, path logged), so a crash's
  stack can be read back with the new `tools/minidump_bt.py <crash.dmp> <map>` instead of being reconstructed
  by hand — which is how the `strtok_r` crash was diagnosed.

## 2026-12-12 16:50:00 -0500

- **There is now one command for "does this tree pass the checks GitHub runs": `scripts/ci_preflight.sh
  --mode quick|normal|full`.** It runs every step `build-check.yml` runs — the common-code build, the
  readability reference, `compileall`, the two fuzzers, the manuals' references — plus `check_docs`, which CI
  does not. What made that possible: taking upstream's two CI fixes into this tree (cherry-picked, because this
  repository's history and Open-rFactor's are unrelated and `git merge` refuses), and the three readability
  figures — the files added by the SPDX sweep gained the copyright/description lines the checker wants, two
  spec-derived function addresses moved out of code comments into `docs/specs/exe_map.md`, and the four
  over-long functions were split the way upstream had already split them. **A host detail the command now
  handles itself:** the build and fuzz steps need the Python `ziglang` was installed into while `doc_refs.py`
  needs Python ≥ 3.11 — using one interpreter for both produced 366 bogus compile failures.
- **`tools/check_all.py` ("every check in one command") now works on a Linux host.** It picks a Python ≥ 3.11
  for `doc_refs.py` instead of failing on the host's default, it runs the rFactor smoke under Wine instead of
  skipping it (comparing the verdict with a baseline run), and it invokes `check_build` with the same arguments
  CI uses — without them the clang frontend crashes on this host's auto-detected zig target, on the same three
  files, every time.
- **The repository is ready to be made public except for two decisions that are the owner's.** `SECURITY.md`,
  both issue-template contact links, `.github/FUNDING.yml` and `docs/CONTRIBUTING.md` name this repository
  instead of Open-rFactor's (the Sponsor button now points at this project's own support page, not upstream's
  Patreon); the local account name is gone from the tree; 40 tracked `__pycache__`/`.pyc` files are untracked
  and ignored; no document sends a reader to one of the nine tools upstream keeps in its private repository; and
  a scan of **every blob in the history** found no key, token or credential and no game-asset file. What was
  left at the time: the account name in the git **history** — **since removed by R10's rewrite (2026-12-12,
  on an explicit request; the name is out of both tree and history)** — and the GitHub-side settings (secret scanning, private vulnerability reporting, branch
  protection).
- **An independent reviewer challenged the "rebase complete / CI green / publication clean" claims** and its
  findings were mostly accepted and fixed the same day: the shipped zips predate the current tree (a rebuild
  from the final HEAD is the mission's last step), the preflight's description of CI's steps was wrong (CI has
  eight, and its two libFuzzer runs need a `clang` this host does not have — they are now skipped with that
  reason rather than silently absent), and the GTR2 gate's written text (`crash-track=0`) is not the criterion
  that has been executed (a calibrated threshold). The review is kept with the evidence.

## 2026-12-12 01:50:15 -0500

- **The pure-MSVC build now runs the race smokes; the crash the 0.8.1 merge had introduced in it is fixed.**
  Merging upstream's terrain tokenizer brought back calls to `strtok_r`, and no header in the project or in
  MSVC's SDK declares it — the compiler therefore assumed it returns `int`, the token pointer came back
  truncated and sign-extended, and the tokenizer read through a bogus address: the MSVC package's RF1 smoke
  died four seconds in with an access violation inside `strchr` (its stack, read out of the crash minidump
  the build writes: `strchr` ← `ter_commit` ← `tdf_load` ← `track_load` ← `race_load`). The MSVC build now
  declares `strtok_r` in its compatibility header, and **RF1 quick and GTR2 quick both PASS on the MSVC
  package** with no crash file written. The warning that gave it away was in the build log all along
  (`warning C4047: 'char *' differs in levels of indirection from 'int'`), and it is now gone — the whole
  build has no implicit declarations left. The zig build was never affected (its headers declare the
  function), which is why every other gate had been green while this one crashed.

## 2026-12-12 00:20:00 -0500

- **The codebase is now on Open-rFactor 0.8.1 and licensed MPL-2.0 (documentation: CC BY-SA 4.0).** The
  merge of upstream `ec971ca` that started on 2026-12-11 is finished: everything our side had changed was
  re-homed into upstream's restructured files (the safety-car fix and its grid-placement forensics, the
  NaN/UB guards, the GTR2 menu and profile handlers, the first-frame diagnostic), and the ~60 variable-length
  arrays upstream's split code had reintroduced are fixed-size again, so the **pure-MSVC build compiles and
  links the whole tree** (354 objects, 0 failures) — it had been left pointing at a stale source list whose
  failed link was reported as a success. The JCA container's tables and keys are now documented as
  **GPL-2.0-or-later** with their provenance verified against the wtcced sources they came from, and every
  licence claim in the docs matches the new terms. Behaviour is unchanged except where a lost fix came back:
  on Donington the AI no longer queues behind a safety car parked on the racing line (**crash-track 30 → 7**,
  gate < 25). Re-verified end to end on this tree: RF1 quick + normal 2/2, GTR2 quick + normal 3/3, the
  full menu click-through, both release packages built and verified from a clean tree, and the doc checks at
  quick/normal/full.

## 2026-12-11 17:02:34 -0500

- **The program now identifies itself as a modified version of Open-rFactor, as the upstream licence requires.** Every run's log opened with the unmodified upstream mention — which presented the build as the original Open-rFactor — because `game/project.h`'s `PROJECT_MODIFIED` was still empty. It now carries `Open-GTR2`, so the line reads `Open-GTR2, modified from Open-rFactor, by retromodding90, https://github.com/retromodding90/Open-rFactor (GPL-3.0-or-later, ...)`: the upstream attribution and URL stay in place (Open-rFactor's NOTICE, section 7(b)) and the modified-version marking (7(c)) is made. No behaviour change; verified by a rebuild and a passing RF1 quick smoke.
- **`NOTICE` now describes the repository truthfully.** It still claimed a documentation-only bootstrap that "does not yet import Open-rFactor source code". It now records the imported Open-rFactor 0.8.0 baseline (`152bfc8`), points at `THIRD_PARTY_NOTICES.md` and `licenses/`, and states exactly how the repository meets the upstream attribution and modified-version terms. Both changes prepare the repository for publication.

## 2026-12-10 21:15:00 -0500

- **Cars no longer stop dead on the racing line and hold up the whole field.** On tracks whose AIW has no `[AUX]` point (all 34 GTR2 tracks), the session's safety car was parked at a fallback waypoint **on the track itself** and, with `Safety Car Collidable` on by default, it was an immovable body: the leader smashed into it at full speed, lost all of its speed in one physics call while still at full throttle, and every car behind queued up and crept along at walking pace for the rest of the race. The parked safety car is now only solid when it is actually leading or parked at a real `[AUX]` point (in the pits); a safety car that is out on caution is still collidable everywhere. RF1 tracks define `[AUX]`, so their behaviour is unchanged. On Donington the affected stretch now runs at 27–38 m/s instead of 0–4 m/s, its crash count fell from 32 to 12, and Dubai's went to 0.
- Known issue still open (tracked as mission task K11, mechanism 2): a few tracks have genuine gaps in the scene's driveable surface — the car falls through and the game teleports it back — notably Barcelona, where the player can loop at one of them. These are missing triangles in the shipped track data rather than a rendering or physics fault, and the remaining work is to confirm that against the game's own prebuilt ground files. **[Superseded 2026-12-15, recorded per policy: that confirmation happened — K11 closed and `knowledge/topics/gtr2-ground-hat.md` now carries the coverage verdict (the shipped `HAT_Dedicated` has no triangle there either: inherited gaps), plus AC5's Zhuhai hole-check. The live tracking moved out of this historical entry.]**

## 2026-12-10 20:20:00 -0500

- **Both release packages now build, verify and run from the final committed source in one command.** `scripts/make_release.sh --mode normal` builds the zig and pure-MSVC exes, stages them, packages both zips and verifies both (checksums, 550 entries, required files, no stray binaries/runtime state/game assets, `dirty=false`, `BUILD_INFO` commit == HEAD, exe-embedded commit present for **both** toolchains, extraction, and a clean-extract Wine UI smoke) — `MAKE_RC=0` in 227 s. This run also fixed a staging bug that aborted before the content packs were written, and the smoke scripts so that a **freshly extracted package** runs without relying on build-tree state: the RF1 race smoke now seeds the shader cache (a clean extract previously died at `Vulkan could not be initialised`), and the UI smoke keeps the shipped cache instead of discarding it (the MSVC exe cannot compile shaders at runtime, so it rendered a blank menu). Verified on fresh extracts of both packages: RF1 quick and GTR2 quick PASS.
- Known limits unchanged: no FFmpeg/Bink (bink_none), the shipped glslang/SPIRV-Tools DLLs are zig-built and dynamically loaded by both engines, and the native-Windows GUI run still needs a Windows host (Wine-side click-through is evidenced).

## 2026-12-10 18:34:38 -0500

- **GTR2 cars no longer explode off the grid at the start.** The exhibition/showroom `<EXPO>` meshes of a car definition (its floor plane, its `Reflect=True` body/wheel/seat copies) were being loaded into race models — the GEN token expander knew `<SPIN>`, `<NOTSPIN>` and the `<LOW>/<MED>/<HIGH>/<MAX>` detail levels but not `<EXPO>`, so those lines were never cut. Where a car lists its `*_EXPO_FLOOR` under the root `SLOT` instance the model's placement front became the showroom floor's extent (`front_z` -8.75/-8.80 m instead of -2.2..-2.7 m), the car was posed metres off its grid slot inside its neighbour's collision sphere, and the solver threw both skyward the moment the green flag fell. **GTR2 normal smoke now passes 3/3** (Donington `crash-track` 32 → 8, Barcelona 46 → 23, Dubai player crash 1 → 0; every case `player-crash=0`, `nan-pose=0`); RF1 and the UI smoke are unaffected (regression PASS). Corrects the 15:46 note above: the grid-launch half of K11 is fixed.
- Known issue remaining under K11 (mechanism 2): track-level ground holes still cost relocations — Zhuhai's 7 holes, Monza/Spa/Dubai hops, plus a Donington hole at (721.4, 83.4) with no ground triangles and a spot where the field jams at (675, z≈3) and gets launched. Because of these the GTR2 crash count varies run to run (Donington quick 3–30), so the normal smoke passes but the ground quality is not yet clean.

## 2026-12-10 15:46:00 -0500

- **GTR2 cars race again**: the engine and tyre files were never loading — GTR2 names them `*.eng`/`*.tyr` where rFactor uses `.ini`/`.tbc`, so every GTR2 car ran with 0 kW / 0 N m and the whole field sat stationary after the green until Vehicle Removal retired it (the new movement assertions caught it). Both extensions now load (identical file formats); RF1 is unaffected (regression PASS). Evidence: GTR2 quick smoke `ai_path=3361 m, player_path=67 m` (was 1161 m/1 m).
- Known issue tracked as mission task K11 (P0): at race pace GTR2's ground throws cars — Donington/Barcelona show 32-46 AI `without ground` relocations (some flung 100-500 m skyward) and Dubai one 4.76 m player hop, where RF1 shows `crash-track=0`; the GTR2 normal smoke fails on this until the ground quality is fixed.

## 2026-12-10 15:09:39 -0500

- The race smokes now prove the race actually happens, not just that it started: `carlog` trajectories feed assertions for a green flag, an AI that completes laps/circulates (>= 2 km of path) and a player car that moves under the `fxdrive` auto-driver, plus a new `green: <session> at <t> s` log line. RF1 passes (`ai_path=4593 m`, AI lap 1); **known issue found by it: GTR2 cars never move after the green on any track tried** (they launch with full throttle, then sit until Vehicle Removal retires them) — tracked as mission task K12, release-blocking; the GTR2 quick smoke now fails by design until it is fixed.

## 2026-12-10 13:59:44 -0500

- The GTR2 main menu's **Race Weekend / Practice / Race Season buttons now start their own mode**: a profile left in multiplayer mode used to send LOAD CIRCUIT to the multiplayer rules page; the buttons set the game mode (and the profile's Settings Type) before their page opens.
- The session monitor now opens from the menus on GTR2: the menu's buttons Do_Page to `MONITORPAGE`, a name GTR2's menu never defines (the game's code resolves it), which logged `nav: no page "MONITORPAGE"` and left the session buttons unreachable — it now resolves to GTR2's own monitor pages (`MONITOR_SINGLE` / `MONITOR_MPHOST` / `MONITOR_MPCLIENT`); RF1's menu defines `MONITORPAGE` itself and is unaffected.
- New player-style click-through test: the `gtr2nav` autotest word presses the real menu buttons from MAIN MENU into a loaded race weekend and on to `session: Race begins`, and `scripts/smoke_gtr2_ui_wine.sh --mode full` runs it with a screenshot per step (24-step acceptance run PASS, no navigation misses). This is the Wine-side half of the native-Windows GUI gate.
- First start no longer copies the install's `Log_Dedicated` (dedicated-server crash minidumps — 4.4 GB in this install): the copy raced smoke timeouts before the log existed; profiles and the client's own logs still copy.
- The UI smoke retakes its menu screenshot when it lands before a fresh copy has painted the menu (up to three attempts).

## 2026-12-10 12:24:16 -0500

- Release provenance is verifiable end to end: `scripts/release_provenance.sh` writes an honest `BUILD_INFO.txt` (full commit, branch, dirty state with a content hash, the exe's embedded build commit, SHA-256 and size) into both packages, packaging refuses a dirty tree unless `--allow-dirty`, and the new `scripts/verify_release_artifact.sh` audits a zip (checksums, required/forbidden contents, provenance against HEAD, exe hash and embedded commit; `--mode normal` also extracts it and can run the Wine UI smoke on the clean extract).
- The MSVC build embeds its build commit (`orf_version.h`, e.g. `0.8.0 (<sha>)`), so the MSVC package proves which sources produced the exe — previously only the zig build carried that stamp.
- `scripts/build_pc_msvc_full.sh` compiles in parallel for real (`--jobs`, a bounded pool with per-object logs; about 5 minutes from scratch at 8 jobs), applies `--nice`/`--ionice` to compiler and linker children instead of only logging them, and stages a runnable dist with `--out DIR` (exe + runtime DLLs + shader cache, no probe exes or runtime state).
- The race smokes (`scripts/smoke_rf1_wine.sh`, `scripts/smoke_gtr2_wine.sh`) run cases concurrently when `--jobs > 1`, giving each case its own run dir seeded with the SPIR-V cache so logs and autotest files never clobber; `--tracks T1,T2,...` runs only the named tracks (targeted coverage without a full 34-track sweep); `LOGDIR` is env-overridable, and the Xvfb a smoke starts is killed on exit (its log lands under `$LOGDIR`, not `/tmp`).
- New `scripts/make_release.sh`: one command from a clean tree to both verified zips (dirty guard -> zig + MSVC builds -> package -> verify -> hashes; `--skip-build`, `--mode quick|normal|full`, `--out-name`).
- `tools/simtest/build.sh` no longer masks compiler failures: a failed build exits nonzero, and the zig/clang 21.1.0 `mbody.c` frontend crash falls back to the host compiler (`--cc`/`SIMTEST_CC` to choose).
- GTR2 track coverage is now 34/34 variants evidenced: `3Anderstorp`, `3Enna` and `GPHockenheim` pass, while `3Monza`, `3Spa` and `4Zhuhai` show local ground holes (the AI loops through relocations on Zhuhai) — a tracked known issue; NaN poses remain zero everywhere.
- Documentation matches the evidence: `DEPENDENCIES.md` documents the real build/smoke/package dependencies (it no longer claims a build-less scaffold), `docs/WINDOWS_RELEASE.md` known limits reflect the actual GTR2 menu/JCA/video state and add package verification commands, README/FEATURES/CAPABILITIES describe the current menus and packages, and the issue templates target GTR2.

## 2026-12-09 23:55:00 -0500

- GTR2's menu now loads its own UI: the UIData archives are `GMOTORMAS10` type-0 MAS files, which `mas_load()` now reads (raw or compressed members, classic rFactor MAS unchanged); the whole 51-layer menu definition is kept (the fixed 16-layer cap was silently dropping pages) and the menu renders its artwork and fonts instead of a text-only screen on black.
- GTR2 first start opens its forced profile popup (`POPUP_ADDPROFILE_FORCED`); the profile selection's player list (`APP_UNIQUE_PLAYERLIST`), LOAD and DELETE buttons are handled, and the profile page's Accept reaches the controls page it names.
- Credits read GTR2's `<LOGO>` and `<HEADER>` tags (its logo pictures and section headers), as rFactor's `<GRAPHIK>`/`<TITEL>`.
- Added `scripts/smoke_gtr2_ui_wine.sh`: a GTR2 UI regression smoke (quick/normal/full) that fails when the UIData archives, menu layers/fonts, a required menu page or the rendered screenshot regress; it runs on a private copy of the distribution.

## 2026-12-09 19:50:00 -0500

- Fixed GTR2 ground collision when a track ships no `.tdf`/TerrainDataFile (e.g. Donington): the ground (HAT) was built from zero terrain definitions, discarding every triangle and leaving a degenerate 1-triangle ground, so the car had no ground under its wheels and was relocated in a continuous crash-track loop at the start. A default road-like terrain is now used when no TDF is found. Donington now builds its full ground (29447 kept / 40458 triangles); race begins and drives with no player crash-track relocations and no NaN poses. RF1 (which has a TDF) is unaffected.
- Corrected the MSVC `crash-track` NaN state and confirmed no regressions: the clean-parity MSVC build (double precision, correct `strtof`) now runs RF1 and GTR2 with `crash-track=0`, `nan-pose=0` in quick Wine smokes. The earlier "fix20 remains the validated marker binary / NaN unresolved" note below is superseded.
- Added `~Crash Debug` port toggle (default off) so CrashRecovery relocation diagnostics (wheel ground probes, body pose/velocity) cost nothing in normal runs; the one-time NaN-pose note stays as a regression detector.
- Smoke scripts gained a `--dist` override (test `dist/rfpc` or `dist/rfpc_msvc`) and stronger pass criteria (fail on player crash-track, relocation loop, or NaN pose), not just missing race markers.
- Windows MSVC package rebuilt from the validated binary and checksum-verified (`dist/open-gtr2-win64-msvc.zip`, `.SHA256SUMS.txt`).

## 2026-12-09 15:00:00 -0500

- Pure-MSVC local build (MSVC 14.52 + VS2010/SDK7.1 headers/libs under Wine, via `scripts/build_pc_msvc_full.sh` / manual relink) now produces a runnable `dist/rfpc_msvc/rfpc.exe` that reaches RF1/GTR2 race sessions under Wine smoke tests.
- Fixed MSVC-runtime blockers with evidence: CRT stdio shim (`__acrt_iob_func` -> msvcrt `__iob_func`, msvcrt-safe `vsnprintf/snprintf`), `track.c` TDF `ter_commit()` tokenization hang (`strtok_r`/`strtok_s` mismatch replaced with manual tokenization + portable shim), AI speed-profile finite/index guards (`game/ai.c`), `apps.c` `veh_mod_id()` case-insensitive token compare (removed msvcrt `_strnicmp` crash path), sky cloud/noise sampling bounds+finite guards (`game/sky.c`), and waypoint nearest-search traversal bound/NaN-safe comparisons (`game/track.c`) that removed a post-`Race begins` hang.
- Smoke evidence (Wine, fix20 marker binary): RF1 `Toban_Long/form06_01.veh` logs `session: Race begins` and repeated `perf drive` (`$HOME/tmp/opencode/evidence/msvc_rf1_fix20_race.txt`, 24 markers before timeout wrapper). GTR2 `3Donington/03004_GT_VIPER.car` logs `session: Race begins` and repeated `perf drive` (`$HOME/tmp/opencode/evidence/msvc_gtr2_quick_donington.txt`, 19 markers).
- Packaged MSVC probe Windows artifact for transfer/testing: `dist/open-gtr2-win64-msvc.zip` (`dist/open-gtr2-win64-msvc.SHA256SUMS.txt`).
- Known limitations (evidenced): fix20 reaches perf drive but RF1/GTR2 logs later show repeated `reloc: ... why=crash-track ... -1.#J` NaN-position entries. Root cause identified: `strtof` resolves/behaves incorrectly in this MSVC+old-SDK/msvcrt link mode (`strtof("166.0")` returned 0 while `strtod` returned 166 in probe; this made physics parse as mass/engine 0 in fix20). A correct-strtof probe build (shim/macro) parsed physics values correctly but regressed to an early page fault before `perf drive` (`$HOME/tmp/opencode/evidence/msvc_rf1_fix21c_race.txt`, `$HOME/tmp/opencode/evidence/msvc_rf1_fix22c_race.txt`, `$HOME/tmp/opencode/evidence/msvc_rf1_fix23_race.txt`), so fix20 remains the validated marker binary while strtof/physics-stability is unresolved. Native Windows 10/11 GUI click-through validation remains external/manual (no Windows host).

## 2026-12-09 06:00:51 -0500

- Pure-MSVC local build probe (`scripts/build_pc_msvc_full.sh`, MSVC 14.52 + VS2010/SDK7.1 headers/libs under Wine) now compiles all selected game/platform C sources (`ok=185 fail=0`, includes `platforms/pc/shared/orf_*.c`, `RFV_RESIM_COPY`, `bink_none` fallback when no MSVC ffmpeg libs are present) and links a PE32+ x64 executable in probe/manual relinks (evidence: `$HOME/tmp/opencode/evidence/msvc_full_normal_20261209-065621.log`). A manual relinked exe starts under Wine and reaches RF1 track load (`Toban_Long_24.gdb/.SCN`) but exits before race/perf drive (`rc=8`); zig `rfpc.exe` RF1 quick smoke still passes. Remaining blockers: CRT/runtime mismatch causing early crash, missing MSVC-built ffmpeg/glslang/spirv-tools libs.
- Added MSVC compatibility guards in `game/common.h` for `va_copy`, `__sync_synchronize`, and `__builtin_popcountll` to support MSVC-built objects.

## 2026-12-08 11:28:51 -0500

- Added local pure-MSVC build probe (`scripts/build_pc_msvc_full.sh`): installs/uses real MSVC 14.52 (Hostx64/x64 cl/link/lib) via msvc-wine + SDK7.1 headers/libs; builds zlib+lua static libs with MSVC and compiles 129/163 game/platform C sources. Blockers for a full linked `rfpc.exe`: MSVC lacks C VLA support (many remaining C99-VLA sources fail), missing MSVC-built SDL3/ffmpeg/glslang libs, and DirectX x64 import libs (dinput8/dxguid) not in SDK7.1 extraction (workaround: generate import libs via `lib.exe`).
- Added a small MSVC portability guard in `game/port.h` (`__attribute__(x)` no-op under `_MSC_VER`) and made `game/mbody.h` alignment macro portable.
- Replaced main.c VLA debug buffers with heap allocation (MSVC C compatibility; no behavior change).
- Fixed all remaining main.c VLAs for MSVC C compatibility; `game/main.c` now compiles with MSVC 14.52 (`/std:c11`) under Wine (verified).

- Added `scripts/build_pc_msvc.sh` (Wine-wrapped VS2010 x86_amd64 cl/link) to probe MSVC x64 compile of representative project sources and attempt cmake configure. Evidence: `jca.c` and `jca_tables_gpl2.c` compile with VS2010 cl.exe (x64 target) under Wine; link probe needs MSVC-built zlib (unresolved `uncompress`); cmake MSVC-wine configure fails at compiler detection (`missing source filename`) — concrete blocker logged.

- Added `menustart` autotest command (`game/main.c`) to evidence a menu-loaded race start path when `UIData/gtr2ui.mnu` is loaded (logs `autotest: menustart...`, then proceeds through normal race/drive startup). Wine smoke evidence: gtr2ui.mnu loaded (`layers 16 attrs 203 fonts 31`), `session: Race begins`, repeated `perf drive` (`$HOME/tmp/opencode/evidence/gtr2_menustart_keylines.txt`); RF1 quick smoke still passes.

- Added `LICENSE` (GPL-3.0-or-later) and `NOTICE` documenting Open-GTR2 status and required upstream Open-rFactor attribution/modified-version obligations.
- Added bootstrap and validation tooling: `scripts/bootstrap.sh`, `scripts/check_docs.py` (quick/normal/full modes, jobs/nice/ionice, benchmark output), and `scripts/prepare_test_install.py` (dry-run-safe local test-copy planner).
- Added `scripts/import_openrfactor_baseline.sh` (dry-run by default) for a reviewed Open-rFactor baseline import.
- Added planning/knowledge artifacts: `docs/PLAN.md` and `knowledge/topics/` (porting baseline, local test installs, authoritative copies, codebase strategy/MVP).
- Imported Open-rFactor `0.8.0` (`152bfc8`) source snapshot as baseline (excluding `.git`; preserved Open-GTR2-owned docs/license/scripts/knowledge).
- Built `rfpc.exe` via Linux cross-build (zig/cmake/ninja) and smoke-ran it under Wine: RF1Vanilla reached menu; GTR2Steam was detected but needs a UI/bootstrap path (no `UI.OSC`).
- Added GTR2 bootstrap slice: detects GTR2 install roots, loads a stub menu without `UI.OSC`, scans GTR2 `.car` vehicles/Teams content, catalogs GTR2 `.gdb` tracks, and (under autotest) selects a GTR2 track/vehicle; track loading now stops on missing GTR2 `.trk` scene support (`SCN not found`).
- Added a minimal GTR2 `.trk` fallback: when no `.scn` exists but a `.trk` does, the track loader boots an empty scene so GTR2 GDB/AIW track data can load (geometry still unsupported).

- Fixed GMOTORMAS10 (GTR2 `.gtr`) archive parsing to seek the type-0 directory at offset 24, allowing GTR2 car MAS members to be indexed/extracted.
- Added minimal GTR2/GTL GMT 2.10 geometry/material parsing (magic at offset 0x08, mesh table at 0x16C): positions/normals/indices plus UV extraction from GTR2 vertex streams and material-table texture name extraction (L0/stage scan), with minimal stage/level setup so track and car renderers can request textures.
- Added a GTR2 MAS-search fallback for unresolved `.mas/.gtr` names (tries common `GameData/Teams/Locations/Shared/Sounds` roots) to improve GTR2 texture/MAS resolution. Donington Wine autotest now loads non-zero textures (track: 210 materials / 212 tex; spinner cars show loaded textures) while the race session still drives.
- Validated GTR2 track coverage under Wine autotest (real text `.trk` geometry/collision/textures, `Race begins`, repeated `perf drive` with 9 AI cars): all 34 GTR2Steam `.gdb` track variants swept with Viper (including Anderstorp/SAnderstorp, Barcelona/NBarcelona, Brno/4Brno, Donington/4Donington/nDonington, Dubai/CDubai/IDubai/NDubai, Enna, Estoril, GPHockenheim/NTHockenheim/SHHockenheim, Imola, Magny/4Magny/NTMagny, Monza/4Monza/JNMonza, Oschersleben/4Oschersleben/4BOschersleben, Spa/4Spa, Valencia GP/NA/NG). Additional cars sampled in earlier cases: BMW M3 GTR, Porsche 996 Cup. No failing case found. RF1 Toban_Long race/drive regression still passes after fixes.
- Autotest vehicle selection no longer reports a false "veh not found in the series" when the vehicle exists in the catalog but is outside the current series-row selection (GTR2/no-rFm-friendly fallback).
- Documented/evidenced remaining GTR2 bootstrap gaps: no binary `.trk` files observed in GTR2Steam/`../isimotor` scans (text CUBEASF/comment-style only); no-autotest Wine launch detects GTR2, loads stub menu, and scans catalog (145 vehicles/34 tracks) without crash.
- GTR2 stub bootstrap (no `UI.OSC`, no `autotest.txt`) now auto-selects a default catalog track/vehicle and starts a drivable race session (evidenced: Anderstorp+BMW M3 GTR, `Race begins`, repeated `perf drive`). Full original GTR2 UI/mod/rFm selection flow is still not implemented.
- Added minimal non-`autotest.txt` bootstrap selection via CLI/env (`--track=... --veh=... --race --drive` / `RFPC_TRACK` / `RFPC_VEH`) so a different GTR2 track/car can be started without `autotest.txt` (evidenced: Barcelona+Porsche 996 Cup, `Race begins`, repeated `perf drive`; RF1 regression still passes).
- Added `--list` CLI mode to print scanned catalog tracks/vehicles and exit (useful for GTR2 installs without UI/rFm; evidenced under Wine on GTR2Steam, exit 0, 34 tracks/145 vehicles listed).
- Corrected GTR2 MAS fallback search to derive install root from `GameData` paths (avoids building invalid `trackdir/GameData/...` lookups); no measured missing-texture reduction on sampled Donington case, but no regression (GTR2 Donington + RF1 Toban_Long smoke still pass under Wine).
- Added `scripts/smoke_gtr2_wine.sh` for repeatable GTR2 Wine smoke runs (`--mode quick|normal|full`, `--nice/--ionice`, timeout/root/wine overrides, per-case keyline evidence and summary). Quick mode verified (Donington+Viper, `Race begins`, `perf drive`, PASS).
- Added Win64 release packaging (`scripts/package_win64_release.sh`) producing `dist/open-gtr2-win64(.zip)` (exe+DLLs+packs+licenses/docs+`rfpc.ini` template, no game assets) and `docs/WINDOWS_RELEASE.md` (native Windows build checklist + Linux cross-build/Wine path). Packaged exe smoke-validated under Wine (GTR2 Donington race+drive; RF1 Toban_Long race+drive).
- Added `run/bootstrap.txt` file-based bootstrap selection (`track=`/`veh=`/`race`/`drive`) as a non-CLI/non-`autotest.txt` path for GTR2 stub mode (evidenced: 4Magny+Viper selected, `Race begins`, `perf drive`; RF1 regression still passes).
- GTR2 root detection now uses `UIData/gtr2ui.mnu` as the menu script when present (instead of forcing stub mode for missing `UI.OSC`), with fallback to stub only when menu load fails; evidenced by Wine boot logging `GTR2 install detected (using UIData/gtr2ui.mnu)` and reaching catalog/menu load + `Race begins`/`perf drive`.

- 2026-12-08 17:00:00 +0000
  - **Added:** Transparent JCA-encrypted file decryption in the engine file loader (magic `0xFFFFB10F`, versions 0-7, Blowfish+zlib+XOR) so Race 07/GTR-Evo-style encrypted `.trk/.scn`/text resources can be read. Engine code is Open-GTR2; JCA key/S-box tables are kept as-is (GPLv2, wtcced/Luigi Auriemma notice preserved in `game/jca_tables_gpl2.c`). External reference/helper copied as-is to `tools/third_party/jca/`.
  - **Evidence:** C decryptor output is byte-identical to the reference Python decryptor for a real Race 07 encrypted TRK (`2007_ANDERSTORP.trk`, ver 3, 86214 bytes out, SHA-256 `f7f83d83b6664e3be6e0a2a12d4a19c4309f830b5eb2bfc2021ec6794aeef708`). In-engine Wine smoke on a writable overlay root (GTR2 base + copied Race 07 Anderstorp 2007 location, JCA-encrypted files) reached `Race begins` and repeated `perf drive` (`track=2007_Anderstorp`, `veh=03004_GT_VIPER.car`, exit 124 timeout while driving). GTR2 Donington quick Wine smoke PASS; RF1 Toban_Long Wine smoke PASS (`Race begins`, `perf drive`).

### 2026-05-08 15:45:00 +0200

#### Changed
- GTR2 GMT 2.10 material loading now applies a conservative alpha-test/chroma heuristic for common cutout material names (fence/tree/bush/leaf/crowd/people/marshal/flag/wire/chain/net/banner/scrn) to avoid obviously opaque cutout quads; heuristic only (no full GTR2 shader/blend/material-flag decode). GTR2 Donington race/drive and RF1 Toban_Long regression still pass under Wine autotest.
- GTR2 `.trk` empty-scene fallback is now treated as a loaded track when AIW/grid data is present, allowing GTR2 autotest to start a drivable race session under Wine.
- GTR2 text `.trk` scene files (CUBEASF/SCN-like) are now loaded as real track scenes. Donington Wine autotest now loads real track geometry/collision (`686/686 meshes`, `167687` collision triangles kept) and runs a drivable race session (`session: Race begins`, repeated `perf drive` with track batches drawn).
- RF1 Wine autotest race/drive regression (Toban_Long, form06_01.veh) starts a race session and produces repeated `perf drive` frames (no regression observed from GTR2 changes).

## 2026-12-08 11:21:37 -0500

- Corrected `docs/ISIMOTOR.md` GTR2Steam details (TimeTrial present; no `MoTeC/` directory observed).
- Added a safety-focused `.gitignore` to reduce risk of accidentally committing game assets/binaries and build artifacts.
- Updated `AGENTS.md` "Read first" list to include `docs/ISIMOTOR.md` and `knowledge/INDEX.md`.

## 2026-12-08 11:16:50 -0500

- Added `docs/ISIMOTOR.md` documenting the local `../isimotor` ISI-motor asset library (game installs, tools, docs, scratch areas, cautions).
- Updated `AGENTS.md`, `README.md`, `DEPENDENCIES.md`, and `knowledge/` indexes to reference `../isimotor`.

## 2026-12-08 11:12:04 -0500

- Added `knowledge/` project-memory skeleton (`INDEX.md`, `SUMMARY.md`, `SOURCES.md`, `CHANGELOG.md`, `topics/`) for cross-session discovery.
- Refined agent instructions in `AGENTS.md` (version-control practice, documentation maintenance rules, knowledge workflow, and tooling defaults).

## 2026-12-08 11:08:10 -0500

- Initialized the Open-GTR2 repository (`git` repo created).
- Added `README.md` describing project goal (Open-rFactor-based port targeting GTR2), status, and principles.
- Added `docs/OPEN_RFACTOR.md` with a thorough reference map of the local `../Open-rFactor` checkout (layout, build, checks, constraints).
- Added `docs/AGENTSHARE.md` with a thorough map of `/home/agentshare` resources relevant to Open-GTR2.
- Added `AGENTS.md` with high-signal agent guidance and tooling conventions.
- Added end-user docs: `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`.
