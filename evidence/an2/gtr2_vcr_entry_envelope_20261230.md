# Original GTR2 replay car-entry envelope (2026-12-30)

Read-only inspection of the owned GTR2 PE32 image `../isimotor/GTR2Steam/GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`), limited to the single entry reader called at PE `0x0052c0c2`. The actual read-only command was:

```sh
objdump -d -M intel --start-address=0x005268e0 --stop-address=0x00526b40 ../isimotor/GTR2Steam/GTR2.exe
```

The entry reader itself ends at `0x005269af`; the display after it includes a separate writer at `0x00526a30` and supplies no reader claim. No helper pivot, original/port launch, staging, build, source edit, xref sweep or frame scan occurred. The reader is reached only conditionally on the still unobserved live gate/continuation, although the preceding static 1.05 path predicts it.

| PE read call | Stream width | Object destination | Boundary |
| --- | --- | --- | --- |
| `0x005268f6` | 1 | Low seven bits to `[entry+0]`, high bit to `[entry+0xcc]` | Packed slot/flag; the exact behavioral role of the high bit is unknown. |
| `0x0052691a`, `0x0052692d` | 1 then L1 | First length, then bytes into `[entry+1]`; NUL appended at `[entry+1+L1]` | First variable name. |
| `0x00526947`, `0x0052695a` | 1 then L2 | Second length, then bytes into `[entry+0x21]`; NUL appended at `[entry+0x21+L2]` | Second variable name. |
| `0x00526973` | 64 | `[entry+0x41]` | First 32 bytes contain the observed `.CAR` basename; next 32 bytes begin the opaque tail. |
| `0x00526985` | 64 | `[entry+0x81]` | Opaque tail continues. |
| `0x00526997`, `0x005269a9` | 4 then 4 | `[entry+0xc4]`, `[entry+0xc8]` | Opaque tail ends. |

Every operation is a vtable `+0x1c` counted read; there is no seek, skip or helper call in the reader. Total requested bytes are **1+1+L1+1+L2+64+64+4+4 = 139+L1+L2**. The 104 bytes after the 32-byte vehicle field are the remaining 32 bytes of the first fixed read, the second 64-byte read and the final eight bytes. The source does not give those 104 bytes' semantic names. The routine does not check any read return count before returning `AL=1`; full consumption is conditional on a valid stream. It also uses one-byte lengths to write into apparent 32-byte object name slots without a visible local length bound; this observation is about the original only, not a port safety recommendation.

Targeted owned-file cross-checks, using existing header map `evidence/an2/gtr2_vcr_header_map_20261229.md`: Imola entry at 94 has L1=2, L2=16 and next entry at 251 (157 bytes, equal to 139+2+16). Monza HOT LAP entry at 96 has L1=9, L2=12 and next entry at 256 (160 bytes, equal to 139+9+12). In each, the `.CAR` field starts at the predicted offset (115/120), and the 104-byte tail begins 32 bytes later (147/152). These two independent adjacent-entry distances exactly match the PE read envelope; no original frame or time advance was inspected.

**Decision:** the entry width and tail *boundaries* are now source-backed, but field meaning, B+7 helper effect, post-entry counts/studio block and frame/index schema are not. The port's RF1 entry reader uses a different fixed layout, and simply changing the string count or stride would not yield safe original-file playback. Next work should isolate the original 1.05 reader's immediate post-entry read order and first frame/index branch, with a strict stop at the first unknown indirect edge; no code branch is justified yet.
