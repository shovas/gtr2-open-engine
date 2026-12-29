# Bounded GTR2 `.Vcr` header map (2026-12-29)

## Method and limits

This is a read-only structural comparison of three owned files in
`../isimotor/GTR2Steam/ReplayData/`: `Imola.Vcr`, `Monza HOT LAP.Vcr`, and
`Monza.Vcr`. Each was gzip-decompressed in memory; the original files were not
modified or copied into this repository. Byte offsets below refer to the
decompressed stream. The method examined the beginning of each file through
the first count-like fields after the car-entry list. It did not decode replay
frames or establish original visual playback. Source hashes are recorded in
`knowledge/topics/gtr2-replay.md`.

The inherited reference `docs/specs/spec_replay.md` §4.3–4.5 describes an
**rFactor 1** layout with four length-prefixed strings (rFm, season, SCN,
AIW), a four-byte session tuple, car entries, and a Studio block before frame
counts. The current port reader follows that layout in `game/replay_file.c`
`read_header()`. The owned GTR2 files below have a different structure; RF1
field names and meanings must not be assigned to GTR2 bytes by position alone.

## Corroborated boundaries

All three files have the 45-byte engine line, `IRSR` at offset 45, and f32
version 1.05 at offset 49. Two length-prefixed track names follow:

| File | First length/name | Second length/name | End of names |
|---|---|---|---:|
| Imola | offset 53: 9-byte `4Imol.TRK` | offset 66: 9-byte `4Imol.AIW` | 79 |
| Monza HOT LAP | offset 53: 10-byte `3Monza.TRK` | offset 67: 10-byte `3Monza.AIW` | 81 |
| Monza | offset 53: 10-byte `3Monza.TRK` | offset 67: 10-byte `3Monza.AIW` | 81 |

Let `B` be the first byte after those two strings. The same boundary pattern
is present in all three files:

| Relative field | Imola (`B=79`) | Monza HOT LAP (`B=81`) | Monza (`B=81`) | Assessment |
|---|---:|---:|---:|---|
| `B+0` u8 | 1 | 1 | 1 | player-slot candidate only |
| `B+1` u8 | 1 | 6 | 6 | session-code candidate only |
| `B+2` f32 | 36,000 | 43,200 | 46,800 | exact values equal 10, 12, 13 hours in seconds; time-of-day interpretation is inferred |
| `B+6` u8 | 5 | 5 | 5 | meaning unknown |
| `B+7` u32 | 1 | 1 | 1 | meaning unknown |
| `B+11` u32 | 3 | 6 | 6 | car-entry count, corroborated by entry list |
| `B+15` | 94 | 96 | 96 | first car-entry start |

The port instead reads the word at `B` as the length of a third RF1-style
string: `0xa0000101`, `0xc0000601`, and `0xd0000601` respectively. Each
exceeds the reader's 4,096-byte string cap. This explains the observed
`Not a replay file of this version` for Imola without requiring a version
number mismatch; see `evidence/an2/original_vcr_interchange_20261229.md`.

## Car-entry envelope

Each entry starts with an observed slot byte, a one-byte length plus a short
printable name, a second one-byte length plus a printable name, then a
32-byte vehicle filename field containing a `.CAR` basename. The entry-to-entry
stride is exactly `139 + first_name_length + second_name_length` bytes in
every adjacent pair examined. The next entry starts at the predicted offset;
the final entry ends at the same predicted boundary. This corroborates the
entry count above. It does **not** identify the segmentation or meanings of
the 104-byte tail after the vehicle field.

| File | Entry start offsets | Slots | End of last entry |
|---|---|---|---:|
| Imola | 94, 251, 412 | 0, 1, 104 | 579 |
| Monza HOT LAP | 96, 256, 422, 590, 753, 924 | 0, 1, 2, 3, 4, 104 | 1091 |
| Monza | 96, 269, 433, 594, 761, 923 | 0, 1, 2, 3, 4, 104 | 1090 |

The inherited RF1 reader expects a shorter tail (`32-byte skin + 8-byte
upgrade + two f32 values` after the vehicle field). Applying that stride to
GTR2 lands in unrelated bytes and gives implausible timestamps, so even a
two-string header fix would not make its entries usable.

## Boundary after entries

At the end of each predicted entry list is one zero byte, then two little-endian
u32 values. Their size and relation to file size make frame and item counts
plausible, but no independent frame walk confirms those meanings. Two f32
values follow; their roles are also unverified.

| File | List end | u8 at end | u32 at end+1 | u32 at end+5 | f32 at end+9 | f32 at end+13 |
|---|---:|---:|---:|---:|---:|---:|
| Imola | 579 | 0 | 1,985 | 5,815 | 284.168 | 17.018 |
| Monza HOT LAP | 1091 | 0 | 7,260 | 142,974 | 152.745 | 20.385 |
| Monza | 1090 | 0 | 4,920 | 78,264 | 107.082 | 1.397 |

This is the first unresolved boundary: the post-entry zero byte, two counts,
and floats have no verified record/timeline schema. The data after `end+17`
was not walked. The RF1 Studio-block layout must not be assumed at this point.

## Decision

A small GTR2-specific `read_header()` branch is **not yet justified**. The
two-string prelude and entry envelopes are repeatable across three files,
but the extra pre-entry fields, 104-byte entry tail, post-entry counts/floats,
and frame start remain semantically unresolved. A header-only branch would
produce plausible listing metadata while still failing playback or misreading
car state.

The next discriminator is a bounded frame/index walk on the same three files:
identify the post-entry count and first frame boundary, validate declared
counts against actual records and file end, then map the entry tail needed
for car identity. Only then can a GTR2 reader branch be scoped and the
separate GTR2 replay-page navigation gap tested. No runtime or code change
was made in this mapping pass.
