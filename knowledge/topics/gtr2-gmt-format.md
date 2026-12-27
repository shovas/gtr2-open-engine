# GTR2/GTL GMT material tail: verified layout, now implemented (B2 milestone; AE1 verified 2026-12-15)

## What
The port's GTR2/GTL GMT **material** parsing (`gmt2_read_materials`, `game/gmt.c:870`) *was*
heuristic — the gap list's **B2** ("no GTR2 GMT spec exists; all GMT specs are RF1 2.20"). This
topic is the clean-room analysis milestone over **owned** installs — what the bytes verifiably
hold — plus AE1's implementation status and what remains open. Mesh/vertex/index structure was
already verified elsewhere (below); this is the **material tail** (file offset 0 → the object-list
offset). **AE1 replaced the guesses with the decoded layout** (boundary walk `ba00ad4`, material
decode `a3965a4`), **verified 2026-12-15** (see Verification).

## Sources (all read-only)
- `/home/agentshare/gtr2-agent-conv/docs/gmt-format.md` — the observed-layout deep dive (mesh table
  at `0x16C`, 108-byte records, `rec[2]` = material index verified **85363/85363**, vertices 32 B,
  indices u16 + 4-byte lead, encryption `skip=4` variant, 26931-file corpus counts). Its own caveat:
  "Not a complete spec; verify with game behavior."
- `/home/agentshare/gtr2-agent-conv/gmt_format.py` — read-only parser (`parse_gmt(path)`,
  `build_stage_type_map`); its `_find_material_starts` is the **same** 'L0'-at-+152-else-equal-split
  heuristic as ours — nobody has a deterministic material-boundary rule yet.
- Data inspection this session (scratch tools `${TMPDIR:-/tmp}/open-gtr2/`, not in the repo):
  `gmt_inspect.py`, `mas_extract.py` (GMOTORMAS10 type-0 per `game/mas.c mas_load_type0`), over the
  30 loose `Animations/Objects/*.gmt` plus ~690 GMTs extracted from `Locations/Anderstorp/Anderstorp.gtr`
  (697 members; read-only; extraction to tmp only).
- Our parser: `game/gmt.c` `gmt2_read_materials` + `parse_gtr2_plain` (B2's row cites `gmt.c:819-1087`).

## Verified layout (observed across the samples; clean-room, from the files themselves)

### Tail prelude
`tail+0`: two u16 (h0, h1 — semantics open; observed `(15,7)`, `(483,484)`, `(3382,3379)`),
`tail+4`: **material count** u32 (matches `gmt_format._parse_materials`'s `<HHI>`).
First material starts at **`tail+8`**.

### Material record (typical size **1144 B**; first material of the tail +8 prelude)
| Offset | Size | Verified content |
|---:|---:|---|
| +0 | 64 | material name, NUL-padded (`WC_MARSHAL01`, `AMBULANCE`, `GRAVELTRANS`…) |
| +64 | 4 | flags u32 — observed `0x68900003`, `0x68900023`, `0x68910023`, `0x68910823` (high word `0x6890` common; low bits vary with blend/alpha-test — semantics open) |
| +68 | 64 | ambient, diffuse, specular, emissive RGBA (4×4 f32; all-1.0 seen) — **RF1 `read_materials` offsets identical** (`gmt.c:195-201`) |
| +132 | 4 | src_blend u32 (2, 5 seen) |
| +136 | 4 | dst_blend u32 (1, 6 seen — 5/6 = alpha-test materials) |
| +140 | 4 | power f32 (specular power: 1.0, 3.0, 5.0, 14.0 seen) |
| +144/+148 | 8 | two u32 (0/1 seen) — open |
| +152 | 3×264 | **level blocks L0, L1, L2** (below) |
| +944 | ~172×N | **stage/texture records** (below); `152+792+N*172` ≈ record end + a 28-byte trailer — the boundary rule below resolves it |

### Level block (264 B, at +152/+416/+680)
- **+0: shader name** (64 B) — the **real** names are in the file: `L0DIFFUSET0`, `L0NOLIGHTING`,
  `L1DIFFUSET0`, `L1DIFFUSET0XT1T2`, `L1BUMPSPECMAPT0`, `L1SPECULART0`, `L1USEVERTEXONLY`,
  `L2SPECULARMAPT0(XT1)`, `L2SPECULART0`, `L2BUMPSPECMAPT0`, `L2DIFFUSET0`, `L2USEVERTEXPIXEL` —
  RF1's documented shader vocabulary from `spec_shaders*`/`spec_modeles_voiture` (incl. the **UV-set
  selectors `T0`/`XT1T2`** — spec_modeles:596 "it is the shader of the stage that chooses the set").
- **+256: stage type u32** — `gmt_format.build_stage_type_map` over 216 materials gives a
  **100%-consistent name→type map**: `L0DIFFUSET0`=1, `L1DIFFUSET0`=1, `L1SPECULART0`=4,
  `L1DIFFUSET0XT1T2`=4, `L1BUMPSPECMAPT0`=5, everything `L0NOLIGHTING`/`L1USEVERTEXONLY`/all `L2*`=0.
  (Its docstring: "new-layout values differ from RaceGMT — e.g. `L1SPECULART0` is 4, not 5".)

### Stage/texture record (~172 B, after the level blocks)
- **+28: texture filename** (64 B): `MARSHAL1.TGA`, `ANDROAD.DDS`, `AMB1.DDS`…
- +24: u32 = 1 seen (present flag?).
- +92…: parameter words — observed `0x18` / `0x800018` / `0x00020018` (mip-ish: `0x18` =
  MIPS|MIPFILTER1, A1's flags), `-1`, then small ints (1/2/3/15 — type/op/factor candidates) and
  `1.0f`; +136..196 often `0xCC…` (exporter padding = unused).
- **Multiple records per material**: `ANNOUNCERSOUND01` has **9** (ANDROAD, ANDROAD, ROAD_S, ROAD_B,
  MATH, ANDROAD, ROAD_S, ROAD_B, MATH — `MATH` = the game's null-texture name);
  `AMBULANCE` = `AMB1.DDS` + `AMB1_S.DDS` (base+specular); `GRAVELTRANS` = `GRAVTRANS.DDS` ×2 +
  `GRVL_MULTIX8.DDS` + `GRVL_ADDX8.DDS` (base+multiply+add) → **GTR2 materials are genuinely
  multi-stage**, exactly the structure RF1's spec describes.
- **Boundary rule RESOLVED 2026-12-15 (AE1 item 1, corpus scan `evidence/ae1/boundary_scan.log`):**
  material size = **`152 + 3×264 + N×172 + 28`** (name/header + three level blocks + N 172-byte stage
  records + a 28-byte trailer) — fits **1,786 of 1,799 materials (99.3%)** over 717 owned GMTs
  (size histogram: 1144 = N1, 1316 = N2, 1488 = N3, 1660 = N4, 1832 = N5, 2004 = N6, 2692 = N9;
  texture-name spacing 172/344 = 1×/2×172). **13 materials (0.7%) break it** (bases 228/236/240/
  452/660/664 — candidates for a record-walk rule or a mis-bounded start); the L0/equal-split
  heuristic can be replaced by the formula + a record walk, with the 13 as the regression set.

### Multi-material tails
count up to 20 seen (`TREE12.GMT`: 20 materials, 60 shader strings); `AMBULANCE00`: 4 with distinct
shaders per material (`L0NOLIGHTING`/`L1DIFFUSET0`/`L2USEVERTEXPIXEL`…).

## Port status (post-AE1 — the decoded layout is live, verified 2026-12-15)
Implemented by AE1 (`ba00ad4` boundary walk + `a3965a4` material decode):
- **Boundaries**: `gmt2_find_mat_starts` walks with the `152 + 3×264 + N×172 + 28` rule
  (`gmt2_stage_looks` / `gmt2_mat_looks` / `gmt2_walk_starts`); the 'L0'/equal-split heuristic
  survives only as the last resort for a file with no `L<digit>` block (13 corpus outliers are
  the regression set).
- **Shader names**: the three real level-block names are read and reach program selection
  (`L0NOLIGHTING`, `L0CMAPT0`, `L0DIFFUSET0T1`, `L0SPECULART0`, `L01`…`L04`, …), with
  `L0DIFFUSET0` only as the fallback when the level block carries no name.
- **Stage records** are parsed into `stages[]` (texture +28, flags +92, mip_levels +96, type
  +104, op +108, factor +112; `GMT_MAX_STAGES` cap; explicit `p+172<=raw_size` guard) —
  `stage_count = N`, base texture on `m->texture`.
- **Colour key** comes from the record's `0x80` key bit (BUSH `0x98` keys, BUSH1ALP `0x18`
  does not); the name-guess chroma survives only on the no-record path where flags are unknown.
- **Header** flags/blend/power (+64..+140, RF1-verified offsets) are consumed.
Remaining heuristics, each deliberate: **`levels[0].count = 1`** — the level-to-stage binding the
port has always done, kept until the open question below is answered (stage_count = N feeds the
loaders, the drawn level still binds one stage); the no-record name-guess chroma; the
equal-split last resort; identity matrix on this layout (`gmt.c:1110`); the UV-stream "prefer
stream2" choice in `parse_gtr2_plain` (geometry UVs, not this material tail).

## What replacing the guesses needed (AE1's implementation scope — all items DONE, verified 2026-12-15)
1. **Deterministic material boundaries** — **done** (`ba00ad4`): the `152 + 3×264 + N×172 + 28`
   rule walked per material, equal-split only as the last resort for files with no `L<digit>`
   block; 13 corpus outliers stay the regression set (recorded).
2. **Real shader names** (level-block +0) → stage roles + UV selectors (`T0`/`XT1T2`) instead of
   the forced `L0DIFFUSET0` — **done** (`a3965a4`), fallback kept only when the block has no name.
3. **Stage records parsed** (texture + params + the type at level-block +256) → real multi-stage
   materials, key from the record's `0x80` bit instead of the name guess — **done** (`a3965a4`);
   `stage_count = N` with `levels[0].count` deliberately still 1 (the open question below).
4. **Material header** flags/blend/power consumed — **done** (`a3965a4`).
5. **Pixel truth external** — unchanged: visual validation needs a capture host (not here);
   verification = the gate smokes + the structural census diff (below).

## Verification (AE1, 2026-12-15 — `evidence/ae1_verify/`)
One chain at `e9a6f15`: `check_limits` → `build_pc_linux.sh` (RC=0) → **GTR2 `--mode normal
--timeout 150 --jobs 1`: 3/3 PASS** (Donington/Barcelona/Dubai, `begin=1 green=1
player-crash=0 nan-pose=0`, `programs 12 (failed 0)` on every case, **0 texture-not-loaded**)
→ **RF1 quick control 1/1 PASS** (Toban, untouched path) → a `gmtsurvey` GTR2 race case
(4Dubai/Viper: 45,859 census lines, `session: Race begins` + 68 `perf drive`) →
`gmtsurvey_diff.py` vs the pre-AE1 AC4 census: **569 materials changed, 0 added, 0 removed**
(before 15,790 lines → after 45,859). The decode is visible in the data: 13+ distinct shader
families now reach program selection (4,166 `L0DIFFUSET0` fallback/legit, 1,019 `L0NOLIGHTING`,
965 `L0SPECULART0`, 529 `L0CMAPT0`, 515 `L0DIFFUSET0T1`, 512 `L0DIFFUSET0XT1`, `L01`…`L04`,
`L0SKYMAPT0`), stage `type` values 0–21 (pre-AE1: all `type=1`), `op=1/3`, `aref=1`, non-zero
`flags` (e.g. `0x20018`, `0x20098` — A1's mip-filter bits live in the decoded flags). The
census run's RC=124 is the 420 s timeout killing an autotest that runs until killed, not a
failure. **No shader-program regressions anywhere** (`failed [1-9]` = zero matches).

## Open questions (recorded, not guessed)
- Tail prelude h0/h1; file-header flags at +4 (bits in `0x06000020`, semantics unconfirmed).
- **Which stage records belong to which level block** (the sampler rule "sN reads stage first+N
  of the level" is RF1-spec knowledge; GTR2 mapping unproven) — the binding reason `levels[0].count`
  stays 1 while `stage_count = N`.
- The 4 UV sets' storage (stream2/stream3 ends exist in `gmt_format`'s mesh record:
  `vertex_block2_offset`, `stream2_end`, `stream3_end`); `uv_set` is still never consulted by
  GTR2's vertex loop (bakes pair 0 — B3's scan: 0 probe lines).
- Every stage-record parameter word beyond the decoded set (flags/mip/type/op/factor/key at
  +92…+112 are read; the rest of the `+92` cluster and `+24`'s present-flag reading are not).
- One encrypted outlier corpus file (the rainscreen, `gmt-format.md`) — not our parser's path.
Closed by AE1: the stage-record size (172-byte walk; the 28-byte trailer is part of the boundary
formula) and the chroma/key field's real location (the record's `0x80` key bit at +92).

### AO5 runtime discriminator (2026-12-27)

The existing port `ao5aicars1` survey reports `WC_TEAM_WINDOWS_GL_A8` as
`lvl=0 base=0 stages=10 shader=L0CMAPT0`. Its ten ordered records repeat base
windows, `EMAP_GLASS.DDS`, and `MATH` combinations; records 8/9 are mask/specular
and environment-map entries. **Source fact:** the GTR2 parser sets the selected
level-0 range to one stage (`first=0,count=1`), and `shader_resolve()` passes that
range to the stage binder. Thus the current L0 draw uses stage 0 even though all
ten records are parsed. This confirms the port's current binding, not the
original game's level grouping or active `ShaderLevel`. The ordered records
suggest per-level groups but do not prove their boundaries. Keep the parser
unchanged until a matched original view or another independent mapping signal
distinguishes the candidates. Details: `evidence/an2/ao5_windscreen_material_20261227.md`.

### Per-level range description conflict (2026-12-27)

Cross-checking `docs/specs/spec_modeles_voiture.md` §4.3–4.5 exposed a format-description
conflict relevant to the AO5 material. That spec says each of three shader levels starts with
`first stage`, `number of stages`, then a 64-byte shader name. In the owned GTR2 GMT layout
measured here, each 264-byte level block instead begins with the shader name at block `+0`.
Initially, the words at `+256/+260` were treated as stage-type-map fields and not range values.
That interpretation was superseded by the 2026-12-27 archive-backed AO5 follow-up: for the
Porsche glass material the three candidate pairs partition all ten records as `(0,3)`, `(3,4)`,
and `(7,3)`, and that pattern appears in eight materials across three cockpit styles. A later
broad-census attempt was withdrawn: its MAS members were inflated but the enclosed GMTs were not
decrypted, so its 24-Porsche and 134-cross-car partition counts were ciphertext false positives.
The evidence note records the failure and the corrected next method. A guarded decoder is in
source, but broader valid corpus coverage and runtime binding remain unverified.

## Cross-references
- Gap list B2 (`evidence/y1_fidelity_gaps.md`); mission workstreams Y1/B3 (done — rank rule) and
  **AE1 (done — verified 2026-12-15, `evidence/ae1_verify/ae1_verify.log`)**.
- `knowledge/topics/gtr2-mas-gmotormas10.md` (the archive container these GMTs live in),
  `autotest-log-forensics.md` (probe method), RF1 side: `docs/specs/spec_modeles_voiture.md` §4,
  `spec_shaders*.md`.

## AO5 example — Porsche 996 GT3 RS cockpit windows (2026-12-27)

The owned `PORSCHE_996GT3RS_COCKPIT_CHASSIS_STYLE1.GMT` in
`../isimotor/GTR2Steam/GameData/Teams/NGT/Porsche 996 GT3 RS Teams/PORSCHE_996GT3RS_CPIT.GTR`
provides a concrete multi-level example. At GMT file offsets `0x1ED98` and `0x20718` are
`WC_TEAM_WINDOWS_PA` and `WC_TEAM_WINDOWS_GL_A8`; the latter has flags `0x68910063`, blend `(5,6)`,
white ambient/diffuse, levels `L0CMAPT0` / `L1CMAPADDALPHAREFLECTT0` /
`L2CMAPSPECMAPADDGRAYSCALEREFLECTT0`, and ten stage records naming the windows map and
`EMAP_GLASS.DDS`. The separate paint material uses blend `(2,1)` and `EMAP_PAINT.DDS`.

The base `PORSCHE_996GT3RS_WINDOWS.DDS` in the shared TEX archive is DXT5 128×128 with alpha
range 0–1 (mean 0.899). The AB Motorsport team archive contains the 512×512 DXT5
`03064_PORSCHE_996GT3RS_WINDOWS.DDS` (alpha mean 0.794); the port run log confirms it resolves the
team-prefixed override. Car `03064_NGT_PORSCHE_GT3.car` has `GenString=121071`; its CAS `<1>`
chassis and `<6>` cockpit tokens both resolve to style 1 under `game/spin_gen.c:178–195`. The run
log identifies car 03064 but does not print the expanded cockpit mesh path; style attribution is
therefore based on the observed vehicle and the inspected token rules. See
`evidence/an2/ao5_windscreen_material_20261227.md`. The port's `levels[0].count = 1` remains a
source-confirmed limitation. The exact GTR2 2.10 stage ranges for the three cockpit window
material styles are now recorded below; that single-asset finding does not prove a general parser
rule or justify a renderer change by itself.
The AO5 source audit confirms material blend `(5,6)` is preserved as D3D `SRCALPHA` /
`INVSRCALPHA` through `gfx_blend_from_file()`; fragment alpha and original active-level parity
remain unverified. The generic unlit L0 generated body returns `c * vCol`, preserving base
texture alpha (multiplied by vertex-colour alpha); this makes the observed port transparency
consistent with its L0 fallback but does not establish whether the original L1 shader behaves
the same way.

## GTR2 core shader archive for the Porsche glass material (2026-12-27)

The earlier loose-file scan did not include the owned install's root `gfx.gtr`.
This is a `GMOTORMAS10` type-0 archive with 100 directory records. Its selected
members include `CUBEMAP.GFX` (data-relative offset `0x84D1`, raw/stored
36,332/2,341 bytes), `PS11_BLINNCMAPADDALPHAREFLECTT0.PSH` (`0x2B5B`,
1,192/454), and `PS20_BLINNCMAPSPECMAP.PSH` (`0x0934`, 2,643/902). The archive
format and read-only inspection are recorded in
`evidence/an2/ao5_gfx_archive_shader_20261227.md`; no archive member was copied
into the repository.

`CUBEMAP.GFX` defines `L1CmapAddAlphaReflectT0` at level 1 / DX8, with the L0
fallback and L2 upgrade, and defines `L2CmapSpecMapAddGrayscaleReflectT0` at
level 2 / DX9 with an L1 downgrade. The L2 definition references the packaged
PS20 shader asset with `NUMTEX=1` and `ADDALPHA=1`; its StageState entries map
samplers 0/1/2 to DiffuseMap/SpecularMap/CubeMap. This proves that the exact
material tokens are in the original core shader library; the prior finding of
zero shaders under `GameData/Shared` described the port's loaded mod-GFX input,
not the original install's core archive.

The PS11 source-level RGB path adds cube reflection to base RGB with base alpha
as the reflection weight. The PS20 grayscale-reflect path adds a specular-map
term and a grayscale-specular-masked cube-reflection term to diffuse base RGB,
then multiplies by vertex colour. Both paths carry base-map alpha through the
lighting and vertex-colour multipliers; the L2 source does not establish that
the level change alone makes the glass opaque.

For `WC_TEAM_WINDOWS_GL_A8` at GMT offset `0x20718`, candidate range words
partition the ten records as L0 `(0,3)`, L1 `(3,4)`, and L2 `(7,3)`. L0's pair
is at material `+144/+148`; L1 and L2 pairs are at the end of the preceding
264-byte level blocks (`+152+256/+260` and `+152+264+256/+260`). The old spec
positions `+64/+68` contain zero. The L2 record-type sequence (1, 2, 11)
matches the shader's diffuse/specular/cube roles. The same range partition
appeared in 8 materials across the three style-1/2/3 cockpit GMTs. Treat this
as strong evidence for these sampled materials, not yet a corpus-wide offset
rule. A source update adds guarded range decoding to
`gmt2_read_materials()` (only complete contiguous partitions are applied; other
materials keep the prior L0-only fallback) and makes `shaders_init()` fall
back to the root `gfx.gtr` when `coreshaders.mas` is absent. The Windows x64
debug build compiles this path. A targeted runtime trace now confirms that the
exact Porsche cockpit GMT is archive-loaded and accepted by the GTR2 parser;
this does not establish that the root `gfx.gtr` fallback is selected, that the
guarded ranges bind in a draw, or which level/draw the original selected in
run 300.

## Packed cockpit GMT production parse trace (2026-12-27)

With `OPEN_GTR2_GMT_TRACE=PORSCHE_996GT3RS_COCKPIT_CHASSIS_STYLE1.GMT`, one
bounded Imola race survey reported the exact request from
`GameData/Teams/NGT/Porsche 996 GT3 RS Teams/PORSCHE_996GT3RS_CPIT.GTR`, member
`porsche_996gt3rs_cockpit_chassis_style1.gmt`. The pre-parse input was 135,580
bytes (FNV-1a-64 `be2ad82ed2c30c1b`); the runtime parser returned success with
5 materials and 5 primitives twice in the same run. The run used NVIDIA GeForce
GTX 1060, Vulkan 1.4.312, driver 580.196.11; the race began and `gmtsurvey`
completed. The survey is global and does not associate its material rows with
the traced source GMT. Three generated render programs failed in the run, so
this verifies archive lookup/parser acceptance, not rendering or visual parity.

The initial debug launch lacked the run's SPIR-V cache and paired resource-
limits DLL and stopped before content load; staging those existing artifacts
allowed the retry to complete. The earlier offline helper rejection remains an
unresolved data-path mismatch because its candidate payload bytes were not
retained for hash comparison. No protected bytes were added to the repository;
the original install remained read-only. Full evidence:
`evidence/an2/ao5_gfx_archive_shader_20261227.md`.

## Brno runtime census and parser-method correction (2026-12-27)

The port's `parse_any()` dispatches the GTR2 2.10 signature to `parse_gtr2_plain()` and
`gmt2_read_materials()`. A Brno runtime race survey through that path reports one material
stage in each `STLITA`/`PTLITA` census row and one in `OBJ_STARTLIGHTS`; its `S` row's
`type` is a stage type and does not encode the legacy animation-kind/sequence fields.

A first offline walk followed the separate legacy `read_materials()` routine and reported
three-stage type-6 sequences for STLITE/PTLIT. That is not a valid GTR2 2.10 reference and
is retracted as evidence about these assets. The `tracksurvey=Brno` run confirms all four
SCN instances load their expected members from `Brno.gtr` in both 3Brno and 4Brno, but it
does not link every `gmtsurvey` row to a specific source GMT. Actual state-to-picture
behavior remains unobserved. Do not change level-to-stage binding or signal animation from
the legacy walk; re-read the asset with the GTR2 layout and capture the original transition
before drawing a fidelity conclusion. Details: `evidence/an2/ao5_startlight_stage_readback_20261227.md`.

A 2026-12-27 Practice-only visual capture launched with `SHADERLEVEL=1` configured and still
shows an opaque-looking black upper windscreen band. It visually resembles the earlier Imola
capture, but is not an exact-pose comparison. The game's trace did not print the effective level;
record this as a configured-level observation only. No shader or alpha behavior is established
by the frame. Full details and the durable image are in
`evidence/an2/ao5_windscreen_material_20261227.md`.
