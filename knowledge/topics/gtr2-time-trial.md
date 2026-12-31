# GTR2 Time Trial and shipped ghost files

Status: original menu and offline corpus observed; port player journey missing (2026-12-30).
Use this topic before changing Time Trial menu activation, session kind, ghost import,
results, or career state. Full per-file hashes and method are in
`evidence/an2/gtr2_gtt_corpus_20261230.md`.

## Sources and observations

- Original installed UI `../isimotor/GTR2Steam/UIData/gtr2ui.mnu:6142-6150`
  routes `APP_BUTTON_GAMEMODESELECT_TIMETRIAL` to `SUMMARY_GHOST`.
  The page at `:12953-13130` offers skip outlap, visible raceline,
  persistent ghost, and Continue to `MONITORPAGE`. This describes UI intent,
  not the actual session or ghost behavior.
- The owned original install contains 29 `TimeTrial/**/*.GTT` files. All 29
  are complete gzip streams. Decoded header offset 45 is `GTTF`, with f32
  version 1.0 at 49. A u32 at 53 gives a `.TRK` basename starting at 57;
  the next u32 and `.AIW` basename follow. Both lengths match per file,
  across values 8..18. Largest decoded file in this corpus is 176,557 bytes.
  See the evidence table for SHA-256, sizes and per-file lengths.
- `game/apps_input.c`, `game/apps.c`, `game/nav.h` have no distinct Time
  Trial selector/session route. Mission capability 10 remains partial for
  Time Trial. Inherited rFactor session behavior does not establish GTR2
  Time Trial semantics.

## Relationship to replay

The 45-byte prelude and first two length-prefixed track paths resemble the
original `.Vcr` envelope. `.Vcr` instead has `IRSR` and version 1.05 at
those offsets. The `GTTF` body and playback semantics are unknown. Do not
route `.GTT` to the `.Vcr` reader based on the shared prefix. See
`knowledge/topics/gtr2-replay.md` for the replay evidence and its distinct
open questions.

The bounded owned-PE selector-1 check now establishes that `0x00527051–0x0052705d` compares `GTTF`/1.0, and caller `0x0052be49` requests two path strings then one byte. Two owned files place that byte at decoded offsets 91 and 77. The selector producer and byte semantics remain unknown (`evidence/an2/gtr2_gtt_loader_edge_20261230.md`; cumulative addresses in `knowledge/topics/gtr2-binary-reverse.md`).

A further bounded static trace found a setter at original PE `0x00526ff0` and two writes of selector 1 from `0x0052e980` through member pointers `+0x18/+0x1c`. One direct incoming reader call at `0x0052f0d7` uses its owner's `+0x6f4` stream. Object aliasing and the visible UI route remain unproved; a third setter caller was not followed (`evidence/an2/gtr2_gtt_selector_producer_20261230.md`).

The bounded alias follow-up confirmed only selector-1 child pointers through parent `+0x18/+0x1c` and a reader owner in `ESI`; the third setter site writes selector 2. No object identity or UI link was established (`evidence/an2/gtr2_gtt_reader_alias_20261230.md`).

## Next discriminator

Prepare a guarded original `SUMMARY_GHOST` to session observation and any `.GTT` file access before extending static alias tracing. Then establish the object identity and following `GTTF` body/ghost lifecycle contract; crosswalk the port's session/result consumers only after those links are evidenced. A navigable page alone is not a playable
Time Trial journey. Treat any original-binary disassembly as read-only and
record addresses, offsets, methods and conclusions cumulatively in
`knowledge/topics/gtr2-binary-reverse.md`.
