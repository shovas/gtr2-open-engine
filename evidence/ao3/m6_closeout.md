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
