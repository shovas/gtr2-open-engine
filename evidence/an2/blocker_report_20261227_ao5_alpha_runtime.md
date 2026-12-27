# AO5 alpha diagnostic runtime blocker (2026-12-27)

## Status

**PARTIAL — code compiled; runtime behavior unverified.** This is not a native
Windows blocker and not evidence of a renderer defect.

## Work completed

- Added opt-in `OPEN_GTR2_ALPHA_DIAG=<material>` with a distinct program cache
  key. The Vulkan fragment emitter displays the selected material's post-shader
  alpha as grayscale; because diagnostic output alpha is 1.0, its normal blend
  factors do not describe normal glass compositing.
- Built with `scripts/build_pc_linux.sh --mode debug --jobs 4`; 300 steps
  completed and linked `dist/rfpc-debug/rfpc.exe`.
- Host capture inventory found no RenderDoc, apitrace or API-dump layer. The
  discrete NVIDIA GPU/driver is present, so this is not a software-renderer
  limitation.

## Source-level scope review (2026-12-27)

Re-read the implementation on the current tree (`game/shaders.c`,
`game/gfx.h`, and `platforms/pc/src/vulkan/vk_prog_glsl.c`):

- `key_family()` zeroes the entire program key before fields are set. In
  `shader_resolve()`, `diagnostic_alpha` is set only when the environment value
  is nonempty and case-insensitively equals `m->name`.
- `program_for()` compares the whole `GfxProgDesc` key with `memcmp()`, so the
  diagnostic variant cannot alias the ordinary program key. With the variable
  unset, that field remains zero and the ordinary key is requested.
- `fragment_glsl()` emits `outColor = vec4(vec3(o.a), 1.0)` only for the
  diagnostic key. The override follows shader evaluation, color clamp/HDR
  handling, fog, tint, and alpha-test discard. Discarded fragments remain
  discarded; surviving fragments show the resulting `o.a` as grayscale.
- The output alpha of 1.0 makes this an invasive visualization for a blended
  material: it does not preserve the original destination contribution. This
  remains a pre-blend value display, not the normal composited glass result.

This is source inspection only. It does not confirm that a runtime material
bind reaches the expected key, that the Vulkan program compiles on this path,
or that only the intended draw changes in a capture. The original executable's
active glass branch is also still not read back.

## Packaged original shader evidence (2026-12-27)

A later read-only inventory found that the owned install's root `gfx.gtr`
contains the exact L1/L2 Porsche glass definitions and their PS11/PS20 text
assets. The archive-backed formula review is recorded in
[`ao5_gfx_archive_shader_20261227.md`](ao5_gfx_archive_shader_20261227.md).
This corrects the loose-file-only conclusion that the original shader source
was unavailable. It establishes the source-level family behavior, but does not
verify original runtime selection, port diagnostic output, stage/sampler
mapping, or visual parity.

## Remaining blocker

The archive-backed stage/sampler contract is statically mapped for the
inspected cockpit glass material. A guarded source implementation now decodes
its contiguous level ranges in `gmt2_read_materials()` and loads root GTR2
`gfx.gtr` if `coreshaders.mas` is missing. This code has not been built or
runtime-verified. The runtime evidence step is to launch the port with
`OPEN_GTR2_ALPHA_DIAG=WC_TEAM_WINDOWS_GL_A8` at the fixed Imola pose, capture
its output and confirm only the named material is affected. No Wine launch or
visual result was produced. Even a successful port capture would not establish
parity because the original active glass branch remains unobserved.

## Planner action

Resume with an explicitly authorized runtime verification of the diagnostic,
recording selected level, texture/stage, alpha-test state and pre-blend
interpretation. Do not change renderer behavior based on this diagnostic until
the original active glass branch is independently established. Full context is
in [`ao5_visual_gap_prioritization_20261227.md`](ao5_visual_gap_prioritization_20261227.md).
