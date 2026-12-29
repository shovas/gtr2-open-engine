# GTR2 Vcr post-block frame check (2026-12-29)

## Scope and method

This read-only check used the two owned, gzip-compressed `Imola.Vcr` and
`Monza HOT LAP.Vcr` files, the header and block boundaries in
`gtr2_vcr_header_map_20261229.md` and
`gtr2_vcr_block_contract_20261229.md`, and a bounded original-executable
disassembly slice. No runtime, port code edit or proprietary bytes were
stored in the repository.

The inherited RF1/port candidate scanner was reproduced in memory at each
offset in `E+261 ±16` (33 starts per file), capped at 100 frames per start.
It required a finite nondecreasing f32 time in `(-10,000, 10,000,000)`, a
u16 element count at most 1,000, and each five-byte element header's encoded
size `(header >> 8) & 0x3ff` to fit within the decompressed file. This is
only a test of RF1 shape near the conditional 248-byte block end; it is not
a GTR2 format claim. `game/replay_playback.c:143–171` defines that inherited
shape. Each candidate stopped on the first failed record.

## Results

| Owned file | Entry end `E` | Conditional block end `E+261` | Starts checked | Frames at exact end | Maximum consecutive valid frames in window | Starts with >20 frames |
|---|---:|---:|---:|---:|---:|---:|
| Imola | 579 | 840 | 33 | 1 | 3 (`end+7`) | 0 |
| Monza HOT LAP | 1091 | 1352 | 33 | 0 | 2 (`end+13`) | 0 |

The two samples yield no sustained RF1-shaped sequence near this candidate
end. The best Monza candidate skips far through one apparent element before
failing a time check; that alone is not a validated record. No candidate
established a coherent count interpretation or aligned to file end. The
decompressed files contain 147,372 and 3,116,603 bytes, leaving 146,532
and 3,115,251 bytes after the conditional block end, respectively.

Original PE disassembly at `0x00529a74–0x00529a9b` shows the call to
`0x00526b40` at `0x00529a80`, then destruction/close through `0x00623bf0`
at `0x00529a94` and success return at `0x00529a99`. There is **no next
read or seek inside `0x00529880`** after the 248-byte helper call. The
known caller `0x0052fc40` uses a constructed `__new.tmp` path, so this
helper's relation to direct playback of a user `.Vcr` is still unresolved.

## Decision

The RF1 frame layout remains unsupported at both the immediate post-entry
region and the conditional post-block region. The file-block helper ends
before any frame/index walk; continuing to scan offsets would be blind
search. Park GTR2 Vcr format implementation until an independent playback
loader chain, format document, or controlled read/seek observation identifies
the index and frame contract. A new task should name that evidence and
bound one specific discriminator; do not repeat the same offset scan or
implement a reader from these values. Replay Studio UI navigation remains
a separate, observed issue.
