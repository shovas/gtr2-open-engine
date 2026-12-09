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
- `menustart` autotest command evidences menu-loaded race start (gtr2ui.mnu loaded -> `autotest: menustart` -> `Race begins` -> `perf drive`). Evidence: `$HOME/tmp/opencode/evidence/gtr2_menustart_keylines.txt`.
- JCA decrypt implemented (transparent in `read_file()`): real Race07 encrypted TRK decrypts byte-identical to reference (SHA256 `f7f83d83b6664e3be6e0a2a12d4a19c4309f830b5eb2bfc2021ec6794aeef708`); Race07 Anderstorp 2007 reaches `Race begins` + repeated `perf drive` (Wine overlay).
- RF1 regression PASS (`scripts/smoke_rf1_wine.sh --mode quick`).
- **Pure MSVC toolchain/build probe (local, no sudo):** real MSVC 14.52 Hostx64/x64 cl/link/lib installed via msvc-wine at `$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025/bin/Hostx64/x64/`. `scripts/build_pc_msvc_full.sh` builds zlib+lua static libs with MSVC and compiles **148/163** game/platform C sources compile with MSVC14 (`/std:c11`) (latest log: `$HOME/tmp/opencode/evidence/msvc_full_normal_20261208-213812.log`; was 129/163, then 142/163). `main.c/settings.c/simmath.c/sky.c/physics.c` verified manually; remaining fails: ai.c apps.c bink.c d3dxdxt.c mbody.c net.c physics.c physrp.c physrp_mb.c port.c race.c simmath.c dr_mp3.c CpuArch.c (VLAs/portability/dep-header).

## Remaining gaps (blockers)
- **Native Windows 10/11 x64 validation:** no Windows host here (manual).
- **Real GUI click-through menu proof:** no GUI automation; `menustart` is the host-side automated menu-loaded evidence.
- **Full pure-MSVC linked `rfpc.exe`:** 34/163 sources still fail to compile under MSVC C (primary: C VLAs not supported by MSVC; also bink.c needs ffmpeg headers, dr_mp3 intrin header mix, minor portability). Missing MSVC-built SDL3/ffmpeg/glslang libs and full SDK wiring. dinput8/dxguid x64 import libs can be generated.
- **GTR2 UI/mod-rFm/material/shader/UV fidelity and exhaustive content matrix:** partial/heuristic.

## Plan (detailed, ordered)

### 1) Make MSVC build compile all game/platform C sources (this host)
1. Fix portability blockers in source (guarded, no behavior change on existing toolchains):
   - `__attribute__` no-op under `_MSC_VER` (done in `game/port.h`).
   - Replace C VLAs in failing sources with fixed-size stack buffers / `_alloca` / heap fallback (start with `main.c`, `ai.c`, `apps.c`, `physics.c`, `race.c`, `simmath.c`, `settings.c`, `career.c`).
   - Fix dr_mp3/CpuArch intrin/header issues by using MSVC14 intrinsics headers or guarded fallbacks.
   - Fix bink.c ffmpeg include path (use build deps headers) or compile with `HAVE_FFMPEG`-appropriate guards for MSVC probe.
2. Re-run `scripts/build_pc_msvc_full.sh --mode normal` after each batch; record ok/fail delta and remaining errors.
3. Add `--nice/--ionice` handling and job control in script (already has args; ensure used).
**Acceptance/evidence:** compile failures reduced toward 0; log shows `compile objects: ok=163 fail=0` (or explicit remaining blockers).

### 2) Build/link deps for MSVC and produce a linked rfpc.exe (this host)
1. Build zlib/lua (done) and then SDL3/ffmpeg/glslang/spirv-tools with MSVC14 (scripted). Reuse fetched sources in `build/pc-linux/release/_deps` where possible.
2. Generate missing x64 import libs (dinput8/dxguid/others) via `lib.exe /def` in script.
3. Link `rfpc_msvc.exe` with MSVC link.exe.
4. Smoke under Wine: `--list`, GTR2 race+drive, RF1 race+drive; compare keylines to zig-built exe.
**Acceptance/evidence:** PE32+ x64 linked by MSVC toolchain, `run/log.txt` shows `Race begins` + `perf drive` for GTR2/RF1.

### 3) Automate menu-path / selection proof further (this host)
1. Extend autotest with a menu-action command (e.g. `menu action <id>` / `menu start`) that invokes loaded gtr2ui.mnu action handlers when menu is loaded.
2. Save keyline evidence (menu loaded, action invoked, session begins).
**Acceptance/evidence:** keylines show menu action + `Race begins`/`perf drive`; RF1 smoke still PASS.

### 4) GTR2/Race07 fidelity (evidence-driven)
1. Pick one concrete install-present defect (from logs).
2. Before/after keylines, minimal fix, rebuild, GTR2 quick smoke + RF1 quick smoke.
**Acceptance/evidence:** specific defect reduced/fixed; no regression.

### 5) Native Windows validation (manual, blocked here)
1. Copy `dist/open-gtr2-win64.zip` (or MSVC-built exe) to Win10/11 x64.
2. Run GTR2/RF1 smokes and GUI menu click-through.
**Evidence:** Windows `run/log.txt` keylines/screenshot.

## Execution rules
- No game assets committed. No push unless explicitly requested.
- After code changes: rebuild, run relevant quick smokes, update docs/CHANGES as needed, commit.
