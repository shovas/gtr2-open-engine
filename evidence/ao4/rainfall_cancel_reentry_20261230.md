# GTR2 Grand Prix Rainfall cancellation reentry, 2026-12-30

## Question and method

The scoped Rainfall adapter cancels an unsaved preview when navigation leaves `SUMMARY_GRANDPRIX`. Two earlier private port runs left that page but stopped on whole-screen OCR before returning. This attempt used the port's existing opt-in `mpboxtest` page log as a deterministic transition witness. The reviewed external controller pinned the staged executable, input profile, options seed, menu and relevant source hashes; it owned an isolated Xvfb display and held the runtime lock. The card permitted one port launch, 120 seconds, 100 MiB of evidence and four screenshots, with no retry.

## Result and first stop

The single launch exited controller rc 1 after 12.80 seconds. The current staged executable SHA-256 was `4234ac4643610bb2e05ae3652a13e6f48c99e7c2e05578383752f9d92eee81fe`. The actual renderer log selected NVIDIA GeForce GTX 1060, Vulkan 1.4.312, driver 580.196.11. The held page logged `mpboxtest: page SUMMARY_GRANDPRIX (was -)`; the first cropped screenshot showed Donington Park and Rainfall NONE.

The first failed condition was the preview check. The controller dragged toward its planned 50% target, but the retained image visibly shows **Rainfall 40%** (and a separate Distance 50%); the Rainfall crop OCR returned `SE`, not `50%`. It stopped before clicking Options. There is no Options, Main Menu or reentered Summary transition in this run, and no cancellation verdict. This is a coordinate/readback failure of the private controller, not evidence of an engine cancellation defect. The one-run card is exhausted; do not authorize a same-card OCR or coordinate retry.

The saved profile at the before-preview checkpoint and the preserved work copy after the stop were byte-identical, SHA-256 `f509606ed02df5db735988e039d3826d7a366ffa021ebe5ef6507bbe53dc726b`. The original input profile differed after ordinary port startup normalization, so it is not the preview comparison baseline. No session/weather/load marker appeared. Two screenshots and 2.2 MiB of bundle data stayed within caps. The owned Xvfb `:1` and runtime lock cleared; the failed private scratch work remains for review.

## Evidence and decision

Raw bundle: `../open-gtr2-evidence/ao4_port_rainfall_cancel_structured_20261230/`; its `SHA256SUMS` independently passed `sha256sum -c` and the manifest file SHA-256 is `b598c39fd8da381dfc2aed63274f8ebff558d7110360e636acbc11e88593918c`. `RUN_REPORT.txt`, `runs/target_11/result.json`, log, stdout, PLR, screenshots and the failed scratch path are retained there. The image was independently viewed; the 40% reading is visually unambiguous even though OCR was not.

Source review still supports `game/nav.c::wetness_depart` calling `settings_gtr2_wetness_cancel()` on Grand Prix summary departure. Live cancellation on reentry remains unverified. Reopen it only under a distinct plan that first proves a stable Rainfall drag target/readback offline or uses direct state injection with an independently visible preview, while retaining structured page transitions and PLR comparison. The next active work moves to the separately identified original replay normal-playback path; no engine change follows this stopped UI run.
