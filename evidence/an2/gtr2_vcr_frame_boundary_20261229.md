# Bounded GTR2 replay frame-boundary check (2026-12-29)

## Scope and method

This read-only check continued from the three verified car-entry list ends in
`evidence/an2/gtr2_vcr_header_map_20261229.md`. It used the same owned
`Imola.Vcr`, `Monza HOT LAP.Vcr`, and `Monza.Vcr` files. Each was decompressed
in memory; no original file, runtime, port code or tracked game asset changed.
The comparison source was the **RF1** frame description in
`docs/specs/spec_replay.md` §4.6 and the port's inherited `tape_scan()` in
`game/replay_playback.c:143–171`, which reads a f32 frame time, u16 element
count, then five-byte element headers whose size is bits 8–17 of the header.
That layout is a candidate to test, not a GTR2 fact.

## Post-entry observations

Each entry list is followed by one zero byte, two little-endian u32 values,
and two f32 values. The offsets and values below reproduce across the three
files; the field meanings remain unproven.

| File | Entry end `E` | u8 at `E` | u32 at `E+1` | u32 at `E+5` | f32 at `E+9` | f32 at `E+13` |
|---|---:|---:|---:|---:|---:|---:|
| Imola | 579 | 0 | 1,985 | 5,815 | 284.168 | 17.018 |
| Monza HOT LAP | 1091 | 0 | 7,260 | 142,974 | 152.745 | 20.385 |
| Monza | 1090 | 0 | 4,920 | 78,264 | 107.082 | 1.397 |

The u32 pair is *consistent with* frame and element counts, because larger
files have larger values. This relation alone cannot distinguish counts from
block sizes or indices. The two f32 values cannot yet be identified as
timeline start/end; no independent timestamp readback was obtained.

## RF1 candidate rejected at this boundary

For each file, a bounded read-only scan tested candidate frame starts from
`E+9` through `E+127`. At each candidate it followed the RF1/port frame
shape: finite nondecreasing f32 time in `(-10,000, 10,000,000)`, u16 count at
most 1,000, then each element's five-byte header and encoded payload size
within the decompressed file. The scan stopped on the first invalid record
and capped accepted frames at the first u32 value above. **No candidate in
this 119-byte window yielded more than 20 consecutive valid frames in any
of the three files.** This does not prove that no RF1-style frame exists
later in the stream; it shows that directly treating the immediate
post-entry area as RF1 frames is unsupported.

The first unresolved length is the block beginning at `E`: neither the zero
byte nor the next two u32 values have a verified size/skip contract. A blind
search through the full decompressed files would not justify one. The
frame/index start and record format remain unknown, so no GTR2-specific
reader branch can yet meet a playback acceptance condition.

## Smallest next discriminator

Obtain an independent GTR2 frame-index or block-size observation at the
boundary after the car entries: a bounded read-only trace of the original
file loader's reads/seeks around this region, or a second documented GTR2
`.Vcr` format source with exact offset and length semantics. Validate the
result against at least Imola and Monza HOT LAP, including declared counts
and file-end alignment, before changing `read_header()` or `tape_scan()`.
The original Replay Studio UI route is a separate issue from frame decoding.
