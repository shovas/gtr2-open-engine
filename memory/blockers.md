# Active Blockers & Unblocking Candidates

2026-12-23. Read before declaring anything blocked, or when picking the next unblocked task.
Full playbook: `docs/BLOCKER_UNBLOCKING_PLAN.md` · Exact file/line blueprints: `docs/WORKER_UNBLOCK_BLUEPRINTS.md`.

## Session status (2026-12-24a, planner visual audit `evidence/an2/planner_review_20261224a.md`)

- **DONE & VERIFIED (`bb889e9..7f833f6`, 25 worker commits):** CI green (`gen_physrp --check`,
  `long_functions=0`, `doc_refs=0`), `g_gtr2_mode` + `SLIP_MIN_SPEED=8.0` + `phys_vel_point_world()`
  (`C~0.000`) + GTR2 `SC` no RF1 braking (`07eae28`; nuance: `TC=0` throttle-cut untested) + GTR2
  `rack_g * 1.03` (`8b0bbc2`, 1-car fit; Arm 1A `R=8.898` vs `orig243 8.894 m` → **AM2 Row 5 ready
  to close**), RF1 smoke PASS, **AI car liveries (`825f349`) VISUALLY CONFIRMED PASS**
  (`ao5aicars9/shot_00.png`: silver/black striped + red opponent cars crisply painted!), **native
  GTR2 HUD (`hud_slice2c`) VISUALLY CONFIRMED** (+ 4 exact px tweaks in `hud.c:2107–2162`). (tested)
- **AO5 P0 #1 — Road asphalt STILL `#000000` in ALL captures; ROOT CAUSE PROVEN (tested):**
  Visual inspection caught that old `road-centre (440,620)-(840,900)` measured the car's hood and
  dashboard (`y=740..900`); actual asphalt `(550,520)-(950,680)` stayed `rgb=(0.3,0.3,0.5)` even in
  `ao5road_nolight` & `ao5slopefix1`. Root cause: **34/34 GTR2 `.trk` files** (0 RF1) place
  `Instance=RREFLECT01..47` (`mat='RREFLECT'`, `blend=5/6`, missing `RREFLECT00.DDS` — GTR2's live
  wet-road reflection target) ~1 cm above `Track*.gmt`, painting solid `#000000` over the whole road!
  Fix: `f->skip = 1` for `RREFLECT*` in `game/track_scn.c:903` when `physics_gtr2_mode()`. Re-check
  `2edb110` shadow quality on the real asphalt once visible.
- **AO5 P0 #2 — Charcoal sky (`18,17,16`) & `2.5×` auto-exposure blowout; ROOT CAUSE PROVEN (tested):**
  `game/track_sky.c` omits GTR2's 4 `*R` rain domes (`SUNRISER`/`DAYR`/`SUNSETR`/`NIGHTR` → opaque dark
  `NIGHTR.TGA` draws over the daytime sky!) and only binds `~Dynamic Sky` to RF1's `"SKY"` child (`0`
  batches in GTR2). Fix: register `*R` domes (hidden when dry) and bind `g_sky_dome_rec` to `"DAY"`
  when `"SKY"` absent + `sky_dome_on()`, hiding the other 7 static domes + `SUN`/`MOON` while keeping
  `skyboxi.gmt` (`BKA..BKD` horizon). Drops auto-exposure from `2.5` → `~1.0` and fixes kerb blowout.
- **Host hygiene (tested):** orphaned `/tmp/cmp_lowg.py` loop killed; no runtime lock held.
- **True external blockers unchanged:** Category C / B14 only (native Windows cert, physical FFB
  hardware, GitHub account, two-PC WAN MP, tagging).

## Four "blockers" already busted (verified 2026-12-23)

- **M6 / AO3 MSVC toolchain "absent here" (`docs/MISSION.md`) — FALSE (tested):** BOTH
  `$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025` and `${TMPDIR:-/tmp}/open-gtr2/vs2010` +
  `sdk7-x64lib-full` + `glslangpkg` ARE present on this host. Unblock: forbid `$ZINC` glslang
  stub fallback in `scripts/build_pc_msvc_full.sh`, add `offsetof(glslang_input_t, code)==24`
  assert, pin header+DLL SHA-256 + `/showIncludes`, run cold empty-cache build under Wine → close M6.
- **AQ1 GPLv2 `game/jca_tables_gpl2.c` in MPL-2.0 engine — ELIMINABLE (tested):** Full scan of
  all **3,985 files in `GTR2Steam`** found **0 JCA-encrypted files (`0xFFFFB10F`)** (JCA is
  Race 07 / GTR Evo, not retail GTR2; single call site `game/fsutil.c:318`). Unblock: default
  `RFV_ENABLE_JCA=OFF` → 100% pure MPL-2.0 `rfpc.exe` with zero retail GTR2 impact (optional
  separate `jca_decrypt.dll` or opt-in flag for Race 07 / encrypted mods).
- **Original GTR2 wet weather forcing (AO4 / wet brake) — FALSE BLOCKER (tested):** Run 217
  (`mode=0`) DID read `UserData/Log/weather.txt` (`ambient/track 21.2/30.3 °C` vs dry `20.0/26.8`),
  but used fractions (`0.97`) instead of percentages (`98.00`). Unblock: commit percent-unit
  generator + backup/restore in `scripts/am_diff.sh` (`mode=0`, all 8 blocks, `Conditions=98.00`,
  wetness `100.00`), run IDs `250+`; fallback: `chmod 444` seed or UI Conditions slider.
- **Driving School (`MISS`, Row 13) — PLAIN ASCII FORMAT (tested):** Both `*.dst` and
  `<Track>/*.ds` (e.g. `Anderstorp/A1_Level 1.ds`) are plain ASCII key-value files containing
  track/car/setup/weather/thresholds AND the full instructor ghost path (`Pos`/`Perp`/`Ori`/
  `Time`/`Gear`/`Speed`/`Pedals`). Unblock: Slice 1 clean-room `.dst`/`.ds` parser + ghost
  polyline renderer; Slice 2 inspect `.DSI` via AL1 only for optional extras.

## Active technical & operational unblocks (priority order, updated 2026-12-24a)

1. **AO5 Road + Sky 1-2 Knockout + 4-line HUD coordinate polish (top priority):**
   - Road: skip `RREFLECT*` in `game/track_scn.c:903` when `physics_gtr2_mode()`; verify pure-road
     rect `(550,520)-(950,680)` (NOT `y=620..900` dashboard!) and re-check `2edb110` on real asphalt.
   - Sky: register GTR2's 4 `*R` rain domes in `game/track_sky.c` and bind `g_sky_dome_rec` to
     `"DAY"` when `"SKY"` absent + `sky_dome_on()`, hiding the other 7 static domes + `SUN`/`MOON`.
   - HUD (`game/hud.c:2107–2162`): `NEXT/PREV` `nx 64→110`, `FUEL` `nx 120→142`, MoTeC gear
     `nx=815, ny=875, scale=4.0f`, speed digits only under `"SPEED"` at `nx=955, ny=932, scale=1.8f`,
     assist LEDs `ny=944, size=9`. (tested: visual inspection `planner_review_20261224a.md`)
2. **Wet brake clean protocol + AO4 (`B2`, Blueprint 3):** Commit percent-unit 7-block `weather.txt`
   generator (`ORIG_WEATHER_MODE=0`) + `--start` overwrite guard in `scripts/am_diff.sh`, run IDs
   **`260+`** (`248–259` used by SC/cornering).
3. **Close M6/AO3 locally (`B5`, Blueprint 4) + AQ1 (`B9`, Blueprint 5):** MSVC 14 is present locally;
   `RFV_ENABLE_JCA=OFF` default makes `rfpc.exe` 100% pure MPL-2.0 (0/3,985 GTR2Steam JCA hits).
4. **AO6 MSVC video (`bink_none`):** `game/bink.c` uses only FFmpeg's C API (`avformat-61.dll`,
   `avcodec-61.dll`, `avutil-59.dll` already built by Zig). Unblock: runtime `LoadLibraryA` +
   `GetProcAddress` loader (zero `.lib` needed, graceful fallback) or `lib.exe /def:` import libs.
   (tested: `bink.c` + `cmake/ffmpeg.cmake`)
5. **AP1/AP2 32-bit plugins (`BLK`, Row 21) & native Linux telemetry:**
   - 4-tier strategy: (1) optional file-backed `plat_telem_map` (`Z:/dev/shm/...`) for native Linux
     readers alongside `$rFactorShared$`; (2) 64-bit native `InternalsPluginV03` ABI (`Plugins64/`);
     (3) optional out-of-process 32-bit WoW64 bridge `rf_plugin_host32.exe` for callback-only legacy
     plugins; (4) absorb CCGEP player features natively, mark x86 memory hooks out-of-scope.
6. **Irreducible external (keep untouched):** Native Windows GUI certification (`Gate 4`/`U1–U3`),
   physical FFB wheel hardware, GitHub account (`R8`), two-PC WAN MP, tagging.
