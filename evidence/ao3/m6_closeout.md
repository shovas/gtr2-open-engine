# M6 / AO3 Closeout — Reproducible MSVC 14 Runtime Shader Compilation & Provenance (2026-12-24)

**Status:** **MET (M6 [x], AO3 [x]) — verified locally under Wine on GTX 1060 Vulkan.**
**Plan reference:** `docs/MISSION.md` (2026-12-24b queue item 5), `docs/WORKER_UNBLOCK_BLUEPRINTS.md` (Blueprint 4 / B5).

## Summary

MSVC-built `rfpc.exe` now enforces real `glslang 16.7.0` C-interface headers at build time, proves the exact header path via `/showIncludes` + SHA-256 matching, embeds compile-time ABI verification (`offsetof(glslang_input_t, code) == 24`), records header + DLL SHA-256 provenance into `BUILD_INFO`, and compiles all track/menu/tone/sun-probe shaders from a **completely empty SPIR-V cache** at runtime with **zero failures**.

## Build & Provenance Evidence

- **Command:**
  ```bash
  env -u TMPDIR WINEPREFIX=/tmp/open-gtr2/wineprefix-aa2-client \
    ./scripts/build_pc_msvc_full.sh --mode normal --jobs 3 --out dist/rfpc_msvc
  ```
- **Toolchain:** MSVC 14.52.37025 (`$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025/bin/Hostx64/x64`) + VS2010/SDK7.1 headers & libs, static CRT (`/MT`).
- **Build result:** `ok=353 fail=0`, `link_exit=0`, wall time `3m07s`, staged `dist/rfpc_msvc/rfpc.exe` (`9,002,496` bytes, `sha256=8d8fda0584c647cdc397bf248fffda1d11897da717a95dadb0b9cf7f4aec2c9c`, embedded version `0.8.1 (27358c1)`).
- **Compile-time ABI tripwire:** `platforms/pc/src/vulkan/vk_prog.c:59-64` (`opengtr2_glslang_input_layout_check`: `offsetof(glslang_input_t, code) == 24` under `_WIN64`).
- **Hardened header enforcement (`27358c1`):** dead synthetic glslang stub removed from `scripts/build_pc_msvc_full.sh`; build fails if real `glslang/Include/glslang_c_interface.h` is missing.
- **`/showIncludes` proof (from build log `${TMPDIR:-/tmp}/open-gtr2/evidence/msvc_full_normal_20261224-214137.log`):**
  - Source header: `${TMPDIR:-/tmp}/open-gtr2/glslangpkg/mingw64/include/glslang/Include/glslang_c_interface.h`
  - Included by `vk_prog.c`: `.../zinc/glslang/Include/glslang_c_interface.h`
  - Verified SHA-256 match: `318b4dcc20e02d078c8b30478f94d9f8bf7dbf2135330eb51f4c6de1d10cff48`
- **Staged runtime DLL provenance (`dist/rfpc_msvc/BUILD_INFO`):**
  - `glslang_header_sha256=318b4dcc20e02d078c8b30478f94d9f8bf7dbf2135330eb51f4c6de1d10cff48`
  - `glslang_dll_sha256=27db71ac2bbac61ea2a058c098f4fbe65a4856c9337a29fe114f2b3332ef8c91`
  - `jca_enabled=0` (AQ1 parity: `game/jca.c` and `game/jca_tables_gpl2.c` excluded; `grep -i jca_ rfpc_msvc.map` returned 0 symbols).

## Cold Empty-Cache Runtime Verification

- **Host & Renderer:** Linux 5.14, Wine (`$HOME/wine/bin/wine`), NVIDIA GeForce GTX 1060 (`PCI 10de:1c03`), Vulkan 1.4.312, driver `NVIDIA 580.196.11`.
- **Test setup:** fresh `dist/rfpc_msvc/run/m6_cold_msvc/` containing **only** `autotest.txt` (`1 file`, 0 cached `.spv` files): `track=4Monza`, `veh=03064_NGT_PORSCHE_GT3.car`, `opponents=4`, `race`, `drive`, `quitafter=30`.
- **Raw log:** `${TMPDIR:-/tmp}/open-gtr2/evidence/ao3/m6_cold_msvc_20261224/log.txt`
- **Key observed lines:**
  - `vulkan: glslang module: ...\dist\rfpc_msvc\glslang.dll`
  - `vulkan: glslang 16.7.0 loaded (programs written as GLSL and mods' HLSL made into SPIR-V at run time)`
  - `session: Race begins (type 7, 4 AI); start standing, start location 0, walkthrough 1, reconnaissance 0`
  - `track: 693/693 meshes, 2482 batches, 372 materials, 343 tex, ..., programs 12 (failed 0), compile 213 ms, SPIR-V cache 13 read, 39 compiled, 39 kept`
  - `perf drive: 15.7 fps` ... `its probe's 2 pass(es)` (sun-probe fragment shader compiled and executed)
  - `textures made smaller 0, not loaded 0`
- **Cold-cache SPIR-V output:** **80 `.spv` files** generated from scratch in `run/m6_cold_msvc/cache/spirv/`.
- **Failure count (`does not compile` / `shader.*fail` / `failed [1-9]`):** **0**.

## Note on Build Dirtiness During Run

During this build, a sibling worker had an uncommitted modification in `platforms/pc/src/platform/plat_pc.c`, so `dist/rfpc_msvc/BUILD_INFO` honestly recorded `dirty=true`. That file is unrelated to `vk_prog.c`/glslang or `fsutil.c`/JCA, and no release package was produced from this dirty build (per stage rules).
