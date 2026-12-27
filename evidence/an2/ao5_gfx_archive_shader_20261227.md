# AO5 GTR2 core shader archive evidence — 2026-12-27

## Question

The earlier AO5 review searched for loose GFX/HLSL/VSH/PSH files and found none.
This read-only follow-up checks the owned install's root `gfx.gtr` archive for
the exact shader definitions named by the Porsche 03064 cockpit glass material.

## Method

- Read `../isimotor/GTR2Steam/gfx.gtr` without modifying it.
- Parsed its `GMOTORMAS10` type-0 directory using the repository's documented
  layout: count at `+16`, directory at `+24`, 0x100-byte records, data area
  immediately after the records. Decompressed selected members in memory only.
- Matched shader names and file references in the GFX descriptor to archive
  members. Inspected the corresponding text shader assets for behavior; no
  game code, shader source, or binary asset was copied into the repository.

## Findings

The archive has 100 members. Its directory includes:

| Member | Data-relative offset | Raw bytes | Stored bytes |
|---|---:|---:|---:|
| `CUBEMAP.GFX` | `0x84D1` | 36,332 | 2,341 |
| `PS11_BLINNCMAPADDALPHAREFLECTT0.PSH` | `0x2B5B` | 1,192 | 454 |
| `PS20_BLINNCMAPSPECMAP.PSH` | `0x0934` | 2,643 | 902 |

`CUBEMAP.GFX` defines the exact case-insensitive material tokens from
`WC_TEAM_WINDOWS_GL_A8`:

- `L1CmapAddAlphaReflectT0` is level 1 (DX8), upgrades to
  `L2CmapAddAlphaReflectT0`, and downgrades to `L0CmapT0`. Its regular and
  omni variants refer to the packaged PS11 shader asset.
- `L2CmapSpecMapAddGrayscaleReflectT0` is level 2 (DX9) and downgrades to the
  L1 alpha-reflect program. It references the packaged PS20 shader asset with
  `NUMTEX=1` and `ADDALPHA=1`.

The PS11 text asset's ordinary variant samples the base and cube maps, computes
lighting, adds cube-map RGB attenuated by base-map alpha to the base RGB, then
multiplies by lighting and vertex colour. It initializes output alpha from the
base map before those lighting and vertex-colour multipliers.

The PS20 text asset's exact grayscale-reflect variant combines base diffuse,
specular-map contribution, and a cube reflection scaled by a grayscale value
derived from the specular map; the result is multiplied by vertex colour. The
specular and cube contributions have zero output alpha, so the resulting alpha
is base-map alpha multiplied by diffuse and vertex alpha.

Both available family implementations therefore preserve a base-map alpha
contribution. The L2 program changes RGB reflection/specular behavior; these
source formulas do not support a claim that selecting L2 alone makes the glass
opaque. The original/port upper-band difference remains unexplained and could
still involve stage binding, material/draw state, texture selection, or another
runtime detail.

## Interpretation and limits

This corrects the earlier statement that the selected stock shader source was
unavailable locally: the loose-file search missed the root `gfx.gtr` archive.
The previous observation that the port loads zero mod GFX definitions remains
accurate; it is separate from the original install's packaged core shader
library.

## GTR2 2.10 stage-range cross-check

Read-only extraction of the style-1 cockpit GMT from the same owned `CPIT.GTR`
showed that the three level ranges are not at the old spec's `+64/+68` positions
inside each 264-byte level block; those words are zero in this material. For
`WC_TEAM_WINDOWS_GL_A8`, candidate range words read:

| Level | Range-word location relative to material start | First | Count | Records |
|---|---|---:|---:|---|
| L0 | `+144/+148` | 0 | 3 | 0–2 |
| L1 | `+152+256/+260` | 3 | 4 | 3–6 |
| L2 | `+152+264+256/+260` | 7 | 3 | 7–9 |

These ranges partition the ten stage records without gaps or overlap. The
groups are consistent with their names/types:

- L0: base windows map, `EMAP_GLASS`, `MATH`.
- L1: base windows map, `EMAP_GLASS`, two `MATH` stages.
- L2: base windows map (type 1), windows mask (type 2), `EMAP_GLASS` (type 11).

The L2 `CUBEMAP.GFX` block assigns samplers 0/1/2 to DiffuseMap, SpecularMap,
and CubeMap respectively. That matches the L2 record types 1/2/11 and the
PS20 entry's three sampled roles. The same candidate contiguous range pattern
appeared in 8 materials across the three style-1/2/3 cockpit GMTs (3/5, 2/4,
and 3/5 materials respectively); this supports the offset interpretation for
these samples, not a claim that every GTR2 2.10 material follows it.

## Wider Porsche archive census (2026-12-27)

A read-only Python census then parsed the containing `PORSCHE_996GT3RS_CPIT.GTR`
as GMOTORMAS10 type 0 (count at `+16`, 0x100-byte directory at `+24`, data
area after the directory). An initial attempt treated it as a classic MAS and
read an invalid member count; the header check corrected the method before any
results were used. The census mirrored `gmt2_walk_starts()` material sizing
and `gmt2_stage_looks()` record guards, then counted only range triples that
start at zero, are contiguous, and end at the parsed stage count.

| GMT member | Declared materials | Walked boundaries | Complete candidate partitions |
|---|---:|---:|---:|
| `...COCKPIT_CHASSIS_STYLE1.GMT` | 5 | 5 | 3 |
| `...COCKPIT_CHASSIS_STYLE2.GMT` | 4 | 4 | 2 |
| `...COCKPIT_CHASSIS_STYLE3.GMT` | 5 | 5 | 3 |
| `...COCKPIT_STYLE1.GMT` | 10 | 10 | 7 |
| `...COCKPIT_STYLE2.GMT` | 10 | 10 | 7 |
| `...STEERINGWHEEL_A.GMT` | 2 | 2 | 2 |

Three other members (`MOTEC_ADL2`, `RAINSCREEN`, `SCREENDIRT`) did not yield
reliable boundaries under this bounded walk and are excluded. The 16 additional
complete partitions outside the three chassis files extend the pattern within
this one Porsche archive; they do not validate the offsets across other cars,
mods, or all material layouts. This was a read-only file census, not a runtime
test or independent parser validation.

## Owned Teams cross-car scan (2026-12-27)

Extended the same read-only census to `../isimotor/GTR2Steam/GameData/Teams`:
537 `.GTR`/`.MAS` archives (424 MiB on disk), with 3,576 `.GMT` members. The
scan dispatched `GMOTORMAS10` members using the type-0 layout and other members
using the classic MAS fields, inflated only compressed GMT members, then used
the source material-walk formula, material-header predicate, stage-record
predicate, and 16-stage ceiling before counting a partition. A result counted
only when all three candidate ranges were nonempty, contiguous, began at zero,
and ended at the parser's accepted stage count.

| Scan result | Count |
|---|---:|
| Materials inside GMTs with complete material walks | 564 |
| Complete candidate range partitions | 134 materials |
| Archive files containing at least one such partition | 26 |
| GMT members with unresolved material boundaries under the strict walk | 3,012 |
| Failed reads or inflations | 0 |

The 134 positives across 26 archives provide cross-car support for the guarded
range interpretation, beyond the Porsche cockpit samples. This is a lower-bound
static census: 3,012 members were not interpreted, the scan did not independently
validate the source parser, and it did not check runtime level selection or
texture binding. Do not remove the parser guard or claim all GTR2 materials use
these offsets from this result alone.

Before this source change, `gmt2_read_materials()` ignored these fields, read
only the shader names, kept every stage record in one flat array, and set L0 to
range 0/1. `shaders_init()` searched loose `*.GFX` and `coreshaders.mas` under
`ShadersDir`; it did not open the owned root `gfx.gtr`.

The port now has a source-only implementation slice: `gmt2_read_materials()`
applies the candidate three-level ranges only if they form a contiguous,
complete partition of all parsed records, otherwise retaining the previous
L0-only fallback; `shaders_init()` falls back to root `gfx.gtr` when the
existing `coreshaders.mas` archive is absent. This change is not built or
runtime-verified. It does not prove the original run-300 active level/draw
state or establish a generic range rule.

The descriptor and shader text establish available original shader definitions
and their source-level behavior. They do not prove which level or draw state the
original used in the run-300 image, whether all GTR2 2.10 materials use these
range locations, or that the port's runtime draw selected the expected texture
and alpha. The source change still needs compilation and a targeted runtime
survey of this glass material, plus broader corpus checks before removing its
conservative guard. Then use runtime capture when authorized to verify actual
selection and draw state.

## Port-side source integration review (2026-12-27)

Read-only source review after the change found the expected static path:
`shaders_init()` enumerates `.GFX` members from the opened core archive and
passes each member to `gfx_parse()`; that parser stores shader definitions and
the first pass's `StageState` sampler mappings. `shader_resolve()` selects the
material's requested level name, looks up its definition, resolves stages from
the material level range, then requests a generated program and resolves
samplers. This shows no missing source-level handoff between archive parsing
and stage resolution. It does not establish that the new archive opens on a
real GTR2 startup, that the glass definition produces the expected program, or
that the runtime draw binds the intended textures. Those remain build/runtime
questions; no build or game launch was performed here.

No tests or game launches were performed; the original install remained
read-only.
