# GTR2 GTTF selector gate and first read boundary (2026-12-30)

## Scope and pin

Read-only static review of the owned original PE32 image
`../isimotor/GTR2Steam/GTR2.exe`, SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`.
The pin matches the earlier selector-0 crosswalk. Two existing owned `.GTT`
files were read-only inputs; no game asset was copied into the repository.
No runtime, staging, build, code edit, broad xref/offset sweep, or payload
interpretation occurred. Static scope was the selector gate at
`0x00527000–0x0052712d` and its direct reader caller beginning at
`0x0052be30`, stopping after its first byte following the two path strings.

Method: `sha256sum` on the pinned PE; bounded `objdump -d -M intel` at those
two address ranges; `objdump -s` for the small referenced data constants; and
gzip decode of the two named files to check only the header and first
post-path byte. No disassembly text or generated symbol names are reproduced.

## Selector-1 gate

At `0x00527051–0x0052705d`, the gate compares the caller object's selector
field at displacement `+0x2c2474` with 1. The equality branch compares the
first four-byte stream read against the NUL-terminated tag at data VA
`0x006ead90` (pointer to `0x0069b7f8`, bytes `GTTF\0`) and compares the next
four-byte stream read with the f32 constant at `0x006ead94` (1.0). The
selector-1 branch returns the read version only on exact equality; mismatch
returns zero. The two virtual stream calls request four bytes each. Their
return counts are not checked in this gate, so cursor advancement is
conditional on the backend satisfying the requested reads.

This establishes an owned-PE selector-1 `GTTF`/1.0 gate. It does **not** prove
that the visible Time Trial page selects this internal value, nor identify
the caller that supplies it.

## Direct caller and owned-file alignment

The direct caller at `0x0052be49` passes through the gate and takes its
post-gate path only for a nonzero return. Its first variable-string sequence
requests a four-byte length at `0x0052be77`, then that many bytes at
`0x0052be85`; it NUL-terminates the temporary string and passes it to the
destination helper at `0x0052bf23`. The next string uses a four-byte length
at `0x0052bf2e`, followed by the length-sized bytes at `0x0052bf3c`; the
second temporary string is passed to the helper at `0x0052bf5f`. The first
subsequent one-byte read is requested at `0x0052bf6a`.

| Owned file (compressed SHA-256) | Decoded bytes | First length/string | Second length/string | First byte after strings |
|---|---:|---|---|---|
| `TimeTrial/Anderstorp/Henrik Roos - 0_45_297_AndS_550.GTT` (`0110d50e05af1822c4c4479ff044e7d101707b4d19695f0ed16d45ec20bdaf2a`) | 64,263 | u32 15 at 53; bytes 57–71 are `SANDERSTORP.TRK` | u32 15 at 72; bytes 76–90 are `SANDERSTORP.AIW` | byte 0 at 91 |
| `TimeTrial/Spa/Henrik Roos - 2_07_117_Spa03_550.GTT` (`4182bdea9ea1eefc322d6f0bc41843ad5b88a9d9cab3e3f5fe690716b069acd7`) | 172,729 | u32 8 at 53; bytes 57–64 are `3Spa.TRK` | u32 8 at 65; bytes 69–76 are `3Spa.AIW` | byte 0 at 77 |

Thus the direct caller's requested widths align exactly through the two
length-prefixed track strings and reach a one-byte field in both files.
The byte's destination is the caller object at displacement `+0x2c2410`;
its meaning, the following reads, and any relation to a Time Trial session
value are unknown. The selector's producer and the original UI-to-reader
runtime route were not inspected. This is a first read boundary, not a GTT
loader, session mapping, or ghost playback contract.

## Port crosswalk and verdict

`game/replay_file.c:675–710` accepts the shared `IRSR`/1.05 replay envelope
and then requests four RF1 strings. The selector-1 GTTF/1.0 branch and the
two observed GTT path strings do not justify routing `.GTT` through that
reader. `game/apps_input.c`, `game/apps.c`, and `game/nav.h` still show no
distinct Time Trial selector/session path; this static slice does not resolve
the missing mode mapping. No port behavior is claimed or changed.

**Result:** acceptance met for the card's first source-backed selector-1
gate-to-read boundary with two-file offset corroboration. The first unresolved
edge is the producer of selector value 1 / whether `SUMMARY_GHOST` reaches
this reader. Even if that is established, the one-byte field at offsets 91
and 77 and the following loader reads remain semantically unclassified.
Continue with a separately bounded static caller/dataflow trace only if it
can identify a concrete producer without broad xref discovery; otherwise
preserve this exact boundary and do not implement an enum or importer.
