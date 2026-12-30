# Original GTR2 replay first record header (2026-12-30)

Read-only inspection of the owned GTR2 PE32 image `../isimotor/GTR2Steam/GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`), limited to the selector-0 first per-record reader and one immediate cursor helper. The preceding `evidence/an2/gtr2_vcr_postentry_reader_edge_20261230.md` places its call at conditional E+13 for three owned zero-item files. Commands:

```sh
objdump -d -M intel --start-address=0x00526730 --stop-address=0x005268e0 ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x00623b60 --stop-address=0x00623c20 ../isimotor/GTR2Steam/GTR2.exe
```

The actual reader ends at `0x00526761`; following comparator/writer code shown by the first command was not used as a reader contract. No original/port run, staging, build, code edit, whole-file walk or frame scan occurred.

| PE location | Direct observation |
| --- | --- |
| `0x0052673a` | Calls `0x00623b60` with stream in ECX; stores EAX at `[record+4]`. The helper tests stream mode; mode 1 tails to backend `0x005cb380` at `0x00623b7c`. That backend's exact cursor-return and side-effect contract was not followed under the one-pivot limit. |
| `0x0052674c` | Virtual stream `+0x1c` requests four bytes into `[record+0]`. |
| `0x0052675b` | Same slot requests two bytes into `[record+8]`. The routine returns `AL=1` at `0x00526761` without checking either read count. |

The direct requested width is **4+2=6 bytes**, conditional on the cursor helper not moving the stream. Starting at owned E+13, those six bytes are Imola `35 25 88 41 02 00` and Monza HOT LAP `72 15 a3 41 10 00`, so a no-move helper predicts next boundaries E+19 (Imola 598, Monza HOT LAP 1110). The four-byte words have f32 interpretations 17.018 and 20.385; the two-byte words have u16 interpretations 2 and 16. Those are structural candidate values, not a verified timing/frame label. The adjacent direct caller at `0x0052c250–0x0052c271` compares `[record+8]` as an unsigned count and calls `0x00527890` that many times; this establishes an element-loop connection, but its element helper was not inspected in this card.

**First unresolved edge:** mode-1 cursor helper delegates to `0x005cb380`; without its side-effect/units contract, E+19 is conditional. The `0x00527890` element read contract must be established before a complete record length or frame/index claim. The original's unchecked read counts are not a safe port pattern. No original playback or port replay interchange was verified.
