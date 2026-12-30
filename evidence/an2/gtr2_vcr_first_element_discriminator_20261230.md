# Original GTR2 replay first element discriminator (2026-12-30)

Read-only inspection of pinned owned GTR2 PE32 `../isimotor/GTR2Steam/GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`) and exactly one first element in each of two existing owned files. The selected 1.05 reader's previous helper contract is at `evidence/an2/gtr2_vcr_first_record_contract_20261230.md`. Commands:

```sh
objdump -d -M intel --start-address=0x005cb380 --stop-address=0x005cb4b0 ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x00527890 --stop-address=0x00527a20 ../isimotor/GTR2Steam/GTR2.exe
objdump -s --start-address=0x006ae460 --stop-address=0x006ae478 ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x00623e80 --stop-address=0x00623fa0 ../isimotor/GTR2Steam/GTR2.exe
```

The first PE command includes code beyond the tiny cursor backend (`0x005cb380–0x005cb389`), and the second includes code beyond the element reader (`0x00527890–0x00527901`); no claims here derive from those later routines. The vtable dump and `+0x38` dispatch were the one essential indirect-width pivot. No original/port run, staging, build, code edit, broad offset scan or whole-file walk occurred.

The mode-1 cursor helper `0x005cb380` calls backend seek `0x005cb230` with relative origin 1 and delta 0. The earlier bounded seek contract plus the live direct-file backend flag `+0x58=1` predicts that a successful call re-seeks the underlying handle to its current logical position, returns that position and leaves it unchanged. A failure could return `-1`; this exact call's return was not sampled live. Consequently the first record's four- and two-byte reads place the first element at E+19 **conditional on successful cursor/read operations**.

Element helper `0x00527890–0x00527901` requests a four-byte control word via stream `+0x1c`, then invokes vtable `+0x38` to skip a size derived from that word. At `0x005278b2–0x005278f6`, the skip is `((word >> 8) & 0x3ff) + 1` only when `(word & 0xe0000000) == 0x20000000` and `(word & 0x00fc0000) == 0`; otherwise it is `((word >> 8) & 0x3ff)`. The mode-1 `+0x38` arm at `0x00623ea0–0x00623eb3` calls backend seek with relative origin 1, so on the observed direct-file backend, a successful skip advances by that byte count. The helper does not read payload bytes and does not check the skip return.

| Owned file | First E+19 control word | Size / extra | Predicted next position |
| --- | --- | --- | --- |
| Imola (`E=579`) | `0x21003468` at 598 | 52 + 1 | `598 + 4 + 53 = 655` (E+76) |
| Monza HOT LAP (`E=1091`) | `0xce1c1001` at 1110 | 16 + 0 | `1110 + 4 + 16 = 1130` (E+39) |

At those exact predicted positions, the next four bytes are `68 01 14 c1` (Imola) and `01 10 1c ce` (Monza HOT LAP). This is a source-backed *one-element* next-boundary calculation, conditional on complete reads and successful relative seek; it does not validate the whole record, frame count, time evolution or original-file playback. The port's current RF1 replay reader still rejects the original file before this point.

**Decision:** a bounded offline first-record walk is now defensible using the original helper's exact skip formula and the already mapped element counts 2/16. Limit it to those counts in both files and compare the resulting next six bytes to the same record-header shape; stop on the first mismatch. Do not return to blind offset scans or implement the port reader before the record boundary and required metadata have evidence.
