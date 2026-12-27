# AO5 first matched-scene visual gap slice (2026-12-27)

## Decision

The highest-priority observed gap is the Porsche 03064 cockpit windscreen
upper band: it is opaque black in the original frame and shows the sky through
it in the port frame. This is a scene-matched rendering observation, not yet a
pixel-exact parity result or a demonstrated shader defect. The dashboard is a
second, separate observation: it appears substantially darker in the port.
Do not adjust exposure, glass alpha, shader aliases, or GMT stage grouping from
these captures alone.

## Capture contract and evidence

| Contract field | Original GTR2 | Port | Match status |
| --- | --- | --- | --- |
| Track | Imola, 2004 FIA GT Championship Round 8 | Imola | Matched |
| Player car | Porsche 03064 NGT GT3-RS | `03064_NGT_PORSCHE_GT3.car` | Matched by the run setup records |
| World pose | Run 300 sidecar latest sample at `et=16.122 s`, CG `(-240.630,-27.330,424.820)`, heading `168.91°` | `putpose` at the same CG, yaw `0.193560 rad` | Matched to displayed telemetry precision; heading conversion is documented in the camera-pose evidence |
| View | Cockpit is visible; profile `Starting View=1` and `defviews.cam` imply nominal cockpit record, FOV `62°`, pitch `-0.07 rad` | Temporary camera fixture used FOV `62°`, pitch `-0.07 rad`; port runtime `camlog` verified it | Nominally matched; original live camera enum/FOV were not read back |
| Output size | `1280×1024` PNG | `1280×1024` JPEG | Matched dimensions; encoding differs |
| Frame timing | Capture sidecar pairs the image with the latest flushed 5 Hz telemetry sample; this is not a render-frame timestamp | Fixed pose test frame; no synchronized original frame clock | Not synchronized |
| Time/weather and graphics options | Not captured in the run-300 sidecar | Not captured in the pose-test metadata | Unverified |

Original image: `../open-gtr2-evidence/ao5_camera_pose_20261227/original_run300/indrive.png`,
SHA-256 `034c4ee9afd09a00e1f9671613818198f96299a43f6c8c3720a85c2b62c4b6b1`.
Port image: `../open-gtr2-evidence/ao5_camera_pose_20261227/port_pose_tests/shared_cg_yaw_0.19356.jpg`,
SHA-256 `d07cc0ed6a6d8431cca04b01fe0dd240bf08bd66322b5d30c556950a7f20a796`.
The images visibly share the pit wall, grandstand and garage opening at the
telemetry-derived pose. The original upper band is opaque black; the port
reveals sky. These are the selected paired visual evidence.

## Prioritized gaps and next work

1. **Windscreen band alpha/material path — selected first.** The port-side
   runtime watch confirms the exact `WC_TEAM_WINDOWS_GL_A8` material reaches a
   car bind with its stage-0 DXT5 texture and `(5,6)` source-alpha blend. The
   current port resolves it to L0; the owned original executable/config
   evidence predicts L0 for the level-1 visual run, but does not directly read
   back the original material's active branch. The observed image difference
   does not identify which implementation is wrong.
2. **Cockpit/dashboard luminance.** It is visibly darker in the port image,
   but camera state, weather/time and render options are not fully controlled;
   keep this independent from the glass investigation.

The concrete missing prerequisite before a renderer fix is a controlled
same-pose capture with the exact original and port glass draw state known at
the material boundary: original active shader/material branch and port
fragment alpha/blend result. A new archive-backed review of the owned root
`gfx.gtr` now establishes exact L1/L2 definitions and source-level RGB/alpha
behavior; the original trace still has no effective `ShaderLevel` readback,
and the port bind trace does not capture fragment output. Static range words
and GFX StageState now map this material's groups as 0–2 (L0), 3–6 (L1), and
7–9 (L2), with L2 types matching diffuse/specular/cube samplers. The port
previously ignored those ranges and did not load the root GTR2 `gfx.gtr` core
shader archive. A guarded source patch now decodes complete contiguous ranges
and adds the root-archive fallback; it compiles and the exact cockpit mesh loads
through the runtime parser. In the 62-degree diagnostic run, shader watch
reported the material's selected L0/stage-0 program and exact base texture, but
did not show L1/L2 binding or the shader's fragment output. Use the observed
glass material as a fixture and do not generalize beyond the inspected corpus.
The initial cockpit control/diagnostic screenshot did not expose a clear
changed region; the corrected Swingman pair below now demonstrates a visible
grayscale region on the target rear window. A known-linear target or direct
readback would still be needed to interpret precise numerical alpha. Pair the
port evidence with a fresh original run using the same car, pose and configured
graphics level, retaining the run sidecar. If the original branch/output still
cannot be observed, report that exact limitation rather than applying a guessed
shader or alpha change. Existing shader and render-path analysis is in
[`ao5_windscreen_material_20261227.md`](ao5_windscreen_material_20261227.md)
and [`ao5_gfx_archive_shader_20261227.md`](ao5_gfx_archive_shader_20261227.md);
pose derivation and limitations are in
[`ao5_camera_pose_probe_20261227.md`](ao5_camera_pose_probe_20261227.md).

## Port diagnostic feasibility review (2026-12-27)

Read `game/spin_draw.c:bind_part_material()` and
`game/shaders.c:shader_resolve()` against the existing shader-watch output.
The opt-in exact-car-bind watch runs before `shader_bind_lit()` and reports the
material index, texture handle, selected level, stage-0 index and blend factors;
it does not observe a fragment. In `game/shaders.c:shader_pixel_body()`, the
selected family emits a local `float4 o`. The Vulkan source emitter
`platforms/pc/src/vulkan/vk_prog_glsl.c:fragment_glsl()` then assigns that
value to `outColor`. There is no current host-side callback or buffer that
reads each draw's fragment alpha back to the CPU. A useful alpha diagnostic
therefore needs an explicitly scoped GPU capture path (or a graphics capture
tool with per-draw shader inspection); extending the existing text log cannot
answer it. This source review does not establish the original fragment result
or justify a material change.

Checked the host's capture options after the source review: `renderdoccmd`,
`qrenderdoc`, and `apitrace` are absent from `PATH`. `vulkaninfo --summary`
reports only the Mesa device-select and NVIDIA Optimus/present instance layers;
there is no API-dump or capture layer installed. It identifies a discrete
NVIDIA GPU with driver 580.196.11, so the current evidence limit is missing
capture tooling rather than a software renderer.

Added an opt-in diagnostic variant: when `OPEN_GTR2_ALPHA_DIAG` exactly names
a material, its `GfxProgDesc` gets a distinct cache key and the Vulkan fragment
emitter replaces the final output with `vec4(vec3(o.a), 1.0)`. It is off by
default and uses a distinct program key. The grayscale encodes `o.a` after
material shading, fog/tint and alpha-test evaluation, immediately before the
output override; it is therefore a pre-blend alpha diagnostic, not the normal
composited glass result. In the observed glass bind, factors `(5,6)` are
`SRC_ALPHA` / `INV_SRC_ALPHA`. Since the diagnostic writes alpha `1.0`, those
same pipeline factors now select the diagnostic RGB fully and suppress the
destination RGB. The blend-factor configuration is retained, but its effective
behavior is intentionally changed. This can visualize the shader's surviving
fragment alpha, but must not be described as preserving normal glass blending
or as evidence about the original executable's output. The initial 62-degree
Imola cockpit pair confirmed a distinct diagnostic program (`prog=5` versus
control `prog=4`) and the exact material bind but showed no distinct grayscale
region (normalized RMSE 0.00484; about 0.146% of pixels changed). A temporary
Swingman-camera attempt using `camfix=0` also stayed in Cockpit; the reader uses
`atoi()`, so zero means Cockpit. Those captures are excluded from exterior
analysis.

A corrected paired run used `camfix=3 camfixnow`; both camera logs report
`Swingman` at session clock 4.02–4.05 s. Shader watch reports program 4 for the
control and 5 for the diagnostic, with the same exact bind: material
`WC_TEAM_WINDOWS_GL_A8`, level 0/stage 0, `PORSCHE_996GT3RS_WINDOWS.TGA`,
blend 5/6, alpha test off. Both runs had zero failed programs. The rear-window
region is visibly gray only in the diagnostic capture. Full-frame normalized
RMSE is 0.02911 and AE 0.0188163 (about 1.88% of pixels); for the 220x78 crop
at offset (530,470), normalized RMSE is 0.175955 and AE 0.123202 (about 12.32%
of pixels). This confirms visible output from the named port diagnostic on the
target draw, not a raw GPU alpha readback or original-GTR2 behavior. Do not
infer parity from this diagnostic. The exterior pair and logs are preserved in
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ao5_alpha_diag_swingman_corrected_pair_20261227/`.


## Compile and port runtime result (2026-12-27)

Built with `scripts/build_pc_linux.sh --mode debug --jobs 4`. CMake compiled the
Vulkan source and linked `dist/rfpc-debug/rfpc.exe`; 300 build steps completed.
The script emitted a separate provenance warning that existing
`dist/rfpc/rfpc.exe` came from `dac43d1` while HEAD was `790d66b`; that
pre-existing release output was not the debug target and was not modified. The
runtime pair, including the temporary 62-degree camera fixture and exact
`shaderwatch` fields, is documented in
[`blocker_report_20261227_ao5_alpha_runtime.md`](blocker_report_20261227_ao5_alpha_runtime.md).
