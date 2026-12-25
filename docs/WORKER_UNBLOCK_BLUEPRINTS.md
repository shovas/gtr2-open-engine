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
- **Driving School Slice 1 (`B8`, current parser/runtime slice; finish end-to-end before Time Trial):**
  1. **Implemented evidence:** corpus scan passed (20 `.dst`, 142 `.ds`, monotonic sample times); Brno ATTEMPT starts at its recorded pose/speed, shows feedback, and uses `race_clock()`. Original UI showed TRAIN's timed cockpit and ATTEMPT's `Hold down Accelerator` prompt. OBSERVE is still unverified; multiple navigation attempts did not confirm the challenge-list page. See `evidence/an2/ds_b8_runtime_validation_20261225.md` and `evidence/an2/ds_b8_original_ui_observations_20261225.md`.
  2. **Current committed follower result:** the fixed-step diagnostic has been repeated at sources `4d63b37`, `83764e8`, and `0e6d5a6`; all three end at idx=200/275, lateral error -10.54 m, speed 4.51 m/s, and no evaluator verdict. `steps=1` did not improve the turn, removing frame-step scheduling as the leading explanation. At idx=177 the follower asks for 0.256 rad with full prior input and measures 0.239 rad; at idx=187 it reports path-heading error -2.454 rad and target bearing -1.085 rad. This does **not** prove the target is behind: path-heading error is local path tangent minus body yaw, while target bearing is a separate quantity. A later sample gives 0.263 rad per unit input, so the single 0.239 measurement does not establish a fixed steering-authority deficit. Do not change vehicle steering or adopt the heuristic braking envelope from this evidence alone. Full traces and provenance: `evidence/an2/ds_b8_follower_experiment_20261225.md`.
  3. **Next controller discriminator — target geometry first:** add diagnostic output for target coordinates in the car frame (longitudinal and lateral), Euclidean target distance, nearest and target indices, target sample time versus elapsed/ghost time, and path-progress change. Capture the turn/overshoot window (indices 160–205) with a fresh output directory. This should distinguish a valid forward target with poor actuator response from a target-selection/progress failure. Current code chooses the first later-index sample outside a radial lookahead; it does not log whether that selected point remains forward of the car after substantial cross-track error. Then make one target-selection/lookahead change and rerun the same fixed-step baseline, holding speed envelope, steering sign, and gear policy constant. Pure Pursuit literature supports testing this variable: lookahead trades damping against corner cutting, and the classical formulation assumes actuator response rather than modeling it ([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
  4. **Steering and speed branches:** if target geometry is sound, pair requested input with measured left/right wheel angles and yaw response at matched speed/curvature; account for command-to-wheel lag before calling the measured 0.239 rad a lock shortfall. Only then make a steering-only discriminator. If wheel response is adequate, evaluate a backward braking envelope as a separate test; the offline 6 m/s² candidate gives 51.66 m/s at idx=126 and 41.91 m/s at idx=145 versus recorded speeds 64.28 and 46.44 m/s, but its deceleration is uncalibrated. Keep the follower test-only. Existing `padline_drive()` (`game/inputtest.c:664–804`) is a method baseline, not the lesson controller; it can leave track above 75% of line speed (see `docs/PORTING_PC.md` §55 and `knowledge/topics/autotest-log-forensics.md`).
  5. **Finish player ATTEMPT:** show a ghost trajectory/cue, apply observed `GoalXOffset`, `GoalYOffset`, `GhostRelativeTime`, collision limits, and line tolerance, then display pass/fail and return to the lesson page. Do not replace those rules with an unverified endpoint-distance heuristic.
  6. **Verify** one pass and one controlled fail, plus one second lesson with different weather/setup. Separately verify the actual UI route and return. Keep row 13 experimental until an original-comparable player-facing lesson is complete. Keep Time Trial separate (`SUMMARY_GHOST` → distinct `SESSION_TIME_TRIAL`).
- **AP1/AP2 Drop-In Strategy (`B10`, M7) — Tier 1 and the compatibility matrix DONE (`6a4eba7`, `9193f24`):**
  - Tier 1 file-backed `rfShared` is live and verified through both Wine named readers and native Linux `mmap()`; do not redo it absent a defect.
  - Tiers 2–4 remain intentionally deferred/on-demand: a 64-bit `InternalsPluginV03` ABI, optional out-of-process 32-bit bridge, and native absorption of high-value player features. Start only when a concrete consumer or missing player capability justifies it; x86 memory-patching compatibility remains out-of-scope.
