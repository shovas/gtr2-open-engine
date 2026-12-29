# GTR2 replay interchange and header format

Status: **observed structural boundaries, incomplete format** (2026-12-29).
Use this topic when changing `.Vcr` listing, load, playback, or Replay Studio
navigation for GTR2. The detailed three-file field table and exact offsets
are in `evidence/an2/gtr2_vcr_header_map_20261229.md`; the bounded port run
failure is in `evidence/an2/original_vcr_interchange_20261229.md`.

## Sources and authority

- Owned, read-only files: `../isimotor/GTR2Steam/ReplayData/Imola.Vcr`
  (`551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3`),
  `Monza HOT LAP.Vcr`
  (`2e433a677ea6c4c8e151a45c988f41e18a2fa529034efcc9b5faeb71eb88e5a1`),
  and `Monza.Vcr`
  (`88f641c8314313d12d7a7c1f109f24b65c669c085fce7df3f58e3254525a910c`).
  Files were inspected through the initial post-entry fields only; no full
  frame decode or original playback occurred.
- `game/replay_file.c`: `read_header()`, `skip_studio()`, `replay_file_info()`;
  `game/replay_playback.c`: `replay_file_open()`; `game/main.c`: `studiotest`.
- `docs/specs/spec_replay.md` §4: inherited rFactor 1 reference, **not a GTR2
  format specification**. `evidence/an2_replaytest_20261221.md` exercises a
  port-produced file only.

## Observations and interpretation

All three owned GTR2 files are gzip streams with a 45-byte engine line,
`IRSR` at decompressed offset 45 and f32 version 1.05 at 49. Unlike the
inherited RF1 four-string prelude, two length-prefixed `.TRK` and `.AIW`
names follow. A repeatable 15-byte region then contains a candidate slot,
candidate session code, a f32 of 36,000/43,200/46,800, two unknown fields,
and a corroborated 3/6/6 car-entry count. The f32 values match 10/12/13
hours in seconds, so a time-of-day role is plausible but unproven.

The car-entry envelopes have slot/name fields and a fixed 32-byte `.CAR`
basename. Each full stride is `139 + length(name1) + length(name2)` bytes;
the 104-byte region after the vehicle field is not segmented. Predicted
boundaries align with 3, 6 and 6 entries, ending at offsets 579, 1091 and
1090. A zero byte and two count-like u32 values follow. Their roles and the
timeline/frame start are unresolved. The RF1 reader's four-string assumption
rejects at its third `rd_str()` before playback; its shorter car-entry stride
would also misalign the following records.

The bounded Imola port run reached the menu and listed one file, then logged
`Not a replay file of this version` and `replaytest: file not loaded`. This
message reflects structural rejection, not an observed version mismatch.
The existing `studiotest` also requested absent `REPLAY MINIMIZED` under the
GTR2 menu. No replay time advance, posed car or visual fidelity is proven.

## Open questions and next use

Identify the remaining pre-entry fields, 104-byte entry tail, post-entry
count-like fields and first frame record through a bounded read-only walk
corroborated across these three files. Do not add a GTR2 reader branch by
guessing field lengths. After a verified record map, test listing and load
separately from GTR2 Replay Studio navigation and rendered playback. Keep
RF1 behavior unchanged and original assets out of the repository.
