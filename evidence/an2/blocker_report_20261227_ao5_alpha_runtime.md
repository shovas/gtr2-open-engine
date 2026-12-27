# AO5 alpha diagnostic runtime status (2026-12-27)

## Status

**PARTIAL — the port diagnostic compiles, binds, and produces a visible change
over the target rear-window region; numerical per-fragment readback and the
original active glass branch remain unverified.** This is not a native Windows
blocker and not evidence of a renderer defect.

## Source behavior

`OPEN_GTR2_ALPHA_DIAG=<material>` is off by default. For a case-insensitive
exact material-name match, `shader_resolve()` sets a distinct field in the
whole program key. The Vulkan emitter replaces final output with
`vec4(vec3(o.a), 1.0)` after shader evaluation, fog/tint, and alpha-test
discard. The grayscale represents surviving pre-blend alpha; output alpha 1.0
changes the effective result of the material's configured `(5,6)` blend
factors (`SRC_ALPHA` / `INV_SRC_ALPHA`). It does not preserve normal glass
compositing.

## Runtime result (2026-12-27)

Two bounded Imola captures used the same `putpose`, 62-degree cockpit camera,
fixed weather seed `0x113493A4`, and `shotat=4`: one without the diagnostic and
one with `OPEN_GTR2_ALPHA_DIAG=WC_TEAM_WINDOWS_GL_A8`. The temporary
`default.cam` was derived from the writable test copy's `defviews.cam`; it was
removed after both runs and the car directory's original mode 555 was restored.
The owned source install was not modified.

Both runs exited 0. The normal program resolved as `prog=4`; the diagnostic
resolved as `prog=5`. Both exact-bind records show
`WC_TEAM_WINDOWS_GL_A8`, material index 3, selected level 0, stage 0,
`PORSCHE_996GT3RS_WINDOWS.TGA`, blend 5/6, alpha test off. Both had 0 failed
programs; the diagnostic run made 8 programs that were absent from its cache.
Renderer: NVIDIA GeForce GTX 1060, Vulkan 1.4.312, driver 580.196.11.

The cockpit-pair screenshots are 1280x1024. ImageMagick reports normalized RMSE
0.00484 and absolute-error metric 1,915 pixels (about 0.146%). Visual review
does not reveal a clearly isolated grayscale region attributable to the
diagnostic. The runs establish exact program selection and material binding,
but not that visible fragments of this material were changed in the captured
frame or what their output alpha was. These images are not original-GTR2 parity
evidence.

A follow-up pair first attempted to use a temporary Swingman `default.cam`
fixture, but both runtime camera logs remained `Cockpit`, FOV 45 degrees.
Inspection found that the current test-word reader parses `camfix=` with
`atoi()`; `camfix=0` explicitly holds Cockpit regardless of the camera file.
Those captures are excluded. The fixture was removed and the test-copy
directory mode was restored.

The corrected exterior pair used the same Imola pose, car, weather seed and
`shotat=4`, with `camfix=3 camfixnow`; both runtime logs confirm `Swingman` at
session clock 4.02–4.05 s. Both exited 0. Shader watch resolved the normal
material to program 4 and the diagnostic to program 5. Both exact-bind records
show material `WC_TEAM_WINDOWS_GL_A8`, index 3, level 0, stage 0,
`PORSCHE_996GT3RS_WINDOWS.TGA`, blend 5/6, alpha test off. Track summaries show
16 and 17 programs respectively, with zero failures in both runs.

In the paired 1280x1024 frames, the diagnostic makes the centered rear-window
region visibly gray while the control retains its normal dark appearance. Full
frame normalized RMSE is 0.02911 and ImageMagick AE is 0.0187955 (about 1.88%
of pixels). On a 220x78 crop at offset (530,470), normalized RMSE is 0.176058
and AE is 0.123239 (about 12.32% of pixels). This verifies a visible output
change in the target draw and demonstrates the diagnostic's post-shader alpha
surrogate on visible fragments. The JPEG and crop metrics are not a numerical
GPU readback of alpha and do not establish original-GTR2 behavior or parity.
The temporary fixtures were removed and the test-copy directory mode restored.

Run integrity: an exploratory pair invoked the lock wrapper from the debug
folder and therefore did not use the repository's shared lock; it is not the
cited result. A subsequent repository-root wrapper invocation had a shell
quoting error that launched a menu without the intended autotest file; that
process was stopped, its generated 163 MiB run folder was removed, and no data
from it is used. The cited control/diagnostic pair was rerun with the wrapper
from repository root holding `docs/locks/runtime.lock` across both runs; both
races exited 0 and the wrapper removed the lock on exit.

Pair output remains under
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ao5_alpha_diag_62_pair_20261227/`.
`control.jpg` SHA-256 is
`92791639459aad9da38d3fd6aecd2d32d20763e9d2daebd995ec13c150bbf329`;
`diagnostic.jpg` SHA-256 is
`5177ae8d7c3ec001042112e68d628d2ff29a7da4fa21e1558b6768481ec280d4`.

## Initial runtime setup failure and correction

The first ad-hoc debug staging directory lacked six transitive glslang/SPIR-V
DLLs. Wine returned `ERROR_MOD_NOT_FOUND 126` while the `glslang.dll` file
itself was present. Copying the dependencies already present in `dist/rfpc/`
to the local debug staging allowed the diagnostic program to compile. This was
a local staging issue; no build-script change was made.

## Preserved output

The successful exterior pair and compact logs remain under
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ao5_alpha_diag_swingman_corrected_pair_20261227/`.
`control.jpg` SHA-256 is
`a4eca2c22723a2f6678f4d83e0d8e927d174378367eb65e6db4247ab880f7f0d`;
`diagnostic.jpg` SHA-256 is
`95177d6a97d13a1e94aa53e6d76eb222b2e3d2ed5c1d9c8dd3a03d4223810c3e`.

## Remaining work

The focused port draw now visibly responds to the diagnostic; raw per-fragment
readback and the original active glass branch remain unobserved. Use a distinct,
evidence-backed route to inspect the original branch before claiming parity or
changing normal renderer behavior. Full context is in
[`ao5_visual_gap_prioritization_20261227.md`](ao5_visual_gap_prioritization_20261227.md)
and [`ao5_gfx_archive_shader_20261227.md`](ao5_gfx_archive_shader_20261227.md).
