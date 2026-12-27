# AO5 Brno start-light material stage readback — 2026-12-27

## Question

Do Brno's separate `STLITE` and `PTLIT` GMT materials describe automatic texture
animation, or state-selected pictures that need the race signal path?

## Sources and method

- Read-only owned archive: `../isimotor/GTR2Steam/GameData/Locations/Brno/Brno.gtr`,
  SHA-256 `d2a40c37fbbb767aca74d58982ff5fb1c8f32eed5f7c9370f1bfeb03b586f094`.
- Listed the four members with the local `GMOTORMAS10` reader, then parsed their material
  tails in memory following the bounds and cursor walk in `game/gmt.c:read_materials()`.
  No archive member was extracted to disk; no game bytes were copied into the repository.
- Cross-checked the instance names and asset links against the owned `3Brno.trk` lines
  3652–3680 and the animation-mode description in `docs/specs/spec_circuits.md` §11.0.

## Results

All four member parses ended exactly at the file boundary:

| Member | Material | Stages | Per-stage readback |
|---|---|---:|---|
| `STLITE.GMT` | `STLITA` | 3 | texture `stlit.tga`; `frames=5`; sequence `[0,0,1,2,3,3,4]`; animation type `6`; rate `0.2`; stage type/op `1/3` |
| `PTLIT01.GMT` | `PTLITA` | 3 | texture `ptlit.tga`; `frames=5`; sequence `[1,1,2,2,3,3,4]`; animation type `6`; rate `0.2`; stage type/op `1/3` |
| `PTLIT02.GMT` | `PTLITA` | 3 | same as `PTLIT01.GMT` |
| `OBJ_STARTLIGHTS.GMT` | `OBJ_STARTLIGHTS` | 1 | texture `OBJ_STARTLIGHTS.DDS`; `frames=1`; no sequence or animation parameters; stage type/op `1/3` |

The existing animation spec defines low animation type 6 as a no-step mode and lists
lights as examples set by code. So the three STLITE/PTLIT records are not expected to
advance under the port's generic animation tick. Their sequence has seven entries even
though `frames=5`; the exact state-to-picture mapping is not inferred from those numbers
alone.

## Port path and limits

The Brno scene instance names are `STLITE`, `OBJ_STARTLIGHTS`, `PTLIT01`, and `PTLIT02`.
The port derives state-controlled signal kind from the instance name, but currently
recognizes only `STARTLIGHT`/`STARTGLOW` and `PITLIGHTOUT`/`PITGLOWOUT`. Its generic
material animation path advances only low animation kinds 1–4. Together with the type-6
readback, this makes a concrete candidate that Brno's separate start-light assets remain
at their loaded picture in the port. No runtime screenshot or frame-by-frame original
comparison was collected here, so this is a source/content gap candidate, not yet a
visual parity verdict.

Next discriminator: observe the original and port on Brno during the red countdown and
green transition, and read back which picture each instance displays. Implement instance
or state mapping only after those observations establish the state-to-picture contract.
