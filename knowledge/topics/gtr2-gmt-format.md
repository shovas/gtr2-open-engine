# GTR2/GTL GMT material tail: verified layout vs the port's heuristics (B2 milestone)

## What
The port's GTR2/GTL GMT **material** parsing (`gmt2_read_materials`, `game/gmt.c:870`) is heuristic —
the gap list's **B2** ("no GTR2 GMT spec exists; all GMT specs are RF1 2.20"). This topic is the
clean-room analysis milestone over **owned** installs: what the bytes verifiably hold, what the port
guesses, and what replacing the guesses needs. Mesh/vertex/index structure was already verified
elsewhere (below); this is the **material tail** (file offset 0 → the object-list offset).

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
| +944 | ~172×N | **stage/texture records** (below); `152+792+N*172` ≈ record end; a 28-byte inter-record question is open (see below) |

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

## Port status today (`gmt2_read_materials` + `parse_gtr2_plain`)
Heuristics (the gap row's list, all confirmed in code): material starts by 'L0' string or **equal
split**; texture name by probe (stage-3-first offsets `152+si*264`, +28/+200) or **"material name
as DDS"**; **one forced stage** `L0DIFFUSET0`; **chroma guessed from the material name**
(FENCE/TREE/CROWD… → `GMT_STAGE_KEY`); **one UV pair only** (stream2 +4/+8); no cube/spec/bump
stages; no blends/flags (material header's real flags/blends/power at +64..+140 are **read-verified
unused**); identity matrix; `default.dds` fallback. GTR2's vertex loop bakes pair 0 directly
(`parse_gtr2_plain`, dst[6]/dst[7]) — `uv_set` never consulted (B3's scan: 0 probe lines from GTR2).

## What replacing the guesses needs (the implementation scope, AE1)
1. **Deterministic material boundaries** — **rule found (2026-12-15)**: `152 + 3×264 + N×172 + 28`
   per material, 99.3% over 717 files (see the boundary-rule note above); implement it as
   start[i+1] = start[i] + size with N found by a stage-record walk, and keep the 13 outliers as
   the regression set (fall back to the old L0/equal-split only for those, recorded).
2. **Read the real shader names** (they are already at level-block +0) → stage roles + UV selectors
   (`T0`/`XT1T2`) instead of the forced `L0DIFFUSET0`.
3. **Parse the stage records** (texture + params + the type at level-block +256) → real
   multi-stage materials (base/spec/bump/add), killing the name-guess chroma (find/confirm the key
   field) and enabling `GMT_STAGE_KEY` from data.
4. Material header: consume flags/blend/power (verified offsets) for the renderer.
5. Keep pixel truth external: per the mission, visual validation needs a capture host (not here);
   verification = load/smoke suites + structural round-trips.

## Open questions (recorded, not guessed)
- Tail prelude h0/h1; file-header flags at +4 (bits in `0x06000020`, semantics unconfirmed).
- Stage-record exact size (172 vs the 200 B tail) and the 28-byte gap; every parameter word
  (+92 cluster) beyond the mip-flag reading.
- Which stage records belong to which level block (the sampler rule "sN reads stage first+N of the
  level" is RF1-spec knowledge; GTR2 mapping unproven).
- The chroma/key field's real location; the 4 UV sets' storage (stream2/stream3 ends exist in
  `gmt_format`'s mesh record: `vertex_block2_offset`, `stream2_end`, `stream3_end`).
- One encrypted outlier corpus file (the rainscreen, `gmt-format.md`) — not our parser's path.

## Cross-references
- Gap list B2 (`evidence/y1_fidelity_gaps.md`); mission workstreams Y1/B3 (done — rank rule) and
  AE1 (implementation).
- `knowledge/topics/gtr2-mas-gmotormas10.md` (the archive container these GMTs live in),
  `autotest-log-forensics.md` (probe method), RF1 side: `docs/specs/spec_modeles_voiture.md` §4,
  `spec_shaders*.md`.
