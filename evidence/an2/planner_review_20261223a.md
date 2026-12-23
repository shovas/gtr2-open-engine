# Planner review 2026-12-23a: GTR2 driving-aids parity bug explains the cornering slip gap; `lowgpair` reveals an 8.3 % radius gap + `rfmap.c` CG offset; HUD `28a73c8` has layout/toggle bugs while native `STEX.GTR`/`UIAssets.GTR` HUD assets exist; Imola road/sky pitch-black in `frame22.png`

Reviewed worker commit `28a73c8` (GTR2 composite HUD overlay), uncommitted worker updates in
`memory/gtr2-hud-fallback.md` and `memory/cornering-comparison.md`, frame capture
`evidence/an2/hudoverlay2/frame22.png`, and the new low-speed geometry pair
(`lowgpair1/telem.csv` vs `am_diff/original/run1/telem.csv`, completed 00:24:02), plus
independent row-by-row physics forensics on `run209-211`, `run230-232`, `cm13-15`, `cm27`,
`cm32-34`, `run220` (T25), GTR2's `.hdc`/`.PLR`/`gtr2ui.mnu`/`STEX.GTR`/`UIAssets.GTR`, and
external GTR2 references. No worker tasks were executed.

---

## 1. Breakthrough physics diagnosis: GTR2 vs rFactor 1 driving-aid parity bug (`Throttle Control` + `Stability Control`) + low-speed geometry analysis

### 1.1 Smoking gun in existing cornering traces: `ORIG` and `PORT` match to 0.02–0.15 deg until TC engages, then diverge monotonically

Independent row-by-row inspection of `run230` vs `cm32` (left ramp, `K=0.05`, full throttle)
and `run211` vs `cm27` (right full-lock, `K=0.15`, setup-matched `tempGarage.svm`) exposes
two facts missed by binned averages:

1. **Before TC engages (`mean(gripR) >= 0.80`, where `f = min(1, g + 0.20) = 1.00`), the
   engines match almost identically** — in `run230` vs `cm32` from `ste = -0.10` to `-0.35`
   (`0.18` to `0.95 g`): `slip_deg` agrees to **0.02–0.15 deg** (`-0.55` vs `-0.44` at
   `-0.26`; `-1.21` vs `-1.19` at `-0.32`), `ax`, `az`, `latF`, `latR`, and `rpm/v` all match.
   (The previous bin average `[0.35, 0.65)` also mixed unequal steer ranges: `run230` exited
   the road at `ste = -0.523`, while `cm32` continued to `-0.600`.)
2. **At the exact threshold where `mean(gripR)` drops below `0.80` (`ste >= 0.37–0.42`),
   longitudinal acceleration, rear wheelspin, rear grip, and body slip diverge together:**

| Pair / point | Original (`run230` / `run211`) | Port (`cm32` / `cm27`) | Delta |
|---|---|---|---|
| `run230` vs `cm32` at `ste = -0.52`, `v = 80.1/80.2 km/h` | `rpm/v = 354.4`, `wR/wF = 1.0648`, `az = -0.382 g`, `slip = -4.50°` | `rpm/v = 361.3`, `wR/wF = 1.0867`, `az = -0.507 g`, `slip = -4.91°` | Port **+33 %** forward accel, **+2.1 %** rear wheelspin |
| `run211` vs `cm27` at `ste = +1.00` (`t_lock+0.27 s`, `v = 78.9/79.1 km/h`) | `rpm/v = 354.2`, `wR/wF = 1.1053`, `az = -0.304 g`, `gR = 0.61/0.26`, `slip = +5.58°` | `rpm/v = 364.7`, `wR/wF = 1.1519`, `az = -0.389 g`, `gR = 0.47/0.21`, `slip = +7.37°` | Port **+28 %** forward accel, **+4.2 %** `wR/wF`, **+1.79°** slip |
| `run211` later (`t = 78.11 -> 78.61 s`, full lock held) | `slip` peaks `+5.58°` then **recovers to `+2.96°`**, `gR` rises `0.61/0.26 -> 0.80/0.38`, `rpm/v` falls `356.7 -> 351.7` | Truncated at 3 m off-path (`+7.67°` rising) | Strong electronic intervention on original |

### 1.2 Verified GTR2 vs rFactor 1 root cause in `game/physics_assembly.c` and `game/settings.c`

Three independent sources confirm a real **GTR2 vs rFactor 1 driving-aid level mismatch**:

- **GTR2 `Throttle Control` (Traction Control) has TWO active levels (`0 = Off, 1 = Low, 2 = High`)**,
  NOT rFactor 1's three (`0 = Off, 1 = Low, 2 = Medium, 3 = High`):
  1. GTR2's own `996gt3_Dunlop.hdc`: `TractionControlGrip=(1.00, 0.20)` and
     `TractionControlLevel=(0.30, 0.90) // effect of grip on throttle for low TC and high TC`.
  2. External GTR2 documentation (`gtplanet.net`, `overtake.gg`, `tapatalk.com`): PLR
     `Throttle Control` is `0 = Off`, `1 = Low`, `2 = High`.
  3. Open-rFactor's `game/physics_assembly.c:962–973` inserts an RF1 midpoint for TC
     (`tc_lam[1] = 0.30`, `tc_lam[2] = 0.60`, `tc_lam[3] = 0.90`) while leaving ABS 2-level
     (`abs_lam[1] = 0.30`, `abs_lam[2] = 0.90`).
- **Consequence under `Shovas.PLR` (`Throttle Control="2"`):**
  - Original GTR2 runs **High TC (`lam = 0.90`)**; Open-GTR2 runs **Medium TC (`lam = 0.60`)**.
  - At `g = mean(gripR) = 0.435` (`f = 0.635`), original cuts throttle to `1 + (0.635-1)*0.90 = 0.672`,
    while the port leaves it at `1 + (0.635-1)*0.60 = 0.781` (**+16 % more throttle**),
    directly driving the observed +28–33 % higher `az`, +2–4 % extra rear wheelspin, lower
    `gripR`, and +1.5–1.8 deg rear slip!
- **Why `cm18` ("aids off") missed this completely:**
  1. `cm18` edited the PLR sound key `Traction Control` instead of `Throttle Control`
     (`docs/specs/spec_aides.md` §1.1 explicitly warns about this name trap), so `cm18`
     logged `tc2` and still ran TC!
  2. Aids were **never** disabled on the original GTR2 arm at all!
- **Second aid mismatch to test (`Stability Control`):** `gtr2ui.mnu:37533–37538` defines
  `APP_SPINBOX_DRIVINGAID_DRIVINGASSIST` ("STABILITY HELP") and `STEERINGHELP` as
  `CheckBox` (`0/1`), whereas RF1 uses 2-level `Stability Control` (`level 1: zone 0.08 rad,
  gain 0.45, cap 0.15`; `level 2: zone 0.04 rad, gain 0.90, cap 0.30`; `game/physics_line_aids.c:688`).
  If GTR2's checked `Stability Control="1"` uses stronger parameters (like RF1 level 2), it
  would fire even in the low-speed full-lock coast (`e ≈ 0.044 rad > 0.04`!) and brake the
  inside wheels — consistent with both `run211`'s slip collapse (`+5.58° -> +2.96°`) and
  `ORIG lowg`'s extra deceleration (`+0.188 g` vs port `+0.145 g`)!
- **Bonus link to T25 launch (`+0.136 s`):** During `run220` (`dt = 0.43–0.85 s`), `gripR`
  plunges to `0.08–0.70`, so `tc_lam[2] = 0.90` vs `0.60` also cuts throttle harder off the
  line on the original.

### 1.3 Coast-pair sign & speed confound corrected

The earlier summary (`corner_match_pilot_20261222.md:176, 320`) stated that the port carried
`~2.4 deg` more slip "in both the throttle and the coast pair". Row-by-row inspection of
`run209/210` vs `cm13/14` shows two errors in that reading:

1. **Speed mismatch:** `ORIG 209/210` ran full lock at **`50.8–48.4 km/h`** ($R \approx 15.5\text{ m}$),
   while `PORT cm13/14` ran full lock at **`45.1–40.8 km/h`** ($R \approx 11.1\text{ m}$ — 7–8 km/h slower).
2. **Opposite sign:** In a **left turn** (`ste = -1.000`), geometric inward slip `+b/R` is
   **positive** and oversteer slip `-alpha_r` is **negative**. `PORT` (`+1.5/+1.8°`) vs `ORIG`
   (`-0.6/-0.9°`) is **more positive (LESS oversteer, MORE geometric inward slip)** — simply
   the tighter radius from being 7 km/h slower, NOT the same oversteer offset as the throttle pairs!

### 1.4 Independent analysis of the low-speed geometry pair (`lowgpair1` vs `original/run1`)

Circle fits (algebraic Kasa fit, `rms = 2.2–2.9 mm`) on the `|steer| >= 0.99`, dry, coasting
rows of `original/run1/telem.csv` (completed 00:24:02) vs `lowgpair1/telem.csv`:

| Metric (matched `v ≈ 19.8 km/h`, `ste = +1.000`, `thr = 0.00`) | Original (`run1`, `n=10`) | Port (`lowgpair1`, `n=19`) | Delta / finding |
|---|---|---|---|
| Circle-fit radius `R` (`rms`) | **`8.976 m`** (`2.9 mm`) | **`9.721 m`** (`2.2 mm`) | **Port is +8.3 % wider (`+0.745 m`)** |
| Mean `v`, `ay_path`, `F_frac` | `19.75 km/h`, `0.342 g`, `0.439` | `19.84 km/h`, `0.318 g`, `0.435` | Speed & static/dynamic weight matched |
| Mean `az` (coast decel) | **`+0.188 g`** | **`+0.145 g`** | **Original decelerates +0.043 g harder** |
| Mean `csv_slip` | **`-4.958°`** (`-4.74° -> -5.18°`) | **`-5.695°`** (flat `-5.73° -> -5.66°`) | Port `-0.74°` more negative despite wider `R` |
| `body - travel(pos)` vs `csv_slip` | `-5.064°` vs `-4.984°` (**diff `0.08°`**) | `-6.708°` vs `-5.695°` (**diff `1.01°`!**) | **`rfmap.c` CG offset bug (see §1.5)** |

**Important corrections to worker notes (`memory/cornering-comparison.md`):**
- `telem.csv` `speed` is in **m/s** (`4.9–6.1 m/s = 17.6–22.0 km/h`, NOT `4.9–6.1 km/h`), and
  `ax` is in **m/s²** (`-4.43..-1.82 m/s² = -0.45..-0.19 g`, NOT `-0.12..-0.07 g`; actual
  $a_y = 0.32\text{ g}$, not `<0.2 g`).
- In `lowgpair1/log.txt`, `cornerdrive` reports `wheel 0.24/0.25 rad` (`14.0°/14.3°`), **~6.4 %
  less** than `SteerLock = 15.0°` (`0.2618 rad`), while `ORIG`'s `R = 8.976 m` corresponds to
  `atan(2.35 / 8.976) = 14.67°`! Two competing explanations for the `8.98 m` vs `9.72 m` gap:
  (a) `Stability Control="1"` braking the inside wheels on `ORIG` (`az = +0.188 g` vs `+0.145 g`),
  or (b) `mb_rack_gains` (`game/physics_mb_setup.c:723`, `G = |sin L_max| * (u x (P - upper))_x`)
  / tie-rod foreshortening / wheelbase yielding `~14.0°` instead of `15.0°`.

### 1.5 Two newly found `rfmap.c` shared-telemetry parity bugs

1. **`pos` vs `localVel` reference-point mismatch (`game/physics_state.c:236` + `game/rfmap.c:199`):**
   `phys_body()` returns `g_car.pos` (the **chassis origin**, where `CG = pos + R * cg`,
   `game/physics.c:436`) while `vel` is the **CG velocity**. With `CGRear = 0.60`, CG sits
   `~0.18 m` behind `pos`. Differentiating `pos` therefore differs from `localVel` by
   `atan(0.18 / R)` = **`1.06°` at `R = 9.72 m`** (measured `1.01°`) and **`0.31°` at `R = 33 m`**
   (measured `0.32–0.34°`, previously misattributed to smoothing bias in `planner_review_20261222c.md`).
   Original GTR2 agrees to **`0.08°`**, proving it exports both `pos` and `localVel` at the same
   point (CG). Fix: export `pos = c->pos + R * c->cg` in `rfmap.c` (verify against static grid
   coords on both engines).
2. **`wheel[i].rotation` sign convention:** Original GTR2 exports **negative** `w_fl..w_rr` when
   rolling forward (`-65.9`), whereas Open-GTR2 exports **positive** (`+65.6`). Document or align
   to the v2 schema (`game/rfmap.c:232`).

### 1.6 Harness failure diagnosis (`lowgpair_orig.log` & `am_diff.sh`)

`lowgpair_orig.log` failed because:
1. It ran with `--start 1` instead of an unused run ID (`240+`), colliding with historical
   `original/run1/` (whose Dec 17 `telem.csv` remained on disk when `telemread` failed with 0 B,
   causing the parser to print a bogus `vbar=66.5 km/h valid=yes` from Dec 17!).
2. Two overlapping original runs (`00:09:46` and `00:16:07`) targeted `--start 1` concurrently.
3. **Fix before next original runs:** add an overwrite guard in `scripts/am_diff.sh` refusing an
   existing `$EV/original/run$i/telem.csv` unless `--force` is passed, and always pick fresh IDs
   (`240+` for cornering/aids, `250+` for wet).

### 1.7 Runnable decisive experiment plan (Cornering & Driving Aids)

**Goal:** Resolve both the high-speed slip gap (`+1.5–1.8°`) and the low-speed radius gap
(`8.98 m` vs `9.72 m`) in **one bounded sequence** so AM2 cornering can close cleanly.

1. **Step 1 — All-Aids-OFF matched pairs on BOTH engines (highest discriminator):**
   - Set **all** driving aids to `0` in **both** original `Shovas.PLR` (with backup/restore via a
     new `ORIG_AIDS_OFF=1` flag in `scripts/am_diff.sh`) and port run PLR:
     `Throttle Control="0"`, `Stability Control="0"`, `Antilock Brakes="0"`, `Opposite Lock="0"`,
     `Brake Help="0"`, `Steering Help="0"`, `Spin Recovery="0"`. Keep `Auto Clutch="1"`,
     `Shift Mode="3"` (or gear 1 fixed) and matched `tempGarage.svm` (`setupsvm=`).
   - Verify in port log: **`aid tc0 abs0 sc0 ol0 sh0 bh0`**.
   - **Arm 1A (Right-turn full lock, throttle held):** `n = 3` per side, run IDs `240–242` (orig)
     and `cm40–42` (port). First parameterize `cornerdrive`'s 3 m off-path cutoff (e.g. `6.5 m`
     or `dry-only` stop) so the port window spans the full `0.7–0.8 s` on-road duration like the
     original. Compare `path g`, `slip_deg(t)` at matched `t_since_lock`, `az_g`, `rpm/v`, `wR/wF`,
     and `latF/latR`.
   - **Arm 1B (Low-speed coast, `15–20 km/h`, `ste = +1.0` AND `ste = +0.5`):** `n = 2` per side,
     run IDs `243–244` (orig) and `lowg_noaid1–2` (port). Compare Kasa circle `R`, `az_g`, `slip_deg`.
2. **Step 2 — Controlled TC & SC level A/B (if Step 1 shows aids caused the gap):**
   - **TC A/B:** Original `Throttle Control="2"` (all other aids `0`, run `245`) vs Port
     `Throttle Control="3"` (`lam = 0.90`) and `Throttle Control="2"` (`lam = 0.60`).
     *Expected:* Original `TC=2` matches Port `TC=3` on `rpm/v`, `az`, `gripR`, and `slip_deg`.
   - **SC A/B:** Original `Stability Control="1"` (all other aids `0`, run `246`) vs Port
     `Stability Control="1"` (`zone 0.08`) and `"2"` (`zone 0.04`).
     *Expected:* identifies which RF1 SC law matches GTR2's single-checkbox Stability Help.
3. **Decision branches (stop after Step 2 unless Branch B/C fires):**
   - **Branch A (Confirmed aid-level bug):** Gate GTR2 2-level TC (`tc_lam[2] = t3` when
     `g_gtr2_install` / GTR2 mode, plus `settings.c` spinbox range `Off|Low|High`) and the
     verified SC checkbox mapping; re-verify Arm 1A with default `Shovas.PLR` aids ON and close
     AM2 Row 5. (Optionally check if T25 `+0.136 s` narrows under the TC fix.)
   - **Branch B (Aids-OFF low-speed `R` still differs by >3 %):** Inspect why port front wheels
     reach `0.24/0.25 rad` (`14.0°`) instead of `15.0°` (`mb_rack_gains`, tie-rod geometry,
     actual wheelbase in `996gt3_Dunlop.hdc`/`.pm`/`.cas`) and fix/record before closing Row 5.
   - **Branch C (Aids-OFF high-speed `slip_deg` still differs by >0.5°):** Compare `latF/loadF`
     and `latR/loadR` vs `wR/wF` and rear tyre slip angle `alpha_r = slip + atan(b/R)` to isolate
     rear tyre combined-slip curve or `DiffPower` (`0.30`).

---

## 2. Independent audit of GTR2 HUD (`28a73c8`) + native `STEX.GTR`/`UIAssets.GTR` asset discovery

### 2.1 What `28a73c8` got right
- Removed the non-GTR2 RF1 7-page MFD renderer from `gtr2_hud_draw` and stopped calling
  `hud_commands` on `!g_loaded` (RF1 loaded-HUD pages untouched).
- Wired manual elements A–N + 8 assists to real engine helpers (`standings`, `race_gap`,
  `fmt_gap`, `fuel_text`, `phys_aid_level`, `gtr2_clock`, `gtr2_gear`, `up_rpm`).

### 2.2 Five verified defects found in `game/hud.c` + `hudoverlay2/frame22.png`

Visual inspection of `hudoverlay2/frame22.png` alongside `game/hud.c:1810–1947` exposes five
concrete bugs that must be fixed before claiming Slice 1 done:

1. **Broken screen-space layout (`game/hud.c:1816–1920`, clearly visible in `frame22.png`):**
   `glview_rect` and `glview_text` take **actual screen pixels** (`1280×1024` here), not
   `1024×768`! Hardcoding `kx = 0.8f`, `ky = 0.75f`, `xr = (sw - 330.0f) * kx` (`760` on a
   `1280`-wide screen), `yb = 768.0f * ky - 150.0f * ky = 463.5` (on a `1024`-tall screen), and
   fixed `x = 824..992, y = 501..531` for the tach/speed cluster puts:
   - the top-right `LAP` box **25 % inward from the right edge**,
   - the bottom-left `FUEL / PIT / ASSISTS` box **halfway up the left A-pillar** (~45 % screen height),
   - the bottom-right `RPM / 51 KPH / 1` cluster **floating in the middle-right of the windshield
     with no dark backdrop** (white `RPM 4985` unreadable over bright grey fence/sky).
   *Fix:* Anchor directly to `(sw, sh)` (`margin = 16`, top-right `sw - w - margin`, bottom rows
   `sh - h - margin`, bottom-right `sw - w - margin` with a dark translucent backdrop).
2. **`Toggle HUD` and `visible` completely broken in `!g_loaded` (`game/hud.c:1938–1946`):**
   - Dropping `hud_commands` without handling `visible` or GTR2's `Toggle HUD` means the fallback
     now **ignores `visible`** (draws even when `hud_camera_ok()` is 0) and **cannot be toggled off**.
   - GTR2's `Shovas.PLR` reveals the real GTR2 HUD keys that `controls.c`/`settings.c` do not yet wire:
     - `Control - Toggle HUD="(0, 3)"` (key `2`), `Control - Toggle MoTeC="(0, 4)"` (key `3`)
     - `HUD="1" // 0=none, 1=Full, 2=Minimal (when enabled)` (enum `0/1/2`, NOT RF1's 3-bit mask `7`!)
     - `Minimal HUD="1"`, `Minimal HUD Position="2" // 0=left, 1=centre, 2=right`
     - `Allow HUD in cockpit="0"`, `Show MoTeC in Cockpit="1"`, `Display Icons="1"`
   - Also `race_hud_car(-1, &h)` ignores `race_follow_ai()` (unlike line 1966), breaking AI-spectate HUD.
3. **Top-left `yellow_lit` coordinate bug + duplicate draw (`game/hud.c:1831, 1885`):**
   `16 + 8 * 8 * strlen(line) + 8` multiplies character count by **64 px/char** (`x ≈ 600` for
   `"POS 01/01"` — halfway across the screen outside the box!), and `yellow_lit` is drawn a second
   time in the bottom-left cluster.
4. **Assist-row spacing & note inaccuracy (`game/hud.c:1892–1896`, `frame22.png`):**
   - `DAMAGE` touches `SHIFT`'s green square at `62 px` column pitch (increase box width / column
     pitch to `~76 px`).
   - `frame22.png` actually shows **`STAB` lit GREEN** (`Shovas.PLR` has `Stability Control="1"`),
     contrary to the commit/evidence note claiming `STEER/STAB/SPIN grey`.
   - Confirm whether manual assist #5 ("Damage") lights on `Invulnerability=1` (assist active)
     via an original capture with `Invulnerability=0` vs `1`.
5. **Minor: `hud_frame` double-call site:** Confirm `gtr2_hud_draw` only runs cleanly at the
   in-pass draw site (`main_drive.c:692`, not wasted work at `603`) and respects `visible`.

### 2.3 Unexplored high-value opportunity: GTR2 ships its OWN HUD & Pit Menu artwork!

The assumption in `game/hud.c` ("GTR2 content carries none of the HUD's assets") is **only true
for RF1's `rFHUD.mas`**. Read-only header inspection of the user's owned GTR2 install
(`${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/`) found the **complete native GTR2 HUD and
pit-stop asset suite** in two `GMOTORMAS10` archives (which `game/mas.c` already reads!):

- **`GameData/Teams/STEX.GTR`** (137 members):
  - **`MOTECHUD.DDS`** — GTR2's native MoTeC HUD dial/overlay texture sheet!
  - **`MOTEC_SURROUND.TGA`**, **`MOTEC_LED_{BLUE,RED,YELLOW}*.BMP`** — MoTeC bezel & shift LEDs!
  - **`PITMENU.DDS`** — GTR2's native in-race pit-stop menu!
  - **`PITBOARD.DDS`**, **`PITEXIT_LEFT.TGA`**, **`PITEXIT_RIGHT.TGA`**, **`PITMARKER*.BMP`**
  - **`CORNER_L1..6.TGA` / `CORNER_R1..6.TGA` / `CORNER_LR*.TGA` / `CORNER_RL*.TGA`** (corner markers)
  - **`REPLAY.DDS`** (GTR2 replay overlay), **`RAINDROP/RAINSPRAY/WETLINE.DDS`**, **`HL_1/2_*.DDS`**
- **`UIData/UIAssets.GTR`** (81 members):
  - **`FNTHMOTL.TGA`**, **`FNTHMOTS.TGA`**, **`FNTCMOTM.BMP`** — native MoTeC HUD fonts!
  - **`FNTPITMN.TGA`**, **`FNTPITBD.BMP`** — native pit-menu & pit-board fonts!
  - **`FTIM24HUD.BMP`** — native 24H HUD font!

**Strategic implication:** Loading `STEX.GTR` and `UIAssets.GTR` **at runtime from the user's
owned install** (strictly clean-room — zero assets copied into the repo, exact same pattern as
RF1's `rFHUD.mas` and GTR2's `UIData/*.GTR` menus) gives authentic MoTeC dial rendering, native
HUD fonts, and real `PITMENU.DDS` pit-stop interaction instead of hand-coding primitive rects.

### 2.4 Runnable HUD implementation plan (next slices)

1. **Slice 1B (Immediate fix-up — small, zero risk):**
   - Fix `(sw, sh)` corner anchoring + dark bottom-right backdrop in `gtr2_hud_draw`, fix
     `yellow_lit` position (remove duplicate + fix char width), widen assist columns (`76 px`),
     pass `race_follow_ai()` instead of `-1`.
   - Respect `visible` in `!g_loaded`, add GTR2 `Control - Toggle HUD` (key `2`) + `HUD` enum
     (`0=none, 1=Full, 2=Minimal`) + `Allow HUD in cockpit` handling (keeping default visible in
     autotest/chase/cockpit per PLR; verify `Toggle HUD` hides/shows the overlay on screen).
   - Add a **multi-car** frame check (`opponents=6`, green race) so `NEXT CAR` / `PREV CAR` gaps,
     `POS`, and bottom-corner anchoring are actually verified on screen (`hudoverlay2` was solo).
2. **Slice 2 (Native `STEX.GTR` / `UIAssets.GTR` MoTeC HUD + original state captures):**
   - Inspect `MOTECHUD.DDS` dimensions/UV regions (in scratch, never committed) and compare with
     original captures across states (idle/mid/redline shift-light, AI gaps, low fuel, overheat,
     pit request / `PITMENU.DDS`, aids on/off, `HUD=2` minimal HUD).
   - Load `MOTECHUD.DDS` + `FNTHMOTL/S.TGA` at runtime in `hud_load` when `rFHUD.mas` is absent
     and `STEX.GTR` exists (falling back to the fixed primitive overlay if missing).
   - Add an automated HUD assertion test (check non-zero overlay pixels in all 4 corner regions
     when `HUD=1`, and absence when toggled to `HUD=0`).

---

## 3. Wet brake clean protocol & AO4 (still pending — ready runnable recipe)

Nothing has changed on the wet arm since `planner_review_20261222c.md` §3. External GTR2
documentation (`overtake.gg`) independently confirms the exact `weather.txt` format:
- `Conditions=` is a decimal percentage `0.00..100.00` (`0–69.99` dry, `70–89.99` light–heavy
  rain, `90–100` storm/monsoon).
- `OnPathWetness=` and `OffPathWetness=` are `0.00..100.00` (`75.01–100.00` saturated).

**Runnable step (unblocks Queue 3 + AO4):**
1. Add a tracked generator + backup/restore block in `scripts/am_diff.sh` (`ORIG_WEATHER_MODE=wet|dry`,
   PLR `Weather="0"` for `FRACE/CURNT/PRACT/TIMET/CHAMP`, generating all 8 session blocks with
   `Conditions=98.00`, `OnPathWetness=100.00`, `OffPathWetness=100.00`, `AmbientTemp=20.00`,
   `TrackTemp=20.00` + matching `Minute=` sub-blocks, installed to `<scratch-install>/UserData/Log/weather.txt`,
   recording SHA-256 and restoring both `weather.txt` and PLR on exit).
2. Positive control (`n=1`, run ID `250`, cold-disc 100→0 brake): verify telemetry `ambient/tracktemp`
   shift AND stopping time ~`3.09 s` (~`1.12×` dry `2.694 s`, matching port's `1.124×`).
3. If positive control passes: run `n=3` wet (`250–252`), record dry vs wet ratio, then run one
   AO4 `wxtyre` comparison + close AO4.

---

## 4. Strategic reassessment: major visual defect exposed by `frame22.png` + project bottlenecks

Applying the five periodic reassessment questions (`docs/MISSION.md`):

1. **What can a GTR2 player do now that they could not before?**
   - Run full race weekends with GTR2-format INI results (`AN2` done), pit stops (`M4`), weather
     tyre stops (`M5`), and now see a default-on GTR2 composite HUD overlay (`28a73c8`) with live
     lap/clock/fuel/assists/tach data.
2. **What behaves more faithfully than before?**
   - Shared-memory telemetry orientation and 0.10 s acceleration parity; cold-disc braking
     matched within scatter (`2.752` vs `2.694 s`); neutral coast within `+0.24 %`; launch settled
     at `+0.136 s`; GTR2 HUD shifted off the wrong RF1 MFD-page model onto GTR2's single overlay.
3. **What is the MOST SIGNIFICANT remaining obstacle to replacing original GTR2?**
   - **LOOK AT `hudoverlay2/frame22.png` BEYOND THE HUD:**
     - **The entire Imola asphalt track surface renders SOLID PITCH BLACK (`#000000`)!**
     - **The sky behind the trees renders SOLID PITCH BLACK!**
     - **The start-gantry lights show green crosshair/wireframe sprite artifacts, and the cockpit
       windscreen renders as a flat opaque grey band.**
   - **This single screenshot answers the AO5 vs AN reassessment decisively:** before investing
     weeks in Driving School `.dst` lessons or Time Trial, **AO5 (visual/rendering correctness)**
     is the highest-visibility player blocker! A player cannot treat Open-GTR2 as a replacement
     engine while the road surface and sky at Imola are pitch black (likely tied to AE1's open
     GMT level-to-stage binding, road shader/lightmap/sky loading, or GTR2 `SKY.GTR`/cube/ambient
     lighting).
4. **Is the current task still the highest-value use of development time?**
   - Finishing the **bounded** HUD fix-up (§2.4 Slice 1B), **Aids-OFF cornering + GTR2 2-level TC
     fix** (§1.7), and **percent-scale wet brake** (§3) will close three open measurement/feature
     threads cleanly in short order — **avoiding sunk-cost drift** into endless micro-fitting.
   - Immediately after those three bounded closeouts, **pivot to AO5** (diagnose & fix the
     pitch-black road/sky/lighting visible in `frame22.png`, compared side-by-side against
     original GTR2 Imola frames!), then return to **AN** (Driving School + Time Trial) and **AP/AQ**.
5. **Operational risk watch:**
   - `${TMPDIR:-/tmp}` is at **76 % used (`15.1 GiB` free of `63.9 GiB`)** and
     `${TMPDIR:-/tmp}/open-gtr2` is at **`27.7 GiB`** (nearing the 32 GiB soft review threshold).
   - Host 1-minute load was `11.59` on 8 CPUs. Keep smoke/original runs serial, prune abandoned
     per-run scratch dirs (`open_gtr2_gc`), and run `scripts/sync_evidence_backup.sh` before heavy
     batches so no pre-reaper evidence is lost.

---

## 5. Recommended execution queue (updated 2026-12-23a)

1. **GTR2 HUD Slice 1B (fix `28a73c8` defects):** fix `(sw, sh)` corner anchoring + bottom-right
   backdrop, fix `yellow_lit` position/duplicate, widen assist columns, respect `visible` +
   `race_follow_ai()` + GTR2 `Control - Toggle HUD` / `HUD=0/1/2`; verify on a multi-car frame.
   Then plan Slice 2 (`STEX.GTR` `MOTECHUD.DDS`/`PITMENU.DDS` + `UIAssets.GTR` fonts).
2. **Cornering & Driving Aids (closes AM2 Row 5):** add overwrite guard to `scripts/am_diff.sh`
   (`--start 240+`), parameterize `cornerdrive` off-path stop, run **All-Aids-OFF** right-turn
   and low-speed pairs on both engines + TC/SC level A/B (§1.7); fix GTR2 2-level `Throttle Control`
   (`0/1/2` → `0/0.3/0.9`) and verified SC mapping (+ `rfmap.c` CG `pos` parity) if confirmed.
3. **Wet brake original arm + AO4:** commit percent-scale `weather.txt` generator/backup/restore
   in `scripts/am_diff.sh` (mode 0, `Conditions=98.00`, wetness `100.00`, run IDs `250+`), verify
   positive control, complete `n=3` original dry/wet brake + AO4 `wxtyre`.
4. **Pivot to AO5 (visual correctness — pitch-black Imola road/sky in `frame22.png`):** capture
   matched original vs port Imola cockpit/chase frames, trace why road asphalt and sky render
   black (AE1 level-to-stage binding / track shaders / sky loading), fix the top P0 visual bugs.
5. **Then AN (Driving School `.dst` + Time Trial), AP (drop-in matrix / 64-bit telemetry), AQ
   (GPLv2 JCA / MPL-2.0 review).**
