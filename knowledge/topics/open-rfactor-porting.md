# Open-rFactor porting baseline

## Purpose
Reference notes for adapting Open-rFactor (`../Open-rFactor`) into Open-GTR2.

## Verified facts (from ../Open-rFactor)
- Version: `0.8.0` (`VERSION`) at the local checkout; `0.8.1` (`ec971ca`) upstream. License: **GPL-3.0-or-later at 0.8.0, MPL-2.0 from 0.8.1 on**, plus `NOTICE` additional terms (attribution + modified-version marking). Open-GTR2 merged 0.8.1 on 2026-12-11 and its code is MPL-2.0.
- PC build: `platforms/pc/build_pc.ps1` (Release/Debug), CMake >=3.25, Python pkgs `ziglang==0.16.0` + `ninja`, Vulkan SDK (`VULKAN_SDK`).
- Source of truth: `cmake/sources.cmake` (`RFV_SOURCES_COMMON`, resim/video/platform lists). Common game code in `game/`; PC platform in `platforms/pc/`.
- Port toggles: `game/port.h` (named additions). Identity/version marker: `game/project.h`.
- Runtime: reads rFactor install (searches upward for `UIData\UI.OSC` or `GameRoot=`/`--root`); keeps own runtime state in `run/` next to exe.
- Checks: `tools/check_build.py`, `tools/ci_pc.py`, `tools/doc_refs.py`, `tools/simtest/` (needs `RFACTOR_ROOT`).

## Implications for Open-GTR2
- Preserve clean-room boundary: reuse/adapt Open-rFactor code under GPL/NOTICE; do not copy GTR2 binary/decomp code.
- Keep port additions explicit (port.h-style toggles) and evidence-backed.
- First adaptation targets likely: install detection/root markers (`UIData`/`.osc`/GTR2 equivalents), content paths, packaging, menu/UI text/assets, then format deltas.

## Open questions — status 2026-12-15
- GTR2 install root markers and minimal files needed for boot/menu — **answered by practice**: see
  `gtr2-menu-profile-flow.md` (the 51-layer menu loads, the profile flow) and `local-test-installs.md`
  (layout + measured sizes); this line stays only as the pointer.
- Which Open-rFactor assumptions are rFactor-specific vs ISI-generic (file names, shaders, vehicle/track
  formats) — **largely answerable from the fidelity gap list** (`evidence/y1_fidelity_gaps.md`, mirrored
  under `$HOME/open-gtr2-backups/`): its A/B rows are exactly the spec-vs-code deltas, and every one is
  dispositioned; no open remainder identified beyond the recorded-external pixel parity.

## Sources
- `../Open-rFactor/README.md`
- `../Open-rFactor/docs/CONTRIBUTING.md`
- `../Open-rFactor/cmake/sources.cmake`
- `../Open-rFactor/NOTICE`, `LICENSE` (review before code import)
