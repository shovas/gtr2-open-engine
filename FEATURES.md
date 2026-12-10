# Features

Brief, end-user-oriented overview of what this project provides today.

## Current

- **Open-GTR2 engine**: a Win64 `rfpc.exe` derived from Open-rFactor that reads a user-owned GTR2 install (read-only) and runs GTR2 race sessions (track + car + AI field) with real ground collision.
- **Two local Windows build paths**: the Linux cross-build (zig/ninja/cmake) and a pure-MSVC probe build (MSVC 14.52 under Wine), both producing a runnable `rfpc.exe`.
- **GTR2 content support**: GTR2 `.trk` scenes, GMT 2.10 geometry/materials, GMOTORMAS `.gtr` archives, and ground (HAT) built from the scene even when a track ships no `.tdf`.
- **RF1 regression support**: RF1 content keeps working as the regression canary.
- **Smoke + packaging tooling**: `scripts/smoke_{rf1,gtr2}_wine.sh` (quick/normal/full, any dist), `scripts/package_win64_release.sh` (zig), `scripts/package_msvc_release.sh` (MSVC), and `dist/open-gtr2-win64-msvc.zip` + checksums.
- **Open-rFactor reference documentation** and **local GTR2/ISI resource maps** for porting work.

## Planned / remaining

- Native Windows 10/11 GUI click-through validation (needs a Windows host).
- Original GTR2 UI/rFm selection flow (currently `--list` / `--track=... --veh=... --race --drive`).
- Broader GTR2 content coverage and higher-fidelity material/shader support.
- MSVC-built FFmpeg/SPIRV-Tools for the MSVC probe (currently `bink_none`, dynamic glslang).
