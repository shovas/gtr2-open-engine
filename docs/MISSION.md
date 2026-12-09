# Current Mission (Open-GTR2)

## Objective (active)
Produce a Windows 10/11 x64 release of Open-GTR2 that can run GTR2 original game content (primary: `../isimotor/GTR2Steam`) with RF1 as regression (`../isimotor/RF1Vanilla`), using clean-room evidence-backed implementation.

## Current evidenced state (2026-12-09)
- Code/build baseline is in-repo and cross-builds on Linux: `./scripts/build_pc_linux.sh --mode release --jobs 4` PASS.
- GTR2 bootstrap/menu path is evidenced: `gtr2ui.mnu` loads, menu-driven RaceWeekend starts (`$HOME/tmp/opencode/evidence/gtr2_menustart_keylines.txt`); RF1 quick smoke PASS (`scripts/smoke_rf1_wine.sh --mode quick`).
- Packaging/smoke tooling exists: `scripts/package_windows_release.sh`, `scripts/smoke_rf1_wine.sh`, `scripts/smoke_gtr2_wine.sh`, `docs/WINDOWS_RELEASE.md`.
- Pure-MSVC local probe (`scripts/build_pc_msvc_full.sh`, MSVC 14.52 + VS2010/SDK7.1 headers/libs under Wine): scripted normal run now compiles and links (`ok=185 fail=0`, `PASS: .../rfpc_msvc.exe`, link_exit=0; log `$HOME/tmp/opencode/evidence/msvc_full_normal_20261209-083952.log`). The produced MSVC exe starts under Wine and reaches RF1 track load (`Toban_Long_24.gdb/.SCN`) but stalls before race start (no `session: Race begins`/`perf drive`; smoke stdout `$HOME/tmp/opencode/evidence/msvc_rf1_scriptedbuild.txt`, run log tail `dist/rfpc_msvc/run/log_1.txt` ends at track load). Zig-built `rfpc.exe` still passes RF1 quick smoke (`session: Race begins` + `perf drive` present). Remaining MSVC blockers: post-track-load runtime stall/deadlock (relay shows `fputs("rfpc unknown")` wait on critical section), missing MSVC-built ffmpeg/glslang/spirv-tools libs (probe uses `bink_none`; glslang dynamic).
- Native Windows 10/11 x64 GUI click-through validation is a manual/external blocker (no Windows host/GUI automation here).

## Next steps (in order)
1. **Pure-MSVC link**: fix `scripts/build_pc_msvc_full.sh` so it compiles required shared sources (`platforms/pc/shared/orf_*.c`), defines `RFV_RESIM_COPY`, uses working dxguid/bcrypt/SDL3 import libs, and provides CRT/math shims; rerun until `rfpc_msvc.exe` links (no ffmpeg -> `bink_none`, glslang loaded dynamically).
2. **Smoke MSVC exe**: run `rfpc_msvc.exe` against RF1 quick smoke and GTR2 bootstrap/menu smoke under Wine (`--game-dir` / wrapper script as needed); capture logs/evidence.
3. **Package Windows release**: produce `dist/open-gtr2-win64.zip` (and MSVC exe variant if linked) with checksums/manifest; verify contents.
4. **Final regression/docs**: run quick checks (`python3 scripts/check_docs.py --mode quick`, relevant smoke), update `docs/MISSION.md`/`CHANGES.md`/`CAPABILITIES.md`/`WINDOWS_RELEASE.md` with exact evidence and remaining manual blocker, then commit (no push).

## Guardrails
- Clean-room only; no original game assets/binaries/decompiled output committed; read-only installs.
- No push unless explicitly requested in the current prompt.
- Prefer relative paths; document unavoidable absolute/toolchain paths.
