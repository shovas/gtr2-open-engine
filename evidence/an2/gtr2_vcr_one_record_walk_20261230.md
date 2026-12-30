# Bounded first replay record walk in two owned files (2026-12-30)

This read-only check applies the original element skip formula documented at `evidence/an2/gtr2_vcr_first_element_discriminator_20261230.md` to exactly one record in each of two owned, gzip-decoded `.Vcr` files. Source hashes were checked before decompression: Imola `551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3`, Monza HOT LAP `2e433a677ea6c4c8e151a45c988f41e18a2fa529034efcc9b5faeb71eb88e5a1`. The original files were not modified or copied into the repository. No game, debugger, build, port edit or offset scan was run.

At the source-backed first record position E+13, read a four-byte f32-like word and two-byte unsigned element count. Starting E+19, for exactly that count, read a four-byte little-endian control word and compute `skip = ((word >> 8) & 0x3ff) + extra`, where `extra=1` only if `(word & 0xe0000000)==0x20000000` and `(word & 0x00fc0000)==0`; otherwise `extra=0`. Advance by `4+skip`, rejecting any short read or offset past the decoded file. Read only the next six bytes at the resulting position. This models successful original counted reads and relative seeks; their returns were not observed for these full records.

| File | E | First header at E+13 | Declared elements | Computed next record | Next six-byte interpretation |
| --- | ---: | --- | ---: | ---: | --- |
| Imola | 579 | f32 17.018168, u16 2 | 2 | 660 (E+81) | f32 30.406725, u16 3 |
| Monza HOT LAP | 1091 | f32 20.385471, u16 16 | 16 | 1430 (E+339) | f32 20.407656, u16 18 |

All 18 control reads and skips stayed within the decompressed files. Exact per-element arithmetic:

| File | Element | Control position | Word | Skip | Next position |
| --- | ---: | ---: | --- | ---: | ---: |
| Imola | 0 | 598 | `0x21003468` | 53 | 655 |
| Imola | 1 | 655 | `0xc1140168` | 1 | 660 |
| Monza HOT LAP | 0 | 1110 | `0xce1c1001` | 16 | 1130 |
| Monza HOT LAP | 1 | 1130 | `0xce1c1001` | 16 | 1150 |
| Monza HOT LAP | 2 | 1150 | `0xce1c1001` | 16 | 1170 |
| Monza HOT LAP | 3 | 1170 | `0xce181001` | 16 | 1190 |
| Monza HOT LAP | 4 | 1190 | `0xce1c1001` | 16 | 1210 |
| Monza HOT LAP | 5 | 1210 | `0xce1c1001` | 16 | 1230 |
| Monza HOT LAP | 6 | 1230 | `0xce1c1001` | 16 | 1250 |
| Monza HOT LAP | 7 | 1250 | `0xce181001` | 16 | 1270 |
| Monza HOT LAP | 8 | 1270 | `0xce1c1001` | 16 | 1290 |
| Monza HOT LAP | 9 | 1290 | `0xce1c1001` | 16 | 1310 |
| Monza HOT LAP | 10 | 1310 | `0xce1c1001` | 16 | 1330 |
| Monza HOT LAP | 11 | 1330 | `0xce181001` | 16 | 1350 |
| Monza HOT LAP | 12 | 1350 | `0xce1c1001` | 16 | 1370 |
| Monza HOT LAP | 13 | 1370 | `0xce1c1001` | 16 | 1390 |
| Monza HOT LAP | 14 | 1390 | `0xce1c1001` | 16 | 1410 |
| Monza HOT LAP | 15 | 1410 | `0xce181001` | 16 | 1430 |

The successor headers at both predicted boundaries are in bounds, have finite positive f32 values and small positive u16 counts. Monza's next f32 is about 0.022 s later; Imola's is about 13.389 s later. These are structural observations, not proof that either field is simulation time or that all replay records will walk to file end. No car pose, playback clock, original gate return or port interchange was verified. This pass stops at the second header in each file as planned.

**Decision:** the first complete record boundary now has a two-file source-backed structural check. Before a port reader branch, independently validate more than one record and the end/count relation within a separate bounded budget, and identify which entry-tail fields the port needs to construct cars. Avoid a listing-only parser that suggests playback support when frames cannot yet be decoded.
