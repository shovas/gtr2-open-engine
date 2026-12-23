# Independent Planner Review 2026-12-23c (Audit of Worker Commits `9a10abe..f6a3fab`)

**Scope:** Strategy, code/CI audit, and physics forensics of the 4 new worker commits (`9e1c10a`, `a3bab4a`, `474a553`, `f6a3fab`, 11:18–11:50 AM). Read-only inspection; no worker tasks executed.

**Coordination alert (why this review is short and urgent):** All four worker commits (`11:18–11:50 AM`) show the worker had **not yet read `9a10abe` (`planner_review_20261223b.md`, 10:44 AM)** — it re-analyzed `run245` HUD PNGs as "requires visual inspection", ran more throttle-on SC probes on Imola points 0/4, and left Arm 1A (`f6a3fab`) without testing `SLIP_MIN_SPEED = 8.0 m/s`. In addition, **`a3bab4a` broke `tools/gen_physrp.py --check`** (and therefore `ci_preflight.sh`).

---

## 1. Audit of `a3bab4a` (GTR2 TC Level 2 -> High Fix) — Core Fix Valid, 4 Concrete Issues Found

### 1.1 Telemetry verification (confirmed valid in the launch window)
Inspecting the raw launch-spin window (`v = 0.8–3.0 m/s`, `thr > 0.9`) directly in `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/tc2fix1/telem.csv` vs `tcacc2_tc3`, `tcacc2_tc2`, and `orig246`:

| Run | `v = 0.82 m/s` (`gR`) | `v = 1.87–1.95 m/s` (`rpm`, `gR`) | Recovery to `gR > 0.90` | Notes |
|---|---:|---:|---|---|
| `orig246` (GTR2 `TC=2`) | `rpm 8205, gR 0.630` | `rpm 2930, gR 0.430` | `v = 2.14 m/s, rpm 2711` | Auto-shift upshifted to 2nd/3rd (`12.1 m/s`) |
| `tc2fix1` (fixed `TC2→3`) | `rpm 8295, gR 0.990` | `rpm 3907, gR 0.145` | `v = 2.25 m/s, rpm 2843` | Manual gear 1 (hit 8400 RPM limiter at `7.16 m/s`) |
| `tcacc2_tc3` (old `TC3`) | `rpm 8262, gR 0.980` | `rpm 3898, gR 0.145` | `v = 2.37 m/s, rpm 2830` | Manual gear 1 (exact match to `tc2fix1`) |
| `tcacc2_tc2` (pre-fix `TC2`) | `rpm 8308, gR 0.990` | `rpm 4943, gR 0.090` | `v = 2.74 m/s, rpm 3299` | Too weak (`lam=0.60`), prolonged spin |

- **Confirmed:** `tc2fix1` matches `tcacc2_tc3` (`lam=0.90`) and `orig246` (`TC=2` High).
- **Method note:** The worker's `3–15 m/s` summary (`rpm/v 567.6` vs `633.0`) was confounded by gear 1 rev-limiter dwell (`tc2fix1` sat at `7.16 m/s`, `8400 RPM` because `Shift Mode=0`, whereas `orig246` auto-shifted to 2nd/3rd). The true TC discriminator is `v = 0.8–3.0 m/s`.

### 1.2 Four concrete code/CI issues to fix immediately in a clean follow-up commit
1. **CI PREFLIGHT BROKEN (`tools/gen_physrp.py --check` FAILS):**
   - `a3bab4a` hand-inserted `#define physics_set_gtr2_aids rp_physics_set_gtr2_aids` at `game/physrp_names.h:32` (under `a`, between `aids_read` and `aqua_ai_wet`).
   - Running `python3 tools/gen_physrp.py --check` fails with: `game/physrp_names.h is not what the physics' and the multibody's files (its SOURCES) give: run python -I tools/gen_physrp.py`.
   - **Rule:** Never hand-edit `game/physrp_names.h`; always run `python3 -I tools/gen_physrp.py` and verify `./scripts/ci_preflight.sh --mode quick`.
2. **In-race TC hotkey (`F8`) and menu spinbox mismatch in GTR2 mode:**
   - `game/race.c:1539` still sets `{CTL_TRACTION_CONTROL, "Throttle Control", "Traction Control:", 1, 3}` (`top = 3`). In GTR2 mode, pressing F8 cycles: `0 (Off) → 1 (Low, 0.30) → 2 (prints "Medium"!! runs High 0.90) → 3 (prints "High", duplicate 0.90 AND writes invalid "3" to GTR2 .PLR!) → 0`.
   - Fix: set `top = g_gtr2_install ? 2 : 3` for `CTL_TRACTION_CONTROL` (`game/race.c:1563` ALREADY formats `v == 2` as `"High"` when `top == 2`!). Update `game/settings.c:89` (`APP_SPINBOX_DRIVINGAID_THROTTLECONTROL`) from `k_aid4` to `k_aid3` when in GTR2 mode.
3. **`physrp` multiplayer re-simulation parity:**
   - `game/main.c:2461` calls `physics_set_gtr2_aids(g_gtr2_install)`, but `game/netreplay.c` (which drives the `rp_*` copy of physics) never sets the GTR2 mode flag (`rp_physics_set_gtr2_mode`). Propagate the flag when `netreplay` configures its copy so server re-simulation matches client physics on GTR2 installs.
4. **Even the residual `tc2fix1` vs `orig246` launch gap (`v = 0.82–1.02 m/s`) is caused by `SLIP_MIN_SPEED = 13.0` vs `8.0 m/s`!**
   - At `v = 0.82 m/s`: `orig246` already drops rear grip to **`gR = 0.630`** (so TC cuts RPM to `7531` by `v = 1.00 m/s`), while `tc2fix1` stays pinned at **`gR = 0.990`** until `v = 1.02 m/s` (`gR = 0.860`, `rpm = 8151`).
   - Reason: longitudinal slip `s_long = vcf / max(v, SLIP_MIN_SPEED)` is scaled down by **`8.0 / 13.0 = 0.615×`** at launch when `SLIP_MIN_SPEED = 13.0f` instead of `8.0f`, delaying the onset of wheelspin drop-off and TC throttle cut by `~0.15 s`!

---

## 2. Quantitative Proof for Arm 1A (`f6a3fab`): `SLIP_MIN_SPEED = 8.0` vs `13.0 m/s` Explains EVERY Number

`f6a3fab` reconciled `ax` (lateral) vs `ay` (vertical) and matched entry history (`orig243` vs `cm46/47`), then cautiously interpreted the port's `-5.15°` slip and `-0.89/-0.91` `latR/loadR` (vs original `-2.30°` and `-1.02/-1.06`) as *"rear operating further past peak slip"*.

**Direct check of `Dunlop_NGT.tyr` proves the exact opposite — and matches the observed delta to ~0.1°:**
- `Dunlop_NGT.tyr` `[SLIPCURVE]` `"Lateral"` (`Step=0.009`) peaks at index 11: `s_peak = 0.099` (`5.65°`). Out of 36 keys in `Dunlop_NGT.tyr`, 34 are already parsed by `game/physics_files.c` (only `AISens` and `Softness` are unused), and **zero GTR2 `.tyr` files set `MinSpeed=`**.
- At `v = 34.2 km/h = 9.50 m/s` (`cm46/47` bin):
  - **Original GTR2 (`ms = 8.0 m/s`):** `den = max(9.50, 8.0) = 9.50 m/s` → peak slip occurs at `atan(0.099) = 5.65°` rear slip angle (body CG slip `≈ -2.3°`, matching `orig242 = -2.20°` and `orig243 = -2.40°`), and `v > 8.0` so the static grip anchor is **OFF** (smooth per-sample rear force: `-7467` vs `-7276 N`).
  - **Current Open-GTR2 (`ms = 13.0 m/s`, `game/physics_internal.h:24`):** `den = max(9.50, 13.0) = 13.0 m/s` → effective cornering stiffness is artificially reduced by **`9.50 / 13.0 = 0.731×`**. To reach `s = 0.099`, the rear axle must swing out to `atan(0.099 × 13.0 / 9.50) = 7.73°` → **`+2.1° to +2.8°` more negative body slip** (`-2.3° → -5.1°`, matching `cm46 = -5.12°`, `cm47 = -5.17°`!), **AND** `v = 9.50 < 13.0` keeps the 3 cm static grip anchor (`w->pa_on`, `game/physics_multibody.c:1040–1085`) armed and snapping every 3 cm — directly causing the per-sample rear-force chatter `f6a3fab` noted (`cm46 -8244 N` vs `cm47 -6009 N` at ~35 km/h)!
- **Triple independent convergence on `ms = 8.0 m/s` (`28.8 km/h`):**
  1. `orig242`/`orig243` wheel-speed discontinuity bracket: `7.96 < ms <= 8.06 m/s` (`8.0 ± 0.05 m/s`).
  2. `cm46/47` vs `orig242/243` cornering (`9.5 m/s`): predicts both the `-2.8°` body-slip offset and the rear-force anchor chatter; above `13.0 m/s` (`run230` vs `cm32`), both engines already match to `0.02–0.15°`.
  3. `tc2fix1` vs `orig246` standing-start launch (`0.82–1.02 m/s`): predicts the `~0.15 s` delayed onset of rear grip drop and TC throttle cut.

### Unified, Minimal Implementation Spec (1 clean patch, replaces `physics_set_gtr2_aids`)
1. Unify `g_gtr2_aids` into a single `int g_gtr2_mode` (declared in `game/physics_internal.h`, setter `physics_set_gtr2_mode(int on)` in `game/physics.h`, called from `game/main.c:2461` with `g_gtr2_install` and propagated in `game/netreplay.c`).
2. In `game/physics_files.c:1104` and `:1150` (`tyre_defaults`), replace `SLIP_MIN_SPEED` with `g_gtr2_mode ? 8.0f : SLIP_MIN_SPEED` (and `PR(8.0)` for `pl_min_speed`). Explicit `MinSpeed=` lines in any `.tyr`/`.tbc` (line 1463) still override it; RF1 stays untouched at `13.0f`.
3. Fix `game/race.c:1539` (`CTL_TRACTION_CONTROL` `top = g_gtr2_install ? 2 : 3`) and `game/settings.c:89` (`k_aid3` in GTR2 mode).
4. Run **`python3 -I tools/gen_physrp.py`** and verify **`./scripts/ci_preflight.sh --mode quick`** is green.
5. Re-run `cm46` (`lowg_noaid1`), `tc2fix1` (launch), and `cm27`/`cm32` (`n=3`):
   - **Pass criterion:** `cm46` body slip collapses from `-5.15°` toward `-2.3°`, `R` from `9.30 m` toward `8.75 m`, `latR/loadR` rises toward `-1.02`, rear-force chatter vanishes above `8.0 m/s`, and `tc2fix1` rear grip drop shifts from `v=1.02` down toward `v=0.82 m/s`. Also verify RF1 quick smoke is unchanged.
   - Then land `rfmap.c` CG `pos` parity (`p + R*cg`) and **close AM2 Row 5**.

---

## 3. Exact Controllable SC Discriminator (`474a553` Answered — Run ONLY *After* `SLIP_MIN_SPEED=8.0` If Still Needed)

In `474a553`, the worker noted all throttle-on probes on Imola points 0 and 4 collapsed and asked for a planner-chosen controllable maneuver.

From `game/physics_line_aids.c:688–697`:
```
e = atan2(-vx, -vz) + 0.5 * steer_max * steer_u1 - 0.1 * yaw_rate
deadzone: zone[1] = 0.08 rad (level 1, gain 0.45, cap 0.15), zone[2] = 0.04 rad (level 2, gain 0.90, cap 0.30)
```
- **Why `orig247` (`SC=1` in steady 35 km/h coast) had zero SC effect:** In steady right cornering (`R = 8.8 m`), `+0.5 * 0.245 = +0.1225` and `-0.1 * 1.10 = -0.110` cancel (`|e| ≈ 0.028 rad < 0.04 rad` deadzone).
- **Why `scprobe1..3` / `scprobe_pt0` collapsed:** Throttle-on in 1st/2nd gear at `30–47 km/h` with `steer = 0.6–0.8` on narrow Imola sections causes power-oversteer spin / grass excursion.
- **Exact controllable maneuver (ONLY run after `SLIP_MIN_SPEED = 8.0` lands, if a real SC mapping question remains — `GTR2 Stability Control="1"` → RF1 level 1 vs level 2):**
  1. On a wide straight (Imola main straight or Monza straight), accelerate straight to **`75–85 km/h` (`21–24 m/s`)**.
  2. Set **`throttle = 0.0` (coast — eliminates power-spin collapse)**.
  3. Execute a **step-steer flick & reversal:** `steer = +0.6` for `0.35 s`, then immediately `steer = -0.8` for `0.8 s`.
  4. At the reversal instant, `0.5 * steer_max * (-0.8)` and `-0.1 * (+yaw_rate)` **add with the SAME sign** (`|e| ≈ 0.18–0.25 rad >> 0.08 rad`), triggering strong asymmetric L/R braking (`k ≈ 0.08–0.20`) and the `0.175` throttle floor cleanly on dry asphalt. Compare `orig SC=0` vs `orig SC=1` against `port SC=0, 1, 2` on yaw-rate decay, `az` pulse, and L-vs-R wheel braking.

---

## 4. Unblock HUD Slice 1B → Slice 2 (`9e1c10a` Already Resolved Visually in `9a10abe`)

`9e1c10a` ran region pixel diffs on `run245` and marked the state mapping pending visual inspection. **All 4 PNGs were already visually verified in `9a10abe` (`evidence/an2/planner_review_20261223b.md` §2):**
- Press 1 = `HUD=2` (**Minimal**: compact dark bottom-right gear box showing orange `-`)
- Press 2 = `HUD=0` (**Off**: completely clear)
- Press 3 = `HUD=1` (**Full**: 4-corner layout; Assist #5 = Shield/`Invulnerability`; red LED dots above active assists)
- Press 4 = `HUD=2` (**Minimal** again)

**Immediate HUD action:** Do not spend any more effort on `run245`. Implement the compact Mode-2 Minimal HUD box (`Minimal HUD Position`), capture 1 visible multi-car green-race PNG with `Allow HUD in cockpit=1` (or nose/chase view — `hudoverlay3`/`hudmulticar6` showed no HUD because `Allow HUD in cockpit="0"` in `Shovas.PLR`), then start **Slice 2 (`STEX.GTR`/`UIAssets.GTR` native HUD assets)**.

---

## 5. Priority Execution Order (Do Not Deviate)

1. **Fix `gen_physrp` CI break + land GTR2 `SLIP_MIN_SPEED = 8.0f` + `race.c`/`settings.c`/`netreplay.c` GTR2 TC cleanup** → run `python3 -I tools/gen_physrp.py` + `./scripts/ci_preflight.sh --mode quick` → re-verify `cm46`, `tc2fix1`, `cm27`/`cm32` + RF1 quick smoke → land `rfmap.c` CG `pos` → **close AM2 Row 5**. (Run the §3 coasting flick-reversal SC test *only* if you want to verify GTR2 `SC=1` → level 1 vs 2 after Row 5 closes.)
2. **Close HUD Slice 1B** (compact Mode-2 box + 1 visible multi-car HUD PNG) → **Slice 2 (`STEX.GTR`/`UIAssets.GTR`)**.
3. **Wet brake clean protocol + AO4** (percent-unit `weather.txt` generator + `--start` overwrite guard in `scripts/am_diff.sh`, run IDs `250+`).
4. **Pivot to AO5 visual correctness** (4-point Imola plan in `evidence/an2/planner_review_20261223b.md` §4: black sky, black road asphalt, untextured/skeletal AI cars, windscreen/start-light artifacts).
