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
- Win64 package built (zig cross-build): `dist/open-gtr2-win64.zip` (PE32+ x64). GTR2+RF1 Wine smokes PASS (`session: Race begins`, `perf drive`).
- GTR2 menu script loads: `GTR2 install detected (using UIData/gtr2ui.mnu)`, `layers 16 attrs 203`, `fonts 31`; no stub fallback.
- `menustart` autotest evidences menu-loaded race start. Evidence: `$HOME/tmp/opencode/evidence/gtr2_menustart_keylines.txt`.
- JCA decrypt implemented (transparent in `read_file()`); real Race07 encrypted TRK decrypts byte-identical to reference; Race07 Anderstorp 2007 reaches `Race begins` + repeated `perf drive`.
- RF1 regression PASS (`scripts/smoke_rf1_wine.sh --mode quick`).
- **Pure MSVC toolchain/build probe (local, no sudo):** real MSVC 14.52 Hostx64/x64 cl/link/lib installed via msvc-wine at `$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025/bin/Hostx64/x64/`. `scripts/build_pc_msvc_full.sh` builds zlib+lua static libs with MSVC.
  - Compile progress (evidence logs): 40/163 (VS2010) -> 103/60 -> 129/34 (`msvc_full_normal_20261208-203942.log`) -> 142/21 (`...211705.log`) -> 148/15 (`...213812.log`) -> 155/8 (`...220140.log`) -> 157/6 (`...225320.log`) -> 161/2 (`...233436.log`, only `race.c`+`CpuArch.c`) -> **162/0 game C objects** (`...000955.log`, game/platform-only source set; link failed: missing platform objs/deps) -> **177/3** (`...002206.log`) -> **178/2** (`...005529.log`, after SDK7.1/VC include+shim fixes and vk_core atomic fix; fails: `plat_pc_dinput.c` still trips SDK7.1 `propidl` parse under MSVC14, `vk_prog.c` fails against incomplete glslang resource-limits stub; link still missing MSVC SDL3/ffmpeg/glslang/spirv-tools/vulkan symbols).
  - Manual MSVC14 verification: `race.c` and `third_party/lzma/CpuArch.c` compile with MSVC14 (objects produced). DX import libs generated (`dinput8.lib`,`dxguid.lib`).
  - Current blocker: no pure-MSVC linked `rfpc_msvc.exe`. Needs remaining compile fixes (dinput/SDK header conflict, glslang headers/build) + MSVC-built SDL3/ffmpeg/glslang/spirv-tools libs and Vulkan loader/import wiring.

## Remaining gaps (blockers)
- **Native Windows 10/11 x64 validation:** no Windows host here (manual/external).
- **Real GUI click-through menu proof:** no GUI automation; `menustart` is host-side automated menu-loaded evidence.
- **Full pure-MSVC linked `rfpc.exe`:** remaining portability/dep issues (apps/race remaining VLAs; bink ffmpeg config/header wiring for MSVC; dr_mp3/CpuArch intrinsics-header mismatch), then build SDL3/ffmpeg/glslang with MSVC and link/smoke.
- **GTR2 UI/mod-rFm/material/shader/UV fidelity and exhaustive content matrix:** partial/heuristic.

## Plan (detailed, ordered)

### 1) Make MSVC build compile all game/platform C sources (this host)
1. Fix remaining VLAs in `apps.c` and `race.c` (heap/fixed buffers; no behavior change).
2. Fix bink/ffmpeg include config for MSVC probe (`avconfig.h` path; or compile with `HAVE_FFMPEG`-appropriate guards when headers unavailable).
3. Fix dr_mp3/CpuArch intrinsics mismatch (use `DR_MP3_NO_SIMD`, and for CpuArch use compatible include path / disable intrinsics / compile with matching toolchain includes).
4. Re-run `scripts/build_pc_msvc_full.sh --mode normal` after each batch; record ok/fail delta.
**Acceptance:** `compile objects: ok=163 fail=0` (or explicit remaining blocker with evidence).

### 2) Build/link deps for MSVC and produce a linked rfpc.exe (this host)
1. Build zlib/lua (done) + SDL3/ffmpeg/glslang/spirv-tools with MSVC14 (scripted). Reuse fetched `_deps` sources.
2. Generate missing x64 import libs (dinput8/dxguid/etc.) in script.
3. Link `rfpc_msvc.exe`; smoke under Wine (`--list`, GTR2 race+drive, RF1 race+drive) and compare keylines.
**Acceptance:** PE32+ x64 MSVC-linked exe runs smokes with `Race begins` + `perf drive`.

### 3) Automate menu-path / selection proof further (this host)
1. Extend autotest with menu-action command invoking loaded gtr2ui.mnu action handlers.
2. Save keyline evidence; keep RF1 smoke PASS.
**Acceptance:** keylines show menu action + `Race begins`/`perf drive`.

### 4) GTR2/Race07 fidelity (evidence-driven)
1. Pick one concrete install-present defect (from logs).
2. Before/after keylines, minimal fix, rebuild, GTR2 quick smoke + RF1 quick smoke.
**Acceptance:** specific defect fixed; no regression.

### 5) Native Windows validation (manual, blocked here)
1. Copy `dist/open-gtr2-win64.zip` (or MSVC-built exe) to Win10/11 x64.
2. Run GTR2/RF1 smokes and GUI menu click-through; capture `run/log.txt`.
**Evidence:** Windows log keylines/screenshot.

## Execution rules
- No game assets committed. No push unless explicitly requested.
- After code changes: rebuild, run relevant quick smokes, update docs/CHANGES as needed, commit.
