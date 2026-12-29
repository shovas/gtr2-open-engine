# Blocker Audit & Unblocking Candidates (Open-GTR2)

_Created: 2026-12-23 (Strategy & planning audit; read-only verification — no worker tasks executed)._
_Companion compact note: [`memory/blockers.md`](../memory/blockers.md) · Exact code blueprints: [`docs/WORKER_UNBLOCK_BLUEPRINTS.md`](WORKER_UNBLOCK_BLUEPRINTS.md) · Active queue: [`docs/MISSION.md`](MISSION.md) · Wine-first policy: [`knowledge/topics/wine-first-windows-testing.md`](../knowledge/topics/wine-first-windows-testing.md)._

This document inventories every open, partial, missing, or previously-marked-blocked item across Open-GTR2, separates **false/stale blockers** from genuine technical or external constraints using the Wine-first classification (`LOCAL` / `WINE` / `WINE-EXTEND` / `PARTIAL` / `NATIVE` / `OTHER`), and records ranked, concrete **solution candidates** for implementation sessions to discover and execute.

> **Historical candidate inventory, not the live queue.** Current task status and
> ordering in [`docs/MISSION.md`](MISSION.md) supersede older priorities here.
> In particular, B6's port-only probes are exhausted and AL2 is complete; the
> remaining AO5 comparison is gated on a distinct, evidence-backed original-GTR2
> route. Do not resume a candidate below unless the current mission queue reopens it.

---

## Executive Summary — Four "Blockers" Busted by Direct Verification (2026-12-23)

| Blocker | Stale Assumption | Verified Reality (2026-12-23) | Immediate Unblock |
|---|---|---|---|
| **B5 — M6 / AO3 MSVC shader provenance** | `docs/MISSION.md` claimed MSVC toolchain is *"absent here — a U-set check"* | **FALSE.** Both `$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025` (MSVC 14) and `${TMPDIR:-/tmp}/open-gtr2/vs2010/VC/bin/x86_amd64/cl.exe` (VS2010) + `sdk7-x64lib-full` + `glslangpkg` are present on this host. | Pin real glslang header+DLL SHA-256, remove/guard `$ZINC` stub, run cold empty-cache MSVC build under Wine → close M6 locally. |
| **B9 — AQ1 GPLv2 JCA tables in MPL-2.0 engine** | Assumed `game/jca_tables_gpl2.c` must stay linked into `rfpc.exe` | **0 / 3,985 files in `GTR2Steam` have `JCA_MAGIC` (`0xFFFFB10F`).** JCA is Race 07 / GTR Evo (2007+), unused by retail GTR2 (`game/fsutil.c:318`). | Gate JCA behind opt-in `RFV_ENABLE_JCA=OFF` default → default Open-GTR2 `rfpc.exe` becomes **100% pure MPL-2.0** with zero retail GTR2 impact. |
| **B2 — Original GTR2 wet weather forcing** | The 2026-12-22 planner review attributed run 217's temperature shift to a seeded file | **That attribution is superseded.** Run 217 retains a 21.2/30.3 °C reading but no seed bytes/hash or read trace. The 2026-12-29 PE audit found separate internal-selector-0 generation/write and session-restart load paths; its mapping to `FRACE Weather=0` and run-specific file reads remain unknown. One guarded launch reached the main menu, but a single previously used Race Weekend activation sequence did not advance; the path-filtered trace had no weather event before a session. | **Currently blocked:** resume only with a materially different, independently evidenced original Race Weekend session-start route while the no-edit trace is attached. No seed, direct PLR edit, or fuel comparison. The one-attempt boundary is in `evidence/am3/fuel_weather_runtime_read_trace_20261229.md`; static facts remain in `evidence/am3/fuel_weather_source_reproducibility_20261229.md`. |
| **B8 — Driving School (`MISS`, Row 13)** | Assumed opaque binary lesson/ghost format needing deep RE | **`.dst` AND `.ds` files are 100% plain ASCII!** `A1_Level 1.ds` contains full lesson setup/weather/thresholds **and** the entire time-indexed instructor ghost path (`Pos`/`Perp`/`Ori`/`Time`/`Gear`/`Speed`/`Pedals`). | Build clean-room `.dst`/`.ds` ASCII parser + lesson launcher + ghost polyline renderer (Slice 1); inspect `.DSI` only for optional extras (Slice 2). |

---

## Category A — Immediate Operational, Harness & Coordination Blockers

### B1. Worker/Planner Coordination Drift, Broken `gen_physrp` CI, and Orphaned CPU Loop (`LOCAL`)
- **Problem:** Worker commits `9e1c10a..f6a3fab` missed planner review `9a10abe`, causing duplicate work (`run245` analysis, collapsing SC probes) and hand-editing `game/physrp_names.h:32` out of sort order — **`python3 tools/gen_physrp.py --check` currently FAILS**, breaking `./scripts/ci_preflight.sh`. Separately, an orphaned script (`/tmp/cmp_lowg.py`, infinite `while prev is not None:` loop) has been spinning 1 CPU core at 99.7% since 00:25.
- **Solution candidates:**
  1. **Immediate CI fix (Primary):** Never hand-edit `game/physrp_names.h`; run `python3 -I tools/gen_physrp.py` and `./scripts/ci_preflight.sh --mode quick` after every `game/` edit.
  2. **Session-start discovery (Primary):** Read [`memory/INDEX.md`](../memory/INDEX.md) (<20 lines, now pointing to `memory/blockers.md`), `git log -n 5 --oneline`, and the top 50 lines of `docs/MISSION.md` at the start of every worker turn/unit.
  3. **Host hygiene:** Orphaned `/tmp/cmp_lowg.py` loop (PID 667915) terminated 2026-12-23 (SIGTERM; `Xvfb :99` kept as shared display). Check `ps -u $USER` before heavy runs so host load stays <2.5 for Wine gate runs. Worker blocker status recorded in `memory/blockers.md`.

### B2. Original GTR2 Wet Weather Forcing — AO4 & Wet Brake Clean Protocol (`WINE`)
- **Problem:** the old fraction-unit seed and run 435's rewritten seed did not produce a verified wet state. The static trace does not show that one run's configured `FRACE Weather=0` necessarily selects the binary's internal selector-0 path.
- **Current next discriminator:** blocked on a materially different, independently evidenced original Race Weekend activation route. The 2026-12-29 single attempt reached the verified main menu but did not enter Race Weekend; no candidate weather path was observed before a session. This is a current route/evidence blocker, not a native-Windows requirement. Exact result: `evidence/am3/fuel_weather_runtime_read_trace_20261229.md`.
- **Do not execute the stale candidates below:** the percent-unit installer/`chmod 444` retry plan was superseded by the 2026-12-29 source trace and the run217 evidence correction. A future wet comparison requires per-run file-path/content and live-condition evidence; do not seed weather or modify `scripts/am_diff.sh` now.

### B3. Low-Speed Cornering Aids-OFF Gap (`cm46/47`) & Uncontrollable SC Probes (`LOCAL` / `WINE`)
- **Problem:** At `30–40 km/h` Aids-OFF, port shows `-5.15°` vs `-2.30°` slip, `R = 9.30` vs `8.75 m`, and `±1500 N` rear-force chatter; launch `tc2fix1` shows delayed rear grip drop (`v = 1.02` vs `orig246` `0.82 m/s`); throttle-on SC probes on Imola points 0/4 spin off-track; steady-coast `orig247` (`SC=1`) shows zero SC effect.
- **Solution candidates:**
  1. **Unified GTR2 `g_gtr2_mode` + `SLIP_MIN_SPEED = 8.0f` (Primary, triple-proven):** Unify `g_gtr2_aids` → `g_gtr2_mode` (`physics_set_gtr2_mode`, propagated to `game/netreplay.c`), set `tyre_defaults()` `min_speed`/`pl_min_speed` (`game/physics_files.c:1104,1150`) to `g_gtr2_mode ? 8.0f : SLIP_MIN_SPEED` (RF1 stays `13.0f`), and fix `game/race.c:1539` (`CTL_TRACTION_CONTROL` `top = g_gtr2_install ? 2 : 3`) + `game/settings.c:89` (`k_aid3`). Explains all three residuals simultaneously (`orig242/243` `7.96–8.06 m/s` anchor jump; `Dunlop_NGT.tyr` `0.731×` stiffness math predicting `-5.1°` to `0.1°`; `tc2fix1` `0.615×` launch slip). See `evidence/an2/planner_review_20261223c.md` §1–2.
  2. **Controllable coasting flick-reversal SC discriminator (Run ONLY after Candidate 1 if GTR2 `SC=1` → RF1 level 1 vs 2 still matters):** From `stability_k()` (`game/physics_line_aids.c:688-697`), steady coast cancels `+0.5*steer_max` vs `-0.1*yaw_rate` (`|e|≈0.028 < 0.04` deadzone) while throttle-on probes power-spin. Instead: wide straight (Imola/Monza) to `75–85 km/h` → **`throttle=0.0` (coast)** → `steer +0.6` (`0.35 s`) → snap reversal `steer -0.8` (`0.8 s`). Terms add (`|e|≈0.18–0.25 >> 0.08 rad`), triggering measurable asymmetric L/R braking and `0.175` throttle floor cleanly on asphalt.
  3. **Telemetry CG-vs-origin parity (`rfmap.c`):** Export CG position `p + R*cg` instead of chassis origin `g_car.pos` so position-derived heading agrees with `csv_slip` to `<0.1°` (currently `1.01°` offset at `R=9.7 m`).

### B4. In-Race HUD Visual Verification & Native Asset Transition (`LOCAL` / `WINE`)
- **Problem:** Worker has no image input; `hudoverlay3`/`hudmulticar6` rendered zero HUD because `Allow HUD in cockpit="0"` in `Shovas.PLR`; Mode-2 Minimal box and Slice 2 (`STEX.GTR`/`UIAssets.GTR`) remain open.
- **Solution candidates:**
  1. **Close Slice 1B (Primary):** `run245` visual mapping is already settled (`1 Full → 2 Minimal compact bottom-right box → 0 Off → 1 Full`; Assist #5 = Shield/`Invulnerability`; red LED dots). Implement the compact Mode-2 bottom-right box (`Minimal HUD Position`) and capture 1 visible multi-car frame with `Allow HUD in cockpit="1"` (or nose/chase view).
  2. **Deterministic vision-free HUD regression checker (Tooling unblock):** Add a small Python check comparing pixel-diff bounding boxes between Mode 1, Mode 2, and Mode 0 captured on the same paused/static frame: assert non-zero diffs in all 4 screen corners for Mode 1 vs 0, and **only** bottom-right/configured box for Mode 2 vs 0 (zero diff elsewhere). Eliminates blind visual stalls.
  3. **Slice 2 native assets:** Clean-room runtime loader for `GameData/Teams/STEX.GTR` (`MOTECHUD.DDS`, `MOTEC_SURROUND.TGA`, `MOTEC_LED_*.BMP`, `PITMENU.DDS`, `PITBOARD.DDS`) + `UIData/UIAssets.GTR` (`FNTHMOTL/S.TGA`, `FNTPITMN.TGA`), keeping the procedural renderer as fallback when assets are missing.

---

## Category B — Engine Fidelity, Content, Build & Ecosystem Blockers

### B5. M6 / AO3 MSVC Runtime Shader Reproducibility & Provenance (`WINE` — False Blocker!)
- **Problem:** `docs/MISSION.md:38` left M6 open assuming the MSVC toolchain was absent on this host.
- **Verified reality:** Both `MSVC 14.52.37025` (`$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025`) and `VS2010` (`${TMPDIR:-/tmp}/open-gtr2/vs2010`) + `sdk7-x64lib-full` + `glslangpkg` exist locally.
- **Solution candidates:**
  1. **Harden `scripts/build_pc_msvc_full.sh` & close M6 (Primary):** (a) Refuse to compile `vk_prog.c` against the broken `$ZINC` `glslang_c_interface.h` stub (require real `glslang 16.7.0` headers unless an explicit `--allow-stub` probe flag is passed); (b) capture `/showIncludes` for `vk_prog.c` confirming the real `glslangpkg` header path; (c) record SHA-256 of both `glslang_c_interface.h` and the shipped `glslang.dll` in `BUILD_INFO.txt`; (d) run one cold-build empty-shader-cache GTR2 drive under Wine (`dist/rfpc_msvc`) asserting `glslang 16.7.0 loaded` and `failed 0`.
  2. **Compile-time ABI tripwire (Defense-in-depth):** Add a `_Static_assert(offsetof(glslang_input_t, code) == 24, ...)` (for x64 glslang 16.x) in `vk_prog.c` so a mismatched stub header can never silently miscompile again.

### B6. AO5 visual correctness — historical hypotheses superseded; original comparison blocked

The 2026-12-23 candidates are not current tasks. Later evidence supersedes the
sky and road hypotheses with validated port fixes and multi-scene dynamic-sky
behavior (`evidence/an2/ao5_rreflect_sky_fix_20261224.md`,
`evidence/an2/ao5_dynsky_day_dome_visual_proof_20261224.md`); the AI archive
fallback is recorded in `evidence/an2/ao5_ai_paint_prefix_fix_20261223.md`.
The hardware-Vulkan/llvmpipe matrix is complete under AL2, with its disposition
and exact WINE limits recorded in `docs/MISSION.md` and
`../open-gtr2-evidence/al2_renderer_matrix_20261227/renderer_matrix_20261227.md`.

The remaining glass and start-light questions have completed their port-side
material, stage and runtime-context investigations. The original active glass
branch and red-countdown/green state remain unobserved because the original
Race Weekend transition is unresolved. No port renderer or animation change is
justified from the unpaired diagnostics. Reopen only when a materially
different, evidence-backed route holds the original game in the required
comparison state. See `evidence/an2/ao5_windscreen_material_20261227.md`,
`evidence/an2/ao5_startlight_stage_readback_20261227.md`, and the current AO5
queue entry in `docs/MISSION.md`.

### B7. AO6 MSVC Package Video Playback (`bink_none` vs Zig `main.bik`) (`WINE-EXTEND`)
- **Problem:** Zig release plays `main.bik`, while `scripts/build_pc_msvc_full.sh:646` substitutes `game/bink_none.c` because MSVC lacks `.lib` import libraries for FFmpeg.
- **Verified reality:** `game/bink.c` calls only FFmpeg's plain C API (`avformat-61.dll`, `avcodec-61.dll`, `avutil-59.dll`), which `cmake/ffmpeg.cmake` already builds for Windows x64 in the Zig build (standard Win64 C ABI, no C++ name mangling).
- **Solution candidates:**
  1. **Dynamic `LoadLibraryA` + `GetProcAddress` loader in `bink.c` (Primary — cleanest, zero `.lib` coupling):** Resolve the ~25 FFmpeg C symbols at runtime from `avformat-61.dll` / `avcodec-61.dll` / `avutil-59.dll` (bundled identically in both Zig and MSVC packages with `COPYING.LGPLv2.1`). If DLLs are absent, fall back gracefully to no-op. Eliminates `bink_none.c` split completely.
  2. **Import `.lib` generation from Zig-built DLLs (Alternative):** Run `gendef` / `llvm-dlltool` or `lib.exe /def: /machine:x64` (under `msvc-wine`) against the 3 Zig-built FFmpeg DLLs, point `build_pc_msvc_full.sh` at FFmpeg's public headers + generated `.lib`s, and compile `game/bink.c` directly.
  3. **Permanent documented split (Fallback):** Only if DLL ABI/CRT-allocator boundary issues arise (`av_malloc`/`av_free` already stay inside `avutil-59.dll` — no cross-CRT free in `bink.c`).

### B8. Driving School (`MISS`, Row 13) & Time Trial (`PART`, Row 10) (`LOCAL` / `WINE`)
- **Problem:** Driving School is the only pure `MISS` gameplay mode; Time Trial lacks a distinct session kind (`game/race.h:86`).
- **Verified reality:** Both `GameData/DrivingSchool/*.dst` (`Track`/`Car`/`Filter`) and `<Track>/*.ds` (`SetupFile`, `WeatherMode`, `TimeOfDay`, `Ghostline`, `GoalXOffset`/`GoalYOffset`, `LineTimeTolerance`, `StartSpeed`, `MaxTrackCollisionImpulse`, `TrackName`, `CarFile`, **plus the entire time-indexed instructor ghost path `Pos`/`Perp`/`Ori`/`Time`/`Gear`/`Speed`/`Pedals`**) are **plain ASCII text**.
- **Solution candidates:**
  1. **Driving School Slice 1 — Clean-room `.dst`/`.ds` ASCII parser & lesson flow (Primary):** Parse `.dst` lesson index + `.ds` parameters/trajectory (~150–250 lines), wire `APP_BUTTON_DRIVINGSCHOOL_{OBSERVE,ATTEMPT}` to load `TrackName`/`CarFile`/`SetupFile`/weather, spawn the car at sample 0 (`Pos`/`Ori`/`StartSpeed`), draw the `.ds` `Pos` points as the ghostline/ghost marker, and evaluate `LineTimeTolerance` + `MaxTrackCollisionImpulse` for pass/fail.
  2. **Driving School Slice 2 — `.DSI` & medal fidelity (Follow-up):** Run 1 Driving School lesson in original GTR2 (AL1) to observe exact bronze/silver/gold pass criteria, cone placement, and whether `.DSI` carries any gameplay-essential data beyond `.ds`.
  3. **Time Trial (`SESSION_TIME_TRIAL`):** Add a dedicated session flag/kind in `game/race.h` (`opponents=0`, `TIMET` PLR weather/rules, hotlap reset, and personal-best ghost polyline save/load sharing Slice 1's ghost renderer).

### B9. AQ1 Licensing Compatibility (`game/jca_tables_gpl2.c` GPL-2.0-or-later in MPL-2.0 Engine) (`LOCAL`)
- **Problem:** Linking GPL-2.0-or-later `game/jca_tables_gpl2.c` into the MPL-2.0 engine creates a distribution-compatibility question (`AQ1`).
- **Verified reality:** Full scan of all **3,985 files in `GTR2Steam`** found **0 JCA-encrypted files (`0xFFFFB10F`)**. `game/fsutil.c:318` only invokes `jca_decrypt` on raw files; JCA belongs to Race 07 / GTR Evolution (2007+), not retail GTR2.
- **Solution candidates:**
  1. **Opt-in `RFV_ENABLE_JCA=OFF` default build (Primary — eliminates blocker cleanly):** Keep `jca_tables_gpl2.c` excluded from default Open-GTR2 builds (`RFV_ENABLE_JCA=OFF`; `jca_is_encrypted`/`jca_decrypt` return `0`/`-1` when disabled). Default `rfpc.exe` becomes **100% pure MPL-2.0** (with dynamically linked LGPL-2.1 FFmpeg) with zero loss of retail GTR2 support. Update `THIRD_PARTY_NOTICES.md` and `NOTICE` to state the exact optional-component boundary.
  2. **External optional runtime DLL (`jca_decrypt.dll`) (Companion for Race 07 / encrypted mods):** If JCA support is desired without affecting the core binary's MPL-2.0 license, load an optional separately-distributed GPL-2.0-or-later `jca_decrypt.dll` via `LoadLibrary` only when a `0xFFFFB10F` file is encountered.
  3. **MPL-2.0 §3.3 combined GPL distribution (Fallback):** If built with `-DRFV_ENABLE_JCA=ON`, explicitly label that build variant as distributed under GPL-2.0-or-later (per MPL-2.0 §3.3 Secondary License compatibility — already lawful, but forfeits pure-MPL-2.0 binary distribution).

### B10. AP1 / AP2 & Row 21 — 32-Bit Plugin Ecosystem (`BLK`) & Native Linux Telemetry (`LOCAL` / `WINE-EXTEND`)
- **Problem:** 32-bit GTR2 DLL plugins cannot load in-process in 64-bit `rfpc.exe`; native Linux telemetry tools cannot open Win32 `$rFactorShared$` directly.
- **Solution candidates (4-tier drop-in compatibility strategy for AP1/AP2):**
  1. **Tier 1 — Dual Wine + Native Linux Shared Telemetry (Highest value, small patch):** Keep `$rFactorShared$` (`v2.0.0.0`, 39,647 B, `game/rfmap.c`) for Win32/Win64 Wine tools, AND add an opt-in file-backed mapping path (`plat_telem_map` backed by a configurable file path, e.g., `Z:/dev/shm/open-gtr2-rfmap` or `UserData/Log/rfmap.bin`) so native Linux readers (Python, MoTeC exporters, CrewChief) can `mmap()` the exact same struct live with zero Wine dependency.
  2. **Tier 2 — 64-Bit Native Plugin API (`Plugins64/*.dll`):** Publish a clean-room 64-bit `InternalsPluginV03` ABI header so open-source plugins (rFactorSharedMemoryMap, CrewChief plugin, RealFeel) can recompile natively as 64-bit DLLs.
  3. **Tier 3 — Out-of-Process 32-Bit Plugin Bridge (`rf_plugin_host32.exe`, Optional):** For closed-source legacy 32-bit plugins that use only the standard `InternalsPlugin` callback API (telemetry/scoring/FFB — NOT x86 code patching), launch a small 32-bit WoW64 helper process that loads the 32-bit DLL and mirrors callbacks over a shared-memory ring buffer (proven 64-bit DAW VST-bridge architecture).
  4. **Tier 4 — Native Engine Parity for Memory-Patching Plugins (CCGEP / Anniversary Patch):** Inventory CCGEP's player-facing features (FOV, HUD, safety-car/rules, multi-class, weather, shared memory, stability) and absorb them directly into Open-GTR2; explicitly document x86 `GTR2.exe` memory-hook DLLs as architecturally out-of-scope in the M7 compatibility matrix.

### B11. AL2 Renderer Matrix, AR3 `perf_bench`, and AR4 PowerShell Portability (`WINE` / `WINE-EXTEND`)
- **Problem:** Open-GTR2's hardware-Vulkan vs llvmpipe path is unmeasured (`AL2`); `perf_bench` (`AR3`) and `smoke_windows.ps1` (`AR4`) remain unexercised locally.
- **Solution candidates:**
  1. **AL2 bounded matrix (15-min pass):** Run one 60 s Open-GTR2 session each with `VK_ICD_FILENAMES` pinned to NVIDIA GTX 1060 vs `lvp_icd.x86_64.json`, sampling `nvidia-smi` + `perf drive` fps/frame-time + 1 screenshot each; table alongside AL1's already-evidenced original GTR2 DXVK+GTX 1060 row. (Also validates whether AO5 visual defects reproduce on hardware NVIDIA Vulkan.)
  2. **AR3 `perf_bench` adapter:** Minimal Linux/Wine wrapper using `taskset` for CPU affinity, `winepath -w` for paths, explicit `WINEPREFIX`, and upstream `perf_bench.py` parsing — 1 bounded case (n=3), labeled Wine/Linux measurement.
  3. **AR4 PowerShell portability:** Extract official rootless Linux x64 `pwsh` tarball into `${TMPDIR:-/tmp}/open-gtr2/pwsh` to parse/dry-run `smoke_windows.ps1` and separate portable orchestration from Win32-only steps.

### B12. M4 Player Pit Service Under AI Takeover & M5 Wet-Race AI Attrition (`LOCAL` / `WINE`)
- **Problem:** Player `pittest` under AI takeover is clobbered by AI state sync; in `m5_wet10`, 5/7 AI cars DNF'd in full rain.
- **Solution candidates:**
  1. **Real player pit-service verification:** Add a scripted player pit-entry mode (or `pitentry` autotest word that hands off from AI to player control at pit-lane entry with speed limiter + stall stop) so the player's own `phys_*` pit service path is proven end-to-end without AI sync overwriting it.
  2. **Wet AI attrition triage:** Inspect `m5_wet10` DNF causes (`ai_mech` vs `crash-track` vs fuel) and check `aqua_ai_wet` (`game/physics_tyres.c`) grip scaling vs original GTR2 wet AI pace.

### B13. Host-Load Sensitivity on Donington Gate (`AI4`) & Shared `/tmp` 10-Day Reaper (`AG1`) (`LOCAL`)
- **Problem:** Donington `crash-track` rises from `1–2` to `31–32` when host 1-min load > 2.8 (inherited hole at `(721.4, 83.4)`); `/tmp` is reaped after 10 days.
- **Solution candidates:**
  1. **Fixed-step / load-resilient smoke option:** Check whether wall-clock frame-dt spikes under CPU starvation change AI trajectory stepping into the Donington hole (`ai_tick.c`); if so, add an optional fixed-frame-dt autotest mode for deterministic CI while keeping real-time mode for gate runs, and emit a loud load warning in `smoke_gtr2_wine.sh` when 1-min load > 2.5.
  2. **Automatic backup cadence:** Call `scripts/sync_evidence_backup.sh` at the end of every milestone or AM2 row closeout so raw CSVs/PNGs survive `/tmp` reaping.

---

## Category C — Irreducible External Blockers (Preserved Unchanged per User Policy)

### B14. Native Windows OS Certification (`Gate 4` / `U1–U3`), Physical FFB Hardware, GitHub Account (`Q7`/`R8`), Two-PC WAN MP (`NATIVE` / `OTHER`)
- **Preserved unchanged (user 2026-12-13/14 decisions):** Do NOT reopen `U1–U3`, `R8`, or release tagging.
- **How they stay isolated:** Every locally-runnable component has been peeled off into `B5` (MSVC shaders), `B7` (MSVC video), `B10` (shared telemetry + plugin strategy), and `B11` (renderer matrix + perf_bench + pwsh). Only the irreducible external shell remains:
  - Native Windows 10/11 GUI click-through & release sign-off (`docs/WINDOWS_RELEASE.md` capture template)
  - Physical DirectInput/HID steering-wheel FFB testing
  - GitHub Actions/account operations (`R8`)
  - Multi-host WAN multiplayer testing (second physical machine/network)

---

## Recommended Unblocking Order (historical; superseded by `docs/MISSION.md`)

1. **B1 + B3 (`LOCAL`/`WINE`):** Fix `gen_physrp.py` CI break + land unified `g_gtr2_mode` & `SLIP_MIN_SPEED = 8.0f` + `race.c`/`settings.c`/`netreplay.c` GTR2 TC cleanup → close AM2 Row 5.
2. **B4 (`LOCAL`/`WINE`):** Close HUD Slice 1B (Mode-2 box + 1 visible multi-car PNG with `Allow HUD in cockpit=1` + deterministic corner-diff checker) → Slice 2 (`STEX.GTR`/`UIAssets.GTR`).
3. **B2 (`WINE`):** Commit percent-unit `weather.txt` generator + `--start` guard in `scripts/am_diff.sh` → unblock original wet brake & AO4.
4. **B6 + B11(A) (`WINE`):** Execute the 4-point AO5 Imola visual triage + AL2 NVIDIA Vulkan vs llvmpipe check.
5. **B5 + B9 + B7 (`WINE`/`LOCAL`):** Close M6 locally (MSVC14 IS here!), close AQ1 cleanly (`RFV_ENABLE_JCA=OFF` default since 0/3,985 GTR2Steam files use JCA), and evaluate B7 (`LoadLibraryA` FFmpeg for MSVC video).
6. **B8 + B10 (`LOCAL`/`WINE-EXTEND`):** Driving School `.dst`/`.ds` ASCII Slice 1 + Time Trial, and AP1/AP2 4-tier compatibility matrix (M7).
