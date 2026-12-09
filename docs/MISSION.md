# Open-GTR2 Mission (active)

## Objective
Build Open-GTR2 (clean-room Open-rFactor-based port targeting GTR2 original game files) so it runs GTR2 content, preserves RF1 regression, and progresses to a Windows 10/11 x64 release.

## Non-negotiables
- Clean-room only: no original game code/assets or decompiled original-binary output in repo.
- Game installs read-only; never commit game assets/binaries from proprietary installs.
- Prefer relative paths; document unavoidable absolute paths.
- Maintain docs: `CHANGES.md` (newest-first, timestamped), `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`.
- Tooling: `--mode quick|normal|full` (default normal), `--jobs=N` (default physical cores), `--nice` default 10 / `--ionice` default 3, progress <=1 line/sec, benchmark material jobs.
- Git: commit after each prompt that changes files (no empty commit). No push unless explicitly requested in the current prompt.

## Current evidenced state (2026-12-08)
- Win64 package built: `dist/open-gtr2-win64.zip` (PE32+ x64). GTR2+RF1 Wine smokes PASS (`session: Race begins`, `perf drive`).
- GTR2 menu script loads: `GTR2 install detected (using UIData/gtr2ui.mnu)`, `layers 16 attrs 203`, `fonts 31`; no stub fallback. Menu-loaded run reaches `Race begins` + `perf drive` (3Donington/Viper).
- JCA decrypt implemented (transparent in `read_file()`): real Race07 encrypted TRK (`2007_ANDERSTORP.trk`, ver 3, 86214 bytes) decrypts byte-identical to Python reference (SHA256 `f7f83d83b6664e3be6e0a2a12d4a19c4309f830b5eb2bfc2021ec6794aeef708`). Real Race07 Anderstorp 2007 (JCA-encrypted location) reaches `Race begins` + repeated `perf drive` in-engine (Wine overlay).
- MSVC toolchain found/assembled locally (no sudo): VS2010 x86_amd64 `cl.exe`/`link.exe` in `/<host>/home/<account>/tiw-gtr2/gtr2-recompile-deps/vs2010/` (VC includes/libs + SDK7.1 includes). Official `GRMSDKX_EN_DVD.iso` downloaded; 115 named AMD64 SDK import libs extracted/mapped. Pure MSVC x64 compile+link proven for non-trivial Win64 programs (GUI + WinSock2/Shell/CRT), runs under Wine (`EXIT=0`). Project `game/jca.c` and `game/jca_tables_gpl2.c` compile with x86_amd64 cl.exe.
- Smoke scripts: `scripts/smoke_gtr2_wine.sh`, `scripts/smoke_rf1_wine.sh` (quick PASS).

## Remaining gaps
- Native Windows 10/11 x64 validation not performed on a real Windows host.
- No automated GUI click-through menu selection-to-race. Menu script loads and `menustart` autotest evidences menu-loaded race start (`gtr2_menustart_keylines.txt`); manual Windows GUI click-through proof still needed.
- No pure-MSVC full `rfpc` project build wiring (toolchain/libs proven; deps/build wiring incomplete).
- GTR2 UI/mod-rFm/material/shader/UV fidelity gaps; exhaustive car/content matrix not done.

## Plan (next steps)

### 1) Native Windows 10 x64 validation (manual, blocker)
1. Copy `dist/open-gtr2-win64.zip` to Win10/11 x64 and extract.
2. Run:
   - `rfpc.exe --list --root C:\Games\GTR2`
   - `rfpc.exe --root C:\Games\GTR2 --track=3Donington --veh=03004_GT_VIPER.car --race --drive --loglevel 2`
   - `rfpc.exe --root C:\Games\RF1 --track=Toban_Long --veh=form06_01.veh --race --drive --loglevel 2`
3. Manual menu proof: launch `rfpc.exe --root C:\Games\GTR2`, navigate gtr2ui.mnu to start race.
**Evidence:** `run/log.txt` with `GTR2 install detected (using UIData/gtr2ui.mnu)`, `session: Race begins`, `perf drive`.

### 2) Automated menu-path smoke (this host) — DONE (2026-12-08)
- Added `menustart` autotest command (`game/main.c`).
- Evidence: `$HOME/tmp/opencode/evidence/gtr2_menustart_keylines.txt` shows `GTR2 install detected (using UIData/gtr2ui.mnu)`, `autotest: menustart ...`, `session: Race begins`, repeated `perf drive`.
- RF1 quick smoke PASS after change.
**Remaining:** real GUI click-through proof on Windows desktop (manual).

### 3) Pure-MSVC x64 build wiring (incremental) — PARTIAL (2026-12-08)
- Added `scripts/build_pc_msvc.sh` (quick probe) and `scripts/build_pc_msvc_full.sh` (full source build attempt).
- **Toolchain (local, no sudo):** real MSVC 14.52 Hostx64/x64 cl/link/lib installed via msvc-wine at `$HOME/opt/msvc/`; VS2010+SDK7.1 headers/libs reused; dinput8/dxguid x64 import libs can be generated via `lib.exe`.
- **Compile proof:** zlib+lua built as MSVC static libs. MSVC14 compiles 129/163 game/platform C sources (C11 mode). Earlier VS2010 compiled 40/163.
- **Blockers (full linked rfpc.exe):** (1) MSVC does not support C VLAs used across game code (main/ai/apps/physics/race/etc. still fail); (2) missing MSVC-built SDL3/ffmpeg/glslang static libs; (3) no MSVC-built Vulkan/SDL3 runtime deps; (4) cmake configure not viable with wine-wrapped cl.exe.
**Remaining:** replace/guard VLAs for MSVC C (or compile those units as C++/clang-cl), build SDL3+ffmpeg+glslang with MSVC, then link.

### 4) GTR2/Race07 fidelity (evidence-driven)
1. Pick one concrete unresolved case (e.g. Race07 Anderstorp GDB/SCN warning or a GTR2 missing texture/material with install asset present).
2. Capture before log/keylines, implement minimal fix, rebuild.
3. Rerun affected case + GTR2/RF1 quick smokes.
**Evidence:** before/after keylines; no regressions.

### 5) Packaging/docs
- After code changes: rebuild, quick smokes, `./scripts/package_win64_release.sh`, update `CHANGES.md`/`CAPABILITIES.md`/`WINDOWS_RELEASE.md` as affected.
- No game assets committed; no push without explicit request.
