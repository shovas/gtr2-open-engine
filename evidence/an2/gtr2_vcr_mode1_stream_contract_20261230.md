# Original GTR2 mode-1 replay stream seek/read contract (2026-12-30)

## Scope and sources

This is a read-only, two-backend-pivot inspection of the owned GTR2 1.1000 PE32 image at `../isimotor/GTR2Steam/GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`). No game, debugger, fixture staging, frame scan or port edit was performed. The prior live owned-Imola trace in `evidence/an2/gtr2_vcr_debugger_menu_readiness_20261230.md` observed `[stream+0x14]=1`, backend `[stream+4]=0x032644d8`, and stored desired position `[stream+0x54]=45` at the gate. Those are live field values; the gate return and effective position were not captured. The playback manager's mode 2 is a separate field.

Exact read-only commands, from the repository root:

```sh
objdump -d -M intel --start-address=0x00623a20 --stop-address=0x00623bc0 ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x006237b0 --stop-address=0x00623950 ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x005cb230 --stop-address=0x005cb380 ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x005caf90 --stop-address=0x005cb1a0 ../isimotor/GTR2Steam/GTR2.exe
```

The header check used Python `gzip.decompress` on only the owned `Imola.Vcr` and `Monza HOT LAP.Vcr`, then `data[45:49]`, `data[49:53]` and `struct.unpack_from('<f', data, 49)`. Source paths and hashes are below. No other file offset was searched.

## Addressed PE observations

| Location | Observation | Consequence within this slice |
| --- | --- | --- |
| `0x00623a43–0x00623a4c` | Stream `+0x2c` dispatch reads `[stream+0x14]`. Mode 0 takes another arm, mode 5 takes an in-memory cursor arm; nonzero non-5 reaches `0x00623a73`. | The live mode 1 takes the backend arm, not the mode-5 cursor assignment. |
| `0x00623a73–0x00623a8c` | It loads `edx=[stream+0x54]`, `ecx=[stream+4]`, pushes origin 0 and calls `0x005cb230`; it returns equality between backend `eax` and `[stream+0x54]`. | Desired 45 is an absolute backend target; success requires backend return 45. A stored desired value alone does not prove success. |
| `0x005cb230–0x005cb266` | Backend seek rejects null backend, origin 2, error states at `+0x38`, then tests backend `+0x5c` for byte `0x77` (`w`). | The remaining branch is the readable backend path if the handle is valid. The live backend `+0x5c` and error state were not sampled. |
| `0x005cb2cd–0x005cb30d` | On the non-`w` path, origin 1 adds backend `[+0x14]` to the target; origin 0 leaves it absolute. When `[backend+0x58]` is nonzero, a file seek with origin 0 uses handle `[+0x40]`; success writes the target to `[backend+0x14]` and `[+0x8]` and returns it. | For the observed origin 0 and desired 45, this direct-file arm can report 45 only after the seek succeeds. |
| `0x005cb310–0x005cb36d` | When `[backend+0x58]` is zero, a forward target is reduced by current `[+0x14]`; a backward target calls `0x005caab0` before bounded read/discard calls to `0x005caf90` in chunks at most `0x4000`. It returns `[backend+0x14]`; invalid/short progress returns `-1`. | This arm also targets a logical position of 45 on success, but its reset and refill internals were not inspected under the two-pivot limit. |
| `0x006237d3–0x00623811` | Stream `+0x1c` read dispatch sends a nonzero non-5 mode to `0x005caf90`, with `ecx=[stream+4]`, `edx=destination`, and the requested count pushed as one argument. Mode 0 and 5 have separate arms. | The live mode 1 reads through the same backend object used by seek. |
| `0x005caf90–0x005cafd6` | Backend read requires a nonnull backend, `+0x5c == 'r'`, a valid error state, and no one-byte EOF state; otherwise it returns 0, `-1` or `-2` as appropriate. | The actual read result cannot be inferred solely from stream mode 1. |
| `0x005cb104–0x005cb15e` | In the `[backend+0x58] != 0` arm, the read consumes any buffered bytes, then calls file read on handle `[+0x40]`. It updates backend `[+0x8]` and `[+0x14]` by the returned byte count. | If both four-byte reads succeed after a seek to 45, their logical start positions are 45 and 49. |
| `0x005caff0–0x005cb101` | The `[backend+0x58] == 0` arm uses refill/decode helpers and returns requested bytes minus remaining bytes. Its deeper helpers were not followed. | This establishes count-based read behavior at the wrapper, but not the live branch's effective byte contents. |

`+0x58` is a backend branch discriminator, not the stream's mode 1. The direct-file versus refill/decode descriptions above reflect the file seek/read calls visible in these two bounded functions; the exact backend construction and live discriminator value are unobserved. The backward reset at `0x005caab0`, refill at `0x005cca10` and decode helper calls are outside the two backend pivots and remain unexamined.

## Two owned-header cross-checks and prediction

| Owned file | Source SHA-256 | Source/decoded bytes | Decoded `[45:49]` | Decoded `[49:53]` |
| --- | --- | --- | --- | --- |
| `../isimotor/GTR2Steam/ReplayData/Imola.Vcr` | `551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3` | 26,484 / 147,372 | `49 52 53 52` (`IRSR`) | `66 66 86 3f` (f32 approximately 1.05) |
| `../isimotor/GTR2Steam/ReplayData/Monza HOT LAP.Vcr` | `2e433a677ea6c4c8e151a45c988f41e18a2fa529034efcc9b5faeb71eb88e5a1` | 468,324 / 3,116,603 | `49 52 53 52` (`IRSR`) | `66 66 86 3f` (f32 approximately 1.05) |

**Conditional contract:** if the gate calls stream `+0x2c` with the observed desired 45, the backend is a valid readable handle, its seek returns 45, and no intervening reposition occurs, two successful four-byte reads through stream `+0x1c` start at logical offsets 45 and 49. Both decoded owned headers have `IRSR` and the 1.05 version there. The prior postrun Imola `__vcr.tmp` snapshot had the decoded length and differed from decoded owned bytes only at offset 38, with no pre-run temp hash; that is supportive context, not proof of gate-time file contents or provenance.

**First unresolved live edge:** no trace captured the actual `0x00623a40` return, `[backend+0x58]`, `[backend+0x14]` before/after seek, or either `0x006237d0` return/bytes at the gate. The smallest later discriminator is one guarded, exact-stream observation of those fields and the first two read results at the known gate, with existing fixture/lock/restore limits. Do not infer a gate pass, reader support, frame boundary, playback success or fidelity from this static contract. No additional original run is authorized by this evidence alone.
