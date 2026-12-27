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

## Remaining blocker

The next evidence step is to launch the port with
`OPEN_GTR2_ALPHA_DIAG=WC_TEAM_WINDOWS_GL_A8` at the fixed Imola pose, capture
its output and confirm only the named material is affected. The current request
did not explicitly ask for runtime verification, and the standing execution
instruction forbids running tests unless asked. No Wine launch or visual result
was produced. Even a successful port capture would not establish parity because
the original active glass branch remains unobserved.

## Planner action

Resume with an explicitly authorized runtime verification of the diagnostic,
recording selected level, texture/stage, alpha-test state and pre-blend
interpretation. Do not change renderer behavior based on this diagnostic until
the original active glass branch is independently established. Full context is
in [`ao5_visual_gap_prioritization_20261227.md`](ao5_visual_gap_prioritization_20261227.md).
