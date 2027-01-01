# Results entry artifact provenance (2026-12-31)

A 288-byte header-only result is retained in the writable-copy **pre-run snapshot** of `../open-gtr2-evidence/an2_vcr_session_end_output_20261230.hF1ZId/`. It has `RaceMode=6`, but this snapshot alone does not identify its writer, creation event or session kind. It is not evidence that the later pinned replay-output run created the file. The creation ancestry and mapping of mode 6 are the first unresolved boundaries; do not add a production entry write or guess a mapping from this artifact.

Read-only verification from the bundle root:

```sh
sha256sum -c PREPARE_SHA256SUMS
sha256sum -c FINAL_SHA256SUMS
sha256sum pre/install/UserData/Log/Results/raceresults.txt
```

The two manifests verified **43/43** and **99/99** entries respectively. Both pin the artifact SHA-256 `31f5a9ce8d972dec11161794b9d6d2bf69607b17b8909329786e743c7d70c816`. Seven other original writable-copy evidence bundles have a pre-install file with that same digest and length; these are not seven independent creation events. No artifact bytes were copied into the repository. `evidence/an2/gtr2_vcr_session_end_output_20261230.md` documents the later original-game run and its post-run output; its preparation inventory establishes this file existed **before** that run, not how it was created.

| Question | Evidence and limit |
|---|---|
| Retained byte structure | Length 288; 12 NUL bytes at offsets 30–41; 14 CRLF pairs; sections only `[Header]` and `[Race]`; no `[Slot...]` or `[END]`; a final blank CRLF after `Track Length`. Keys are Game, Version, TimeString, Aids, RaceMode, Scene, AIDB, Race Length and Track Length. `RaceMode=6`; its `TimeString` is 2026/12/30 11:58:37. These are facts about the snapshot, not an identified game event. |
| Earlier original observations | `knowledge/topics/gtr2-results-format.md` and `evidence/an2/gtr2_ini_writer_20261221.md` report header-only writes on session entry and observed race mode 3 / dedicated practice mode 5. They do not prove the provenance of this specific later pre-run snapshot. Their assertion that only those two values had been observed predates this snapshot inspection. |
| Finished contrast | `evidence/an2/raceresults_finished_20261221.md` and `.od.txt` document one original completed race with slot data and `[END]`, and the same 12-NUL header convention. The finished capture does not prove this 288-byte snapshot's writer, event or mode. |
| Port session entry | Initial non-replay weekend setup calls `results_open` in `race_session.c`, then `start_session`; `start_session` calls `results_session_open` before `weather_session_restart`. `results_session_open` clears session state, requires an open weekend, records kind/date and sets `on`; it writes no INI file. Next-session, restart-race/weekend and multiplayer session transitions also call `start_session`, with their own guards and previous close operations. |
| Port close and multisession | `race_results.c:session_close` returns early for inactive/replay/no-session cases and calls `results_session_close`. The latter returns early at clock ≤5 or without an open weekend. The non-multisession branch writes the fixed INI at close; the multisession branch accumulates XML blocks and its weekend close writes XML only. `race_unload` invokes close/weekend close only for active, non-replay sessions. This is source-flow analysis, not a runtime observation of each path. |
| Existing serializer | `gtr2_ini` writes the captured-finished-style header, race fields, eligible slots and always a blank line plus `[END]`. Calling it with zero drivers removes slots but **still emits `[END]`**, so it is not the retained header-only shape. Its mode selection is currently 3 for race and 5 otherwise; neither rule for value 6 nor original entry timing is established by this snapshot. |
| Fixed-path publication | `results_dir` derives the path from configured LogDir and `plat_own_root`, may create directories, and close writes `raceresults.txt` with `write_file` after XML/rotation work. `write_file` has bounded randomized exclusive temporary creation and reports failures, but the current INI close call ignores its return. Existing target ownership/replacement identity, correct entry-time overwriting of an earlier completed result, failure handling, multi-session/network/replay routing and live behavior have not been established for a new entry write. |

The safe next discriminator is a retained, manifest-pinned observation that identifies the **writer and session kind at the instant** a header-only file is produced, plus a before/after result-file identity and overwrite/failure policy for that path. Search a specifically attributable existing run first; any new original launch requires its own reviewed bounded plan. A synthetic serializer fixture could examine the structural distinction, but would not resolve those event or overwrite questions. No entry write or RaceMode mapping change is authorized by this evidence alone; no game, Wine, build or production file was modified in this pass.

Independent review reran both named manifest checks (43/43 and 99/99) and confirmed the stated 288-byte structure and digest. It did not independently inspect the seven other snapshots or establish the writer/session event.
