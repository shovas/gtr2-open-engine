# Open-rFactor reference (local: `../Open-rFactor`)

This documents the local Open-rFactor checkout used as the parent/reference for Open-GTR2.

- **Path:** `$HOME/Open-rFactor` (sibling of this repo)
- **Remote:** `https://github.com/retromodding90/Open-rFactor` (`origin`)
- **Branch/HEAD at time of doc:** `main` / `152bfc8` ("A PC's gamepad acts in the car only through the player's bindings")
- **Version file:** `VERSION` = `0.8.0`
- **License:** GPL-3.0-or-later (`LICENSE`), with additional terms in `NOTICE` (keep "Open-rFactor, by retromodding90" mention and repo address; mark modified versions in `game/project.h`). Third-party notices in `THIRD_PARTY_NOTICES.md`. **Upstream relicensed the engine from 0.8.1 on to MPL-2.0** (the local checkout above is still 0.8.0; Open-GTR2 merged 0.8.1 `ec971ca` and is MPL-2.0 — `knowledge/topics/upstream-licensing.md`).
- **Status (from README):** PC version playable end-to-end (menus/profiles/career/championships/garage/setups, practice/qual/race vs AI, rules, pit stops, physics/tyre wear/damage, tracks/cars/mods, audio, wheel/FFB, multiplayer, dedicated server). PS Vita and Android in progress.

## What it is

A clean-room recreation of the rFactor 1 engine in C (x64 PC target, Vulkan). It reads a user-owned rFactor 1 installation (tracks/cars/mods/menus/profiles) and aims to behave like the original. It does **not** ship game assets and does **not** modify the source game installation; the PC version keeps its own runtime state in `run/` next to `rfpc.exe` (or in the Open-rFactor-managed copy's layout when using the launcher).

Key philosophy (from README/CONTRIBUTING): no copied original code; behavior is derived from observable evidence (files, telemetry, screen, study of a legally owned copy) and written as plain-language specs (`docs/specs/`) before implementation. Differences are fixed toward the original, not tuned by feel.

## Repository layout (real)

| Path | Role |
|---|---|
| `game/` | Shared game/engine code (platform-agnostic core). This is the bulk of the engine: physics, AI, replay/netcode, UI/menu, audio, rendering logic, formats, etc. |
| `platforms/pc/` | PC platform layer + Vulkan renderer + PC build (`build_pc.ps1`, `CMakeLists.txt`, `cmake/`, `shared/`). |
| `cmake/` | Shared CMake pieces: `sources.cmake` (source lists), `ffmpeg.cmake`, `lua.cmake`, `build_id.cmake`, `notices.cmake`, `themes.cmake`. |
| `packs/` | Runtime packs shipped beside the engine: `pitcrew/` (CC0/CC-BY, see `packs/pitcrew/LICENSE.md`), `weather/` (rain/thunder sounds), `steering/` (stock-car steering data), `wheels/` (wheelbase metadata). |
| `docs/` | Manuals/specs: `PORTING.md` (canonical per-subsystem manual), `PORTING_PC.md`, `specs/` (behavior specs), `MULTIPLAYER.md`, `MODS.md`, modding guides, theme docs, `CONTRIBUTING.md`, `ROADMAP.md`, translation notes. |
| `tools/` | Dev/test tools: `simtest/` (physics test bench), `smoke.py`, `simlog_diff.py`, `ci_pc.py`, `check_build.py`, `doc_refs.py`, fuzzers, analysis scripts, telemetry plugin, etc. |
| `themes/` | UI themes (desk/retro/telemetry/timing_board). |
| `.github/workflows/` | `build-check.yml` (Linux compile/check, no game files) and `build-pc.yml` (Windows PC build). |
| `VERSION` | Release version (`0.8.0`). |
| `README.md` | User-facing build/run/docs entry point. |

## Architecture notes (high-signal)

- **Source of truth for sources:** `cmake/sources.cmake` defines `RFV_SOURCES_COMMON` (shared C code, including render logic but no platform syscalls/GL calls), `RFV_SOURCES_VIDEO` (`game/bink.c`), `RFV_SOURCES_VITA`/`RFV_SOURCES_VITAGL` for Vita, and `RFV_SOURCES_RESIM` (`game/physrp.c`, `game/physrp_mb.c`) for the PC-only server re-simulation copy. PC build consumes common + its own Vulkan/platform sources.
- **Platform abstraction:** `game/plat.h` / `game/gfx.h` separate platform/rendering from common game code. Common code is standard C with no `sce*`/vitaGL calls.
- **Port toggles:** `game/port.h` names every port addition/behavior toggle (the "What's new compared to the original" table in README maps user-visible features to these names). Keep additions explicit and switchable.
- **PC float/ABI choices:** PC defines `MB_DOUBLE`, `PHYS_DOUBLE`, `AI_EVAL_DOUBLE` (see `cmake/sources.cmake` / `docs/PORTING.md`) to match original x87/double-sensitive behavior where required.
- **Re-simulation:** PC builds a renamed copy of player physics (`physrp`/`physrp_mb`, `RFV_RESIM_COPY`) used by netcode cheat checks (`docs/MULTIPLAYER.md`).
- **Runtime model (PC):** `rfpc.exe` finds game root by searching upward for `UIData\UI.OSC` (or `GameRoot=` in `rfpc.ini` / `--root`). It reads the game install; keeps its own profiles/log/caches in `run/` next to the program. Any `rfpc.ini` key can be passed as `--Key value`.
- **Launcher vs engine:** `Open-rFactor.exe` (installer/launcher), `cartool.exe`, and `dedicated.exe` are separate closed programs shipped in releases; this repo builds the engine (`rfpc.exe`) and includes `game/cartool_public.c` / `game/dedicated_public.c` stubs/interfaces as needed.

## Build (PC, from source)

Documented in `README.md` ("Build rfpc from source") and `platforms/pc/build_pc.ps1`.

**Requirements (Windows):**
- Python 3 with `pip install ziglang==0.16.0` and `pip install ninja` (`zig cc` is the compiler)
- CMake >= 3.25
- Vulkan SDK (headers + `glslang.dll`); set `VULKAN_SDK` (default in script: `C:\VulkanSDK\1.4.363.1`)
- Git for Windows (`sh` used for FFmpeg configure on first build)

**Commands (run from repo root on Windows):**
```powershell
powershell -File platforms\pc\build_pc.ps1                # Release -> dist\rfpc\rfpc.exe
powershell -File platforms\pc\build_pc.ps1 -Config Debug  # Debug  -> dist\rfpc-debug\rfpc.exe (Vulkan validation layer)
```

Build notes:
- CMake fetches SDL3, zlib, FFmpeg, Lua at fixed versions (SHA-256 checked); no system install required.
- Output `dist\rfpc` contains the program, libraries, four packs, and `licenses/`.
- To run a source-built engine against a game install: place `rfpc` folder into an rFactor 1 install (fresh/vanilla recommended) next to `rFactor.exe`, or point `GameRoot=` / `--root`.

## Checks / developer commands

No game files required:
```sh
python -I tools/check_build.py --zlib <zlib-source>   # compile common code + test bench with zig cc
python -I tools/ci_pc.py vulkan-sdk <dir>             # fetch Vulkan SDK pieces (Windows CI helper)
python -I tools/ci_pc.py build --vulkan-sdk <dir>     # Windows PC build (warnings fail)
python -I tools/doc_refs.py                           # validate doc heading references
```

Game-install-dependent / local validation:
- `tools/simtest/` — physics test bench run against an rFactor install (`RFACTOR_ROOT`); see `tools/simtest/README.md`. Same inputs must give the same race down to the byte across worker-thread counts.
- `tools/smoke.py` — PC smoke run.
- `tools/simlog_diff.py` — compare simulation log lines.

CI (`.github/workflows/`):
- **Build check** (`build-check.yml`, Linux, on changes): runs `tools/check_build.py` + Python tool compile checks + `tools/doc_refs.py`.
- **PC build** (`build-pc.yml`, Windows, on PC-relevant changes): runs `tools/ci_pc.py` build; warnings fail.

## Conventions / constraints worth preserving

- **No PRs accepted upstream** (CONTRIBUTING states repo receives version commits from author). For Open-GTR2 this is a reference only.
- **Clean-room rule is strict:** never copy original game code/assets; never attach game files in reports.
- **Specs first:** behavior is described in `docs/specs/` then implemented.
- **When porting behavior, compare to original evidence** (telemetry/video/screen), not intuition.
- **`game/port.h` is the feature-toggle registry** — new port behaviors get named toggles.
- **Generated/fetched deps are pinned** (SHA-256) via CMake; don't casually float versions.
- **Packs have their own licenses** (especially `packs/pitcrew/LICENSE.md`); preserve notices.

## Files to read first when adapting to GTR2

1. `README.md` and `docs/PORTING.md` / `docs/PORTING_PC.md` — what the engine claims/implements.
2. `cmake/sources.cmake` — authoritative source grouping and PC compile definitions.
3. `platforms/pc/CMakeLists.txt` + `platforms/pc/build_pc.ps1` — actual build graph/flags.
4. `game/port.h` / `game/project.h` / `game/plat.h` / `game/gfx.h` — port toggles, identity, platform boundaries.
5. `game/main.c`, `game/race.c`, `game/physics.c`, `game/ai.c`, `game/menu.c`, `game/content.c` — top-level flow (then drill down by subsystem).
6. `docs/specs/` — behavior contracts for tricky subsystems.
