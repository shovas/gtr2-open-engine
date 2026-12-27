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

## Rejected broad-census attempt (2026-12-27)

The first wider Porsche/Teams census results in this session are invalid and
must not be used: although the MAS members were inflated, the GMT payloads were
still encrypted. A follow-up header read of the owned Porsche cockpit GMT
showed ciphertext at offset `+0x08`, whereas `game/gmt.c` requires
`GMOTOR_GMT_2.10` there after decrypting the 16-byte prefix. The earlier counts
(24 Porsche partitions and 134 partitions across 26 Teams archives) were
therefore produced by interpreting ciphertext as GMT records. They are
withdrawn; the saved outputs and mission/knowledge references to those counts
must be removed. The valid eight-material Porsche result above came from the
prior documented decryption-aware investigation and is unchanged.

Next route: reuse the existing clean-room `gmtcrypt` implementation or an
already-supported owned-file loader to decrypt each GMT before applying the
material walk. Validate the decoded version marker first, then count only
records accepted by the same predicates as the production parser. Keep game
archives read-only; do not claim results until that discriminator succeeds.
A one-off Python transcription of `gmt_crypt_key()` and
`gmt_crypt_apply_to()` was attempted against the Porsche member, but no decoded
candidate passed `gmt_version_ok()` at `+0x1D4`. I then compiled the existing
`game/gmtcrypt.c` helper into a temporary shared library and called
`gmt_plain_copy()` read-only on all 3,576 Teams GMT members after MAS
decompression. It returned null for all 3,576, so no member passed its
version-marker discriminator and no decrypted census was produced. This does
not show that the runtime GMT parser fails; it shows that this helper/API path
does not accept these payloads as supplied. Source tracing found the production
path in `game/spin_load.c::load_request()`: it obtains bytes with
`mas_search_read_alloc()` and calls `gmt_parse_full_owned()` or
`gmt_parse_full_heap()`. Both parser entry points first try the GTR2 marker at
`+0x08`, then use `gmt_version_ok()` and the same `decrypt_in_place()` routine
backed by `gmtcrypt.c`. There is no separate source-visible decryption path in
that call chain to explain the difference. This static contradiction remains
unresolved; the next discriminator is the exact extracted bytes and parse
result for one known successfully loaded packed GMT, not another guessed
decrypt transcription.

The writable test install's `PORSCHE_996GT3RS_CPIT.GTR` is byte-identical to
the owned read-only source archive (SHA-256
`781e4c03872f18409b799e2c9a11de13017d09799577682a5af090f29205db09`). This
rules out an install-copy content difference for this archive, but does not
resolve why the helper rejects the member or independently capture the
production parser's result.

A case-insensitive file inventory found no loose
`PORSCHE_996GT3RS_COCKPIT_CHASSIS_STYLE1.GMT` under either the owned GTR2
install or its writable test copy. Since `mas_search_read_alloc()` checks for
a loose file before searching indexed archives, a production load of this
named mesh should come from an archive. This still does not prove that the
existing `gmtsurvey` record came from this exact mesh instance; capture that
lookup's `MasWhere` result and parser outcome to close the loop.

A directory-only scan of the 537 owned Teams archives found the exact GMT
member name once, in `NGT/Porsche 996 GT3 RS Teams/PORSCHE_996GT3RS_CPIT.GTR`.
This narrows the expected Teams archive source for that basename, but does not
prove that a particular survey lookup requested this basename or that the
runtime accepted the extracted bytes.

## Opt-in production load trace (2026-12-27)

To make the next permitted runtime survey discriminating, `load_request()` now
has an opt-in `OPEN_GTR2_GMT_TRACE=<exact GMT basename>` trace. For the matching
request it logs the resolved `MasWhere` source/member, extracted byte count,
FNV-1a 64-bit hash of the bytes before parsing, parser success, material count,
and primitive count. With the variable unset or a different filename, the
trace emits nothing. This records the exact production lookup and input
identity without copying game bytes into tracked evidence. The source change
was initially unbuilt; it has since passed the compile-only check below but
remains unexercised at runtime.
The selector compares case-insensitively against the requested file's basename,
so a GEN reference that includes a folder can still be selected by the same
exact GMT filename.

## Compile-only check (2026-12-27)

Ran `scripts/build_pc_linux.sh --mode debug --jobs 4 --nice 10 --ionice 3`.
The Windows x64 Zig debug cross-build completed and compiled both
`game/spin_load.c` and `game/shaders.c`, linking `dist/rfpc-debug/rfpc.exe`.
The build warned that the separate staged `dist/rfpc/rfpc.exe` was built from
older commit `dac43d1`, not the current HEAD; that release staging path was not
overwritten. This is compile evidence only: the debug executable was not
launched, and no GMT trace or survey output was produced.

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
