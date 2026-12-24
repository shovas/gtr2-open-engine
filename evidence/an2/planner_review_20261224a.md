# Independent Planner Review 2026-12-24a (Audit of Worker Commits `bb889e9..7f833f6` + Visual Inspection of AO5 & HUD)

**Scope:** Independent assessment, visual inspection of captured PNGs (`ao5slopefix1`, `ao5toneoff_afterfix`, `ao5aicars9`, `ao5road_nolight`, `ao5sky0`, `hud_slice2c` Full & Minimal), binary `.gtr`/`.gmt` forensics (`4Imol.gtr`, `4Imolmap.gtr`), and code audit of all 25 new worker commits (`bb889e9..7f833f6`). Read-only analysis — zero worker tasks executed.

**Headline:** Extraordinary worker velocity (25 commits: `g_gtr2_mode` + `SLIP_MIN_SPEED=8.0` + CI green, Arm 1A closed, native GTR2 HUD Slice 2b/2c live, AI car liveries fixed). **Visual inspection + binary forensics just cracked TWO P0 AO5 rendering defects that could not be seen without image inspection:** (1) the road asphalt is **still 100% solid pitch black `(0,0,0)`** in every capture because **34/34 GTR2 tracks place `RREFLECT01..47` wet-reflection overlay meshes 1 cm above the road**, and Open-GTR2 paints them opaque black; (2) the dark charcoal sky (`RGB=18,17,16`) is caused by **unhidden GTR2 `*R` rain domes (`NIGHTR.GMT`, `DAYR.GMT`, `SUNRISER`, `SUNSETR`) drawn over the daytime sky** while `~Dynamic Sky` never activates (`0 dome batches of SKY`), which in turn drives auto-exposure to `2.5×` and blows out the left kerb and hood to pure white `255`!

---

## 1. AO5 Visual Breakthrough #1 — Pitch-Black Road Asphalt on ALL 34 GTR2 Tracks = `RREFLECT*` Overlay Meshes

### 1.1 Why the worker's 8 road-lighting experiments saw brightness change while the road stayed `#000000`
Visual inspection of `ao5slopefix1/shot_00.png`, `ao5road_nolight/shot_00.png`, `ao5aicars9/shot_00.png`, and `ao5toneoff_afterfix/shot_00.png` + exact TGA pixel strips (`1280×1024`) shows:
- The worker's measured rectangle `road-centre (440,620)-(840,900)` **overlaps the Porsche 996 GT3 RS white sunlit hood (`y=740..760`) and grey dashboard (`y=760..900`)**.
- The **actual asphalt road** is at **`x=550..950, y=520..720`**, and it remained **literally solid `(0,0,0)`** (plus `(1,1,3)` aerial haze near the horizon `y=520`) in **every single build** — including `ao5road_nolight` (`L0NoLighting` + `vCol=white`), `ao5road_sunv1` (`SUNV=1`), and `ao5slopefix1` (`2edb110`):

| Capture | Pure Road `(550:950, 520:680)` RGB / 255 | Dashboard `(440:840, 740:900)` RGB / 255 | Sky `(200:1000, 30:180)` RGB / 255 |
|---|---:|---:|---:|
| `ao5sky1` (base) | `(0.3, 0.3, 0.4)` | `(28.1, 28.1, 28.9)` | `(18.3, 17.2, 16.7)` |
| `ao5sky0` (`SkyAfter=0`) | `(0.3, 0.4, 0.6)` | `(33.9, 33.3, 33.5)` | `(27.9, 24.0, 21.9)` |
| `ao5road_nolight` (`L0NoLighting`) | **`(0.3, 0.3, 0.5)`** | **`(54.2, 53.4, 54.5)`** | `(59.6, 54.7, 52.0)` |
| `ao5slopefix1` (`2edb110`) | **`(0.2, 0.3, 0.7)`** | **`(45.3, 44.5, 45.4)`** | `(20.9, 17.1, 14.8)` |

### 1.2 Exact root cause proven from `4Imol.trk` & `4Imol.gtr`
- `TRACK01.GMT` road materials (`ROADGRD1`, `B3ROAD`, `ROADPITCEMENT`, etc.) have healthy DXT1 textures (`ROADGRD1.DDS` / `ROAD.DDS`: mean `80/255`, white grid boxes `max=255`), healthy normals `(0,1,0)`, `vcol=0xffffffff`, `blend=2/1`, and the **exact same triangle winding (`crossY < 0`)** as `GRASSA` (`prim[10]`, which renders bright right next to the road).
- However, `4Imol.trk:4036–4077` places **47 planar reflection overlay meshes** directly over the entire asphalt road:
  ```text
  //--------------Reflection Meshes-----------------------------------------
  Instance=RREFLECT01 { MeshFile=RREFLECT01.gmt CollTarget=False HATTarget=False }
  ... (RREFLECT01..47)
  ```
- Direct inspection of `RREFLECT01.GMT` inside `4Imol.gtr`:
  - Material `'RREFLECT'`: `flags = 0x68900023` (`bit 0x20` = blended), **`blend = 5/6` (`SRC_ALPHA / INV_SRC_ALPHA`)**, `sh = (L0NOLIGHTING, L1USEVERTEXONLY, L2DIFFUSET0T1XT2XT3)`, stages `RREFLECT00.DDS` / `DRYINGLINE.DDS` / `REFLECTNOISE.DDS`.
  - Bounding box: `x=[-326.01,-172.29]`, **`y=[-27.7112,-27.4898]`** — hovering **~1 cm above `TRACK01.GMT` (`y=[-27.72,-27.50]`)** across the entire road surface (and NOT over `GRASSA`!).
  - **`RREFLECT00.DDS` does not exist anywhere on disk in `GTR2Steam`** (in original GTR2 it is a live wet-road planar reflection render target faded in only when wet).
  - Open-GTR2 has zero references to `RREFLECT` in `game/`, binds a black/unbound texture at `alpha = 1.0`, and **paints solid opaque `#000000` over the entire asphalt road in the blended pass!**
- Corpus scope: **`34 / 34` GTR2 `.trk` files** contain `Instance=RREFLECT*`; **`0`** files in `RF1Vanilla` contain `RREFLECT`.

### 1.3 Exact 2-line fix & verification protocol
1. In **`game/track_scn.c:903`** (inside `scn_open_block`, where `f->skip` is set): when `physics_gtr2_mode()` and `ps->pending == 1 && strncasecmp(ps->pending_name, "RREFLECT", 8) == 0`, set `f->skip = 1;` (Open-GTR2 already renders `~Wet Track Look` + SSR reflections natively on `Track*.gmt` road batches!).
2. **Use the corrected pure-road measurement rect `(550,520)-(950,680)`** (never `y >= 740`!). Expect pure road mean luminance to jump immediately from `0.001` (`0.2/255`) to `~0.25–0.38` with visible asphalt texture, starting-grid white boxes (`ROADGRD1.DDS`), and yellow pit lines (`ROADPITYELLOW.DDS`)!
3. **Important re-check on `2edb110` (cascade slope-bias drop):** Once `RREFLECT` is skipped and the real asphalt is visible, check 1 capture for shadow acne on the newly-visible road surface (in `ao5slopefix1`, walls/trees/grandstand look clean; confirm the road does too).

---

## 2. AO5 Visual Breakthrough #2 — Dark Charcoal Sky (`RGB=18,17,16`) & Auto-Exposure Blowout (`2.5×`)

### 2.1 Root cause proven from `ao5slopefix1/log.txt` & `game/track_sky.c`
`ao5slopefix1/log.txt` logs all 11 meshes of GTR2's `SKYBOXI`:
- Horizon ring: `skyboxi/skyboxi.gmt` (`BKA..BKD`, `-5.5°..8.7°`) — should stay visible.
- 4 dry sky domes: `day`, `night`, `sunrise`, `sunset` (`-3.7°..90.0°`, `blend 5/6`) + `sun`/`moon` billboards.
- **4 GTR2 rain sky domes: `dayR`, `nightR`, `sunriseR`, `sunsetR` (`-3.7°..90.0°`, `blend 5/6`, including `NIGHTR.TGA` — dark stormy night sky!)**.

Two bugs in `game/track_sky.c`:
1. **`k_dome_name[4]` (`game/track_sky.c:59, 136–143, 691–702`) only knows `SUNRISE`/`DAY`/`SUNSET`/`NIGHT` — NOT `SUNRISER`/`DAYR`/`SUNSETR`/`NIGHTR`!** Because the 4 `*R` rain domes are never registered as `SKYE_DOME` entries, `sky_domes()` never hides them, so **`nightR/nightR.gmt` draws dark stormy charcoal-black right over the daytime sky at full opacity!**
2. **`g_sky_dome_rec` (`game/track_sky.c:127`) only searches for an RF1 child instance literally named `"SKY"`** (`0 dome batches of SKY` on all GTR2 tracks) → `g_dyn_sky == 0`, so Open-GTR2's dynamic sky never draws on GTR2 tracks (even though `sky and clouds` still spends 6.54 ms/frame!).
3. **Cascading auto-exposure blowout:** Because the road was `#000000` (`RREFLECT`) and the sky was `#16120c` (`NIGHTR`), `auto exposure 1` saw a 70%-black frame and cranked `exposure` up to **`2.5`** (`log.txt`), blowing out the left concrete kerb and car hood to pure white `(255,255,255)`!

### 2.2 Exact fix in `game/track_sky.c`
1. Register the 4 GTR2 rain domes (`"SUNRISER"`, `"DAYR"`, `"SUNSETR"`, `"NIGHTR"`) in `sky_resolve()` / `sky_adopt()` / `sky_domes()` (hidden when dry; blended with rain only when `~Dynamic Sky = 0`).
2. When `box >= 0 && g_sky_dome_rec < 0` (GTR2 tracks lacking an RF1 `"SKY"` child) and `sky_dome_on()`: bind `g_sky_dome_rec = sky_find("DAY", box)` (so `~Dynamic Sky` draws on the `DAY` hemisphere dome!) and mark the other 7 static domes (`NIGHT`, `SUNRISE`, `SUNSET`, `DAYR`, `NIGHTR`, `SUNRISER`, `SUNSETR` + `SUN`/`MOON` billboards) hidden while keeping `skyboxi/skyboxi.gmt` (`BKA..BKD`, horizon ring `-5.5..8.7°`) visible!
3. **Pass criterion:** Sky rect `(200,30)-(1000,180)` rises from `(20,17,15)` to natural daytime blue/clouds (`mean > 0.25`, `B > R`), auto-exposure drops from `2.5` toward `~1.0`, and the left concrete kerb is no longer clipped to `(255,255,255)`.

---

## 3. Visual Verification of Worker's Two Big Wins + Exact 1-Minute HUD Polish

### 3.1 `825f349` (AI per-car paint liveries) — VISUALLY CONFIRMED PASS!
Visual inspection of `ao5aicars9/shot_00.png` (which the worker noted lacked direct visual colour confirmation) **confirms a complete visual win**:
- Both opponent cars ahead on the Imola grid now display full, crisp racing liveries (silver/black striped coupe on the left, red Ferrari on the right) with proper wheels, tail lights, diffusers, and shading — **no longer flat grey or skeletal**!

### 3.2 Native GTR2 HUD (`6416799`, `6cf10e3`, `91ec37a`) — VISUALLY CONFIRMED HUGE WIN + 4 Exact Coordinate Fixes
Visual inspection of `hud_slice2c/shot_00.png` (Full) and `shot_01.png` (Minimal) confirms that native `MOTECHUD.DDS`, MoTeC bezel, yellow assist icons, top-right timing panel, and Mode-2 minimal box look crisp and faithful. Four small alignment overlaps spotted visually in `game/hud.c:2107–2162`:
1. **`NEXT CAR` / `PREV CAR` (`hud.c:2107`):** Driver names at `nx=64` overlap the baked `"NEXT CAR"` / `"PREV CAR"` text → shift to **`nx=110`** (or keep name clipped/right-aligned inside the panel).
2. **`FUEL 50/22` (`hud.c:2138`):** Value at `nx=120` overlaps the `'L'` of baked `"FUEL"` → shift right to **`nx=142`**.
3. **MoTeC Gear (`hud.c:2158`) & Speed (`hud.c:2156`) & RPM (`hud.c:2160`):**
   - Gear at `nx=750, ny=810` lands at the top-left of the tach arc instead of the MoTeC center → move to **`nx=815, ny=875, scale=4.0f`**.
   - Speed at `nx=880, ny=918` overlaps the baked `"SPEED"` text → print digits only (no `"KPH"` suffix; `"SPEED"` is baked) right-aligned under `"SPEED"` at **`nx=955, ny=932, scale=1.8f`**.
   - Move `"RPM"` up slightly (`ny=976`) or keep clean inside the bezel; shift light at `nx=690, ny=800` is already spot-on!
4. **8 assist red LEDs (`hud.c:2148–2152`):** Move slightly higher (`ny=944`, size `nx=9`) so active red LEDs sit cleanly above each yellow assist icon (matching `run245_hudtoggle_3.png`).

### 3.3 Remaining minor AO5 visual items (after Road + Sky)
- **Start-gantry lights (`STLITA`, `stlit.tga`, `flags=0x20014, type=7`):** Currently shows a static green-ring + red-dot grid because `gmt2_read_materials()` doesn't yet parse GTR2's animated sequence frame count/chroma for `STLIT00..02`.
- **Cockpit windscreen top sunstrip (`WC_TEAM_WINDOWS_GL_A8` / `_PL_A8`):** Appears as a semi-opaque flat grey-brown curved band across the upper windscreen — check whether `PORSCHE_996GT3RS_WINDOWS.TGA` binds its prefixed team version (`<prefix>_WINDOWS.TGA`) and alpha channel cleanly.

---

## 4. Independent Audit of Physics Commits (`120546f`, `a09062b`, `07eae28`, `8b0bbc2`)

- **`120546f` (`g_gtr2_mode`, `SLIP_MIN_SPEED=8.0`, TC UI/netreplay) + `aaacb70` (CI green) + `07c2168` (RF1 quick smoke PASS) + `a09062b` (`phys_vel_point_world()`):**
  - Excellent execution. Removed rear anchor chatter, eliminated `rfmap.c` reference-point split (`C = +0.004/-0.002 m`), kept RF1 byte-identical (`g_gtr2_mode=0`, quick smoke PASS), and restored green CI (`gen_physrp --check`, `long_functions=0`, `doc_refs=0`).
- **`07eae28` (`g_run[PHYS_AID_STABILITY] = 0` in GTR2 mode):**
  - Well-evidenced across 3 distinct maneuvers (`orig253–259`: fast flick, slow flick with `ABS=0/2`, big-slip power slide through spin — `0.00 K` L-R brake heating in original vs `+1.05..+2.75 K` in port).
  - **Recorded nuance (do not reopen now):** `orig258/259` ran with **`TC=2` active**, which could mask a *throttle-cut-only* SC in unassisted `TC=0` power oversteer. Keep `07eae28` (proven: no RF1 asymmetric braking) and note this single nuance for any future deep SC check.
- **`8b0bbc2` (GTR2 `rack_g *= 1.03` in `game/physics_mb_setup.c:769`):**
  - Closes Arm 1A cleanly on Porsche 996 GT3 RS (`cm46g`: `R = 8.898 m` vs `orig243 8.894 m`, `delta = 14.56°` vs `14.58°`; RF1 unchanged & PASS).
  - **Recorded caution (discipline):** `x1.03` is a **single-car empirical calibration**. Notably, at `lmax = 23°` (`0.4014 rad`), `lmax / sin(lmax) = 1.0274` (~`1.03`), suggesting GTR2 may use linear `lmax` instead of `sin(lmax)` in `mb_rack_gains` (or a different tie-rod calibration). Keep `8b0bbc2` and **close AM2 Row 5 now**; validate on a 2nd car (`F360` or `Viper`) if steering radius is ever revisited.

---

## 5. Updated Priority Queue (Highest Impact First)

1. **AO5 Road + Sky 1-2 Knockout (`track_scn.c` `RREFLECT*` skip + `track_sky.c` `*R` rain domes & GTR2 `~Dynamic Sky` `DAY` dome) + 4-line HUD coordinate polish (`hud.c:2107–2162`):**
   - Measure with corrected pure-road rect `(550,520)-(950,680)` and sky rect `(200,30)-(1000,180)`; re-check `2edb110` on the newly-visible asphalt; confirm auto-exposure drops from `2.5` toward `~1.0` and kerb blowout disappears; run `./scripts/ci_preflight.sh --mode quick` + GTR2/RF1 quick smokes.
2. **Formally close AM2 Row 5** in `docs/MISSION.md` (with the `07eae28` `TC=0` nuance and `8b0bbc2` 1-car caution recorded).
3. **Wet brake clean protocol + AO4 (`B2`, Blueprint 3):** Commit percent-unit 7-block `weather.txt` generator (`ORIG_WEATHER_MODE=0`) + `--start` overwrite guard in `scripts/am_diff.sh` and run IDs **`260+`** (note `248–259` were used by SC/cornering!).
4. **Fast Milestone / Workstream Closures (Blueprints 4 & 5):**
   - **M6 / AO3 (`B5`):** Close locally with `$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025` (`offsetof(glslang_input_t, code)==24` assert, forbid `$ZINC` stub fallback, SHA-256 pin + `/showIncludes`, cold empty-cache Wine run).
   - **AQ1 (`B9`):** Default `RFV_ENABLE_JCA=OFF` (0/3,985 `GTR2Steam` files use JCA → 100% pure MPL-2.0 default binary).
5. **Next Gameplay & Drop-In Milestones:** AO5 remaining polish (`STLITA` start lights, windscreen sunstrip), Driving School ASCII `.dst`/`.ds` Slice 1 + Time Trial (`B8`), AP1/AP2 4-tier drop-in compatibility matrix (`M7`, `B10`), AO6 MSVC `LoadLibraryA` Bink video (`B7`).
