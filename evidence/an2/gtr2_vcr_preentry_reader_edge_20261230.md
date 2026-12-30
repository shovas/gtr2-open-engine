# Original GTR2 replay pre-entry reader edge (2026-12-30)

Read-only, version-1.05-specific inspection of the owned GTR2 PE32 image at `../isimotor/GTR2Steam/GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`). The direct selector-0 reader path was inspected from PE `0x0052bf6a` to the first car-entry call at `0x0052c0c2`; only immediate helper `0x0052ba00` was inspected for stream side effects. The preceding gate's live return and this reader continuation were **not** observed at runtime. The path below is a source-backed prediction for a valid selector-0, f32 1.05 replay. No game launch, staging, build, source edit, broader xref or frame scan occurred.

Exact bounded commands:

```sh
objdump -d -M intel --start-address=0x0052bf6a --stop-address=0x0052c160 ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x0052ba00 --stop-address=0x0052bb80 ../isimotor/GTR2Steam/GTR2.exe
```

The known `B` offset is the first byte after the two length-prefixed `.TRK`/`.AIW` strings in `evidence/an2/gtr2_vcr_header_map_20261229.md`.

| Original PE read call / destination | Width | B offset | Observed values (Imola / Monza HOT LAP / Monza) | Supported meaning |
| --- | ---: | ---: | --- | --- |
| `0x0052bf7c`, `[EDI+0x2c2410]` | 1 | +0 | 1 / 1 / 1 | One unsigned scalar; player-slot role remains a hypothesis. |
| `0x0052bf9b`, `[EDI+0x2c2414]` | 1 | +1 | 1 / 6 / 6 | One unsigned scalar; session-code role remains a hypothesis. |
| `0x0052bfbc`, `[EDI+0x2c2418]` | 4 | +2 | f32 36,000 / 43,200 / 46,800 | Copied as f32; values equal 10/12/13 h in seconds, but source does not prove time-of-day use. |
| `0x0052bffe`, `[EDI+0x2c241c]` | 1 | +6 | 5 / 5 / 5 | Version-gated scalar on the observed 1.05 path; name unknown. |
| `0x0052c07e`, passed to `0x0051c950` with `ECX=0x00950b84` | 4 | +7 | 1 / 1 / 1 | Field meaning and helper effect unresolved; helper was outside this card's one-pivot budget. |
| `0x0052c0ac`, `[ESP+0x20]` | 4 | +11 | 3 / 6 / 6 | Signed positive count (`jle 0x0052c0f2` skips loop); corroborated as car-entry count by three observed entry lists. |

The first entry parser dispatch is `0x0052c0c2 call 0x005268e0` after a new entry object from `0x005310e0`. The displayed caller tail through `0x0052c160` was not used to make any post-entry claim. Thus the 1.05 path reads exactly **1+1+4+1+4+4 = 15 bytes** from B before the first entry, placing it at decoded Imola offset 94 and both Monza offsets 96. The width/position alignment is independently checked by decompressing only the three owned headers at their previously recorded B positions; their source SHA-256 values match `knowledge/topics/gtr2-replay.md`. `0x0052ba00` traverses/clears reader object lists and does not itself call the stream read/seek vtable; nested side effects were not assessed. This contract is **not generalized** to other versions: the visible 1.04 branch reads 72 bytes and uses stream slot `+0x38` for an additional skip.

The port still cannot parse these files: `game/replay_file.c:675–710` reads the B word as a third RF1 string length, and its RF1 entry stride is shorter than the mapped GTR2 envelope. This result justifies separating a GTR2 prelude parser in principle, but does not justify a functional original-file loader: the B+7 helper meaning, 104-byte car-entry tail, post-entry counts, frame/index boundary and original playback behavior remain unknown. No code change was made.

**First unresolved edge:** the B+7 word passed to `0x0051c950` / singleton `0x00950b84` may affect session state; it needs one bounded helper interpretation before assigning a field name. The adjacent first-entry parser `0x005268e0` would need a separate entry-tail contract. Do not read past that call under this card or repeat RF1-shaped frame scans.
