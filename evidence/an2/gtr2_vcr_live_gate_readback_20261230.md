# Original GTR2 owned-Imola replay gate readback (2026-12-30)

## Scope and source

One guarded original GTR2 WineDbg launch selected the owned Imola replay in the writable test copy. The PE SHA-256 was `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`; the read-only owned `Imola.Vcr` source SHA-256 was `551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3`. A new private controller was prepared from the previously verified menu route with fresh fsynced test-copy backups. The selected yellow Imola row and enabled PLAY were independently reviewed against the fresh screenshot before PLAY. No original-install file, port source or reader was changed.

The prior mode-1 static contract is in `evidence/an2/gtr2_vcr_mode1_stream_contract_20261230.md`. The new trace asked only whether the selected stream's gate seek succeeded and what its first two counted reads returned. It did not break after the gate or into a frame parser.

## Addressed observations

WineDbg `info files` placed the preferred `.text` at `0x00401000` and this run's runtime `.text` at `0x003c1000`, so runtime VAs were PE VAs minus `0x00040000`. The earlier run's different relocation was not reused. All eight planned breakpoints hit after PLAY:

| PE VA | Runtime VA | Live observation |
| --- | --- | --- |
| `0x004a53ad` | `0x004653ad` | Selected-path setter received `ReplayData/Imola.Vcr`. |
| `0x0052f1c8` | `0x004ef1c8` | Mode-2 source open received the same complete path; staged test-copy source still matched the owned hash. |
| `0x0052f2df` | `0x004ef2df` | Copy destination was `ReplayData/__vcr.tmp`. |
| `0x0052f0d7` | `0x004ef0d7` | Reader entry received stream `0x027e0714`. |
| `0x00527010` | `0x004e7010` | Gate used the same stream. Vtable `0x0066e434`, backend `0x035de6e8`, stream mode `[+0x14]=1`, desired `[+0x54]=45`; backend `[+0x14]=45` before seek, `[+0x58]=1`. |
| `0x00527014` | `0x004e7014` | Immediately after virtual `+0x2c` seek, `EAX=1` and backend `[+0x14]=45`. |
| `0x00527041` | `0x004e7041` | First virtual `+0x1c` read returned `EAX=4`; four bytes at `ESP+8` were `49 52 53 52` (`IRSR`), backend position 49. |
| `0x00527051` | `0x004e7051` | Second `+0x1c` read returned `EAX=4`; four bytes at `ESP+0x14` were `66 66 86 3f` (little-endian f32 about 1.05), backend position 53; `[EDI+0x2c2474]=0`. |

The two four-byte buffers were interpreted only after their respective returned count was exactly 4. This matters because `0x0052701a–0x00527038` initializes stack locals before the reads. The observed eight bytes equal gzip-decoded owned Imola bytes at offsets 45–53. Backend position was already 45 before the seek, so this run proves a successful seek call and successful reads at the expected logical positions, not that the seek had to move the cursor. The live backend `+0x58=1` selects the direct-file arm in the bounded PE inspection; the low-level file seek itself was not broken on.

At `0x00527051`, selector 0 makes the `jne 0x005270ad` branch after `cmp [edi+0x2c2474],1`; that is the alternate `IRSR`/version comparison described by the static gate inspection. **The gate's return value and reader continuation were not captured.** The matching bytes therefore resolve the seek/read/header-input edge, but do not prove gate acceptance, parsed car entries, frame/index location, time advance, original-file playback or visual fidelity. The port still rejects owned original `.Vcr` interchange before playback.

## Budget, restoration and raw evidence

The one launch reached the selected screenshot at 57.45 s, received independent approval at 84.70 s, clicked PLAY at 85.36 s, hit all eight breakpoints by 87.94 s and completed cleanup at 88.46 s. It used three root screenshots; the 240 s total, 225 s trace, 20 MiB transcript, 100 MiB bundle and five-screenshot limits were not reached. No retry occurred.

The controller terminated only the exact game PID, restored the pre-existing writable-copy Imola fixture and profile, and verified all nine pinned test-copy hashes and metadata, ReplayData mode `0555` and mtime, and no owned GTR2 process/window. The named runtime lock was released. An independent postcheck reproduced these results. The private raw bundle is `../open-gtr2-evidence/an2_vcr_live_gate_readback_20261230.GQ0ljz/`; its 76-file `RUN_SHA256SUMS` SHA-256 is `2d5be9a2cac5556d0cf64a3284f8de6dafa67da8eabf109a0ecb620f072de451`, and every listed file verified. The supplemental independent `POSTCHECK.json` SHA-256 is `ebe79b536ca8e2855bc80920e6e3cdda7f67b7c3108cefb53a2bd68c18f3d641` and is outside the sealed run manifest. No proprietary replay bytes are tracked.

**Next discriminator:** one bounded gate-return or reader-continuation observation on this known selected stream, followed by the first two `.TRK`/`.AIW` string reads only if the gate accepts. Do not repeat blind frame scans or add a port reader branch from this header result alone.
