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

## Blueprint 3 (`B2`) — Unblock Original GTR2 Wet Weather (`scripts/am_diff.sh`)

### Verified Format Facts (From Shipped `UserData/Log_Dedicated/weather.txt`)
- Exact 7 top-level session blocks inside `Weather { ... }`:
  `TestDay`, `Practice1`, `Practice2`, `Qualify1`, `Qualify2`, `Warmup`, `Race`.
- Units are **percentages** (`0.00..100.00`), NOT fractions (`0.00..1.00`):
  ```text
  Weather
  {
   TestDay
   {
    Conditions=98.00
    OnPathWetness=100.00
    OffPathWetness=100.00
    AmbientTemp=20.00
    TrackTemp=20.00
    Minute=0.00
    {
     Conditions=98.00
     AmbientTemp=20.00
    }
    Minute=60.00
    {
     Conditions=98.00
     AmbientTemp=20.00
    }
   }
   ... (same for Practice1, Practice2, Qualify1, Qualify2, Warmup, Race)
  }
  ```

### Exact Script Changes (`scripts/am_diff.sh`)
1. **`--start` overwrite guard:** Before launching a run into `$EV/original/run$id` or `$EV/port/run$id`, refuse with a clear error if the target directory already contains `telem.csv` unless `--force` is passed (prevents clobbering historical runs like `run1`).
2. **Commit percent-unit `weather.txt` generator + backup/restore:**
   - When `ORIG_WEATHER_FILE=1` (default `ORIG_WEATHER_MODE=0`, **not** `4` — fix line 770 default from `"4"` to `"0"`!):
     - Back up `$ROOT/UserData/Log/weather.txt` (if present) and install a trap to restore/remove it on exit.
     - Generate the 7-block percent-unit `weather.txt` above (configurable via `ORIG_WEATHER_COND=${ORIG_WEATHER_COND:-98.00}`, `ORIG_WEATHER_WET=${ORIG_WEATHER_WET:-100.00}`, `ORIG_WEATHER_TEMP=${ORIG_WEATHER_TEMP:-20.00}`) and log its SHA-256.
     - Set all 5 PLR mode `Weather` keys (`FRACE`, `CURNT`, `PRACT`, `TIMET`, `CHAMP`) to `"0"`.
3. **Positive control (run IDs `250+`):**
   - Run 1 cold-disc 100→0 brake test (`Porsche GT3 RS`, `4Monza`). Pass criterion: telemetry `ambient`/`tracktemp` reflects seeded values + rain icon visible + 100→0 stop slows from `2.69 s` toward `~3.05–3.15 s` (~`1.12×`).
   - **Fallback A (if Race Weekend overwrites `weather.txt` before reading):** `chmod 444 "$ROOT/UserData/Log/weather.txt"` during launch (restore `644` + backup in trap).
   - **Fallback B:** Drive the Race Weekend Weather UI option via `xdotool` (verified by monitor icon OCR).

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

- **AO5 Road + Sky 1-2 Knockout (`B6`, root-caused visually 2026-12-24 in `evidence/an2/planner_review_20261224a.md`):**
  1. **Pitch-black road on ALL 34 GTR2 tracks (`game/track_scn.c:903`):** `34/34` GTR2 `.trk` files (0 RF1) place `Instance=RREFLECT01..47` (`blend=5/6`, missing `RREFLECT00.DDS` — GTR2's live wet-road reflection target) ~1 cm above `Track*.gmt`, painting solid `#000000` over the entire asphalt! Set `f->skip = 1` when `physics_gtr2_mode()` and `ps->pending == 1 && strncasecmp(ps->pending_name, "RREFLECT", 8) == 0`. **Use corrected pure-road rect `(550,520)-(950,680)`** (old `y=620..900` measured the car's hood/dashboard!), and re-check `2edb110` for shadow acne on the newly-visible road.
  2. **Charcoal sky (`18,17,16`) & `2.5×` auto-exposure blowout (`game/track_sky.c:59,127,691`):** Register GTR2's 4 `*R` rain domes (`SUNRISER`/`DAYR`/`SUNSETR`/`NIGHTR`, hidden when dry) so opaque dark `NIGHTR.TGA` stops covering the daytime sky; when `sky_find("SKY", box) < 0` + `sky_dome_on()`, bind `g_sky_dome_rec = sky_find("DAY", box)` and hide the other 7 static domes + `SUN`/`MOON` billboards while keeping `skyboxi.gmt` horizon ring (`BKA..BKD`, `-5.5..8.7°`). Auto-exposure should drop from `2.5` toward `~1.0` and stop blowing out the kerb/hood to `255`.
  3. **Native HUD 4-line coordinate polish (`game/hud.c:2107–2162`):** `NEXT/PREV` `nx 64→110`, `FUEL` `nx 120→142`, MoTeC gear `nx=815, ny=875, scale=4.0f`, speed digits only under `"SPEED"` at `nx=955, ny=932, scale=1.8f`, assist red LEDs `ny=944, size=9`.
  4. **Remaining minor AO5 items:** `STLITA` (`stlit.tga`) start-gantry animation sequence frames, and cockpit windscreen top sunstrip (`WC_TEAM_WINDOWS_*`).
  5. **AL2 GPU matrix (`B11(A)`):** Run 1 Imola frame on NVIDIA GTX 1060 Vulkan vs llvmpipe (`VK_ICD_FILENAMES`, `nvidia-smi`) to close AL2.
- **AO6 MSVC Video Playback (`B7`):**
  - Replace direct FFmpeg link in `game/bink.c` (under `#ifdef _WIN32`) with a ~70-line `LoadLibraryA` + `GetProcAddress` loader targeting `avformat-61.dll` / `avcodec-61.dll` / `avutil-59.dll` (already built by `cmake/ffmpeg.cmake` in Zig), falling back to no-op if absent. Removes the `bink_none.c` split in `scripts/build_pc_msvc_full.sh:646`.
- **Driving School Slice 1 & Time Trial (`B8`):**
  - Clean-room parser for plain-ASCII `GameData/DrivingSchool/*.dst` (`Track`, `Car`, `Filter`) and `<Track>/*.ds` (`SetupFile`, `WeatherMode`, `TimeOfDay`, `Ghostline`, `LineTimeTolerance`, `StartSpeed`, `MaxTrackCollisionImpulse`, `TrackName`, `CarFile`, plus full `Pos`/`Perp`/`Ori`/`Time`/`Gear`/`Speed`/`Pedals` trajectory). Wire `APP_BUTTON_DRIVINGSCHOOL_{OBSERVE,ATTEMPT}` and reuse the ghost polyline renderer for `SESSION_TIME_TRIAL` (`game/race.h:86`).
- **AP1/AP2 4-Tier Drop-In Strategy (`B10`, closes M7):**
  - Tier 1: add optional file-backed mapping path to `plat_telem_map()` (`Z:/dev/shm/open-gtr2-rfmap` or `UserData/Log/rfmap.bin`) so native Linux tools `mmap()` the exact same 39,647-byte `v2.0.0.0` struct alongside Wine `$rFactorShared$`.
  - Tier 2–4: publish 64-bit `InternalsPluginV03` ABI (`Plugins64/`), document optional 32-bit out-of-process WoW64 callback bridge (`rf_plugin_host32.exe`), and absorb CCGEP player features natively while marking x86 `GTR2.exe` memory hooks out-of-scope.
