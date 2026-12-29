# GTR2 replay stream-block read contract (2026-12-29)

## Scope and method

Read-only static inspection of the owned GTR2 1.1000 PE32 executable (SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`)
and in-memory decompression of owned `Imola.Vcr` and `Monza HOT LAP.Vcr`.
The local analysis file at
`../../agentshare/gtr2.1/src/crt_stdio/0x00126b40_M_StreamBlock_WriteStreamBlock.c`
was a symbol/navigation aid; all read widths below were checked in
`objdump -d -M intel` at PE VA `0x00526b40–0x00526c49`. No original bytes,
decompiled output, runtime launch or port code entered the repository.

## Original read width and caller edge

The known `0x00529880` replay file-block helper calls `0x00526b40` at
`0x00529a80` after its one-byte field and three four-byte reads. At
`0x00526b40–0x00526c49`, the callee makes virtual slot `+0x1c` calls on the
passed stream for widths `0x40, 8, 0x40, 0x40`, nine four-byte fields at
object offsets `+0xc8..+0xe8`, and three final four-byte fields at
`+0xec..+0xf4`. Total requested width is **248 bytes** (`0xf8`). It has no
visible seek or length-controlled loop; the only loop has constant count 3.
The stream object constructor at `0x00623620` assigns vtable VA
`0x006ae434`; its slot `+0x1c` points to `0x006237d0`. That target performs
read dispatch based on the stream mode, confirming this is a logical read
sequence, although exact underlying compressed-file positioning and short
read handling were not proved.

A single bounded caller-edge check used radare2 `aaa; axt @ 0x529880` and
`objdump` at `0x0052fc40–0x0052fd17`. It found a direct call from
`0x0052fcf8` in `0x0052fc40`. The caller constructs a path using a local
prefix and `__new.tmp` (string VA `0x0069b90c`), passes it to `0x00529880`,
then conditionally calls `0x0052f750`. Other xrefs include Time Trial UI
paths, but were not traced. Thus the fixed read contract is established for
the file-block helper; its use in **normal direct `.Vcr` playback remains
unproven**. The local analysis function name is not proof of that role.

## Cross-check with two owned files

The previous header trace identified car-entry end `E` and a zero post-entry
byte followed by three four-byte values. If `0x00529880` reads these same
files, `0x00526b40` begins at candidate `E+13` and completes at `E+261`.
Both candidate intervals are within their decompressed files. These are
arithmetic read boundaries, not independently observed frame starts.

| File | Decompressed bytes | `E` | Candidate block start `E+13` | Candidate block end `E+261` | Bytes after candidate end |
|---|---:|---:|---:|---:|---:|
| Imola | 147,372 | 579 | 592 | 840 | 146,532 |
| Monza HOT LAP | 3,116,603 | 1091 | 1104 | 1352 | 3,115,251 |

The candidate end is not at file end in either sample; downstream records
remain. No frame/index signature or count relationship was verified there.
The prior negative RF1 scan through `E+127` remains valid but did not reach
the candidate block end.

## Result and next discriminator

The block helper requests exactly 248 logical bytes with no in-function
variable skip. A source-grounded continuation must establish whether normal
playback reaches this helper and then inspect the **next original read/seek**
after `0x00526b40`, including any later block or index count. Compare its
predicted boundary with both owned files and file-end alignment before
modifying `game/replay_file.c` or `game/replay_playback.c`. If caller state or
compressed stream semantics remain ambiguous, preserve that as a blocker
instead of guessing a frame offset.
