# GTR2 Vcr loader boundary, bounded static trace (2026-12-29)

Read-only inspection used the owned GTR2 1.1000 PE32 executable (SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`),
the local analysis index under `../../agentshare/gtr2.1/src/telemetry_replay/`, and the three
owned replays named in `gtr2_vcr_header_map_20261229.md`. Local analysis was
a navigation aid; read ordering was checked against PE disassembly. No
original bytes or decompiled code were copied, and no runtime was started.

## Two bounded pivots

`Loading VCR File for playback` has VA `0x0069ba54` (file offset
`0x0029ae54`). Radare2 `aaa; axt` locates its use at `0x0052f186` within
`0x0052f140`. `objdump -d -M intel` shows file open call `0x00623db0` at
`0x0052f1c8`, then read/write helpers and call `0x0052f130` at
`0x0052f2df`. `0x00623db0` is a generic file-opening helper. This playback
preparation path did not establish a replay frame start or seek distance.

The local `M_ReplayLoader_ReadFileBlocks` reference led to VA `0x00529880`.
Direct PE disassembly from `0x00529880` to `0x00529a80` confirms file open
through `0x00623db0` at `0x005298be`; two length-prefixed strings at
`0x00529901–0x0052993d`; two one-byte and two four-byte reads at
`0x00529951–0x0052998b`; a counted object loop calling `0x005268e0` at
`0x005299c0`; a one-byte read at `0x005299ee` and that many strings through
`0x00526640` at `0x00529a1d`; three four-byte reads at `0x00529a4f`,
`0x00529a5f`, `0x00529a6f`; then call `0x00526b40` at `0x00529a80`.
The local analysis calls that last callee a stream-block routine, but its
length contract was not checked. The function's relation to normal playback
is also unproven.

## Cross-check and limit

The read order matches the two path strings, scalar fields and counted car
entries mapped across Imola, Monza HOT LAP and Monza. At entry-list end `E`,
all three have a zero byte, so the three four-byte reads occupy `E+1..E+12`.
The subsequent call begins at **candidate** `E+13`: 592, 1104 and 1103 in
the three files, respectively. The u32 triples decoded in memory are
1,985/5,815/1,133,385,098; 7,260/142,974/1,125,695,136; and
4,920/78,264/1,121,331,676. The third word is also a finite f32, as
recorded in `gtr2_vcr_frame_boundary_20261229.md`; its type remains unknown.
No first frame or index boundary, count meaning, or file-end alignment was
established. The prior bounded RF1 frame scan remains negative.

The two-pivot budget is exhausted. The smallest next discriminator is the
original `0x00526b40` stream-block read/skip contract and its normal-playback
caller context, cross-checked against Imola and Monza HOT LAP. Do not infer
a GTR2 reader layout from this partial boundary.
