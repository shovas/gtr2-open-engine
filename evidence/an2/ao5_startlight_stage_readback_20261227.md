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
material animation path advances only low animation kinds 1–4. These remain candidate
reasons for a mismatch, not a visual parity verdict.

## Port runtime survey (tested 2026-12-27)

Ran the port on Brno with the Viper 03004, `race`, `drive`, and `gmtsurvey`, under the
existing Wine prefix and the runtime lock. The run loaded `3Brno.gdb` / `3Brno.trk`,
started a standing-start race with four AI, presented its first frame, and advanced to
the 31 s session clock. The process was stopped by the 90 s harness timeout while the
race continued (`rc=124`); this is not a race-start failure. The selected renderer was
NVIDIA GeForce GTX 1060, Vulkan 1.4.312, NVIDIA driver 580.196.11.

The port survey contains two `STLITA` material rows, each one stage with `stlit.tga`,
type 7; two `PTLITA` rows, each one stage with `ptlit.tga`, type 7; and two
`OBJ_STARTLIGHTS` rows, each one type-1 stage from `OBJ_STARTLIGHTS.DDS`. Correction to
the first pass: `gmtsurvey` reports material names, not SCN instance names, so absence of
the instance name `STLITE` from this file would not establish a missing asset. The
runtime material records differ from the offline Brno archive readback above (three-stage
type-6 `STLITA` and `PTLITA` records). The survey does not associate each material row
with an SCN instance or source GMT, nor establish which picture is drawn during
countdown/green. No screenshot was captured and no original-side transition was matched.
Treat this as a runtime stage/source mapping discrepancy to resolve, not proof of a
visible defect.

Raw output is preserved outside the shared scratch mount at
`../open-gtr2-evidence/ao5_brno_port_run_20261227/`:

- `gmtsurvey.txt` SHA-256 `acfb62531bbacf9cce237edac69642a600bdfcaaeaf28b808aa60cb31d5c292e`
- `runner.stdout` SHA-256 `a0fdd6622fb93812adec72017818f86443e9d5aa43856b92af2f3b875dd52ddb`

Next discriminator: determine which Brno GMT filenames and instance/material bindings
the port actually selects for the start-light instances, then capture both engines during
red countdown and green. Do not add aliases or alter frame semantics until that mapping
and state-to-picture contract are observed.
