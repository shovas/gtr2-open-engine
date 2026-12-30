# Original GTR2 replay post-entry reader edge (2026-12-30)

Read-only inspection of the owned GTR2 PE32 image `../isimotor/GTR2Steam/GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`). This follows only the direct 1.05 selector-0 reader after car entries to its first per-record dispatch. One permitted helper pivot covered the optional item reader. Commands:

```sh
objdump -d -M intel --start-address=0x0052c0c7 --stop-address=0x0052c260 ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x00526640 --stop-address=0x005266d0 ../isimotor/GTR2Steam/GTR2.exe
```

The preceding gate return and reader continuation were not observed live. No game, staging, build, source edit or frame scan occurred. The signed entry loop at `0x0052c0eb–0x0052c0f0` repeats to the B+11 count (3/6/6 in three owned files). Selector 0 retains the parsed slot byte at `0x0052c0c7–0x0052c0d8`. Then:

| PE location | Source-backed read/branch | Owned zero-item alignment |
| --- | --- | --- |
| `0x0052c110–0x0052c119` | Virtual stream `+0x1c` reads one byte into stack `ESP+0x13`; unsigned zero skips item loop. | E+0 is zero in all three selected owned files. |
| `0x0052c13f → 0x00526640` | If positive, each item reads four bytes, a one-byte length and that many string bytes; the helper does not locally check counts. | Skipped for these E+0=0 cases. |
| `0x0052c16c`, `0x0052c17e`, `0x0052c190` | Three four-byte virtual reads into `[EDI+0x2c2420]`, `+0x2c2424`, `+0x2c2428`. | E+1..4 = 1985/7260/4920 as u32; E+5..8 = 5815/142974/78264 as u32; E+9..12 has f32 interpretations 284.168/152.745/107.082, but role is unproved. |
| `0x0052c192–0x0052c213` | Selector 0 skips selector-1-only `0x00526b40` and its additional block. | The earlier `__new.tmp` fixed-width helper is **not** on this selector-0 path. |
| `0x0052c21a–0x0052c23d` | Signed positive `[EDI+0x2c2420]` controls a per-record loop; first dispatch is `call 0x00526730` with stream pushed. | The first field is positive in all three files; record kind and width remain unknown. |

For these zero-item cases, direct reads consume **1+4+4+4 = 13 bytes** after entry end E, placing first `0x00526730` dispatch at E+13 (Imola 592, Monza HOT LAP 1104, Monza 1103), conditional on successful reads. Existing E+13..E+16 floats are only byte interpretations; this slice does not assign them as a top-level field. The 1.05 selector-0 path bypasses `0x00526b40`, resolving the prior uncertainty about that fixed 248-byte helper's relevance to this selected playback branch.

**First unresolved edge:** `0x00526730` determines first per-record read width and whether it is a frame/index component. It was not inspected in this card. Do not equate the positive loop count with frames or implement the port's RF1 Studio/frame layout from these three scalar reads. No runtime playback or port interchange was verified.
