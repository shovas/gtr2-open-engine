# AN2 original GTR2 replay interchange: bounded first result (2026-12-29)

## Scope and sources

This pass tested whether the existing port replay reader can open an owned GTR2
`.Vcr` file. It used the current `game/replay_file.c` reader, the RF1 replay
format description in `docs/specs/spec_replay.md` §4, and the earlier
port-produced replay result in `evidence/an2_replaytest_20261221.md`. That
earlier result demonstrates port write/read only; it does not establish
original-to-port interchange.

The source files were read from the owned, read-only `../isimotor/GTR2Steam/ReplayData/`
tree. A copy of `Imola.Vcr` was placed in a writable, ignored port run directory;
the source tree was not modified. No replay bytes or game assets are tracked here.
The second chosen file, `Monza HOT LAP.Vcr`, was inspected read-only. Its runtime
launch was skipped after the same structural header mismatch was observed in both
files. The external bundle at
`../open-gtr2-evidence/an2_original_vcr_interchange_20261229/` contains the
Imola run log, stdout, autotest words, run path and SHA-256 manifest. The source
file hashes are:

| Source file | SHA-256 | Compressed bytes |
|---|---|---:|
| `Imola.Vcr` | `551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3` | 26,484 |
| `Monza HOT LAP.Vcr` | `2e433a677ea6c4c8e151a45c988f41e18a2fa529034efcc9b5faeb71eb88e5a1` | 468,324 |

## Structural discriminator

Read-only gzip decompression found the 45-byte engine line, `IRSR` at
decompressed offset 45, and IEEE f32 version 1.05 at offset 49 in both files.
The reader's initial magic/version check therefore matches. The next fields
diverge from the inherited RF1 header assumption:

| File | First length/string | Second length/string | Third word interpreted as length |
|---|---|---|---:|
| Imola | offset 53, 9 bytes, track `.TRK` name | offset 66, 9 bytes, track `.AIW` name | offset 79: `0xa0000101` = 2,684,354,817 |
| Monza HOT LAP | offset 53, 10 bytes, track `.TRK` name | offset 67, 10 bytes, track `.AIW` name | offset 81: `0xc0000601` = 3,221,227,009 |

`read_header()` in `game/replay_file.c` reads four length-prefixed strings as
`rfm`, `season`, `scn`, `aiw`. Its third `rd_str()` sees the large word above,
sets `r->bad` at the `n > 4096` guard, and the file description is rejected.
The first two original strings being track/AIW names also show that simply
relaxing the length limit would not produce correct field meanings. This
observes a header-layout mismatch; it does not establish the complete GTR2
header schema or its frame encoding.

## One port run

After `scripts/check_limits.sh` passed with 8.6 GiB free on the shared scratch
mount (state root 32.1 GiB, above its soft review threshold), one sequential
run used `scripts/runtime_with_lock.sh` and `timeout 150 xvfb-run -a` with the
existing Wine prefix and GTR2 writable test copy. `autotest.txt` contained
`log nopad` and `studiotest`. The port reached its menu and presented a frame
on NVIDIA GeForce GTX 1060 / Vulkan 1.4.312 / driver 580.196.11. The relevant
log sequence was:

```text
studiotest: the first file of ReplayDir in the studio
nav: no page "REPLAY MINIMIZED"
replaytest: 1 replay files
Not a replay file of this version
replaytest: file not loaded
```

The existing studio test route also assumes an RF1 `REPLAY MINIMIZED` page
that the loaded GTR2 menu does not provide. The file was nevertheless listed
and its description rejected by the reader. The runner reached its 150 s
bound (`rc=124`); the runtime lock was removed. No replay loaded, no replay
clock advanced, and no car pose was observed. The UI-page issue and the
header rejection are separate boundaries. The generic version error is not
evidence of a version-number mismatch.

## Verdict and next discriminator

Original GTR2 `.Vcr` interchange is **unverified and currently fails** for
the selected file. The two owned headers indicate a format family different
from the port's four-string RF1 reader; this exceeds the card's one minimal
verified fix. No reader, playback or physics code was changed, and an
identical second runtime run would not test a new condition.

The smallest next task is a bounded, read-only GTR2 replay-header map across
the two samples, with field boundaries and car-entry/frame-count positions
corroborated by more than one file. Only after that map is supported should a
GTR2-specific reader branch and GTR2 replay-page route be planned, then tested
on the same two files for load, advancing replay time and posed cars. Structural
playback would still not establish visual fidelity to the original renderer.
