# Features

Brief, end-user-oriented overview of what this project provides today.

## Current

- **Open-GTR2 engine**: a Win64 `rfpc.exe` derived from Open-rFactor that reads a user-owned GTR2 install (read-only) and runs GTR2 race sessions (track + car + AI field) with real ground collision.
- **GTR2's own menus**: the original menu loads from the game's UIData archives (all 51 layers, artwork and fonts), first start opens the forced profile popup, and profile list/LOAD/DELETE work — not a text-only screen.
- **Experimental Driving School slice**: stock lessons load with timing feedback, and a failed O13 attempt was returned through the school monitor and LEAVE TRACK confirmation to Main Menu with player input. Grading parity, progression, earned GOLD and later race reentry remain unverified.
- **Two local Windows build paths**: the Linux cross-build (zig/ninja/cmake) and a pure-MSVC build (MSVC 14.52 under Wine), both producing a runnable `rfpc.exe`.
- **GTR2 content support**: GTR2 `.trk` scenes, GMT 2.10 geometry/materials, GMOTORMAS `.gtr` archives, and ground (HAT) built from the scene even when a track ships no `.tdf`.
- **RF1 regression support**: RF1 content keeps working as the regression canary.
- **Verified release packages**: `dist/open-gtr2-win64.zip` (zig) and `dist/open-gtr2-win64-msvc.zip` (MSVC) with checksums, a content audit script (`scripts/verify_release_artifact.sh`) and truthful `BUILD_INFO.txt` provenance (a dirty tree is refused).
- **Smoke + packaging tooling**: `scripts/smoke_{rf1,gtr2}_wine.sh` race smokes and `scripts/smoke_gtr2_ui_wine.sh` UI regression smoke (quick/normal/full, any dist), `scripts/package_win64_release.sh`, `scripts/package_msvc_release.sh`.
- **One command for the checks**: `scripts/ci_preflight.sh --mode quick|normal|full` runs what GitHub's `build-check.yml` runs (plus the docs check) — **all eight steps locally, libFuzzer included since Z2's rootless clang** — and `tools/check_all.py --mode quick|normal|full` runs the whole set — builds, readability figures, manuals' references, the physics bench (with `--baseline`) and the race smoke — on Linux as well as Windows.
- **Crash dumps are readable**: `tools/minidump_bt.py <crash.dmp> <map>` turns a Windows access violation into a named call stack, and the MSVC build now writes the link map it needs.
- **Open-rFactor reference documentation** and **local GTR2/ISI resource maps** for porting work.

## Planned / remaining

- Native Windows 10/11 GUI click-through validation (needs a Windows host; the scripted click-through itself runs and reaches a race under Wine).
- The menu-driven race entry (Race Weekend -> event -> race) reproduced on a **native** Windows host; under Wine it already works, and a chosen session can always be started with `--list` / `--track=... --veh=... --race --drive`.
- Higher-fidelity GTR2 material/shader support (the content-coverage part is done: all 34 track variants and all 145 cars raced and evidenced — V4, W1/W2).
- Video playback (Bink/FFmpeg): **supported in the zig-cross-built package** — `open-gtr2-win64.zip` ships FFmpeg's `avcodec-61.dll`/`avformat-61.dll`/`avutil-59.dll` and the engine decodes GTR2's Bink files (verified 2026-12-15 under Wine: the menu background `main.bik` plays at 800x140, 25 fps, frames decoding through the mixer). The MSVC package builds its player against `bink_none` (no MSVC-built FFmpeg) and plays no video.
