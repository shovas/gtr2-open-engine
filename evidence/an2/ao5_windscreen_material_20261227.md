# AO5 Porsche windscreen material census — 2026-12-27

## Question

The AO5 captures show a broad, grey-brown windscreen band in the port. This read-only check asks
whether the selected team window texture is missing its alpha channel or whether the owned cockpit
GMT describes separate glass and paint materials. It does not make an original/port visual parity
claim; those captures have different camera framing.

## Sources and method

- Read-only GTR2 assets under `../isimotor/GTR2Steam/GameData/Teams/NGT/Porsche 996 GT3 RS Teams/`.
- Read the `GMOTORMAS10` type-0 member tables in `PORSCHE_996GT3RS_TEX.GTR`,
  `PORSCHE_996GT3RS_CPIT.GTR`, and `AB Motorsport/03064_tex.gtr`; inspected the cockpit GMT
  material tail using the established `game/mas.c` archive layout and
  `knowledge/topics/gtr2-gmt-format.md` material-boundary rule.
- Decoded only the two DDS members in a randomly named temporary directory under
  `${TMPDIR:-/tmp}/open-gtr2`, inspected channel/alpha statistics with ImageMagick, and removed
  the temporary extraction when the command exited.
- Cross-checked texture resolution against the port run log in
  `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_matrix_20261224/imola_day_dry/log.txt`.

## Findings

- Main texture archive member `PORSCHE_996GT3RS_WINDOWS.DDS` is 128×128, DXT5, with alpha range
  0–1 and mean alpha 0.899.
- Team archive member `AB Motorsport/03064_tex.gtr` contains
  `03064_PORSCHE_996GT3RS_WINDOWS.DDS`, 512×512 DXT5, with alpha range 0–1 and mean alpha 0.794.
  The Imola port log explicitly reports binding the `PORSCHE_996GT3RS_WINDOWS.TGA` material name
  to the `03064_...WINDOWS.DDS` team-prefixed texture. This is evidence the intended team override
  is selected and has alpha; it does not establish that original GTR2 selects the same member in
  this session.
- In `PORSCHE_996GT3RS_COCKPIT_CHASSIS_STYLE1.GMT`, material `WC_TEAM_WINDOWS_GL_A8` begins at
  file offset `0x20718`. It has material flags `0x68910063`, blend pair `(5, 6)`, white ambient
  and diffuse RGBA, and shader names `L0CMAPT0`, `L1CMAPADDALPHAREFLECTT0`, and
  `L2CMAPSPECMAPADDGRAYSCALEREFLECTT0`. Its ten-record stage list includes the base windows TGA,
  `EMAP_GLASS.DDS`, and `MATH` entries. A separate `WC_TEAM_WINDOWS_PA` starts at `0x1ED98`,
  uses blend pair `(2, 1)`, and names `EMAP_PAINT.DDS` in its corresponding stages.
- The chassis style 2/3 members use their own window materials and masks (`WINDOWS_MASK160.TGA`
  and `WINDOWS_MASK2004.TGA`). The captured car is `03064_NGT_PORSCHE_GT3.car`; its
  `Graphics=PORSCHE_996GT3RS.cas` and `GenString=121071` select the `<1>` chassis token as style 1
  (port token expansion in `game/spin_gen.c:178–195`). The CAS also selects cockpit token `<6>`,
  which resolves to style 1. The player runtime log identifies car 03064; it does not separately
  log the expanded cockpit mesh path, so attribution combines the observed car selection with
  the inspected CAS/GenString rule.

## Interpretation and next discriminator

The source texture has alpha and the glass material is explicitly a blended, multi-level material.
The evidence does not support fixing a missing-alpha or wrong team-prefix bug. Style 1 is selected
by the observed car's CAS/GenString. It does not settle whether the apparent band difference comes
from stage/level binding, glass lighting, or camera pose. The port's `levels[0].count = 1` policy
and the GTR2 mapping from stage records to levels remain open in the GMT topic; compare a matched
cockpit view and trace the active style's selected level before changing those semantics.

## Port runtime survey of the selected glass material (reviewed 2026-12-27)

The existing `ao5aicars1` port `gmtsurvey` output reports:

```text
M WC_TEAM_WINDOWS_GL_A8 lvl=0 base=0 stages=10 uv=0 shader=L0CMAPT0
S #0 PORSCHE_996GT3RS_WINDOWS.TGA type=1 op=1
S #1 EMAP_GLASS.DDS type=11 op=2
S #2 MATH type=15 op=6
S #3 PORSCHE_996GT3RS_WINDOWS.TGA type=1 op=3
S #4 EMAP_GLASS.DDS type=11 op=4
S #5 MATH type=15 op=4
S #6 MATH type=15 op=4
S #7 PORSCHE_996GT3RS_WINDOWS.TGA type=1 op=3
S #8 PORSCHE_996GT3RS_WINDOWS_MASK.TGA type=2 op=4
S #9 EMAP_GLASS.DDS type=11 op=4
```

This is a port-side fact: the survey selects level 0 and parses all ten records.
`game/gmt.c` sets `levels[0].first=0` and `levels[0].count=1` for this GTR2
path. `shader_resolve()` then feeds `stages_of()` the selected level's range, so
the current level-0 draw binds stage 0; the parser does not map records 1–9 to
L1/L2. The record sequence repeats base/environment/MATH combinations and is a
candidate for per-level grouping, but the grouping is not established by this
survey. The original's active `ShaderLevel` and original level-to-stage mapping
are still unobserved. Do not infer that those records should all be bound at
L0 or change the parser from this output alone.

Raw survey: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ao5aicars1/gmtsurvey.txt`.

### Render-path trace after the pose-paired capture (2026-12-27)

Traced the selected material through the current port source. `gmt.c` assigns this
GTR2 material's L0 range to stage 0 only (`levels[0].first=0`, `count=1`).
`shaders.c:stages_of()` therefore binds its base texture (`T0`) from stage 0 for
`L0CMAPT0`; it does not consume records 1–9 at L0. `gfx.h:gfx_blend_from_file()`
maps material blend factors `(5,6)` to `SRC_ALPHA` and `INV_SRC_ALPHA`, and
`material_prepare()` carries those factors into the program pipeline. So the
current path does select the alpha-bearing base texture and configure ordinary
source-alpha blending. This rules out a missing alpha texture and a zero/default
blend state in the inspected port path; it does not prove that every cockpit draw
uses this resolved material or that the original selects L0/stage 0 identically.

The matched-scene screenshot difference (original upper band opaque black, port
sky visible) is therefore still unexplained. Next trace the actual cockpit draw's
resolved material/level and alpha at runtime, then compare original shader-level
selection if it can be observed. Do not regroup the ten GMT records or change
alpha semantics based on the census alone.

### Runtime resolved-material probe (2026-12-27)

Added an opt-in `OPEN_GTR2_SHADER_WATCH=WC_TEAM_WINDOWS_GL_A8` trace in
`shader_resolve()` and an exact source-material-name tag at
`spin_meshes.c:prim_part_material()`, consumed by `spin_draw.c:bind_part_material()`.
The release build linked. A one-car Imola Wine run emitted:

```text
shaderwatch resolved: material=WC_TEAM_WINDOWS_GL_A8 shaderlevel=3 requested=0 drawn=0 L1=L1CMAPADDALPHAREFLECTT0/0 L2=L2CMAPSPECMAPADDGRAYSCALEREFLECTT0/0 prog=0 t0=0 texture=PORSCHE_996GT3RS_WINDOWS.TGA blend=5/6
shaderwatch exact car bind: material=WC_TEAM_WINDOWS_GL_A8 index=3 texture_handle=00000268 level=0 t0=0 blend=5/6 test=0 entry=-1
```

This confirms the exact glass material reaches a car bind, with its stage-0
texture handle and alpha blend state. The capture was stopped immediately after
the trace; the smoke wrapper reported failure because this short run did not
reach green, and it is not a gameplay verdict. Track load reported 588 materials,
542 textures, 12 programs, and zero program failures. The watched trace reports
`ShaderLevel=3`, raw L1/L2 names present, but `level_name()` accepts neither
(`known=0` for both); `shader_level_pick()` therefore chooses level 0. In this
code, `known()` requires either an internal shader or a name in loaded GFX shader
definitions. The writable GTR2 test install's `GameData/Shared` is empty; the
same runtime log says `ShaderLevel 3, 0 shaders (0 from mod GFX)`. This establishes
why the port skips the higher records: neither name is defined by the loaded
input. The selection fallback matches `docs/specs/spec_shaders.md` §1.3, which
says an unknown higher-level name falls back to the next known level. That
specification does not establish which shaders the original exe has built in.
A follow-up read-only inventory found no loose `.gfx`, `.fx`, `.hlsl`, `.vsh`, or
`.psh` files anywhere under the owned GTR2 Steam install; `GameData/Shared` is
also empty. **Correction (2026-12-27):** that inventory missed the root
`gfx.gtr` core archive. Its `CUBEMAP.GFX` defines the exact material L1 and L2
tokens, and the corresponding PS11/PS20 text shader assets are packaged in the
same archive. The archive-backed static behavior and record offsets are
documented in [`ao5_gfx_archive_shader_20261227.md`](ao5_gfx_archive_shader_20261227.md).

The original archive's L1 path uses base-map alpha to attenuate cube reflection
and carries that alpha through lighting and vertex colour. Its exact L2
grayscale-reflect path adds specular and masked cube-reflection contributions
to RGB while carrying base-map alpha through diffuse and vertex colour. This
source evidence does not show that L2 alone makes the windscreen opaque. The
archive-backed stage-range review now maps this material's ten records to L0
0–2, L1 3–6, and L2 7–9, with L2 types matching its diffuse/specular/cube
samplers; it is detailed in `ao5_gfx_archive_shader_20261227.md`. The prior
statement that the stock L1 source was unavailable is withdrawn. Original
run-300 level/draw selection remains open, and the observed sample does not
prove that these range-word offsets generalize to all GTR2 2.10 materials. No
shader alias or parser change follows from this evidence alone.

### Original executable shader-name mapping evidence (2026-12-27)

Read-only exact-byte search of the owned GTR2 1.1000 executable (SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`) found one
ASCII occurrence of `L1CMAPADDALPHAREFLECTT0` at file offset `0x2AA350` and no
ASCII or UTF-16LE occurrence of `L2CMAPSPECMAPADDGRAYSCALEREFLECTT0`. The `.rdata`
section maps file offset `0x26A400` to VMA `0x66B000`; applying that section
delta gives the L1 string VA `0x6AAF50` (RVA `0x2AAF50`, ImageBase `0x400000`)
and preceding `P123` VA `0x6AAF48`. The earlier note's `0x6AA950`/`0x6AA94C`
addresses were arithmetic errors (off by `0x600`) and have been corrected.

The string pair is referenced in code at file offsets `0x1F8398` and `0x1F839D`
(text VAs `0x5F8F98` and `0x5F8F9D`), in the same sequence of adjacent
`P###`/shader-name pairs. At `0x5F8F97`, the code loads `0x6AAF50` into ESI and
`0x6AAF48` into EAX, then calls `0x5F8590`. That helper passes EAX and EDI to
`0x63D0C9`; when that routine returns zero, the helper copies the NUL-terminated
string at ESI to the address in EDI and returns true. This is direct evidence
that the pair participates in a token-to-name mapping routine. The three
previously reported P123 references at file offsets `0x1F2052`, `0x1F209E`, and
`0x1F2177` instead push `0x6AA34C`, which maps to the unrelated string `No
pending query for %s`; they are not P123 references.

This mapping supports recognition of P123 as `L1CMAPADDALPHAREFLECTT0` by that
routine. The inspected call-site sequence alone does not establish whether the
Porsche material path invokes it, which renderer implementation is selected, or
the shader's pixel formula. The absent exact L2 token and documented fallback
rule remain suggestive but do not prove the original material's active level.
One caller at text VA `0x615EA0` copies a string returned from a field at object
offset `+4` into a stack buffer, passes that buffer to the mapping routine at
`0x5F8BE0`, then compares the converted result with `L2USEVERTEXPIXEL`. Its
subsequent branch handles record types `0x404` and `0x408` through a virtual
handler. This places the mapper in a shader-related graphics-record parser,
stronger than a generic string-processing path. It still does not identify the
record as the Porsche material or establish the runtime level. No shader alias
or formula change is justified in the clean-room port from this evidence alone.
No executable bytes or decompiled output were copied.

### Port blend-factor audit (2026-12-27)

The port copies the GMT material's `(5,6)` source/destination pair into its
render material. `game/shaders.c` marks an `RMat` blended when flags contain
`0x20` or `0x40000`, then `material_prepare()` passes the stored factors through
`gfx_blend_from_file()`. `game/gfx.h` defines values 5 and 6 as the D3D
`SRCALPHA` and `INVSRCALPHA` factors and preserves D3D values 1–10. Thus the
port-side material blend factors are not silently changed by the enum
conversion. This does not establish the selected program's fragment alpha or
whether the original uses the same L0 path; those remain plausible sources of
the visible band difference.

The port's generated unlit L0 body in `shader_pixel_body()` (`game/shaders.c`)
emits `float4 o = c * vCol`; its own comment says DX7 keeps base alpha because
the fixed stages combine the colour only. Thus texture alpha reaches the port's
output multiplied by vertex-colour alpha. Together with the observed DXT5
texture alpha and source-alpha blend, sky showing through is consistent with
the port's L0 path. It is not evidence that this L0 behavior is wrong; original
L1 pixel-alpha behavior is still unknown.

### Parser method table context

The method entry `0x615EA0` has one raw pointer reference, at file offset
`0x2AB2D0`. It lies in `.rdata` among consecutive 32-bit code addresses
(`0x5F2AF0`, `0x5F3550`, `0x5F35E0`, `0x610940`, `0x615BD0`, `0x6162E0`,
`0x615990`, `0x5FA7F0`, then `0x615EA0`, etc.), consistent with a method-pointer
table. A bounded search found no nearby MSVC `.?AV`/`.?AU` type-name string, so
the class owning this table is not identified. This does not strengthen the
specific Porsche-material link beyond the shader-related parser context above.

### Original ShaderLevel visual capture attempts (2026-12-27)

Attempted one original run with the writable test copy's `Config.ini`
temporarily changed from `SHADERLEVEL=0` to `SHADERLEVEL=1`, retaining the
03064 Porsche and Imola recipe. `scripts/am_diff.sh --engine original --mode
accel --n 1 --start 400` reached its summary flow but its fail-closed monitor
check recognized `Continue to Practice` instead of a valid race session and
stopped before the in-car capture. Therefore this produced no ShaderLevel-1
frame and no evidence about original alpha or active shader selection. The
configuration was restored to `SHADERLEVEL=0`, the runtime lock was removed,
and the exact owned `GTR2.exe` process left by the failed wrapper was stopped.
This was a session-selection limitation, not a renderer result.

A follow-up added an explicit `--visual-only` path to `scripts/am_diff.sh`.
It accepts the detected Practice page only for screenshot work, skips telemetry
and physics parsing, and closes the game after the in-drive capture; the default
practice guard is unchanged. With the writable test copy configured to
`SHADERLEVEL=1`, run 402 reached cockpit view and saved
`../open-gtr2-evidence/ao5_shaderlevel_20261227/original_run402/indrive.png`
(SHA-256 `98583839fb2d5f10ff73c596744b896298b863db845727099a3cb4dc0415afb8`).
The saved monitor frame visibly shows `PRACTICE 1` and `CONTINUE TO PRACTICE 2`;
the in-car dash also says `PRACTICE`. The script's small session-name OCR was
unreadable, so the images are the direct evidence for the session type. The
in-drive frame shows the Imola pit-out scene and an opaque-looking black upper
windscreen band, visually similar to run 300. Its sidecar records capture time
and visual-only mode, but no telemetry or pose; run 300 is not proven to be the
same pose. The runtime trace did not report the effective ShaderLevel, so this
is evidence from a launch with `SHADERLEVEL=1` configured, not proof that the
original selected L1 or that the material's L1 path ran. No alpha or renderer
change is justified. Durable captures are in
`../open-gtr2-evidence/ao5_shaderlevel_20261227/original_run402/`; the in-drive
PNG SHA-256 is `98583839fb2d5f10ff73c596744b896298b863db845727099a3cb4dc0415afb8`.
The test-copy config was restored to `SHADERLEVEL=0`, the runtime lock was
removed, and no GTR2 process remained.

### Follow-up run with original trace preserved (2026-12-27)

Run 403 was refused before launch because its scratch telemetry path already existed; no files
were overwritten. Run 404 used the same visual-only recipe with the writable test copy's
`Config.ini` changed byte-preservingly from `SHADERLEVEL=0` to `SHADERLEVEL=1` and restored by an
exit trap. The Race monitor passed both session-name and enlarged-heading OCR, and the in-drive
capture completed. No telemetry or physics verdict was collected. The preserved original
`UserData/Log/trace.txt` has SHA-256
`18032344a3ca989a3c4b846f8485d263b3bd713c8257afd274b5c022e202d7fe`; it contains no
`SHADERLEVEL`/`ShaderLevel` marker. The frame SHA-256 is
`50588f0e02d7f3df6338a98eae5bc57991154c5698b887c8c1808e6d0ccb6aa6`. This confirms the configured
level-1 visual capture can be repeated with the session positively identified, but the log still
does not expose the effective shader level. Follow-up disassembly review found the `SHADERLEVEL=%d`
formatter among adjacent configuration `key=value` serializers; it should not have been treated as
a runtime logging path. Raw screenshots, pose sidecar, launcher log and original
trace are in `../open-gtr2-evidence/ao5_shaderlevel_20261227/original_run404/`. The config was
read back as `SHADERLEVEL=0` after completion; the runtime lock was removed.

### Static Config.ini ShaderLevel trace (2026-12-27)

Read-only disassembly found the key string at link address `0x66D26C` and a parser reference at
`0x41D840`. That routine calls `0x622B80` with the key and stores the parsed integer at object
offset `+0x10C` on a successful lookup (`0x41D855–0x41D85F`). A formatter at `0x41C621–0x41C630`
serializes `SHADERLEVEL=%d` from that same offset among neighboring config key/value fields. The
project RE spec `docs/specs/spec_pc_video.md` §9.12 documents the device-open mapping from the
parsed setting to a capability flag. Run 404's known `WINDOWEDMODE=1` and measured-valid
`VIDEOMODE=0` do not match the spec's exception for a windowed mode synthesized because it is
absent from the mode list. Therefore the level-1/DX7 cap is source-supported as applied in run
404, although no runtime readback exists. Under `docs/specs/spec_shaders.md` §1.3 this cap selects
the material's L0 shader; the owned Porsche glass GMT names that shader `L0CMAPT0`. Run 404's
original L0 selection is therefore source-predicted, not directly read back. The port also draws
this material at L0, so level selection alone does not explain its visible difference. A second
key reference at `0x5FA988` remains unidentified; the broad `+0x10C` search remains
nondiscriminating. Full address mapping and method are recorded in
`knowledge/topics/gtr2-binary-reverse.md`.

### Range-layout cross-check

The source description in `docs/specs/spec_modeles_voiture.md` §4.3 says each level record begins
with a first-stage index and stage count before its shader name. That does not match the measured
GTR2 2.10 material blocks here: the shader name is at block `+0`, and the final words at `+256/+260`
are the stage-type-map values. For the Porsche glass they are `(3,4)`, `(7,3)`, `(0,0)` across
L0/L1/L2. They are not self-evident stage ranges. This may be a layout/version distinction or a
problem in the older description; the current evidence cannot decide. No stage regrouping or GMT
parser change follows. This mismatch is recorded in `knowledge/topics/gtr2-gmt-format.md`.
