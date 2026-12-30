# Original replay element read and assembly (2026-12-30)

## Bounded source and corpus check

The investigator read only owned `../isimotor/GTR2Steam/GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`) at `0x00527800–0x00527890` with `objdump -d -M intel --start-address=0x00527800 --stop-address=0x00527890`, cross-checking the known skip helper at `0x00527890–0x00527910` and literal bytes at `0x0069b828–0x0069b830`. The coordinator independently reread the `0x00527800` disassembly and decoded the eight-byte little-endian constant. No original or port game run, source edit, broad xref, payload dump or proprietary asset commit occurred.

`0x0052780a–0x0052781f` requests four control bytes into output `+0` and returns false unless exactly four were read. `0x00527822–0x00527839` tests the same class/subtype masks as the skip helper: `(word&0xe0000000)==0x20000000 && (word&0x00fc0000)==0`. **Only** on that condition, `0x0052783b–0x00527849` asks for one extra byte; its return count is not checked. `0x0052784b–0x00527862` adds the unsigned byte multiplied by double constant `0.00016700000560376793` (rdata `0x0069b828`) to the caller's base float. Otherwise `0x00527864` uses the base float unchanged; `0x00527869` stores the resulting time-like value at output `+4`. `0x0052786c–0x0052788d` extracts `size=(word>>8)&0x3ff`, requests exactly that many bytes into output `+8`, and returns true only when the counted read equals size. The instruction shape establishes a time adjustment, but its gameplay clock meaning remains unverified. The extra-byte constant differs from the port scanner's unconditional `/4000` rule.

For the two source-backed first class-6 subtype-6/7 controls, only positions and encoded fields were checked; their 16-byte contents were not printed or interpreted:

| Owned file | Record / element | Control offset and word | Class/sub/base size | Extra byte | Requested data span | Predicted next byte |
| --- | --- | --- | --- | ---: | --- | ---: |
| Imola | 1 / 1 | 676 / `0xc9181001` | 6/6/16 | 0 | 680..696 | 696 |
| Monza HOT LAP | 0 / 0 | 1110 / `0xce1c1001` | 6/7/16 | 0 | 1114..1130 | 1130 |

Both files' compressed SHA-256 pins were checked, gzip expansion was bounded to 64 MiB, every walk/read stayed in bounds, the declared 1,985/7,260 records and 5,815/142,974 elements matched, and the computed ends equaled decoded lengths 147,372/3,116,603. The bounded corpus check finished in about 0.1 s. These are structural offsets, not pose or field values.

## Decision

Card 47 resolves the immediate read/assembly edge: class-6/subtype-6 or -7 size-16 elements use the record's base time-like input without the special extra byte and read 16 bytes into an in-memory object. The function has no class-6 subtype dispatch or payload interpretation. A playable decoder is still blocked by the **downstream semantic consumer of output `+8`**, plus unproved track/vehicle metadata. This card's stop condition bars another speculative replay scan; reassess a different engine workstream before a future explicitly scoped class-6 field trace. No GTR2 playback, RF1 runtime regression or fidelity claim follows.
