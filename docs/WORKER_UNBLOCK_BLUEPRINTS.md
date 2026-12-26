# Worker Unblocking Blueprints (Actionable Implementation Plans)

_Created: 2026-12-23 (Planner blueprint; read-only source audit — zero worker tasks executed)._
_Strategic overview: [`docs/BLOCKER_UNBLOCKING_PLAN.md`](BLOCKER_UNBLOCKING_PLAN.md) · Quick memory pointer: [`memory/blockers.md`](../memory/blockers.md) · Mission queue: [`docs/MISSION.md`](MISSION.md)._

These blueprints give exact file/line targets, pre-checked pitfalls, and pass criteria for the worker's highest-leverage unblocking units so each unit lands cleanly on the first attempt without trial-and-error.

---

## Blueprint 1 (`B1` + `B3`) — Fix `gen_physrp` CI + Unified `g_gtr2_mode` + GTR2 `SLIP_MIN_SPEED = 8.0f` + Close AM2 Row 5

### Pitfalls Already Caught (Read Before Editing)
1. **`g_gtr2_install` is `static int` in `game/main.c:279`** — `game/race.c`, `game/settings.c`, and `game/netreplay.c` cannot access it directly. Expose a clean getter `physics_gtr2_mode()` instead of leaking `main.c` globals.
2. **Never hand-edit `game/physrp_names.h`** — `a3bab4a` broke `python3 tools/gen_physrp.py --check` by inserting line 32 out of sort order. Always regenerate with `python3 -I tools/gen_physrp.py`.
3. **`game/settings.c` does not include `physics.h`** — follow `settings.c`'s existing mutable-label pattern (`g_basic_labels` at line 64 / `g_weather_labels` at line 112) rather than adding a physics header dependency.
4. **`phys_cg_world(float out[3])` already exists at `game/physics.h:492`** — fixing `rfmap.c` CG-vs-origin `pos` parity is 2 lines, no new physics API needed.

### Exact Code Changes
1. **`game/physics.h:946–948`** — replace `physics_set_gtr2_aids` with:
   ```c
   /* GTR2 compatibility mode: 2-level TC (2=High) and tyre MinSpeed default 8.0 m/s (vs RF1 13.0). */
   void physics_set_gtr2_mode(int on);
   int physics_gtr2_mode(void);
   ```
2. **`game/physics_internal.h`** — declare `extern int g_gtr2_mode;` alongside `extern int g_aid[AID_COUNT];` (keep `SLIP_MIN_SPEED = 13.0f` unchanged as the RF1 default; add `static const float GTR2_SLIP_MIN_SPEED = 8.0f;` or inline `8.0f`).
3. **`game/physics_drivetrain.c:95–99, 124, 154`** — change `static int g_gtr2_aids = 0;` to `int g_gtr2_mode = 0;`, implement `physics_set_gtr2_mode(int on) { g_gtr2_mode = on != 0; }` and `int physics_gtr2_mode(void) { return g_gtr2_mode; }`, and update the two `g_gtr2_aids` checks (`aids_read` and `aids_pass`) to `g_gtr2_mode`.
4. **`game/physics_files.c:1104` and `:1150` (`tyre_defaults`)** — change:
   - line 1104: `t->min_speed = g_gtr2_mode ? 8.0f : SLIP_MIN_SPEED;`
   - line 1150: `t->pl_min_speed = g_gtr2_mode ? PR(8.0) : SLIP_MIN_SPEED;`
   *(Leave line 1463 untouched so any explicit `MinSpeed=` key in a `.tyr`/`.tbc` still overrides the default.)*
5. **`game/physrp.h` + `game/netreplay.c:639`** — declare `void rp_physics_set_gtr2_mode(int on);` in `game/physrp.h` and call `rp_physics_set_gtr2_mode(physics_gtr2_mode());` right before `rp_phys_load_body(...)` in `game/netreplay.c:639` so server re-simulation matches client GTR2 physics.
6. **`game/settings.h` + `game/settings.c:41, 89`** — add `static char g_tc_labels[40] = "Off|Low|Medium|High";`, reference `g_tc_labels` on line 89 (`APP_SPINBOX_DRIVINGAID_THROTTLECONTROL`), and add `void settings_set_gtr2_mode(int on)` copying `on ? "Off|Low|High" : "Off|Low|Medium|High"` into `g_tc_labels`.
7. **`game/main.c:2461`** — replace `physics_set_gtr2_aids(g_gtr2_install);` with:
   ```c
   physics_set_gtr2_mode(g_gtr2_install);
   settings_set_gtr2_mode(g_gtr2_install);
   ```
8. **`game/race.c:1545–1565`** — compute per-entry effective top `int top = (k_aid[a].cmd == CTL_TRACTION_CONTROL && physics_gtr2_mode()) ? 2 : k_aid[a].top;` and use `top` for `cap`, wrap check, and state label (`v == 2` already formats `"High"` when `top == 2`!).
9. **`game/rfmap.c:200, 227`** — read world CG via `float cg[3]; phys_cg_world(cg);` and export `g_rfmap_buf.pos = (rfVec3){ cg[0], cg[1], cg[2] };` (fixes the `1.01°` heading-vs-`csv_slip` offset at `R = 9.7 m`).
10. **Regenerate & check CI:**
    ```bash
    python3 -I tools/gen_physrp.py
    ./scripts/ci_preflight.sh --mode quick
    ```

### Verification & Pass Criteria
- **CI:** `python3 tools/gen_physrp.py --check` and `./scripts/ci_preflight.sh --mode quick` exit `0`.
- **Aids-OFF cornering (`cm46` re-run, 30–40 km/h dry, Imola, Porsche GT3):**
  - Body slip collapses from `-5.15°` toward original `-2.20..-2.40°`
  - Kasa radius `R` tightens from `9.30 m` toward original `8.64–8.86 m`
  - `latR/loadR` rises from `-0.89` toward `-1.02`, and per-sample rear-force chatter (`-8244` vs `-6009 N`) vanishes above `8.0 m/s`
  - `body_heading - travel(pos)` agrees with `csv_slip` within `~0.1°`
- **Launch (`tc2fix1` re-run, `TC=2` High, `v = 0.8–3.0 m/s`):** rear grip drop shifts earlier from `v = 1.02 m/s` toward `orig246` `v = 0.82 m/s`.
- **High-speed cornering (`cm27`/`cm32`, `n=3` vs `orig211`/`orig230`) + RF1 quick smoke:** RF1 unchanged (`SLIP_MIN_SPEED = 13.0f`, 3-level TC preserved); **close AM2 Row 5**.
- **Optional SC follow-up (ONLY after Row 5 closes, if GTR2 `SC=1` → RF1 level 1 vs 2 still matters):** coasting flick-reversal on wide straight (Imola/Monza): accelerate to `75–85 km/h` → **`throttle = 0.0`** → `steer +0.6` (`0.35 s`) → snap `-0.8` (`0.8 s`). Compare `orig SC=0/1` vs `port SC=0/1/2` on yaw-rate decay, `az` pulse, and L-vs-R braking.

---

## Blueprint 2 (`B4`) — Close HUD Slice 1B + Deterministic Vision-Free Checker → Slice 2 (`STEX.GTR`)

### Pitfalls Already Caught
1. **`game/hud.c:1954–1958`** currently calls `gtr2_hud_draw(&h, screen_w, screen_h)` for BOTH `hud == 1` (Full) and `hud == 2` (Minimal), so Mode 2 draws all 4 corners instead of original GTR2's compact bottom box.
2. **`hudoverlay3`/`hudmulticar6` drew ZERO HUD** because `Shovas.PLR` has `Allow HUD in cockpit="0"` and the capture stayed in cockpit view (`visible == 0`).
3. **Manual visual review bottleneck:** Comparing Mode 1 / Mode 2 / Mode 0 on the same paused/static frame with a 25-line Python pixel-diff script eliminates blind visual stalls permanently.

### Exact Code & Tooling Steps
1. **`game/hud.c:1812` & `:1954–1958`:**
   - Add `static void gtr2_hud_draw_minimal(const RaceHud *h, float sw, float sh)`:
     - Read `int pos = (int)settings_value("Minimal HUD Position", 2);` (`0=left`, `1=center`, `2=right`).
     - Compute compact box (`w = 160.0f`, `h = 56.0f`, `y = sh - 68.0f`, `x = pos == 0 ? 12.0f : pos == 1 ? 0.5f * (sw - w) : sw - w - 12.0f`).
     - Draw dark translucent backdrop (`RGBA8(0, 0, 0, 175)`) + orange gear (`gtr2_gear`) + speed (`KPH`/`MPH`) + compact RPM bar (matches `run245_hudtoggle_1.png` bottom-right box).
   - At `game/hud.c:1956`, dispatch `if (hud == 2) gtr2_hud_draw_minimal(&h, screen_w, screen_h); else gtr2_hud_draw(&h, screen_w, screen_h);`.
   - Note on Assist #5 (`game/hud.c:1891–1893`): label `"INVULN"` or `"DAMAGE"` is already wired to `PHYS_AID_INVULNERABLE` (confirmed Shield icon in `run245_hudtoggle_3.png`), and active LED indicator matches original's red dot (optional polish: red dot above active assist).
2. **Visible multi-car capture + vision-free verifier:**
   - In the HUD test PLR/autotest, set `Allow HUD in cockpit="1"` (or switch camera to nose/chase) and capture 3 frames on the same static/grid state: `HUD=1` (Full), `HUD=2` (Minimal), `HUD=0` (Off).
   - Run a small Python verifier asserting mean abs pixel diff against `HUD=0`:
     - `HUD=1 vs HUD=0`: all 4 corner quadrants (`TL`, `TR`, `BL`, `BR`) > threshold (e.g. `> 1.0`), center region `< 0.2`.
     - `HUD=2 vs HUD=0`: ONLY the configured `Minimal HUD Position` bottom box > threshold; `TL`, `TR`, `BL` (when `pos=2`), and center all `< 0.2`.
3. **Slice 2 (after Slice 1B passes):** Clean-room runtime loader for `GameData/Teams/STEX.GTR` (`MOTECHUD.DDS`, `MOTEC_SURROUND.TGA`, `MOTEC_LED_*.BMP`, `PITMENU.DDS`, `PITBOARD.DDS`) + `UIData/UIAssets.GTR` (`FNTHMOTL/S.TGA`, `FNTPITMN.TGA`), keeping the procedural overlay as fallback when archives are absent.

---

## Blueprint 3 (`B2`) — Finish Original GTR2 Wet Brake Comparison

### Evidence and Current State (2026-12-24)
- Runs 260–262 show that seeding `UserData/Log/weather.txt` (readonly or writable; both `Log` and `Log_Dedicated`) does not apply weather in this Race Weekend flow.
- The effective controls are PLR `ORIG_WEATHER=2` and `ORIG_RAIN_AMOUNT`. Run 265 at `ORIG_RAIN_AMOUNT=0.7` is the positive control: ambient 20.0 C, track 20.6 C, 100→0 in **3.208 s**. Dry runs 260–262 were 2.635–2.686 s. At 0.5 the slowdown was smaller (2.759 s); at 1.0 the car did not reach 100 km/h.
- Full run details and the harness conclusion: `evidence/am_brake/b2_weather_method_20261224.md`.

### Next Worker Steps
1. Use the proven PLR controls for the remaining brake measurements; do not spend more runs trying to force `weather.txt` into this session path.
2. Collect `n=3` original dry and wet 100→0 runs with matching car, track, entry speed, and cold-disc protocol. Use `ORIG_RAIN_AMOUNT=0.7` for the wet arm so the car reaches the target speed. Preserve the existing run-ID overwrite guard and backup/restore behavior.
3. For each run, record effective ambient/track temperature, rain state, disc temperatures, entry speed, stop time, and the setup/PLR weather values. Report spread and distinguish weather-effect evidence from brake-system parity.
4. Finish AO4's open wet-session `wxtyre` decision/effect comparison using the established wet controls. Stop if the wet state fails its telemetry/monitor positive control; classify that as a harness/configuration failure, not a physics result.

---

## Blueprint 4 (`B5`) — Close M6 / AO3 Locally Under Wine (MSVC 14 Present Here!)

### Verified Environment Facts
- `$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025` (MSVC 14) AND `${TMPDIR:-/tmp}/open-gtr2/vs2010/VC/bin/x86_amd64/cl.exe` (VS2010) + `sdk7-x64lib-full` + `glslangpkg` are all present on this host.

### Exact Steps to Close M6
1. **Compile-time ABI tripwire in `platforms/pc/src/vulkan/vk_prog.c`:**
   - Add `#if defined(_WIN64)` `_Static_assert(offsetof(glslang_input_t, code) == 24, "glslang_input_t ABI mismatch: real glslang 16.x header required");` `#endif` (or equivalent `typedef char glslang_code_off_ok[offsetof(glslang_input_t, code) == 24 ? 1 : -1];` for C89/MSVC compatibility).
2. **Harden `scripts/build_pc_msvc_full.sh`:**
   - Fail loudly if no real `glslang/Include/glslang_c_interface.h` is found (do NOT silently fall back to the `$ZINC` stub unless an explicit `--allow-stub` probe flag is passed).
   - Compile `vk_prog.c` with `/showIncludes` (logged to `objlogs/`) and verify the included header path is inside `glslangpkg` / `vulkansdk`, never `$ZINC`.
   - Record SHA-256 of both the resolved `glslang_c_interface.h` and the staged `glslang.dll` into `BUILD_INFO.txt`.
3. **Cold empty-cache verification:**
   - Run `./scripts/build_pc_msvc_full.sh --mode normal --jobs 4 --out dist/rfpc_msvc`, delete any shader cache in the test run dir, execute one GTR2/4Monza drive under Wine, and assert log contains `glslang 16.7.0 loaded` and `failed 0`. Record evidence in `evidence/ao3/m6_closeout.md` and mark **M6 [x]**.

---

## Blueprint 5 (`B9`) — Eliminate AQ1 Licensing Blocker Cleanly (`RFV_ENABLE_JCA=OFF` Default)

### Verified Fact
- Scan of all **3,985 files in `GTR2Steam`** found **0 files** with `JCA_MAGIC` (`0xFFFFB10F`). Single caller: `game/fsutil.c:318`.

### Exact Steps to Close AQ1
1. **`CMakeLists.txt` / `cmake/sources.cmake:46–47`:**
   - Add `option(RFV_ENABLE_JCA "Enable Race 07 / GTR Evo JCA decryption (links GPL-2.0-or-later tables)" OFF)`.
   - Only add `jca_tables_gpl2.c` and define `-DRFV_ENABLE_JCA=1` when `RFV_ENABLE_JCA` is `ON`.
2. **`game/jca.c` (or `game/fsutil.c:318`):**
   - When `RFV_ENABLE_JCA` is not defined, `jca_is_encrypted()` returns `0` and `jca_decrypt()` returns `-1` (or log once `"JCA-encrypted file encountered; rebuild with -DRFV_ENABLE_JCA=ON"`).
   - Mirror the same default (`RFV_ENABLE_JCA=0`) in `scripts/build_pc_msvc_full.sh`.
3. **Docs & Verification:**
   - Update `THIRD_PARTY_NOTICES.md`, `NOTICE`, and `knowledge/topics/upstream-licensing.md`: default Open-GTR2 binaries are **100% pure MPL-2.0** (plus dynamic LGPL-2.1 FFmpeg DLLs); `-DRFV_ENABLE_JCA=ON` is an opt-in GPL-2.0-or-later combined build per MPL-2.0 §3.3.
   - Verify GTR2 quick smoke + `./scripts/ci_preflight.sh --mode quick` pass with `RFV_ENABLE_JCA=OFF`. Mark **AQ1 [x]**.

---

## Blueprint 6 (`B6`, `B11(A)`, `B7`, `B8`, `B10`) — AO5 Road+Sky Knockout & Next-Wave Unblocks

- **AO5 rendering findings and remaining cockpit work (`B6`):**
  1. **Closed with evidence:** the `RREFLECT*` skip fixes the dry black road; wet SSR reflections remain visibly present on track barriers, gantries, grandstands, and opponent cars (`evidence/an2/ao5_wet_reflections_and_exposure_matrix_20261224.md`). This proves the feature is present, not that reflection strength/coverage exactly matches GTR2. Do not build a second planar pass absent a concrete missing-reflection case.
  2. **Closed with visual proof:** GTR2 `*R` domes are registered/hidden in dry weather and the `DAY`-dome fallback is enabled for `~Dynamic Sky`. Across Imola/Monza day, rain, and night, sky improved without kerb clipping (`evidence/an2/ao5_dynsky_day_dome_visual_proof_20261224.md`). The earlier fixed-seed revert was based on a white cloud misclassified as blowout. Do not revert or retune without new visual evidence.
  3. **Closed:** retain Vulkan `T.exposure = 1.5`; the multi-scene test found zero clipped pixels across its port scenes. It does not fix the cockpit disparity.
  4. **Next AO5 issue:** cockpit is much darker than original in available crops (port dry 0.032–0.044 vs original 0.214; rain 0.003–0.005 vs 0.141). Compare same car/camera/time and isolate texture/material color, vertex color, ambient/diffuse, shadow reception, and window alpha/blend one at a time. Keep separate crops for cockpit, road, and sunstrip; do not compensate with global exposure.
  5. **Parked:** `STLITA` animation layout is unknown. Continue only from observable owned assets/runtime behavior or a legitimate format reference; no guessed offsets or decompiled output copied into the repo. AL2 remains an independent GPU matrix item if it is not already recorded elsewhere.
- **AO6 MSVC Video Playback (`B7`) — DONE 2026-12-24 (`b91353c`):** MSVC uses the FFmpeg 7.1.5 DLL loader and `main.bik` was verified live. Do not revisit absent new evidence. Evidence is recorded in the AO6 closeout and blocker report.
- **Driving School B8 Slice 2 — defects, original semantics, and player-facing completion:**
  1. **Current evidence:** 142 `.ds` lessons parse and the correct Saleen Brno ATTEMPT follower returns `FAIL 27.57s vs 26.22s`; this verifies one automated path, not player pass/fail or UI completion. 90°C tire A/B is port-side only. Keep capability row 13 PART. Detailed run evidence: `evidence/an2/ds_b8_follower_experiment_20261225.md`.
  2. **Fix proven code hazards:** correct `hud.c` radar lateral sign (positive-left must render screen-left; verify both turn directions using recognized `shotat=` screenshots); add a lifecycle teardown so ATTEMPT/OBSERVE exit clears DS state before another session but preserves result until consumed; reject stale impacts from prior attempts with age relative to attempt elapsed. Test same-process DS→menu→normal-race for inactive status, no overlay/teleport, and restored race start holds. Test restart with a recent prior impact and a new over-limit impact.
  3. **Do not infer collision categories from one generic API.** `phys_last_impact()` records both object and vehicle impacts, negative when the player was struck; it does not identify track vs ghost. Validate `MaxTrackCollisionImpulse` against track-wall and car-contact arms; map `MaxGhostCollisionImpulse` to the proper instructor/ghost collision once that entity is identified. Do not claim ghost-impulse enforcement from parsing alone.
  4. **Semantic coverage:** the 142-file audit found 99 `SuggestedStats=1`, 7 `MaxGhostCollisionImpulse=3500`, 41 nonzero `GhostRelativeTime`, all `GoalYOffset=-1.6` and no nonzero `GoalXOffset`. Source only consumes `GhostRelativeTime` for live status delta, while finish verdict compares elapsed to raw final sample time. Compare original O11 (`+0.3`) behavior before deciding whether verdict needs the offset. `SuggestedStats` has no post-parse consumer; compare original UI on true/false lessons and either implement the visible effect or explicitly record metadata-only/unsupported. The 7 ghost-impulse lessons are Donington O11–O17 and `DisableObserve=1`.
  5. **Fixtures chosen to discriminate semantics:** (a) Brno T41 for base ATTEMPT, goal Y offset and standard track impact; (b) Anderstorp A1 Level 3 (`GhostRelativeTime=-0.1001`, Ghostline 2, Observe enabled) for Observe playback and guide rendering; (c) Donington O11 (`GhostRelativeTime=+0.3`, `MaxGhostCollisionImpulse=3500`, `SuggestedStats=1`, Observe disabled) for refusal, offset and collision distinction; compare Donington O13 (`SuggestedStats=0`) for suggested-stats visibility. Use original UI to confirm car/setup independently; map `vehicleName` alone is ambiguous.
  6. **Reconstruct the three player contracts.** The manual says Observe demonstrates the skill, Train is ungraded, and Attempt is rated toward a golden gear. The original Brno UI evidence is more specific: pass at no more than 1 s behind the instructor; gold for beating the instructor. Current `DsStatus` has only completed/failed, and no gold award/progression persistence path exists. Observe original results for (i) pass within tolerance but slower than instructor, (ii) beat instructor/gold, and (iii) miss outside tolerance. Determine whether `GhostRelativeTime` sets the live ghost offset, score baseline, or both. Implement distinct pass/gold/fail status and persistent unlock only after observing the rule; verify challenge count and unlock survive restart. Do not weaken tolerance to make a follower pass.
  7. **OBSERVE parity:** a contemporary review describes a ghost car plus record/braking guidance. Current `ds_observe_step()` teleports the player car along `.ds` samples, which is not evidence of the original instructor experience. Under the attached Wine/lock workflow capture actor(s), camera, visible racing/braking guides, speed/control behavior, duration, end state and return. Compare Observe-enabled Anderstorp A1 Level 3 to disabled Donington O11. Implement only observed behavior and readable owned formats; no original code/assets. Keep Train interactive/ungraded.
  8. **Verification/closeout:** use a minimal `dsmode=` selector for deterministic mode probes and `shotat=` for screenshots. Verify Observe allowed/refused, both radar turn signs, collision class and restart isolation, pass/gold/fail, gold persistence/unlock, one non-Brno lesson, and same-process DS exit→normal race. Use actual UI click-through evidence in addition to logs. Run documented quick CI/affected smoke after changes. Do not make a passing autonomous follower a product gate. Keep Row 13 PART until player-visible grading, persistence, result and return are proven. Sources: local OCR manual (`knowledge/topics/isi-simwiki-archives.md`); [4Gamer review](https://www.4gamer.net/review/gtr2/gtr2.shtml).
- **AP1/AP2 Drop-In Strategy (`B10`, M7) — Tier 1 and the compatibility matrix DONE (`6a4eba7`, `9193f24`):**
  - Tier 1 file-backed `rfShared` is live and verified through both Wine named readers and native Linux `mmap()`; do not redo it absent a defect.
  - Tiers 2–4 remain intentionally deferred/on-demand: a 64-bit `InternalsPluginV03` ABI, optional out-of-process 32-bit bridge, and native absorption of high-value player features. Start only when a concrete consumer or missing player capability justifies it; x86 memory-patching compatibility remains out-of-scope.
