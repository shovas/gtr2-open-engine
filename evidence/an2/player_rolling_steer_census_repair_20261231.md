# Card85 runtime-size census repair and one-run result

## Bounded accounting change

Card84's first run stopped because `du -sb` returned nonzero while a temporary Vulkan shader-cache file disappeared during the live size traversal. Card85 added a private Bash helper used at both live readiness and cleanup. It makes at most three complete `du -sb -- <tree>` traversals, waits 50 ms between attempts, and accepts only a zero-exit, single-line numeric total whose returned path is exactly the requested tree. Persistent traversal/format failure is a distinct status; an over-cap measurement returns the measured size with a separate status. The 100 MiB growth cap remains unchanged, and the prelaunch exact-size checks remain strict one-shot checks.

The pure offline accounting suite passed 7/7 cases: a partial numeric output followed by nonzero transient ENOENT then a complete success; persistent ENOENT stopped after three attempts; malformed and wrong-path output stopped after three attempts; under-cap and over-cap measurements were distinguished; and the helper matched a real single-tree GNU `du` read. The Card84 fake-key controller suite passed 18/18. Test fixtures used a random `TemporaryDirectory` under the owner-validated 0700 scratch root and cleaned it on teardown. Shell syntax and Python AST syntax checks passed. The helper did not exclude shader cache data or ignore a failed traversal.

## Sealed run setup

PREPARE manifest SHA-256: `87a1bf9a085b4f202058adfbf65aa18086252480b61cc981da95ab45453920dd` (57 entries, all verified). It pinned clean HEAD `64b62718a36672831232de4e2b2ed5bb16129a2f`, the existing Windows-target executable and BUILD_INFO, and the telemetry reader; no engine or reader build occurred. The fresh private stage was 830,709,749 bytes with 2,221 regular files and 30 symlinks. Its full manifest and link map passed. The direct-Race autotest was exactly 75 bytes with SHA-256 `5323c9ec06753250c6ad43f27322b6b40081ef6f893e0782c683d12ddda719d8`. The 23 pinned source/seed rows, active binding check, five runtime-tool pins, clean-stage check and all 56 absent-output checks passed. Post-stage limits passed with 8,168,493,056 bytes free and more than 1 GiB reserved; runtime lock and display :77 were absent before launch.

One earlier stage-copy attempt stopped before launch at a generic serialized-manifest comparison after source hashes had passed. Its owner-validated partial stage was removed. The verifier was changed to compare path-to-SHA maps, and the next fresh stage passed all content and symlink checks. This preparation failure launched no process and consumed no game-run allowance.

## Single authorized port run

The one Card85 `run_locked.sh` invocation passed the pinned-input and runtime-tool checks. The port log independently records the NVIDIA Vulkan renderer, `session: Race begins (type 7, 0 AI)`, and `green: Race at 10.35 s`. The read-only telemetry reader reported a filled map for exactly one player Porsche on the pinned Imola display name.

The controller then stopped before parsing telemetry or sending an input. `measure_stderr.txt` records `ModuleNotFoundError: No module named 'telemetry_parser'` at the import in `measure.py`. The parser was an inherited static dependency omitted from this fresh bundle; this is a sealed-bundle dependency failure. No `actions.txt`, `input_edges.tsv`, or `pose_summary.txt` was created, and no Shift, A, comma, or Z key was sent. A partial 1,848-byte telemetry file exists, but no samples were adjudicated. There is no throttle, motion, steering, braking, stable-stop, or pit-entry result from Card85.

The size helper did not report a traversal error during the run. Cleanup measured baseline 830,709,749 bytes and final 858,393,752 bytes, or 27,684,003 bytes growth, below the unchanged 104,857,600-byte cap. `cleanup.txt` records an empty cleanup issue. The private stage was removed; the game, reader and Xvfb PIDs were gone; runtime lock and X lock were absent and display :77 was unavailable. The inner RUN manifest SHA-256 is `cb101c209385b8aac5e381f149b98e8a8b4dfc33fcbf4b1e102045f0cf9618f5`; the final RUN manifest SHA-256 is `0c0507acb09107c5be44bfbb7527fab6c83c3e21d949ff13599e5980731534d7`. Both `sha256sum -c` checks passed; the finalizer recorded 90 files and 1,104,735 bytes under the output cap. The one-launch/no-retry allowance is spent. Do not repair this bundle and relaunch it under Card85.

## Import-closure lesson

The direct non-standard imports in `measure.py` are `telemetry_parser.TelemetryCSVParser` and the pure controller helpers in `input_protocol`. The bundle included `input_protocol.py` and its tests but omitted `telemetry_parser.py`; AST syntax checks and the helper suites did not prove runtime import closure. A later PREPARE should explicitly enumerate every local import edge for each launch-time Python entry point, require every local module in the manifest, and perform a manifest-bound offline import smoke before stage copy. This does not authorize another Card85 launch.

Private PREPARE and RUN evidence is retained at `../open-gtr2-evidence/an2-player-rolling-steer-census.7molrw86`. Any later attempt needs a distinct mission card and a fresh independently reviewed bundle whose manifest includes the telemetry parser and all measurement imports before launch.
