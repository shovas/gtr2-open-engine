# AO5 road-asphalt discriminator (2026-12-23)

Defect persists in the current build. Pixel evidence (existing paused Imola grid frames,
road-centre rect 440,620-840,900):

| frame | mean lum | dark(<8) frac | lum histogram (16-wide bins) |
|---|---:|---:|---|
| port hud_slice2c | 0.071 | 0.48 | 0:57% 16:20% 32:19% |
| port hudmulticar6 | 0.043 | 0.56 | — |
| original run245 | 0.361 | 0.00 | 48:12% 64:18% 80:36% 96:10% ... |

Walls render fine in the same port frames (wall-left mean 0.430 vs orig 0.248). The road texture
is faintly present (lum 16-47 variation), not pure black: ~4x darker than original, not missing.

## gmtsurvey census (Imola, `ao5road/gmtsurvey.txt`, 30581 lines)

Distinct road materials (27): ROADGRD1/2, ROADPITCEMENT, ROADPITYELLOW(1), ROADPITARROW(1),
ROADPITPLAIN, ROAD4, ROADGAR — all `lvl=0 base=0 stages=9 shader=L0NOLIGHTING`, stages
diffuse(type1,op3)/ROAD_S(type2,op4)/ROAD_B(type5,op4)/MATH(type9,op4), then diffuse/spec/bump,
MATH(type15)x2. ROAD and B3ROAD: `stages=10 shader=L0DIFFUSET0` (ROAD.DDS twice as stage0/1).
Working walls (CWALLWALLGREEN04 etc.) have the same stage pattern and also lvl=0/L0NOLIGHTING.

Differences road vs working walls/garage:
- **w68 (mip_levels) = -1 on every road texture stage** (diffuse/spec/bump), vs walls 4-6 and
  garage floor 4. Port treats -1 as "all" (gmt.h), so this is a suspect, not yet a proven bug.
- Diffuse stage flags 0x20018 (road) vs 0x20014 (wallgreen); spec/bump flags otherwise similar.
- Textures themselves load fine: log shows `not loaded 0` throughout, no shader-compile failures.
- Texture content (extracted read-only from scratch install, `/tmp/open-gtr2/evidence/an2/ao5road/tex/`):
  ROAD.DDS 128x256 DXT1 9 mips mean lum 0.284; ROAD_S 0.347; ROAD_B 0.668; WALLGREEN04 0.229.
  Healthy mid-grey asphalt — not a content/load failure. (Mip-level extraction via ImageMagick
  returned level 0 for every index; deeper levels unchecked.)

## Read / next suspects (ranked, no code change this step)

1. Mip sampling for w68=-1 ("all") stages on the road textures — e.g. level selection/bias
   sampling a dark level or wrong level count vs DDS stored levels (9).
2. MATH stage ops (type9/15, op4) multiplying down on the road stage set.
3. L0DIFFUSET0 lighting term for up-facing road (walls also L0NOLIGHTING and fine; ROAD/B3ROAD
   are the L0DIFFUSET0 ones — but ROADGRD surfaces also cover the track, so check which material
   actually covers the start straight in the frame).
Next discriminator: force mip_levels=-1 -> explicit full count (or 1) for a test build and
re-measure road rect; or log sampled level. Sky defect (previous discriminator) is separate:
SkyAfter accounts for dark fraction only.

## Mip test (2026-12-23): ruled out

Temporary test build forced `mip_levels==-1 -> 1` (level 0 only) in both GMT readers
(`game/gmt.c`, reverted after the test). Same paused Imola capture (`ao5road_mip1/shot_00.png`,
SkyAfter=1):
- road-centre mean 0.064, dark 0.49 — identical to base ao5sky1 (0.065 / 0.49). **Mip-chain
  handling for w68=-1 is not the cause.**
- Side observation: top-strip dark fraction fell 0.23 -> 0.00 with level-0-only sky textures
  (mean similar 0.070 vs 0.078) — sky far-mip sampling does contribute near-black sky pixels,
  separate from the road defect.

New arithmetic suspect: if the road stage chain multiplies diffuse*spec*bump, the product of the
measured texture means is 0.284*0.347*0.668 = 0.066, matching the observed road-centre mean
(0.064-0.071) almost exactly. Walls share the stage pattern but their rect includes sky/trees,
so this needs a wall-only pixel check. Next discriminator: A/B the MATH (type 9/15, op4) stages
and/or op4 modulate chain for road-spec/bump stages (skip or identity), then re-measure.
No permanent rendering change made; test patch reverted (`git checkout game/gmt.c`).

## L0NoLighting test (2026-12-23): vertex lighting is ~half the darkening, not all

Temporary test build forced `drawn_name(level0) = "L0NoLighting"` (`game/shaders.c`, reverted
after). Identical paused Imola capture (`ao5road_nolight/shot_00.png`, SkyAfter=1):
- road-centre mean 0.065 -> **0.123** (orig 0.361; framing differs, within-port A/B valid),
  dark fraction unchanged 0.48 (rect includes dark cockpit area in both).
- road-low mean 0.069 -> 0.121 (orig 0.183).
- top-strip mean 0.078 -> 0.206, dark 0.23 -> 0.00 (orig 0.379/0.01); wall-left 0.324 -> 0.425
  (orig 0.248 — overshoots walls).

Read: level-0 DX7 vertex lighting (`light=1`, output diffuse*vCol with vCol lit per-vertex)
accounts for roughly half the road darkening (and most of the near-black sky pixels). The rest
(road still ~43% of diffuse texture mean 0.284) is in the SH_UNLIT `c*vCol` product itself
(mesh vertex colours / material colour as read by the port) or grazing-angle mip sampling.
Next discriminator: log/inspect road-mesh vertex colours as loaded (GMT colour attribute) vs
wall mesh colours, and A/B forcing vCol=white for L0NoLighting. No permanent change made;
test patch reverted and dist rebuilt from HEAD.

## vCol / tonemap / N.L tests (2026-12-23): all ruled out as the remaining factor

Identical paused Imola capture (`ao5road_vcolwhite`, `ao5tone_forcedoff`, `ao5road_sun1`):
- **vCol=white** (L0NoLighting forced + `col=float4(1)` for light==0 in shader_vertex_body):
  road-centre 0.118 vs nolight-only 0.123 — mesh vertex colours are ~white already. Ruled out.
- **Tone mapping forced off** (`vk_tone.c` T.on=0 temporary; rfvita_options.ini did not take
  effect for this choice): road 0.055 (darker than base 0.065), wall 0.224, top 0.037.
  The GT7 curve lifts midtones; it is not the darkening cause. Ruled out.
- **N.L forced to 1** (DX7 gouraud term in shader_vertex_body): road 0.061 vs base 0.065 —
  the sun term is already saturated. Ruled out.
- Material colours: GMT2 loader defaults diffuse/ambient to 1.0 (never reads file colours);
  classic reader reads float colours at +68/+84/+100. Road tint therefore ~white in the port.

Remaining arithmetic (texture mean 0.258): base 0.065 = 0.258 x ~0.25 (DX7 vCol) x ~1.0 (curve at
low input); nolight 0.123 = 0.258 x 1.0 x ~0.48 (curve at 0.258 input). The DX7 vCol factor ~0.25
with N.L already saturated points at the light-block terms downloaded per material
(`shader_light_block`: vDif/vAmb from material diffuse/ambient x scene light colours) — i.e. the
port computes ROAD's diffuse/ambient light terms ~4x darker than the original's D3D fixed-function
result, or the GMT2 material record's colour fields (ignored by the loader, defaulted white) are
being read from the wrong place for the *scene* light colours. Next step for a fix attempt:
log mp.dif/mp.amb per material (ROAD vs CWALLWALLGREEN04) at bind time and compare with the
tod scene colours (track_tod.c). All test patches reverted; dist rebuilt from HEAD.

## Light-block log + SUNV test (2026-12-23): sun shadow term ~0 explains the lit-path factor

Light-block diag (temporary, reverted): during driving I=1.000 constant (omni sun intensity is
the first directional light's intensity, not the sky cloud share), fAmb~0.46-0.49,
fSun~0.997/0.994/0.988, rAmb=rDif=1.000 (GMT2 defaults), rSpc=0. Outputs: amb~0.46, dif~0.997.
So the light-block terms themselves are healthy — the ~0.25x DX7 vCol factor is not there.

Remaining lit-vs-nolight difference is in the fragment: DX7 programs mix
`vCol = mix(vColS, vCol0, SUNV)` where vColS is ambient-only (shader_vertex_shade_body) and
SUNV = sun_term(shadow). Forcing SUNV=1 in the fragment (temporary patch, reverted):
- road-centre 0.065 -> **0.113** (nolight-only test: 0.123), road-low 0.069 -> 0.084,
  wall-left 0.324 -> 0.437 (nolight: 0.425), top-strip dark 0.23 -> 0.00.
Read: **SUNV ~ 0 in the base build** — the sun shadow term occludes everything, so DX7-lit
level-0 materials render ambient-only (~0.46x), matching the base/nolight ratio (0.53).
Arithmetic closes: base 0.065 ~ tex 0.258 x ambient-only ~0.5 x tonemap-curve ~0.5 at that input;
nolight/SUNV=1 0.12 ~ tex 0.258 x curve 0.48. Original 0.361 additionally has the D3D pipeline
(no tonemap compression at diffuse level, specular add).

## Tonemap-off recheck after slope-bias fix (2026-12-23, temp patch reverted, clean rebuild)

Same paused Imola protocol, rects as above (`ao5toneoff_afterfix/` vs `ao5slopefix1/` vs `ao5sky1/`):
- tonemap ON + slope-bias fix (`ao5slopefix1`): road-centre 0.102, road-low 0.053, wall 0.105, top 0.067
- tonemap OFF + slope-bias fix (`ao5toneoff_afterfix`): road-centre 0.053, road-low 0.027, wall 0.065, top 0.035 (dark_frac 1.0)
- tonemap ON + broken shadow (`ao5sky1`): road-centre 0.064

Read: with the shadow fix in place, tonemap still lifts midtones (ON ~2x OFF on road-centre).
Tonemap is not the remaining road-darkness cause; turning it off makes the gap to original (0.361) worse.
Remaining suspects unchanged: DL/vCol0-vs-D3D fixed-function difference, specular/stage-sum/other pipeline term.

Next fix step (planner): debug sun_term/shadow cascade sampling for DX7 programs
(vSh varying, cascade setup, depth bias) — cascades draw ("prof sun shadows: on... cascades"),
so suspect the sampling/compare or the vSh varying plumbing for light=1 programs, not the maps.
All test patches reverted; dist rebuilt from HEAD. Frames: `ao5road_sunv1/`, `ao5lightdiag3/`.

## Shadow-choice A/Bs (2026-12-23): cascades/clouds do not explain SUNV~0.25

Identical paused Imola protocol (road-centre mean / dark frac):
- base (ao5sky1): 0.065 / 0.49
- `~Cloud Shadows=0` (verified in log): 0.069 / 0.48 — cloud multiply ruled out.
- `~Dynamic Shadows=0` (verified): 0.078 / 0.48 — cascades contribute ~20% only.
- both off: 0.063 / 0.49 — paradoxically back to base (single-frame variance from the
  real-time dynamic sky/cloud state is ±0.01-0.015; do not over-read).
- SUNV forced 1.0 in fragment (previous test): 0.113 / 0.48.
- fog mix forced identity (temporary patch, reverted): 0.065 / 0.49 — fog ruled out.

Code read: `sun_term` (vk_prog_glsl.c) starts v=1, applies cascade PCF (`sun_share`) when
`s.k.x>0.5` mixed by strength `s.k.z`, then cloud-map multiply when `s.cl.x>0.5`.
`vk_sun_rows` zeroes k.x when no cascade image. Light-block diag: I=1.000 constant
(omni sun intensity = first directional light's intensity, not sky cloud share),
fAmb~0.46-0.49, fSun~0.997, rAmb=rDif=1.0 (GMT2 defaults), outputs amb~0.46 dif~0.997 —
healthy. So base SUNV~0.25 average over the road rect is inside `sun_share` PCF sampling
(depth compare/bias) or the s.k.z strength, not choice gating. Next step: histogram SUNV
for road pixels via a debug output channel, or log SunP k/radius/depth + cascade image
stats at capture. All test patches reverted; dist rebuilt from HEAD.

## Cascade debug encodes + slope-bias fix (2026-12-23): root cause found and fixed

Temporary debug encodes in the DX7 fragment (all reverted after capture; frames in
`ao5sunvdbg2/`, `ao5sunvhb1/`, `ao5sunvdd1/`, `ao5sunvctr1/`, `ao5sunvsign1/`,
`ao5sunvnc1/`, `ao5sunvpcf1/`). One capture (`ao5sunvdbg1`) is invalid — its
build-log mktemp failed and the previous binary ran — and was discarded.
Tonemapped encodings are qualitative; cross-run sky/sun state varies a little.

Findings:
- Joint 3-channel encode (cascade/cloud/SUNV): foreground road DX7 pixels are
  cascade≈0/cloud≈1 (82% green); upper road/walls cascade≈1/cloud≈0.
- Blocker height `hb` in the foreground shadow is millimetric (self-shadow, not
  tall casters); first-four-gather count `nc`≈1–2 (not the `nc>15.5` early-out);
  PCF lit fraction ≈0.07. The analytic `dz` plane slope was verified against the
  true ground-plane gradient (ratio 1.0).

Decisive A/Bs (normal rendering, road-centre / wall / top-dark):
- base (slope bias 1.0/1.75, LESS_OR_EQUAL): 0.065 / 0.324 / 0.23
- compare flipped to GREATER_OR_EQUAL only: 0.061 / 0.319 / 0.00 (road unchanged)
- slope bias 0 + flipped compare: 0.061 / 0.319 / 0.00 (flip breaks the lit path)
- **slope bias 0 + original LESS_OR_EQUAL: 0.107 / 0.395 / 0.00**

Root cause: the cascade pass's slope-scaled rasterizer depth bias is negated on
back-facing polygons; the track road lots are back-facing from the sun, so stored
road depth sits nearer than the receiver plane and the PCF reads shadow over the
foreground/start straight (level-0 road rendered ambient-only, SUNV≈0 there).
The original compare op was correct (reference-vs-sampled); flipping it breaks
the lit path, as the slope0+flip arm shows.

Fix (committed): `vkCmdSetDepthBias(cb, 0, 0, 0)` in `vkg_sun_cascade_begin`
(platforms/pc/src/vulkan/vk_frame_shadows.c) — no rasterizer bias; the reading
side's receiver-plane comparison + epsilon + normal offset carry the bias.
Validation (`ao5slopefix1/`, `ao5slopefix2/`): road-centre 0.103/0.105 (base
0.065; SUNV-forced ceiling 0.113), wall-left 0.390/0.397, top-strip dark 0.00,
0 shader-compile failures, `ci_preflight --mode quick` green. Renderer: NVIDIA
GeForce GTX 1060, driver 580.196, Vulkan, depth clamp on, cascades 5×4352.

Remaining AO5 gaps (separate): road still ~0.10 vs original 0.361 — the
tonemap/DL/vCol0-vs-D3D remainder (specular/stage sum), the dark sky (top mean
0.073 vs orig 0.379; SkyAfter contributor recorded earlier), grey AI cars and
windscreen/start-light artifacts untouched.
