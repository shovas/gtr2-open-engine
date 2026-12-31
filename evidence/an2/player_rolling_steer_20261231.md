# Card84 rolling-steer discriminator: pre-input harness stop

## Scope and preparation

Card84 prepared one bounded copied-profile port run to distinguish throttle response, rolling steering response, and post-brake-release motion before pursuing a human pit-entry trajectory. The controller was first exercised offline with fake callbacks only: its 18 safety cases covered A speed/cap/staleness/focus/key-release paths, steering eligibility and refusals, Z braking/readback and unconditional release, and post-release stable/rebound classification. No offline test had a key-dispatch path.

The sealed PREPARE manifest was `1cb5ceee3ef522b35212c116d17cea33c5611b64fbc322f5ba0c78d93071398b` (55 entries). It pinned clean HEAD `f5774bbc2c3674efe6d3e3dbc58050fc442fe7a2`, build source `67c1af5c6b127f5af483af5e34f9e3addaa1a35d`, the executable, BUILD_INFO and telemetry reader. The fresh stage contained 2,221 regular files and 30 symlinks, occupied 830,719,513 bytes, and passed its complete file and symlink manifests. The staged seven-line direct-Race autotest was 75 bytes with SHA-256 `5323c9ec06753250c6ad43f27322b6b40081ef6f893e0782c683d12ddda719d8`. All 56 declared runtime output paths were absent before launch. The post-stage limits check passed with 8.2 GiB free on the shared scratch mount; no runtime lock or display :77 was present.

## Single run and first failure

The one authorized `run_locked.sh` invocation returned wrapper rc 1. It stopped in the runtime growth accounting path before starting the telemetry reader or the input controller. The retained `run_log.txt` reaches the player's-car load and `vulkan: the load's pipelines ready`; it contains no direct Race-green marker. The cleanup controller's stop label says `zero-AI Race green`, but the retained raw log does not independently establish that state. Therefore the evidence supports a run-time harness failure during renderer/readiness accounting, not a gameplay result.

The precise failure in `wrapper.log` was:

```text
du: cannot access '<private-scratch>/run/cache/spirv/654e0be22af99ffb.spv.tmp': No such file or directory
```

`run_port.sh` uses `set -Eeuo pipefail`. At line 144, the live growth check runs `du -sb "$WORK" | awk '{print $1}'` inside command substitution. A temporary shader-cache file disappeared while `du` traversed the tree; `du` returned nonzero, the pipeline propagated that status, and strict shell handling exited before measurement. This is a concurrent-file accounting race in the controller. It does not show that the growth cap was exceeded or that A, steering, or Z input failed.

No reader/controller output was produced: the run has no `telemetry.csv`, `actions.txt`, `input_edges.tsv`, or `pose_summary.txt`. No Shift, A, comma, or Z input was sent, and no player-control or pit-entry claim follows. The copied stage grew from 830,719,513 to 854,073,946 bytes (23,354,433 bytes) before cleanup.

## Cleanup and evidence integrity

`cleanup.txt` records `rc=1`, an empty `cleanup_issue`, game PID/PGID 962843 and Xvfb PID 962818. Post-run process inspection showed neither owned runtime process remaining. The owned stage was removed, source/profile inputs remained pinned, and the runtime lock and display lock were absent after cleanup. The inner RUN manifest has SHA-256 `651c1da7a4779fe45476ed1584e7d0e659e013571d5276245f3656b212b33a7c`; the post-wrapper final manifest has SHA-256 `13732e7dfaa42184c92c8a6fc35464ee7e974a7f94b26de326ab082f325b907c`. Both `sha256sum -c` checks passed. The finalizer recorded 79 files, 1,120,526 bytes, under the 100 MiB evidence-output cap.

Private raw evidence, including the sealed PREPARE, controller, wrapper output, manifests and cleanup record, is retained at `../open-gtr2-evidence/an2-player-rolling-steer.4WAiaf`. The single Card84 launch allowance is spent; do not rerun this controller unchanged.

## Follow-up discriminator

Card85 should make runtime size accounting tolerate a transient traversal race without weakening the cap. A bounded helper may make at most three complete `du -sb` attempts with about 50 ms between attempts, accepting a size only when the command succeeds and returns one valid numeric total. A persistent traversal/read failure must become an explicit stop and cleanup result. Keep the 100 MiB growth cap and strict prelaunch baseline checks unchanged. Exercise transient failure then success, persistent failure, malformed output, under-cap success, and over-cap stop with a fake `du`/small fixture before any new stage or run. Card85 must independently review and seal its preparation; no second Card84 run is implied.
