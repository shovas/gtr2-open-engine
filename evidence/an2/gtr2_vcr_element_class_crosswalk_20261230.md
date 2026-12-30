# Owned replay element class crosswalk (2026-12-30)

## Method and bounds

Two read-only, legally owned 1.05 `.Vcr` files were pinned by the compressed SHA-256 values already recorded in `evidence/an2/gtr2_vcr_declared_count_walk_20261230.md`. The one-pass in-memory walk began only at their established E+13 offsets (Imola E=579, Monza HOT LAP E=1091), used each declared record and u16 element count, and advanced elements by the source-backed `4 + ((word>>8)&0x3ff) + extra`, where `extra=1` only if `(word&0xe0000000)==0x20000000` and `(word&0x00fc0000)==0`. Every read/skip was in bounds; counts and ends matched the prior evidence. The aggregate took 0.303 s, under the 120 s cap. No payload bytes, per-element dump, game run, source edit or offset scan were produced. Groups use `class=(word>>29)&7` and `sub=(word>>18)&63`; “size” below is the ten-bit base skip, not a decoded semantic payload length.

| Owned file | Declared/walked elements | Class 1 | Class 2 | Class 3 | Class 4 | Class 6 | Special extra-byte elements | Computed end = decoded length |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Imola | 5,815 | 523 | 120 | 7 | 26 | 5,139 (88.37%) | 523 | 147,372 |
| Monza HOT LAP | 142,974 | 6,058 | 1,127 | 61 | 120 | 135,608 (94.85%) | 5,977 | 3,116,603 |

Class 0, 5 and 7 occurred zero times in these two files. The class totals each sum exactly to the declared element total. Dominant detailed groups:

| Class/subtype/base size | Imola count | Monza HOT LAP count | Extra-byte condition |
| --- | ---: | ---: | --- |
| 6/6/16 | 4,659 | 33,902 | no |
| 6/7/16 | 476 | 101,706 | no |
| 1/0/52 | 523 | 5,977 | yes |
| 1/6/26 | 0 | 81 | no |
| 2/2/6 or 18 | 69 (25/44) | 886 (671/215) | no |
| 2/4/12 | 48 | 152 | no |

All remaining groups have fewer than 100 occurrences per file except Monza 2/4. The full aggregate can be reproduced without inspecting payloads by applying the documented declared-count walker and incrementing counters keyed by `((word>>29)&7, (word>>18)&63, (word>>8)&0x3ff, extra)` at each four-byte control word. The independent reviewer checked the class totals against both declared element counts and port branches.

## Port crosswalk and original caller boundary

`game/replay_playback.c:111–137` accepts class 0 subtype 7..48 size 50 as pose samples and a selected set of event classes/subtypes. It ignores **all class 6**. These owned GTR2 files have no class-0 pose element. The port recognizes class 1/subtype 0 as an event shape, and Monza's class 1/subtype 6 and class 2/subtype 0 also reach its event branch; this does not prove their GTR2 payload meanings. Port `tape_scan()` at `game/replay_playback.c:143–171` always reads five bytes and advances `5+size`, whereas the original selector-0 element helper uses `4+size` for class 6 and most others, and `5+size` only for the special class-1/subtype-0 case. Thus moving the new shape probe's record offset into the inherited scanner would misalign the dominant class-6 stream and leave no pose samples for rendering. `docs/specs/spec_replay.md` §3.4 says RF1 did not record classes 4/6/7; it is an inherited RF1 source, not authority for GTR2 class-6 meaning.

The independent reviewer inspected only the original selected-reader caller slice with `objdump -d -M intel --start-address=0x0052c230 --stop-address=0x0052c340 ../isimotor/GTR2Steam/GTR2.exe`, pinned to the same PE SHA-256 as the preceding AN2 traces. At `0x0052c233`, it calls `0x00531110` after `lea ecx,[edi+0x20]`; `0x0052c23d` calls six-byte record reader `0x00526730`. At `0x0052c244–0x0052c24b`, it passes the record pointer and `edi+0x75c` as `this` to `0x004dee30`. Treating this as a record-list insertion is an **inference**; that callee was not inspected. `0x0052c250–0x0052c271` loops on `[record+8]` and calls element read/skip helper `0x00527890` at `0x0052c265`, while `0x0052c273–0x0052c282` advances the record loop against `[edi+0x2c2420]`. This caller does not branch on element class or decode payloads. No original playback consumer has been identified by this card.

## Decision

Class 6/subtypes 6 and 7 with base size 16 are the highest-value target: they are 88–95% of observed elements and currently have no port handler. There is no defensible pose, time or payload-field interpretation yet. The exact implementation prerequisite is an original playback consumer of records passed through the `edi+0x75c` call, with a class-6 dispatch and read-width contract, followed by a one-element structural comparison against an owned file. Continue with one bounded consumer trace; do not enable PLAY or guess a 16-byte state decoder from frequency alone.
