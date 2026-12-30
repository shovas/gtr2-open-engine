# Original GTR2 replay selector-0 and port reader crosswalk (2026-12-30)

This read-only check used the owned PE32 image at `../isimotor/GTR2Steam/GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`), `evidence/an2/gtr2_vcr_live_gate_readback_20261230.md`, two existing owned headers, `game/replay_file.c:675–710`, and the inherited RF1 `docs/specs/spec_replay.md` §4.3/§8.2. No launch, staging, build, offset scan or code edit occurred. The prior live trace measured selector 0, `IRSR`, f32 1.05 and cursor 53 after the second read; it did **not** sample the gate return or reader continuation.

Read-only commands:

```sh
objdump -d -M intel --start-address=0x00527051 --stop-address=0x0052712d ../isimotor/GTR2Steam/GTR2.exe
objdump -d -M intel --start-address=0x0052be30 --stop-address=0x0052bf90 ../isimotor/GTR2Steam/GTR2.exe
objdump -s --start-address=0x006ead70 --stop-address=0x006eada0 ../isimotor/GTR2Steam/GTR2.exe
objdump -s --start-address=0x0069b7e0 --stop-address=0x0069b820 ../isimotor/GTR2Steam/GTR2.exe
```

| PE VA | Source-backed condition or action |
| --- | --- |
| `0x00527051–0x0052705d` | Compare reader `[EDI+0x2c2474]` to 1; live selector 0 takes `jne 0x005270ad`, after the two four-byte reads. |
| `0x005270ad–0x005270da` | Load pointer `[0x006ead7c]=0x0069b800`; bytes there are `IRSR` followed by NUL. Compare stack magic; mismatch reaches `0x00527126` zero return. |
| `0x005270dc–0x00527128` | Compare stack float to four `.data` constants at `0x006ead80/84/88/8c`: words `0x3f828f5c`, `0x3f83d70a`, `0x3f851eb8`, `0x3f866666` (approximately 1.02, 1.03, 1.04, 1.05). Exact equality returns the original float at `0x00527128`; otherwise `0x00527124–0x00527126` returns zero. |
| `0x0052be49–0x0052be77` | The caller stores the gate float and compares it with zero. Nonzero continues to the first length-prefixed string read at `0x0052be77`; zero returns false at `0x0052be61–0x0052be74`. |

Selector 1 instead compares `GTTF` and version 1.0; it was not observed live. The live `IRSR`/1.05 inputs satisfy the selector-0 static conditions, so gate acceptance and first-string continuation are **predictions**, not measured results. There is no reason to broaden the port's exact-1.05 check to older versions without owned fixtures.

The port's `read_header()` skips the 45-byte engine line and accepts `IRSR`/1.05, agreeing with the observed bytes. It then calls `rd_str()` for `rfm`, `season`, `scn`, `aiw` in RF1 order. Owned GTR2 files instead have length-prefixed `.TRK` and `.AIW` strings at decoded offsets 53 and 66 for Imola (53 and 67 for Monza HOT LAP). The first two original selector-0 string reads are visible at `0x0052be77–0x0052be98` and `0x0052bf2e–0x0052bf4f`. Their observed values are track paths, but their complete state destinations are not yet proved.

After those two strings, the port treats decoded offset `B=79` (Imola) or `B=81` (Monza HOT LAP) as its third RF1 string length. The actual words are `0xa0000101` and `0xc0000601`, exceeding `rd_str()`'s 4,096-byte cap. This is the **first exact port rejection** for these inputs, rather than a version mismatch. The mapped 15-byte GTR2 region starts at B; its candidate slot/session, float matching time of day, two unknown fields and entry count still need source-backed meanings. A two-string port patch would also misalign its shorter RF1 entry stride. The 104-byte GTR2 entry tail, post-entry counters, frame/index and playback remain unverified.

**Decision:** do not change the reader yet. The smallest next discriminator is the original selector-0 reader's direct post-string read order and field destinations beginning at `0x0052bf6a`, cross-checked against the three owned 15-byte regions. Require a bounded contract through entry start before a GTR2 branch; then separately map entries and frames. Do not repeat RF1-shaped scans at `E+261` or infer frames from header counts.
