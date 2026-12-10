# MSVC probe build (pure MSVC under Wine)

Local path: `scripts/build_pc_msvc_full.sh` (MSVC 14.52 Hostx64/x64 `cl/link/lib` under Wine,
with VS2010 + SDK 7.1 headers/libs and the x64 import libs from `sdk7-x64lib-full`).
Package: `scripts/package_msvc_release.sh` -> `dist/open-gtr2-win64-msvc.zip` (+ `.SHA256SUMS.txt`).
Smoke: `scripts/smoke_{rf1,gtr2}_wine.sh --dist dist/rfpc_msvc`.

## Why it exists
The mission requires a locally built Windows x64 release. The Linux cross-build (zig) already
produces `dist/rfpc/rfpc.exe`; the MSVC probe proves the same C sources build and run with a real
Microsoft compiler/linker (no clang/zig), which is what a native Windows build would use.

## Link/runtime quirks in this MSVC + old-SDK/msvcrt mode (all evidenced)
- **strtof returns 0**: `strtof("166.0")` gave 0 while `strtod` gave 166, so physics parsed mass/engine
  as 0. Fix: default `strtof` -> `(float)strtod` shim in `msvc_compat.h` (disable with
  `OPENGTR2_MSVC_NO_STRTOD_SHIM=1` for A/B); plus an `__cdecl strtof` in the stdio shim.
- **fabsf unresolved** at link: dedicated `math_shim.c` providing `__cdecl fabsf` (guard `#ifdef fabsf #undef`).
- **stdio deadlock**: UCRT `__acrt_iob_func` mapped to msvcrt `__iob_func()`; msvcrt-safe `vsnprintf/snprintf`.
- **strtok_r/strtok_s mismatch**: the shim delegated to MSVC `strtok_s` (different context arg) -> infinite
  loop in `ter_commit()`. Fix: manual in-place tokenization in `game/track.c` + a portable `strtok_r` shim.
- **_strnicmp AV under Wine**: `apps.c veh_mod_id()` uses a local case-insensitive compare.
- **va_copy/static_assert**: compat macros in the shim header.

## Precision / parity defines
The MSVC probe compiles with `PHYS_DOUBLE MB_DOUBLE AI_EVAL_DOUBLE` (the PC build's
`RFV_DEFINITIONS_PC`), matching the zig build's double-precision simulation. Mixing objects built
with different defines caused ABI mismatch (a former "fix25b" pre-`perf drive` crash): always
rebuild the whole set with one define set.

## Build reproducibility
The validated binary is produced by a clean scripted run of `build_pc_msvc_full.sh` (each run uses a
fresh timestamped TMP dir). Manual relinks were used during debugging; do not ship a manual relink
without a matching clean-build log.

## Debug toggle
`~Crash Debug` (`PORT_CRASH_DEBUG`, default 0) enables CrashRecovery relocation detail (wheel ground
probes, body pose/velocity). Off by default: the count is the game's, with no per-check overhead.
A one-time `nan-pose` note is always written if a pose goes non-finite (regression detector).
