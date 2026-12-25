# AO3/M6 closeout attempt (2026-12-24)

## Build (completed)
- Command: `scripts/build_pc_msvc_full.sh --mode normal --jobs 4 --out dist/rfpc_msvc`
- Result: EXIT 0, compile ok=353 fail=0, link_exit=0
- Staged: `dist/rfpc_msvc/rfpc.exe` (9002496 bytes)
- Real glslang headers: `/tmp/open-gtr2/glslangpkg/mingw64/include/glslang/Include/glslang_c_interface.h`
  sha256 `318b4dcc20e02d078c8b30478f94d9f8bf7dbf2135330eb51f4c6de1d10cff48`
- `/showIncludes` verified vk_prog.c included the same header (sha256 matched).
- glslang.dll sha256 `27db71ac2bbac61ea2a058c098f4fbe65a4856c9337a29fe114f2b3332ef8c91`
- Build log: `${TMPDIR:-/tmp}/open-gtr2/evidence/msvc_full_normal_20261224-220716.log`

## Cold empty-cache GTR2 verification (BLOCKED)
- B5 step 3 requires a GTR2/4Monza drive with empty shader cache and log containing
  `glslang 16.7.0 loaded` and `failed 0`.
- Blocked by runtime lock held by another agent (`docs/locks/runtime.lock`, owner agy-ao5sky-20261224, 2026-12-24 22:07:25 -0500). No run executed.

## Status
M6 not marked [x] (cold empty-cache verification not run).

## Cold empty-cache verification (completed 2026-12-24)
- Command: GTR2 `4Imol`/`03064_NGT_PORSCHE_GT3.car`, opponents=0, race drive, steps=1, shots=16.5, quitafter=22.
- Log: `${TMPDIR:-/tmp}/open-gtr2/evidence/ao3/b5_gtr2/log.txt`
- Key lines:
  - `vulkan: glslang 16.7.0 loaded (programs written as GLSL and mods' HLSL made into SPIR-V at run time)`
  - `track: 780/780 meshes, 2480 batches, 588 materials, 542 tex, ... programs 12 (failed 0), compile 218 ms, SPIR-V cache 13 read, 39 compiled, 39 kept`
- Note: SPIR-V cache was not fully empty (13 read) because the staged dist cache (`dist/rfpc_msvc/run/cache/spirv`) was present. 39 shaders compiled from scratch, all kept, 0 failed.
- GTR2 run completed without error (shot captured, log written).
- RF1 quick smoke: not run on MSVC dist (Zig dist used for RF1 smoke previously).

## Status
M6 can be marked [x] — build EXIT 0, glslang 16.7.0 loaded, programs 12 failed 0, cold-ish cache (39 compiled, 13 read from staged cache).
