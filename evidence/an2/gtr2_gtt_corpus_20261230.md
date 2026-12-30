# GTR2 Time Trial ghost corpus, read-only envelope audit (2026-12-30)

Card 53 examined the 29 shipped `.GTT` files in the owned original install's
`TimeTrial/` tree. It read each file without copying game bytes into the repo,
validated the complete gzip stream (including checksum and EOF), capped each
expanded file at 64 MiB, and inspected only bounded header fields. All 29 passed.
This is offline structure, not ghost motion, Time Trial runtime, or port support.

## Method and source boundary

A Python 3 read-only walk over `../isimotor/GTR2Steam/TimeTrial/**/*.GTT`
used `zlib.decompressobj(16+MAX_WBITS)`, checked `eof` and no trailing data,
and recorded compressed/decoded size and compressed SHA-256. The decoded
prefix was checked at fixed offsets 45..52; the two immediately following
little-endian u32 lengths were range-checked and their strings checked for
`.TRK`/`.AIW` suffixes. No decoded payload, ghost trajectory, or proprietary
file was stored. The observed maximal decoded size was 176,557 bytes.

Every file has `GTTF` at decoded offset 45 and IEEE754 f32 1.0 at 49.
The first path length is at 53, the `.TRK` basename begins at 57, and the
second length and `.AIW` basename follow. The two lengths match in all 29.
The path-length values range 8..18 and reflect differing track basenames.
The common 45-byte prelude and two length-prefixed track paths resemble the
owned `.Vcr` envelope, but `.Vcr` uses `IRSR`/1.05 at 45/49; the `GTTF` body
has not been parsed. It would be unsound to pass these files to the `.Vcr`
reader on the shared prefix alone. See `knowledge/topics/gtr2-replay.md` and
`evidence/an2/gtr2_vcr_header_map_20261229.md` for that format's scope.

The installed `UIData/gtr2ui.mnu:6142-6150` routes
`APP_BUTTON_GAMEMODESELECT_TIMETRIAL` to `SUMMARY_GHOST`. That page begins
at line 12953 and defines `SKIP OUTLAP`, `VISIBLE RACELINE`, `PERSISTENT`,
and `CONTINUE` to `MONITORPAGE` (lines 12990-13139). The port's
`game/apps_input.c`, `game/apps.c`, and `game/nav.h` contain no Time Trial
selector/session route. These UI definitions establish offered controls, not
runtime semantics or `.GTT` playback.

## Per-file reproducibility record

| Relative original-install path | Compressed B | Decoded B | SHA-256 of compressed file | Track-path length |
|---|---:|---:|---|---:|
| `TimeTrial/Anderstorp/Henrik Roos - 0_45_297_AndS_550.GTT` | 49540 | 64263 | `0110d50e05af1822c4c4479ff044e7d101707b4d19695f0ed16d45ec20bdaf2a` | 15 |
| `TimeTrial/Anderstorp/Henrik Roos - 1_23_404_And_550.GTT` | 85472 | 111747 | `d627af035bafb1f9bc2b86953b041fcc5781794c427eb28b9082b426730895c9` | 15 |
| `TimeTrial/Barcelona/Henrik Roos - 1_05_517_BaNa_550.GTT` | 70073 | 92461 | `434bfb6ca299f6b92e9b03220c4705a7878674c5726cc5435e6b667202c5cabd` | 14 |
| `TimeTrial/Barcelona/Henrik Roos - 1_35_320_Barc_550.GTT` | 82851 | 109699 | `94575bd5f1e45b14fb05dd00ecb45a0338c3487f04bb916d1a3485fe06736351` | 14 |
| `TimeTrial/Brno/Henrik Roos - 1_51_512_br04_550.GTT` | 96248 | 126699 | `84406eeb1ce98e3249297edc9ba1b7022c113343b143a32af9d2f4d2841ffe34` | 9 |
| `TimeTrial/Donington/Henrik Roos - 1_02_384_DoNa_550.GTT` | 64451 | 84937 | `68193a36fe7ad9f21b13738b7a1d8340adb6313ba4f7ddbcd2cead757cb137fd` | 14 |
| `TimeTrial/Donington/Henrik Roos - 1_24_518_do04_550.GTT` | 84747 | 110404 | `646f5a8b00865ce47030a4cc963191e4ec8ff219b4fe9a9a3e3bd980941a30ef` | 14 |
| `TimeTrial/Dubai/Henrik Roos - 0_56_512_DuCl_550.GTT` | 61508 | 80537 | `3141abb7eabc6a92a5f869746750203b85aa5082cfd90741aa3a808d3e85a6e6` | 10 |
| `TimeTrial/Dubai/Henrik Roos - 1_17_822_DuNa_550.GTT` | 81120 | 105638 | `92df062ebcd76034ad2ee27e9c6f8a1811a2ac9c6070a3e7db1239457804f946` | 10 |
| `TimeTrial/Dubai/Henrik Roos - 1_31_100_DuIn_550.GTT` | 96058 | 125882 | `858765f8fa1c12e41ec5b997b7d23b6d62f8c667923bb2345c586dc2b85b4d43` | 10 |
| `TimeTrial/Dubai/Henrik Roos - 1_52_235_DuGP_550.GTT` | 116767 | 153695 | `2d8b9bac76400c57df4f071dcf59d0fcbe5e47b8f8da7bcc70f2467724d541ab` | 10 |
| `TimeTrial/Enna/Henrik Roos - 1_29_611_Enna_550.GTT` | 88448 | 115194 | `5e77dc692889116c30a6ae5723562bb918b6e1ccabe0a601a2f740f77c064d1a` | 9 |
| `TimeTrial/Estoril/Henrik Roos - 1_33_945_Est_550.GTT` | 98034 | 128127 | `45daa4169f9c83d9f874ddf7ed3109223eb5e8e44b5863219b80afdae59285d9` | 12 |
| `TimeTrial/Hockenheim/Henrik Roos - 0_58_744_HoSh_550.GTT` | 62453 | 80990 | `50e8260ddf2483c2264da0bc1a05bcb84234551643b49b7c3b9b1fc245c88425` | 16 |
| `TimeTrial/Hockenheim/Henrik Roos - 1_21_040_HoNa_550.GTT` | 86549 | 112508 | `d1e5477006e0d6ef6f479edb4ff463fe6c0616c3e0cf3af4120bbd3613370d34` | 16 |
| `TimeTrial/Hockenheim/Henrik Roos - 1_34_365_HoGP_550.GTT` | 98570 | 129086 | `d0cebdf1f228718e11c1132b1ef0c5c297a458d622a84cb092656da9e58b537d` | 16 |
| `TimeTrial/Imola/Henrik Roos - 1_42_146_Imola_550.GTT` | 105900 | 138972 | `993a471ec14ed1523d1321e70d8356363f1f7365588d7dc0b988d79531c71691` | 9 |
| `TimeTrial/Magny-Cours/Henrik Roos - 0_52_262_MaNa_550.GTT` | 54840 | 71410 | `d2d1ccfee40d769b9e0f71878709068753b6cacd387bf93cfda4903d0a52b446` | 11 |
| `TimeTrial/Magny-Cours/Henrik Roos - 1_31_101_MagGP_550.GTT` | 95584 | 125084 | `7d838f0b9056743f497db11ee7f09276c695e399985ecc9afbd9c695dee3ff44` | 10 |
| `TimeTrial/Monza/Henrik Roos - 0_49_291_MoJu_550.GTT` | 45081 | 59716 | `10798d809462299db43e36e8f1ca52a8256cb25ba5cc7b74fab09ad4148b29e0` | 11 |
| `TimeTrial/Monza/Henrik Roos - 1_41_375_MoGP_550.GTT` | 101946 | 135971 | `fa758f35a781c8f49b20ad163b562163cdad4432c96e3a6bb92dc58816bcb3ae` | 10 |
| `TimeTrial/Oschersleben/Henrik Roos - 0_57_454_OscB_550.GTT` | 62459 | 81009 | `489bfda48254132f34a9834b2ce4bfe874dfbe8c032994af54a43e4929ac1f04` | 18 |
| `TimeTrial/Oschersleben/Henrik Roos - 1_21_411_Oscher_550.GTT` | 76833 | 100000 | `8bc9e98b9fffc0a5cb58284dd0ce57f2a9c8e786a753ef1a72d060af37a444bb` | 17 |
| `TimeTrial/Spa/Henrik Roos - 2_07_117_Spa03_550.GTT` | 129713 | 172729 | `4182bdea9ea1eefc322d6f0bc41843ad5b88a9d9cab3e3f5fe690716b069acd7` | 8 |
| `TimeTrial/Spa/Henrik Roos - 2_10_445_Spa04_550.GTT` | 133300 | 176557 | `51c0bcc15bc4f8284ae7d64ecd47da0478662cb56891d6dc0aabd7fac2ae253b` | 8 |
| `TimeTrial/Valencia/Henrik Roos - 1_08_569_VaNa_550.GTT` | 69856 | 90471 | `44500e770b06d54779dbfdf08a5ad5f0f3f7aa976a14b65d012afaf65eabc519` | 15 |
| `TimeTrial/Valencia/Henrik Roos - 1_28_395_VaGP_550.GTT` | 86415 | 111099 | `ce9729788f3e35b5be887c7b04fe1cd9f1478581580559ca6c9d4f5075a78734` | 15 |
| `TimeTrial/Valencia/Henrik Roos - 1_46_487_VaLo_550.GTT` | 112151 | 144975 | `a278392bd9f516754fb19706095b9a3e5aea6152204d70f63e688d1c912db154` | 15 |
| `TimeTrial/Zhuhai/Henrik Roos - 1_27_841_Zuh_550.GTT` | 90213 | 119026 | `50d1ff94eb3b5ca632ba4807e7d44bd1ea19911d2e99da9697a1d701e46acf2f` | 11 |

## Decision and next edge

The ghost format is a distinct `GTTF`/1.0 envelope. The next bounded edge is
an **offline original loader/port crosswalk**: identify the original
`SUMMARY_GHOST` Continue action's selected Time Trial session value and the
`GTTF` loader's next field/read boundary, then compare the port's
session/result consumers. Only after those facts should a distinct Time Trial
mode and ghost importer be designed. Keep player journey capability partial;
no Time Trial game code changed in this card.
