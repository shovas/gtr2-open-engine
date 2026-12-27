# AO5 Brno start-light material stage readback — 2026-12-27

## Question

What can the port establish about Brno start-light material records, and which
parser path is authoritative for GTR2 2.10 GMTs?

## Sources and method

- Read-only owned archive: `../isimotor/GTR2Steam/GameData/Locations/Brno/Brno.gtr`,
  SHA-256 `d2a40c37fbbb767aca74d58982ff5fb1c8f32eed5f7c9370f1bfeb03b586f094`.
- Listed the four members with the local `GMOTORMAS10` reader, then parsed their material
  tails in memory following the bounds and cursor walk in `game/gmt.c:read_materials()`.
  No archive member was extracted to disk; no game bytes were copied into the repository.
- Cross-checked the instance names and asset links against the owned `3Brno.trk` lines
  3652–3680 and the animation-mode description in `docs/specs/spec_circuits.md` §11.0.

## Initial legacy-reader output (retracted as GTR2 behavior evidence)

All four member walks ended exactly at the file boundary:

| Member | Material | Stages | Per-stage readback |
|---|---|---:|---|
| `STLITE.GMT` | `STLITA` | 3 | texture `stlit.tga`; `frames=5`; sequence `[0,0,1,2,3,3,4]`; animation type `6`; rate `0.2`; stage type/op `1/3` |
| `PTLIT01.GMT` | `PTLITA` | 3 | texture `ptlit.tga`; `frames=5`; sequence `[1,1,2,2,3,3,4]`; animation type `6`; rate `0.2`; stage type/op `1/3` |
| `PTLIT02.GMT` | `PTLITA` | 3 | same as `PTLIT01.GMT` |
| `OBJ_STARTLIGHTS.GMT` | `OBJ_STARTLIGHTS` | 1 | texture `OBJ_STARTLIGHTS.DDS`; `frames=1`; no sequence or animation parameters; stage type/op `1/3` |

**Correction after source-dispatch review:** the method above followed the legacy
`game/gmt.c:read_materials()` walker. `parse_any()` dispatches files with the GTR2
2.10 signature to `parse_gtr2_plain()` and `gmt2_read_materials()`, not that legacy
reader. The table is retained as the output of the first walk only; its stage counts,
animation-kind-6 values, sequences, and no-step conclusion are not established for
Brno's GTR2 2.10 files. Do not use them to explain runtime behavior or change code.

## Port path and limits

The Brno scene instance names are `STLITE`, `OBJ_STARTLIGHTS`, `PTLIT01`, and `PTLIT02`.
The port derives a state-controlled signal kind from the SCN instance name; its current
`signal_kind()` recognizes `STARTLIGHT`/`STARTGLOW` and `PITLIGHTOUT`/`PITGLOWOUT`,
not Brno's four names. The GTR2 2.10 parser records material stages but does not populate
the legacy animation-kind/sequence fields. This identifies a port routing difference to
investigate, but does not establish the original GTR2 signal contract or which picture is
rendered.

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
the instance name `STLITE` from this file would not establish a missing asset. These are
the current port-side GTR2 parser readbacks. The survey does not associate each material
row with an SCN instance or source GMT, and it does not report legacy animation-sequence
fields or which picture is drawn during countdown/green. No screenshot was captured and
no original-side transition was matched. Treat the loaded stage rows and source mapping
as separate open questions, not as a visual defect finding.

The follow-up documented `tracksurvey=Brno` run resolved the file-selection part. It
matched `3Brno.gdb` and `4Brno.gdb`; in both, `STLITE`, `OBJ_STARTLIGHTS`, `PTLIT01`,
and `PTLIT02` are drawn in the survey's P/Q/W/R session set and their mesh files are
loaded from the expected Brno archive members (`stlite.gmt`, `obj_startlights.gmt`,
`ptlit01.gmt`, `ptlit02.gmt`). This rules out a missing SCN mesh or archive member in
the port. It still does not tie each material census row to a specific instance/GMT. The GTR2-specific runtime parser reports one stage for these rows; the legacy-reader
table above is not a valid reference for explaining that result, and `gmtsurvey` per-stage
`type` values are not the legacy walk's animation-kind field. The raw track survey files
are preserved at `../open-gtr2-evidence/ao5_brno_trackscan_20261227/`:

- `3Brno.txt` SHA-256 `71d3ee12c146f2a0f9d122aa56dd131354ee8fe5d1c8a1cbc849a6762d8b6287`
- `4Brno.txt` SHA-256 `d1aee7804a735a8dee0451baee94364c0bcf683e0878056194b472d11b7aaf2a`
- `tracksurvey.txt` SHA-256 `717ffa64306464b11b33a84a60889672d335d115d2991c7e7c64a0f009ee1a5e`

Raw output is preserved outside the shared scratch mount at
`../open-gtr2-evidence/ao5_brno_port_run_20261227/`:

- `gmtsurvey.txt` SHA-256 `acfb62531bbacf9cce237edac69642a600bdfcaaeaf28b808aa60cb31d5c292e`
- `runner.stdout` SHA-256 `a0fdd6622fb93812adec72017818f86443e9d5aa43856b92af2f3b875dd52ddb`

Next discriminator: re-read the Brno members with the GTR2 2.10 material layout and
correlate runtime census rows to loaded GMTs. Then capture the original and port during
red countdown and green. The original race-menu route is currently failing under the
Wine automation path; do not infer the state-to-picture contract or alter frame semantics.

## Targeted source-instance survey added (2026-12-27)

`gmt_survey_instance_materials()` now writes `I`/`J` rows for only `STLITE`,
`OBJ_STARTLIGHTS`, `PTLIT01`, and `PTLIT02` from the parsed `GmtMesh` at the scene load
boundary. The rows include scene instance, `MeshFile`, material name, active level, stage
count/shader, and each active GTR2 2.10 stage's texture, flags, mip count, type, and op. This
joins the parser census to the actual source GMT without changing material interpretation or
rendering. The source compiled in the Linux-hosted Windows release build. A bounded Brno runtime survey then
ran under the existing Wine prefix on NVIDIA GTX 1060 / Vulkan 1.4.312 / driver 580.196.11. It
reached a standing-start race with four AI and passed session clock 26 s before the 100 s harness
timeout (`rc=124`; race still running). The four `I`/`J` pairs in the output map STLITE →
STLITE.gmt/STLITA, OBJ_STARTLIGHTS → OBJ_STARTLIGHTS.gmt/OBJ_STARTLIGHTS, and PTLIT01/PTLIT02 →
their respective GMTs/PTLITA. Each light GMT parses as one active stage through GTR2 2.10; STLITE
uses `stlit.tga`, while both PTLIT instances use `ptlit.tga`. OBJ_STARTLIGHTS uses
`OBJ_STARTLIGHTS.DDS`. Its stage metadata matches the existing runtime census and is no longer
ambiguous by source file. Raw output is durable at
`../open-gtr2-evidence/ao5_brno_material_context_20261227/`: `gmtsurvey.txt` SHA-256
`39b1850a09cff2898e2b67aba46df219d6cc0455a608ea9625c63822191590e4`, `runner.stdout` SHA-256
`fbc66a33eb8a17eb788a04ec2f8d971263d79e2965f021b6a706fc8227f527f5`. Original red/green capture
and state-to-picture parity remain open.


## Port race-view capture (2026-12-27)

A second bounded Brno run recorded the X11 display at 5 fps for 45 s while the game harness ran
for up to 100 s. The capture includes the main menu, Race monitor, grid view, and cockpit view.
Across the visible grid interval the overhead start-light panel does not show an identifiable
red-to-green transition; the image alone does not establish its simulated state. The runner log
reports `track anim: 0 animated batches, 0 clocks` and no lit signal lamps (`lamps 0 (0 lit; caution
0, pit entry 1)`), which is consistent with the four instance names not entering the port's known
state-controlled signal path. This is a port-side observation only, not evidence of original GTR2
behavior. No mapping or animation change is justified from this capture.

Durable files under `../open-gtr2-evidence/ao5_brno_material_context_20261227/`:

- `port_capture.mp4` SHA-256 `978ed16f35e5914cafa87118a2700969afc9dc18290fd5bbbf17db92b70d0fb5`
- `runner_capture.stdout` SHA-256 `0becd9e07ff533e7672fbfe6e55dcc2aa31b639b63b2bec679122e66ca4bf2ab`
- `port_contact_sheet.png` SHA-256 `23c513af24bbb3edca66b02b29b8b976abbb34ca6fe78c35cddf037acb86452d`

The harness ended at its 100 s timeout (`rc=124`) with the race still running. GPU selection was
NVIDIA GTX 1060 / Vulkan 1.4.312 / driver 580.196.11. Original red-countdown/green comparison
remains gated on the unresolved original menu activation route.
