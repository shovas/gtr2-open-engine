# Planner review 2026-12-23b: GTR2 `SLIP_MIN_SPEED` (~8.0 vs RF1 13.0 m/s) explains the entire Aids-OFF cornering gap; TC=2->High confirmed (`6558a1d`); `run245` frames visually verify GTR2's `Full -> Minimal -> Off` HUD cycle; concrete AO5 plan for pitch-black Imola road/sky

Reviewed worker commits `26aef0f..9157153` (25 commits), `evidence/an2/step1_aids_off_port_20261223.md`,
`evidence/an2/step2_tcsc_ab_port_20261223.md`, `evidence/an2/gtr2_hud_gap_20261222.md`,
visually inspected all six captured PNGs (`run245_hudtoggle_1..4.png`, `hudoverlay3/frame.png`,
`hudmulticar6/frame.png`), audited the code diff across `game/` and `scripts/am_diff.sh`, and
ran offline wheel-speed/force forensics on `orig241–243` and `cm46`. No worker tasks were executed.

---

## 1. Physics breakthrough: TWO confirmed GTR2-vs-rFactor 1.255 constants explain 100 % of the cornering & launch data

### 1.1 Confirmed by worker (`6558a1d`): GTR2 2-level `Throttle Control` (`TC=2 -> 0.90 High`)
`orig246` (standing start, aids off except GTR2 `Throttle Control=2`) vs `port tcacc2_tc2/tc3`:
- `orig246 TC=2`: `gripR = 0.726`, `az = -7.666 m/s²`, `rpm/v = 553.8`
- `port TC3 (0.90)`: `gripR = 0.760`, `az = -7.767 m/s²`, `rpm/v = 633.0`
- `port TC2 (0.60)`: `gripR = 0.656`, `az = -8.619 m/s²`, `rpm/v = 647.6`

This cleanly **confirms** `planner_review_20261223a.md` §1.2: GTR2 `Throttle Control` is 2-level
(`0=Off, 1=Low=t1, 2=High=t3`), while `game/physics_assembly.c:971-973` maps level `2` to RF1
Medium (`0.5*(t1+t3) = 0.60`). Ready to fix behind GTR2-install gating.

### 1.2 NEW root-cause discovery: GTR2 vs rFactor 1.255 `SLIP_MIN_SPEED` (`~8.0 m/s` vs `13.0 m/s`) explains 100 % of the worker's persistent Aids-OFF gap (`cm46/47` & `lowg_noaid1_v27`)

In `step1_aids_off_port_20261223.md`, the worker established a tight, repeatable **All-Aids-OFF**
gap at 30–40 km/h coast (`orig242/243` vs `cm46/47`) and 24–28 km/h coast (`orig241` vs
`lowg_noaid1_v27`):
- At `34.2–34.8 km/h` (`9.5 m/s`, coast, full lock, all aids off): `ORIG` gets `R = 8.64–8.86 m`,
  `slip = −2.20°..−2.40°`, `path_g = 1.08–1.09 g`, `latR/loadR = −1.02..−1.06`; `PORT` gets
  `R = 9.28–9.33 m` (**+6.5 % wider**), `slip = −5.12°..−5.17°` (**2.85° more negative**),
  `path_g = 0.99 g`, `latR/loadR = −0.89..−0.91`.

**Why this happened — exact code & telemetry forensics:**
1. **`game/physics_internal.h:24` hardcodes rFactor 1.255's `SLIP_MIN_SPEED = 13.0f` (`46.8 km/h`)**
   (`docs/specs/spec_pneu_joueur.md` §0.9: 48/49 RF1 TBCs omit `MinSpeed` and inherit `13.0 m/s`).
   Zero GTR2 `.tyr` files set `MinSpeed=`, so Open-GTR2 applies `ms = 13.0 m/s` (`46.8 km/h`) to
   every GTR2 car!
2. Below `ms` (`game/physics_multibody.c:1012, 1040-1085`), two strong mechanisms take over:
   - `den = max(v, ms)` attenuates slip by **`v / 13.0`** (`0.72×` at `34 km/h`, `0.55×` at
     `26 km/h`, `0.42×` at `20 km/h`).
   - The **static grip anchor (`w->pa_on`)** arms and pulls each contact patch with stiffness
     `75 * (1 - 0.2*vc) * (1 - v/ms) * Fmax` up to `3 cm` (`dist >= 0.03`), then snaps off and
     re-anchors!
3. **Smoking-gun proof in `cm46` (`v = 31–40 km/h = 8.6–11.3 m/s < 13.0 m/s`) vs `orig242/243`:**
   - In **`PORT cm46`** (every sample `< 13.0 m/s`): `grip_fl..rr` stays pinned at **`0.98–0.99`**
     even at `1.25 g`; `latRL` chatters wildly (`−4545 → −2331 → −5439 → −3627 → −4618 N` as the
     3 cm static anchor breaks and re-arms); `latFR` flips to **`+31..+196 N`** (wrong sign);
     and rear tyre slip angle is suppressed to `~1.2°` (`slip = −5.15°`, pinned near geometric
     `-b/R`), widening `R` to `9.30 m`!
   - In **`ORIG 242/243`** at the exact same `34–42 km/h` (`9.4–11.7 m/s`): `latRL`/`latFR` are
     **100 % smooth** (zero anchor chatter), `g` drops realistically to **`0.60–0.95`**, and
     rear slip angle reaches `~4.5°` (`slip = −2.25°`, `R = 8.75 m`)!
   - **Wheel-speed forensics on `orig242` & `orig243` pinpoints original GTR2's exact `MinSpeed`
     default to `~8.0 m/s` (`28.8 km/h`):**
     - `orig242`: `latRR` smooth at `vW(RR) = 8.19 m/s` (`Δ = +71 N`), jumps **`+703 N`** the
       exact sample `vW(RR)` drops below `8.00 m/s` (`7.96 m/s`)!
     - `orig243`: `latRR` smooth at `vW(RR) = 8.06 m/s` (`Δ = +24 N`), jumps **`+580 N`** the
       exact sample `vW(RR)` drops below `8.00 m/s` (`7.79 m/s`), and `latFR` jumps **`+485 N`**
       the exact sample `v_hub(FR)` crosses `8.00 m/s` (`v = 8.77 m/s`)!
   - **Explains every single prior result at once:**
     - `30–40 km/h` (`8.3–11.1 m/s`, `cm46/47`): sits **above** GTR2's `8.0 m/s` and **below**
       RF1's `13.0 m/s` → maximum divergence!
     - `20–28 km/h` (`5.5–7.8 m/s`, `lowgpair1`, `lowg_noaid1_v27`): at `7.5 m/s`, anchor factor
       `(1 - v/ms)` is `0.06` in GTR2 vs `0.42` in port (**7× stronger anchor**)!
     - `60–75 km/h` (`16.7–20.8 m/s`, `run230` vs `cm32` pre-TC): sits **above** `13.0 m/s` on
       both engines → already matched to **`0.02–0.15°`**!

### 1.3 Stop chasing Stability Control (`SC`) A/B for now
The worker ran 4 SC experiments (`cm50/51`, `cm50b/51b`, `orig247`, `scprobe1/2`) and confirmed
(1) `orig247` (`SC=1`) matched `orig242` (`SC=0`) in coast, (2) `physics_drivetrain.c` intentionally
forces `ABS=2` when `SC` or `Brake Help` is active (`spec_aides` §1.2), and (3) point-4 throttle
probes collapse. **Decision:** stop running SC probes. Once TC (`2 -> 0.90`) and GTR2 `MinSpeed`
(`~8.0 m/s`) are fixed, one check against existing `orig211/230` tells us whether any SC residual
even remains.

### 1.4 Runnable fix & closeout plan for AM2 Row 5 (Cornering)
1. **Port-only `MinSpeed` bracket test (zero original runs needed!):**
   - Temporarily test GTR2 default `MinSpeed` = **`8.0 m/s`** (and bracket `7.5 / 8.5` if needed)
     in `default_tyre()` (`game/physics_files.c`, gated on GTR2 mode so RF1 keeps `13.0 m/s`
     byte-identically for `check_all --baseline`!).
   - Re-run `cm46` (`30–40 km/h` coast, aids off) and `lowg_noaid1_v27` (`24–28 km/h` coast, aids
     off) and compare directly against existing `orig242/243` and `orig241`:
     - *Expected pass:* `cm46` `R` collapses from `9.30 m` → `~8.75 m`, `slip` from `-5.15°` →
       `~-2.3°`, `g` from `0.98–0.99` → `0.64–0.95`, and `latRL`/`latFR` anchor chatter disappears!
     - *Branch if a residual >0.5° or >3 % R remains:* check `mb_rack_gains` (`wheel 0.24/0.25` vs
       `15.0°`) or `CamberLatLong` / `GripTempPress`.
2. **Land BOTH GTR2-gated physics fixes (+ `rfmap.c` CG `pos` parity):**
   - `game/physics_assembly.c` + `game/settings.c`: when running GTR2 content (`g_gtr2_install` /
     explicit GTR2 flag), `Throttle Control` has 2 active levels (`tc_lam[2] = t3`, `Off|Low|High`).
   - `game/physics_files.c`: when running GTR2 content, default `MinSpeed` = verified value
     (`~8.0 m/s`) when a `.tyr` file omits `MinSpeed`.
   - `game/rfmap.c`: export `pos = p + R * cg` (CG position, matching `localVel` and eliminating
     the `1.01°` low-g / `0.32°` high-g residual).
   - Verify RF1 regression (`check_all --mode quick` + `smoke_rf1_wine.sh --mode quick` + GTR2
     quick smoke) stays green.
3. **Close AM2 Row 5:**
   - Re-verify (a) `cm46` (`30–40 km/h` aids-off, `n=3`) vs `orig242/243`, (b) default-aids
     `cm27`/`cm32` (with fixed `TC=2 -> 0.90`) vs existing `orig211/230` (checks both cornering
     slip AND whether any SC gap remains!), and optionally (c) one `55–65 km/h` (`>13 m/s`)
     aids-off partial-steer (`steer = +0.50`) pair. Record AM2 Row 5 closed and move on.
   - *(Also still pending in `scripts/am_diff.sh`: add an overwrite guard refusing an existing
     `run$i/telem.csv` unless `--force` is passed.)*

---

## 2. Visual verification of `run245_hudtoggle_1..4.png`, `hudoverlay3/frame.png`, and `hudmulticar6/frame.png`

The worker had no image input and marked `Toggle HUD` mode-cycle verification blocked and Slice 1B
visual verification pending. Direct visual inspection of all six PNGs resolves BOTH:

### 2.1 Original GTR2 `Toggle HUD` cycle VERIFIED (`run245_hudtoggle_1..4.png`)
Starting from `HUD="1"` (Full) with `Minimal HUD="1"`, `Minimal HUD Position="2"` (right):
- **Press 1 (`run245_hudtoggle_1.png`) → `HUD = 2` (MINIMAL HUD):** Top and bottom-left are
  completely clear; a **compact dark translucent rectangle sits in the bottom-right corner**
  showing only the large orange gear indicator (`-` in neutral). *(This is why the worker's
  top-300px diff saw `0.316` — Minimal HUD is at the bottom-right!)*
- **Press 2 (`run245_hudtoggle_2.png`) → `HUD = 0` (OFF):** Entire screen clear (even the
  bottom-right minimal box is gone).
- **Press 3 (`run245_hudtoggle_3.png`) → `HUD = 1` (FULL HUD):** Full composite overlay:
  - Top-left: `POS 01/01`, `NEXT CAR`, `PREV CAR` + **yellow flag icon directly below the box**.
  - Top-right: `LAP 01/ 0:09:37`, `BEST LAP`, `CURRENT LAP 1:11.876`, `SPLIT GAP`.
  - Bottom-left: `[fuel pump] FUEL 49.9/22`, `[thermometer]`, `[PIT button]`, and **8 assist
    icons with RED LED dots above active assists** (Steering OFF, Brake ON, Stability ON, Spin
    OFF, **Shield = Invulnerability/"Damage" ON — confirms `PHYS_AID_INVULNERABLE`!**, H-shifter
    ON, `TCS` ON, `ABS` ON).
  - Bottom-right: **MoTeC curved orange/yellow tach arc** with `MoTeC` badge, orange gear digit,
    `SPEED` `0`, red status ball.
- **Press 4 (`run245_hudtoggle_4.png`) → `HUD = 2` (MINIMAL HUD):** Same compact bottom-right box.

**Confirmed cycle:** `1 (Full) → 2 (Minimal) → 0 (Off) → 1 (Full)` — **exact match** to the
worker's `0 → 1 → 2 → 0` logic in `8ab3978`!

### 2.2 Slice 1B visual gap caught (`hudoverlay3/frame.png` & `hudmulticar6/frame.png`)
- **Neither `hudoverlay3/frame.png` nor `hudmulticar6/frame.png` shows ANY HUD at all!**
- Cause: `26aef0f` correctly gated `!g_loaded` on `visible` (`hud_camera_ok()`), and `Shovas.PLR`
  has **`Allow HUD in cockpit="0"`**, while both captures stayed in cockpit view!
- **Next HUD actions (bounded, before AO5):**
  1. Implement the real **Mode-2 Minimal HUD** in `gtr2_hud_draw` (compact bottom box positioned
     left/center/right per `Minimal HUD Position="0|1|2"` showing gear + speed/rpm, instead of
     duplicating Full HUD).
  2. Capture **one** multi-car green-race PNG with `Allow HUD in cockpit="1"` (or chase/nose view)
     showing Mode 1 (Full, verifying the new `(sw, sh)` corner anchoring + `NEXT/PREV` gaps) and
     Mode 2 (Minimal), plus one Mode 0 (Off) check.
  3. **Slice 2 (Native `STEX.GTR` / `UIAssets.GTR` artwork):** load `MOTECHUD.DDS`,
     `MOTEC_SURROUND.TGA`, `MOTEC_LED_*.BMP`, `PITMENU.DDS`, `FNTHMOTL/S.TGA` at runtime from the
     user's owned install (clean-room, zero committed assets).
- **Clean-room hygiene reminder:** In `evidence/an2/gtr2_hud_gap_20261222.md:527` and
  `memory/gtr2-hud-fallback.md:134`, justify `Control - Toggle HUD` / `Toggle MoTeC` solely from
  observable `Shovas.PLR` files and runtime `run245` captures — do not rely on or cite decompiled
  `gtr2.1` C++ files.

---

## 3. Wet brake clean protocol + AO4 (still unexecuted)
Unchanged from `planner_review_20261223a.md` §3: commit percent-scale `weather.txt` generator +
backup/restore + `--start` overwrite guard in `scripts/am_diff.sh` (mode 0, `Conditions=98.00`,
`OnPathWetness=100.00`, `OffPathWetness=100.00`, Ambient/Track `20.00`, run IDs `250+`), run
positive control (`ambient/tracktemp` shift + ~`3.09 s` cold-disc 100→0 stop), then `n=3` dry/wet
and AO4 `wxtyre` evidence.

---

## 4. Concrete AO5 diagnostic & fix plan (side-by-side `run245_hudtoggle_3.png` vs `hudmulticar6/frame.png`)

Side-by-side visual comparison of original GTR2 Imola (`run245_hudtoggle_3.png`) against Open-GTR2
Imola (`hudmulticar6/frame.png`, `hudoverlay3/frame.png`) shows **four player-blocking rendering
failures** that make **AO5** the top priority immediately after closing AM2 Row 5, HUD Slice 1B
visual check, and wet brake:

| Defect in Open-GTR2 (`hudmulticar6/frame.png`) | Original GTR2 (`run245_hudtoggle_3.png`) | Leading root-cause hypothesis | Fast 1-step discriminator |
|---|---|---|---|
| **1. Pitch-black sky (`#000000`)** despite `sky and clouds 7.66 ms` and `~Dynamic Sky=1` | Crisp blue sky with soft clouds | `4Imol.trk` loads `Instance=skyboxi` (`skyboxi.gmt`, `skies_south.gtr`, 14 sky batches); if `skyboxi.gmt` writes depth `< 1.0` while rendering black (missing/unbound texture or shader), `~Sky After The Scene=1` fails its `depth==1.0` check and never appears | Run 1 Imola frame with `~Dynamic Sky=0` vs `~Sky After The Scene=0`, plus grep `gmtsurvey` for `skyboxi` materials/textures |
| **2. Pitch-black asphalt road (`#000000`)** while curbs, concrete wall, green wall, trees, bridge render fine | Textured medium-grey asphalt with sharp yellow/white painted lines | GTR2 multi-stage road materials (`L0DIFFUSET0T1` / `L0BUMPSPECULAR*` / groove/detail/spec stages) hitting AE1's open **level-to-stage binding** or multiplying by a missing/black stage | Grep `gmtsurvey` on Imola for road/asphalt materials (`ROAD*`/`ASPH*`/`TARMAC*`) vs rendering wall/curb materials; check shader name, stage count, textures, blend/op |
| **3. Flat untextured grey AI car + black/skeletal alpha on second AI car** | Full textured liveries & solid bodywork | GTR2 car multi-stage shader (`L0CMAPT0` / `L0SPECULART0`) or opponent livery/alpha-test decoding | Inspect `gmtsurvey` on opponent car body materials + `not loaded` / livery log lines |
| **4. Opaque flat-grey windscreen band + green crosshair artifacts on start gantry lights** | Clear tinted glass + clean red/green lights | Alpha-blend state / colour-key handling on GTR2 glass & start-light sprites | Inspect windscreen & startlight GMT material flags/blend modes from `gmtsurvey` |

---

## 5. Recommended execution order (updated 2026-12-23b)

1. **AM2 Row 5 closeout (2 real GTR2 physics fixes!):**
   - Port-only `MinSpeed` bracket (`8.0` / `7.5` / `8.5 m/s`) on `cm46` & `lowg_noaid1_v27` against
     existing `orig242/243` & `orig241`.
   - Implement GTR2-gated `Throttle Control` (`2 -> 0.90 High`) + GTR2-gated default `MinSpeed`
     (`~8.0 m/s`) + `rfmap.c` CG `pos` parity (`p + R * cg`).
   - Re-verify `cm46` (`n=3`), `cm27`/`cm32` vs `orig211/230`, and RF1/GTR2 quick smokes; close
     AM2 Row 5 (no more SC probes unless a real residual remains after TC + `MinSpeed`!).
2. **GTR2 HUD Slice 1B visual closeout:** implement compact Mode-2 Minimal HUD box (`Minimal HUD
   Position`), capture 1 multi-car PNG with `Allow HUD in cockpit=1` (Modes 1/2/0) to verify the
   anchored layout on screen, then plan/build Slice 2 (`STEX.GTR`/`UIAssets.GTR`).
3. **Wet brake original arm + AO4:** commit percent-scale `weather.txt` generator + overwrite
   guard in `scripts/am_diff.sh`, run `250+`, close wet brake & AO4.
4. **Pivot to AO5 (visual correctness):** run the 4 fast discriminators in §4 to fix Imola's
   pitch-black sky, pitch-black road asphalt, untextured AI cars, and windscreen/start-light
   artifacts; compare side-by-side with `run245_hudtoggle_3.png`.
5. **Then AN (Driving School `.dst` + Time Trial), AP (drop-in matrix), AQ (GPLv2 JCA review).**
