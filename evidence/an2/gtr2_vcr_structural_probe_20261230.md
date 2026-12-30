# Decoded GTR2 replay structural probe (2026-12-30)

## Scope and provenance

Mission card 44 added `game/replay_gtr2_probe.{c,h}` to the common engine source list. Its public C function accepts an already decoded memory buffer and returns structural offsets and counts only. No existing replay reader, writer, playback, menu, Studio, or RF1 source changed; no port or original game run occurred. The module is linked into the Windows-target executable but is not called by the replay UI. It does **not** establish original-file playback, frame/payload meanings or fidelity.

The parser covers the observed selector-0 version-1.05 shape: 45-byte engine-line envelope, `IRSR`, two length-prefixed names, 15-byte pre-entry fields, positive entry count, `139+L1+L2` entry envelopes, zero optional-item count, three four-byte post-entry words, then declared six-byte records and control-word elements using the PE-backed conditional skip. It requires all reads/skips in bounds, finite record scalars, per-record and aggregate count caps, and exact decoded EOF. Unsupported shapes reject without changing the output structure. The rest of the engine line, unknown B+7 field and 104-byte entry tail remain opaque; the probe does not assign gameplay names to them.

Source evidence: `evidence/an2/gtr2_vcr_preentry_reader_edge_20261230.md`, `evidence/an2/gtr2_vcr_entry_envelope_20261230.md`, `evidence/an2/gtr2_vcr_postentry_reader_edge_20261230.md`, `evidence/an2/gtr2_vcr_first_record_contract_20261230.md`, `evidence/an2/gtr2_vcr_first_element_discriminator_20261230.md`, and the independent full walk in `evidence/an2/gtr2_vcr_declared_count_walk_20261230.md`.

## Checks

`python3 scripts/test_gtr2_replay_probe.py --mode normal --imola '../isimotor/GTR2Steam/ReplayData/Imola.Vcr' --monza '../isimotor/GTR2Steam/ReplayData/Monza HOT LAP.Vcr'` compiled the C module with native `cc -std=c11 -Wall -Wextra -Werror` into a secure scratch temp directory. It pinned both compressed input SHA-256 values before use, capped compressed input and gzip expansion at 64 MiB, and read only the owned installs. Result: **PASS in 0.070 s**:

| Owned file | Entries | Records | Elements | Decoded end / length | Structural offsets (B, entry start, E, record start) |
| --- | ---: | ---: | ---: | ---: | --- |
| Imola | 3 | 1,985 | 5,815 | 147,372 | 79, 94, 579, 592 |
| Monza HOT LAP | 6 | 7,260 | 142,974 | 3,116,603 | 81, 96, 1091, 1104 |

The same run passed 16 targeted malformed cases and 257 truncation positions. Cases include unsupported version and optional-item arm, over-cap first/second name and entry/record/element counts, count mismatch, NaN/Inf record scalar, payload overrun, missing special extra byte and trailing data. Valid synthetic cases cover a zero-element record, zero-payload element, ordinary element, special extra byte, and near-miss class/subtype. Result offsets and unchanged output on rejection were checked. `--mode quick` passed the targeted cases plus nine representative truncations in 0.057 s. An independent reviewer found no C bounds/grammar defect and identified the originally unbounded test decompression; that was corrected before the final run.

A single-module Windows-target `zig cc -target x86_64-windows-gnu -Wall -Wextra -Werror -c` passed. The first incremental CMake build attempt failed at configure because direct `cmake --build` did not export `RFPC_ZIG`, yielding a bogus `/lib/libc/mingw/COPYING` lookup. The same build with `RFPC_ZIG` set to the installed Zig binary passed in 8.134 s; it compiled `replay_gtr2_probe.c.obj` and linked `dist/rfpc/rfpc.exe`. This is a build-environment failure followed by a passing build, not an engine defect. `git diff -- game/replay_file.c game/replay_playback.c game/replay_internal.h game/replay.c game/apps_replay.c game/main.c` was empty: the RF1 replay path is source-identical; RF1 playback was not rerun in Wine.

Before the build, `scripts/check_limits.sh --mode quick` refused heavy work because shared `/tmp` was 91% used and the project scratch root was 32.2 GiB (over its soft 32 GiB limit). Five older owned evidence directories were copied with `rsync -a` to a permanent `$HOME/open-gtr2-evidence-archive-20261230` directory, compared back with `rsync -aicn --delete` with no differences, then replaced in scratch by links to the verified copies. This freed about 2 GiB; the guard passed at 88% used and 30.2 GiB project scratch. No original install or tracked asset was moved.

## Decision and limitation

The structural probe satisfies the card's bounded shape, malformed-input and build acceptance. The source-level RF1 non-regression is strong because the new function has no callers and existing replay sources were unchanged; a live RF1 replay rerun was not performed. Direct GTR2 PLAY remains unsafe: `game/replay_playback.c` assumes one extra timing byte on every element, while the observed original reader adds it only for one class/subtype, and menu/race loading also needs unproved vehicle, track and state metadata. The next work should compare one actual element class/payload consumer with the port decoder under a bounded source/data crosswalk, without broad offset scanning or exposing the replay UI.
