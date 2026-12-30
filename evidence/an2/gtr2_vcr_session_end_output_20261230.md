# Original GTR2 session-end replay output (2026-12-30)

Mission card 52 used **one** original GTR2 Race Weekend launch on the writable
4Imol test copy. The race started, reached the six-lap post-race monitor, and
returned to the single-player menu after an independently approved CONTINUE.
The normal session produced a new `ReplayData/Imola HOT LAP.Vcr` and replaced
`ReplayData/Imola.Vcr`. Both copied outputs pass gzip integrity and the
side-effect-free GTR2 1.05 structural probe. This establishes a concrete
session-end output edge for this route; it does not establish player control
content, class-6 payload meaning, port playback, or a matched motion pair.

## Pinned setup and route

The private raw bundle is
`../open-gtr2-evidence/an2_vcr_session_end_output_20261230.hF1ZId/`.
`PREPARE.json` pins repository HEAD `a65ad581573d7c9a47660261616c9c6b8212bad1`,
the controller SHA-256
`9add703605d90eaa977e2f7d20c5553af88624acdb06318f57c40d8f276d395a`,
4,229 test-copy paths, 26 selected-file backups and three launcher-output
backups. The two no-atime preparation inventories matched. Preflight required
`check_limits --mode quick`, at least 1 GiB scratch free, the actual NVIDIA
renderer, free display `:90`, and the named runtime lock. Only the writable
test-copy profile, `.gal`, and ReplayData mode were staged. The owned original
install was not changed. The private bundle's positive OCR calibration and
cross-page negatives are in `OFFLINE_GUARDS.json` and `STATIC_REVIEW.json`.

The exact launch was
`python3 ../open-gtr2-evidence/an2_vcr_session_end_output_20261230.hF1ZId/runner.py`
from the repository root, once. `events.txt` records MENU at 46.01 s,
`DISTANCE 6%` on the summary at 55.25 s, the RACE monitor at 92.45 s, and a
positive race-start conjunction at 103.92 s: red DRIVE control, cockpit after
click, and `Entered Game::Restart()` in the original trace. The pause menu's
orange Autopilot row was found at index 5 after two bounded Down keys, accepted
at 108.17 s, then `K` time acceleration was pressed at 110.37 s. A fresh
finished-monitor screenshot at 162.65 s read six laps. The independent reviewer
verified the six-lap post-race monitor and enabled CONTINUE against the exact
image SHA and challenge before approving the single click. A fresh screenshot
at 201.06 s read `SINGLE PLAYER` and `RACE WEEKEND`; the route reached its
normal post-race menu marker at 201.69 s. Five root screenshots were retained.

## Session-end files

The output diff was taken **after** stopping the exact owned original process
and before restoring the test copy. `output_diff.json` and `changed_files/`
preserve the changed bytes. A structural result means only that the decoded
file fits the observed 1.05 selector-0 envelope and ends exactly at EOF.

| Writable-copy path | Pre-run state | Copied post-run state | Bounded validation |
|---|---|---|---|
| `ReplayData/Imola HOT LAP.Vcr` | Absent | 7,346 bytes; SHA-256 `edfe4daeb4279a3614f1c84e6e53500007f50d564823f5183cda6a827c0be1d2` | `gzip -t` pass; 29,019 decoded bytes; structural probe accepted 2 entries, 310 records, 1,221 elements, exact end |
| `ReplayData/Imola.Vcr` | 62,851 bytes; SHA-256 `d2ec06bdd528f344b330c07a64df5cb22c7c67bb6ae0bd4ff2a79b802c9ca6ac` | 48,308 bytes; SHA-256 `d2c9987b4f01d9ad9f722195246e5097d2d081411317bbb2e9b12f1625846b11` | `gzip -t` pass; 213,901 decoded bytes; structural probe accepted 2 entries, 2,318 records, 9,128 elements, exact end |

The preexisting 147,372-byte `ReplayData/__vcr.tmp` disappeared during the
session; its prior bytes and metadata were restored. `POSTRUN_PROBE.json`
records the `gzip -t` and private `probe_output.py` results. That helper uses
the repository's `game/replay_gtr2_probe.c` callable interface on copied files,
with a 64 MiB gzip expansion cap. It does not modify the tracked probe test or
the original files.

## Cleanup boundary and recovery

The controller's first cleanup guard stopped at 201.69 s **before restoration**:
Wine placed the game process in the child `timeout` group rather than the
launcher-logged `bash` group. This was a process-attribution guard failure,
not an original-game crash or failed race finish. The lock, display, staged
fixture and pinned backups were preserved. Read-only process/window checks
then tied the exact live GTR2 window PID to the launcher through the timeout
child, matching UID, start-time tokens, `:90`, Wine prefix, session, parent
chain and argv. The independently reviewed one-time `recover.py` sent TERM
only to that verified timeout/game process group. It observed no remaining
same-user GTR2 process or game window before copying outputs and restoring the
selected roots. No broad process-name kill or second game launch occurred.

The recovery's first full postrestore inventory reported 27 **directory
metadata only** differences: 26 atime values and the `UserData` parent
atime/mtime. Every file byte/hash/mode and path set matched. Readdir during
inventory advanced directory atime after restoration. A separate reviewed
`finalize_recovery.py` made one last full inventory, required the same 4,229
paths and exact files, restored those pinned directory timestamps deepest
first, then checked all 4,229 paths by direct stat and no-atime file hashing
without another directory traversal. It verified the three launcher outputs
and ReplayData mode `0555`, stopped exact owned Xvfb `:90`, and left the task
lock for independent review. The coordinator independently checked selected
restored hashes/modes and removed only that exact lock after no game/display
remained. `FINALIZATION_VERDICT.json` records `restored=true`. The 201-second
original `events.txt` remains intact; recovery has its own event file.

`PREPARE_SHA256SUMS` validates all 43 preparation entries. The controller's
immediate `RUN_SHA256SUMS` has 66/67 entries still matching: its
`launcher.controller.stdout` changed when the detached launcher finished
writing after the controller's early cleanup stop. This is recorded in
`MANIFEST_VALIDATION.json`; the file was captured after writer exit in the
final bundle. `FINAL_SHA256SUMS` covers 99 current bundle files, SHA-256
`8d300d243303f1ce0e2b1324377f87dac349b83cfa69191e618d6862fdbbe6b7`,
about 15.5 MiB. The final manifest is the stable raw-evidence pin.

## Boundary for the next experiment

One session proves that the configured original Race Weekend can emit both a
new HOT LAP replay and a changed Imola replay at normal completion. It does
not explain their relationship or show controlled vehicle motion. A later
matched stationary/moving experiment needs a separately bounded control
protocol, unique naming/rotation checks, and an independent pose or control
timeline before class-6 records can be interpreted. Reuse the observed Wine
child-group topology in any later exact-process cleanup; do not assume the
launcher-logged PGID contains the game process.
