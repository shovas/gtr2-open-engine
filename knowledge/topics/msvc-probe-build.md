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
  as 0. Fix: default `strtof` -> `(float)strtod` shim in the generated `msvc_compat.h` (disable with
  `OPENGTR2_MSVC_NO_STRTOD_SHIM=1` for A/B); plus an `__cdecl strtof` in the stdio shim.
  **The A/B was run on 2026-12-12 and the shim is load-bearing — keep it** (`evidence/s3_strtof_ab.txt`):
  without it RF1 gives `crash-track=7412 player-crash=1961 player_path=0 ai_path=3222922784` and GTR2
  `crash-track=13097 player-crash=1844 ai_path=2847169402` (both FAIL); with it both PASS. **The flag only
  works because `build_pc_msvc_full.sh` now passes `/DOPENGTR2_MSVC_NO_STRTOD_SHIM` to `cl.exe`** - the shim
  is a `#ifndef` in a generated header, and an environment variable reaches the shell but never the C
  preprocessor: the first A/B built two byte-identical exes and proved nothing.
- **fabsf unresolved** at link: dedicated `math_shim.c` providing `__cdecl fabsf` (guard `#ifdef fabsf #undef`).
- **stdio deadlock**: UCRT `__acrt_iob_func` mapped to msvcrt `__iob_func()`; msvcrt-safe `vsnprintf/snprintf`.
- **strtok_r/strtok_s mismatch**: the shim delegated to MSVC `strtok_s` (different context arg) -> infinite
  loop in `ter_commit()`. Fix: manual in-place tokenization in `game/track.c` + a portable `strtok_r` shim.
  **The 0.8.1 merge re-opened this (found 2026-12-12):** taking upstream's `ter_commit` brought the
  `strtok_r` calls back, and **nothing in the tree declares `strtok_r`** - MSVC's `<string.h>` has
  `strtok_s` only - so C assumed `int strtok_r(...)`, the token pointer was truncated and sign-extended,
  and `strchr(tok, '=')` walked a bogus address: the MSVC package's RF1 smoke died 4 s in with an access
  violation inside `strchr` (`ter_commit` <- `tdf_load` <- `track_load` <- `race_load`). Evidence: the
  per-object log's `track_gdb.c(438): warning C4047: '=': 'char *' differs in levels of indirection from
  'int'` (3 sites, 6 warnings - the only implicit declarations in the whole build) and the crash minidump
  the build writes (`run/crash.dmp`, fault address `0xffffffffbcc3b481` = a heap pointer cut to 32 bits).
  Fix now: `msvc_compat.h` (force-included, `#ifdef _MSC_VER`) declares `strtok_r`; the shim's
  implementation was already correct and mingw's `<string.h>` already declares it for the zig build.
  Symbolising the minidump needed a `/MAP` link of the **same objects in the script's order** - a naive
  `find | sort` gives a different object order, a different layout and useless symbols. **This is now a
  command: `python3 -I tools/minidump_bt.py <crash.dmp> <rfpc_msvc.map>` prints the exception, the module it
  hit and the stack** (the faulting `Rip`, then every stack slot that points at this program's *code*, each
  resolved to the nearest public). `scripts/build_pc_msvc_full.sh` links with `/MAP` by default and logs the
  map's path, so every future build has the pair. Validated on the bug itself: a pre-fix build's crash gives
  `strchr+0x9 <- ter_commit+0x1cd <- tdf_load+0x72f <- track_load+0x78c <- race_load+0x2c1`, the same chain
  `log.txt` prints as RVAs (`evidence/t1_minidump_bt.txt`).
  **A map only symbolises dumps from its own link.** The saved `extract/p5final/.../run/crash.dmp` has no
  matching map (its build never wrote one; the one experimental map here is from a different object order -
  its exe's `.text` differs in 3.4 MB of 6.4 MB), and symbolising it with the wrong map returns confident,
  wrong names - check `exe_sha256`/the link before trusting a result.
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
