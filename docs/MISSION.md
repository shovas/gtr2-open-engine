# Current Mission (Open-GTR2)

## Objective (active)
Produce a Windows 10/11 x64 release of Open-GTR2 that can run GTR2 original game content (primary: `../isimotor/GTR2Steam`) with RF1 as regression (`../isimotor/RF1Vanilla`), using clean-room evidence-backed implementation.

## Current evidenced state (2026-12-09)
- Code/build baseline is in-repo and cross-builds on Linux: `./scripts/build_pc_linux.sh --mode release --jobs 4` PASS.
- GTR2 bootstrap/menu path is evidenced: `gtr2ui.mnu` loads, menu-driven RaceWeekend starts (`$HOME/tmp/opencode/evidence/gtr2_menustart_keylines.txt`); RF1 quick smoke PASS (`scripts/smoke_rf1_wine.sh --mode quick`).
- Packaging/smoke tooling exists: `scripts/package_windows_release.sh`, `scripts/smoke_rf1_wine.sh`, `scripts/smoke_gtr2_wine.sh`, `docs/WINDOWS_RELEASE.md`.
- Pure-MSVC local probe (`scripts/build_pc_msvc_full.sh`, MSVC 14.52 + VS2010/SDK7.1 headers/libs under Wine): scripted normal run compiles and links (`ok=185 fail=0`, `link_exit=0`, `PASS: .../rfpc_msvc.exe`; log `$HOME/tmp/opencode/evidence/msvc_full_normal_20261209-093621.log`).
- MSVC runtime blockers fixed/evidenced this session:
  - CRT stdio deadlock fixed: shim maps UCRT `__acrt_iob_func` to msvcrt `__iob_func()`; msvcrt-safe `vsnprintf/snprintf` shim; Wine relay no longer shows `fputs("rfpc unknown")` + critical-section timeout.
  - Post-track-load stall root cause isolated by instrumentation: hang in `tdf_load()->ter_commit()` token loop (log showed `msvcdbg: ter_commit enter` then no progress). Cause: `strtok_r` shim delegated to MSVC `strtok_s` (incompatible context-arg semantics) -> infinite loop. Fix applied: manual in-place tokenization in `game/track.c:ter_commit()`; portable `strtok_r` shim in `scripts/build_pc_msvc_full.sh`.
- Verification in progress (not yet passing): scripted rebuild after fix running (`$HOME/tmp/opencode/evidence/msvc_full_normal_20261209-101500.log`). MSVC RF1/GTR2 smoke must be rerun after rebuild; previous MSVC RF1 smoke ended at `Toban_Long_24.gdb/.SCN` with `session: Race begins`/`perf drive` count = 0 (`$HOME/tmp/opencode/evidence/msvc_rf1_fix5.txt`), while zig baseline has 15.
- Remaining blockers: confirm RF1/GTR2 smoke pass for rebuilt MSVC exe; no packaged Windows release from MSVC path; missing MSVC-built ffmpeg/glslang/spirv-tools libs (probe uses `bink_none`; glslang dynamic); native Win10/11 GUI click-through validation is manual/external (no Windows host).

## Next steps (detailed, in order)
1. **Finish scripted MSVC rebuild (in progress).** Wait for `./scripts/build_pc_msvc_full.sh --mode normal --jobs 4` (`$HOME/tmp/opencode/evidence/msvc_full_normal_20261209-101500.log`) to PASS (`ok=185 fail=0`, `link_exit=0`).
2. **RF1 smoke acceptance gate (MSVC exe).** Run RF1 Wine smoke with rebuilt MSVC exe; pass only when `dist/rfpc_msvc/run/log.txt` contains `session: Race begins` and `perf drive`. Save evidence to `$HOME/tmp/opencode/evidence/`.
3. **If RF1 still stalls, debug next hang point.** Use targeted instrumentation / Wine debug at the new stall location; compare to zig baseline; apply minimal evidenced fix; rebuild and repeat.
4. **GTR2 smoke/regression.** Run `scripts/smoke_gtr2_wine.sh --mode quick` (and menustart/full as needed) for MSVC exe; confirm no missing-dll/early-exit regressions; capture evidence.
5. **Package Windows release (MSVC path).** Produce/verify `dist/open-gtr2-win64.zip` with required runtime DLLs/docs; record checksums/manifest and smoke evidence.
6. **Docs + verify + commit.** Run `python3 scripts/check_docs.py --mode quick`; update `docs/MISSION.md`, `CHANGES.md`, `CAPABILITIES.md`/release docs with exact commands/results/limits; commit each meaningful file-changing step (no push).
7. **External/manual only.** Native Windows 10/11 x64 GUI click-through validation and any symbolized Windows-native runtime debug that cannot be reproduced under Wine require a real Windows host/user action; report exact blocker/evidence.

## Guardrails
- Clean-room only; no original game assets/binaries/decompiled output committed; read-only installs.
- No push unless explicitly requested in the current prompt.
- Prefer relative paths; document unavoidable absolute/toolchain paths.
