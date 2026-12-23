# Cornering comparison (AM2 row 5, original vs port)

2026-12-22. Details and numbers: `evidence/an2/corner_match_pilot_20261222.md`,
`evidence/an2/cornering_review_20261222.md`, `evidence/an2/planner_review_20261222b.md`,
`evidence/am_brake/cornering_pulse_loop_and_localaccel_review_20261222.md`.

- **Steer axis:** the shared map's `steer` (unfilteredSteering) is right - left; the
  original's Left key reads **-1.000**. `cornerdrive`'s STEER is on the same axis
  (negative = left). The old "`(signed, + left)`" comment was wrong; it is corrected.
  (tested: original run200 CSV + the port's CSV)
- **The 0.1 s on / 0.1 s off steer pulse was the harness, not the game.** It existed from
  `6c76d23` to 2026-12-22 and produced the "oscillating keyboard steering" and the lateral-g
  spread. The default is now one continuous hold; `ORIG_CORNER_PULSE=1` keeps the pulse
  experiment. A held key ramps at `10*Keyboard Steering`/s and then holds +-1
  (`spec_reglages` 4.1); the port matches with `cornerdrive`'s `RAMP_K`. (tested:
  original run200 ramps -0.04..-1.00 in ~0.7 s at K=0.15; the port ramps likewise)
- **Do not use the old circle-fit parser gate for the ramp design.** It was written for the
  release-then-steer maneuver and counts the pre-ramp acceleration (vspan/vbar fail by
  design). Use the raw per-sample analysis, BUT `tools/corner_compare.py`'s `hr` column is
  not usable as a yaw metric (see next bullet). (observed: run200 `valid=NO` while its
  window is dry and its map ax tracks the heading rate)
- **`tools/corner_compare.py` `hr` is noisy and must be fixed before reuse.** Port CSVs
  carry 46-121 exact duplicate `et` rows and mixed 0.033/0.05/0.083 s spacing (map ~24 fps
  read at 20 Hz); the original is ~0.055 s (1 dup). The tool takes heading from 4
  consecutive raw rows and `mean |hr|`, giving rectified noise (adjacent full-lock samples
  0.8-1.8 g) and the bogus 1.37 vs 1.21 g. Dedupe `et`, use time-aware fits (circle fit or
  velocity regression), never `mean |noisy|`. (tested: row/interval histograms + robust
  fit, `evidence/an2/cornering_review_20261222.md`) **Fixed 2026-12-22:** the tool now
  dedupes `et`, fits x(t),z(t) locally (quadratic, dry samples only) for path curvature,
  reports signed map means and a lag fit; the `hr` column is gone.
- **Matched full-lock result (n=3 original / n=5 port; no grip verdict):** at
  |steer|>=0.95, 75-80 km/h, all-dry, map |ax| original 1.196 g vs port 1.110 g (port
  7-8 % lower). But robust circle fit of the positions gives **original R 41.6-41.7 m,
  path g 1.14-1.19 g (map/path ~1.02-1.04) vs port R 37.1-38.2 m, path g 1.27-1.29 g
  (map/path 0.85-0.88)**: the port's path is ~10 % tighter and carries ~8-10 % more path
  g. The original's full-lock dry window is tiny (4-5 samples, 0.17-0.20 s, road edge at
  ~79.4 km/h ~0.3 s after full lock) - an edge transient. (tested: circle fit rms 0-3 mm)
- **Port map `localAccel` is an exact ~0.35 s backward difference, not instantaneous.**
  `rfmap_accel_step` scans from the **oldest** ring sample (age 0.15-0.4 s), so in steady
  running it uses ~0.35-0.4 s, not 0.15 s. cm15 t=13.900: age 0.35 gives body (-1.099,+0.606)
  g = map (-1.098,+0.606); ages 0.13/0.22/0.27/0.35/0.42 give angles -69.0/-66.2/-64.3/
  -61.1/-58.5 deg vs map -61.1. Original matches near-zero lag. This alone explains the
  -11.4 % map `ax` in the right-turn pair (speed rising ~8-9 km/h/s) and most of the earlier
  ramp/full-lock vector rotation. It is also a shared-map parity defect for telemetry
  consumers: replace with a short-window slope (~0.05-0.10 s) or a physics acceleration.
  (tested: planner_review_20261222b.md; cm15/run211, cm2/run200)
- **Slip, measured directly (the earlier 10-15 deg inference is withdrawn):** the body-frame
  map accel vector rotation seen at full lock was the ~0.35 s accel window over a
  full-throttle turn (forward component 0.5-0.7 g), not a 10-15 deg slip. From the CSV
  `slip_deg` (`localVel`; both maps have local +x = left) at right-turn full lock: original
  +4.77 deg (spread 0.06) vs port +6.30 deg (spread 0.71), port ~1.5 deg more and still
  rising across its 0.25-0.43 s window (original 0.70-0.82 s); left-turn throttle pair
  port -6.4/-6.6 vs original -4.9; coast pair port +1.5/+1.8 vs original -0.6/-0.9. (tested:
  runs 211-213 vs cm15-17)
- **Candidates, none established:** limit tyre response for GTR2 content; **car setup parity
  was checked 2026-12-22 and the setups DIFFER** (original saved svm: FW 1, RW 9, ARB 10/5,
  toe 19; port factory: FW 3, RW 15, ARB 110000/30000, pressures 160/175, camber -3.7/-2.7,
  fuel 50 vs 49). The `setupsvm=` test word loads the original's svm (index-level trace: FW
  index=1 from the load onward; an earlier "overwritten" reading compared physical values, not
  indices - corrected). Setup-matched port runs cm27-29: path 1.258 g, map 1.223 g, slip 6.17
  deg - the map moves toward the original's (1.242) but the slip does not (original 4.77), so
  the slip gap is NOT a setup effect; **aids are confirmed active at equal levels on the port**
  (log `tc2 abs2 sc1 ol1 sh0 bh1`, same PLR; their action/SC `k` is not logged); rack/lock
  mapping (linear range matches); grip fractions and wheel speeds similar both sides.
  (inferred/untested)
- **Steering settings are identical by construction** (same Shovas.PLR: Speed Sensitive
  Steering 0.10, Steer Ratio Speed 0, Keyboard Steering 0.15 for the pilot, lock from the
  same car content). Both engines apply S = 0.95 x key (`spec_reglages` 5.3); the pilot
  note's "port 0.95*0.1 vs original 0.1" is wrong. Equal settings do not by themselves
  prove equal road-wheel angle at speed - log the rack/wheel angle if needed. (tested:
  PLR + spec)
- **Right-turn full-lock pair (tested, 2026-12-22; the steady window):** turning right has
  ~6 m of margin. n=3 per side (orig 211-213, port 15-17), circle fit: path g original
  1.306 g (spread 0.018) vs port 1.279 (0.036) - 2.1 % lower, effectively equal; map ax
  original 1.242 vs port 1.100 (the ~0.35 s accel window); measured slip original 4.77 deg
  (0.06) vs port 6.30 (0.71). This supersedes the "port ~10 % tighter path" reading on
  reliability - that came from the original's 4-5 sample left-turn windows. The slip
  difference (1.5 deg) is a limit-behaviour candidate, not yet attributable (setup parity
  unchecked; one car, one corner point, n=3; port slip still rising in its shorter window;
  the original does not export the wheel angle).
- **Pinned repeat (cm5/cm6 at AIW 0):** no material change (map 1.101/1.072 g, path g
  1.29/1.27 g, R 37.1/37.2 m). Path point is not the cause. (tested)
- **Linear-range pair (tested, 2026-12-22):** original runs 203-204 (K=0.05, Left at ~53 km/h)
  vs port 7-8 (`cornerdrive=0,53,1.0,-0.6,1.2,2,1,0.05`), fixed tool. Path g matches at moderate
  steer (bins 0.1-0.4: 0.35 vs 0.35/0.30; 0.68/0.59 vs 0.62/0.61; 1.09/0.94 vs 1.01/0.97) -> no
  rack/lock-mapping difference. The left-turn bins' apparent port pull-ahead above 0.4
  (1.24-1.29 vs 1.09-1.14 g) is superseded by the right-turn steady pair (path g 1.279 vs
  1.306). Port map lag in the ramp +0.25 s, original ~0.
- **Next (planner review 2026-12-22b):** (1) fix the `oriX/Y/Z` transpose regression from
  `999dbcd` (see memory/shared-map-orientation.md); (2) make map `localAccel` near-instantaneous
  (short-window slope, not the oldest ~0.35 s sample); (3) verify car setup parity; then record
  the cornering row (path g equal; slip ~1.5 deg candidate; no grip verdict).
- **Entry geometry:** the original reaches ~60 km/h at AIW point 4 (lap 12.6 m). The port
  placed standing at point 4 corners ~20 m later on the same straight - acceptable for
  per-sample comparison, but pin the path point before quoting a single number.

## Update 2026-12-22c — slip offset checked, still unattributed; next tests

- Geometric validation: exported `slip_deg` equals body heading (`-yaw_deg`, restored
  mapping) minus position-derived travel heading within **0.10-0.13 deg original**
  (runs 230-232) and **0.32-0.34 deg port** (cm32-34, smoothing/time bias). The ~1.5-2 deg
  body-slip offset is real, not a formula artefact. (tested)
- Ruled out as cause: setup (port loaded original `tempGarage.svm` via `setupsvm=`:
  slip 6.17 vs 6.30, map ax 1.223 vs 1.242); aid action (aids-off cm18: 6.2 deg);
  rear tyre force-vs-slip curve / front-rear limit split (force-vs-body-slip curves
  agree ~5 %, front share within 0.03 at all steer bins); rack settings by construction
  (same HDV SteerLockRange (5,0.5,37), SteerLockSetting=20, PLR S=0.095; port wheel
  angle 0.23-0.25 rad full lock). (tested)
- **Still open:** with same path curvature, axle forces and loads, a 1.5-2 deg higher
  body slip needs a different actual front-wheel angle or wheel-slip curve. The
  original's road-wheel angle is not in the map, and `K` (port 134e-4 vs orig 103e-4)
  uses the assumed port `delta` (and has negative intercepts), so it is not independent
  evidence. Also the port's full-lock window is truncated at 3 m off-path after
  0.25-0.43 s with slip still rising; the original's is 0.7-0.82 s.
- Next: (1) low-speed pair ~20-30 km/h steer 0.4-0.6 (<0.2 g) -> path radius per steer
  and geometric slip at negligible tyre slip (tests GTR2's steering law vs the rFactor
  1.255 formula the port uses); (2) make the off-path stop a parameter / keep on road
  and compare at matched time since full lock; (3) only then tyre/balance or second car.
  (`evidence/an2/planner_review_20261222c.md` §2)

## Update 2026-12-23a (planner review `evidence/an2/planner_review_20261223a.md`) — GTR2 2-level TC/SC bug + low-speed pair analysis + `rfmap.c` CG offset

- **Unit corrections on `lowgpair1` above:** CSV `speed` is **m/s** (`4.9–6.1 m/s = 17.6–22.0 km/h`,
  not km/h), and `ax` is **m/s²** (`-4.43..-1.82 m/s² = -0.45..-0.19 g`, path `a_y = 0.318 g`,
  not `<0.2 g`). (tested: `lowgpair1/telem.csv` + Kasa circle fit)
- **Low-speed geometry pair (`orig run1` vs `port lowgpair1`, matched `19.8 km/h`, `ste=+1.0`,
  coast):** Kasa circle fit (`rms 2.2–2.9 mm`) gives **`R = 8.976 m` original vs `9.721 m` port
  (+8.3 % wider)**; original decelerates harder (`az = +0.188 g` vs `+0.145 g`), `slip` original
  `-4.958°` vs port `-5.695°`; port `cornerdrive` logs `wheel 0.24/0.25 rad` (`14.0°`) vs setup
  `SteerLock = 15.0°` (`0.2618 rad`). (tested)
- **Root-cause candidate #1 for the `+1.5–1.8°` slip gap — GTR2 vs RF1 Driving Aids mismatch:**
  - Row-by-row `run230` vs `cm32` and `run211` vs `cm27` match to **`0.02–0.15°`** while
    `mean(gripR) >= 0.80` (TC inactive), then diverge at the exact TC threshold (`gripR < 0.80`):
    port has **+28–33 % higher `az`**, **+2–4 % higher `wR/wF` (`rpm/v` 361–365 vs 354–356)**,
    lower `gripR`, and `+1.5–1.8°` higher slip.
  - GTR2 `Throttle Control` is **2-level** (`0=Off, 1=Low=0.30, 2=High=0.90` per `996gt3_Dunlop.hdc`
    & GTR2 docs), whereas `game/physics_assembly.c:970-973` maps `2 -> 0.60` (RF1 Medium, `3 -> 0.90`).
  - `cm18` edited the sound volume key `Traction Control` instead of `Throttle Control` (`tc2`
    remained active!) and never disabled aids on the original. `gtr2ui.mnu:37536` also makes
    `Stability Help` a single `CheckBox` (`0/1`) vs RF1's 2-level SC (`zone 0.08` vs `0.04 rad`).
  - **Coast pair (`209/210` vs `cm13/14`) corrected:** original ran `50.8 km/h` (`R~15.5 m`, `-0.6°`)
    vs port `43.0 km/h` (`R~11.1 m`, `+1.5°`); in a left turn `+1.5°` is LESS oversteer / more
    geometric slip `+b/R` — opposite sign to the throttle gap. (tested)
- **`rfmap.c` CG-vs-origin `pos` parity bug:** `phys_body()` returns chassis origin `g_car.pos`
  while `vel` is CG velocity (`0.18 m` aft for `CGRear=0.60`), making `body - travel(pos)` differ
  from `csv_slip` by **`1.01°` at `R=9.72 m`** and `0.32°` at `R=33 m` (orig agrees to `0.08°`).
  Also `wheel.rotation` has opposite sign (`-` orig, `+` port). (tested)
- **Harness hygiene:** `lowgpair_orig` ran `--start 1` (clobbering historical `original/run1/`)
  with two overlapping runs; add an overwrite guard to `scripts/am_diff.sh` and use fresh IDs
  (`240+`).
- **Next:** run **All-Aids-OFF** pairs on **BOTH** engines (`Throttle Control=0`, `Stability Control=0`,
  `Antilock Brakes=0`, `Opposite Lock=0`, `Brake Help=0`, `Steering Help=0`, `Spin Recovery=0`,
  verifying `tc0 abs0 sc0 ol0 sh0 bh0`) for right-turn full lock (with wider off-path stop) and
  low-speed coast, plus TC/SC level A/B. (`evidence/an2/planner_review_20261223a.md` §1)

## Update 2026-12-23b (planner review `evidence/an2/planner_review_20261223b.md` §1) — TC=2->High CONFIRMED; GTR2 `SLIP_MIN_SPEED` (~8.0 vs RF1 13.0 m/s) explains the Aids-OFF gap!

- **TC mismatch CONFIRMED (`6558a1d`, `orig246`):** original `TC=2` (`gripR 0.726`, `az -7.67`)
  matches port `TC3` (`0.90`: `gripR 0.760`, `az -7.77`), NOT port `TC2` (`0.60`: `gripR 0.656`,
  `az -8.62`). Ready to fix behind GTR2-install gating (`tc_lam[2] = t3`). (tested)
- **Aids-OFF 20–40 km/h gap root cause FOUND — `SLIP_MIN_SPEED = 13.0 m/s` (`46.8 km/h`) vs
  GTR2 `~8.0 m/s` (`28.8 km/h`):**
  - `game/physics_internal.h:24` inherits rFactor 1.255's `SLIP_MIN_SPEED = 13.0f`; no GTR2
    `.tyr` sets `MinSpeed=`. Below `13.0 m/s`, `den = max(v, 13.0)` attenuates slip and
    `w->pa_on` (3 cm static grip anchor) fires — causing `cm46`'s `g=0.98–0.99`, wild `latRL`
    chatter (`±1500 N`), `latFR` flipping `+41..+196 N`, `+6.5 %` wider `R` (`9.30` vs `8.75 m`),
    and `-2.9°` pinned geometric slip (`-5.15°` vs `-2.30°`).
  - Direct wheel-speed forensics on `orig242`/`orig243` pinpoints original GTR2's `MinSpeed`
    default at **`~8.0 m/s` (`28.8 km/h`)**: `latRR` jumps `+703 N` / `+580 N` the exact sample
    `vW(RR)` drops below `8.00 m/s` (`8.19→7.96`, `8.06→7.79`), and `latFR` jumps `+485 N` as
    `v_hub(FR)` crosses `8.00 m/s`. Above `13.0 m/s` (`60–75 km/h` pre-TC), both engines already
    matched to `0.02–0.15°`! (tested)
- **Stop SC probes:** `orig247` (`SC=1`) matched `orig242` (`SC=0`) in coast; `ABS=2` with SC is
  spec-correct (`spec_aides` §1.2). Do not spend more runs on SC unless a real residual remains
  after TC (`2→0.90`) + `MinSpeed` (`~8.0 m/s`) are fixed.
- **Next:** bracket GTR2-gated `MinSpeed` (`8.0 / 7.5 / 8.5 m/s`) on `cm46` & `lowg_noaid1_v27`
  (port-only, against existing `orig242/243` & `orig241`), land both GTR2-gated physics fixes +
  `rfmap.c` CG `pos`, re-verify `cm46` & `cm27`/`cm32`, and close AM2 Row 5.

## Update 2026-12-23c (planner review `evidence/an2/planner_review_20261223c.md`) — `a3bab4a` TC fix audit, `Dunlop_NGT.tyr` proof of `SLIP_MIN_SPEED=8.0`, and controllable SC flick-reversal maneuver

- **`a3bab4a` TC fix verified in launch window (`0.8–3.0 m/s`), 3 follow-up bugs caught:**
  - Raw launch telemetry confirms `tc2fix1` (`v=1.87 m/s: rpm 3907, gR 0.145`; recovery at `v=2.25 m/s`) matches `tcacc2_tc3` (`lam=0.90`, `v=1.89 m/s: rpm 3898, gR 0.145`) and `orig246` (`TC=2`, recovery `v=2.14 m/s`), separating from pre-fix `tcacc2_tc2` (`rpm 4943`, recovery `2.74 m/s`). Note: `3–15 m/s` means were confounded by manual gear-1 rev-limiter dwell (`7.16 m/s`) vs `orig246` auto-shifting to 2nd/3rd. (tested)
  - **CI broken:** `a3bab4a` hand-edited `game/physrp_names.h:32` out of alphabetical order → `python3 tools/gen_physrp.py --check` FAILS. Always run `python3 -I tools/gen_physrp.py` and `./scripts/ci_preflight.sh --mode quick`. (tested)
  - **Hotkey/menu/netreplay gaps:** `game/race.c:1539` (`CTL_TRACTION_CONTROL` `top=3` prints `"Medium"` for `2` and writes invalid `3` to GTR2 `.PLR`; set `top = g_gtr2_install ? 2 : 3`), `game/settings.c:89` (`k_aid4`→`k_aid3`), and `game/netreplay.c` (`rp_physics_set_gtr2_mode`).
- **Triple quantitative convergence on GTR2 `SLIP_MIN_SPEED = 8.0f` (RF1 `13.0f`):**
  - `Dunlop_NGT.tyr` (`Step=0.009`, peak `s=0.099 = 5.65°`) proves `f6a3fab`'s `-5.15°` slip is NOT "past peak": at `v = 9.50 m/s`, `den = 13.0` cuts effective cornering stiffness by `0.731×`, requiring `atan(0.099*13/9.5) = 7.73°` rear slip (`+2.1..2.8°` more negative body slip → `-5.1°` vs `-2.3°`!) AND keeps the 3 cm anchor (`w->pa_on`) snapping (`f6a3fab`'s `-8244` vs `-6009 N` rear chatter).
  - Also explains the remaining `tc2fix1` vs `orig246` launch lag: at `v = 0.82 m/s`, `orig246` already drops `gR = 0.630` vs `tc2fix1` `gR = 0.990` (longitudinal slip scaled by `8.0/13.0 = 0.615×`). (tested)
- **Controllable SC discriminator (`stability_k` in `game/physics_line_aids.c:688-697`):** steady coast (`orig247`) cancels `+0.5*steer_max` against `-0.1*yaw_rate` (`|e|≈0.028 < 0.04` deadzone); throttle-on point 0/4 probes power-spin off-track. Clean maneuver (run ONLY *after* `SLIP_MIN_SPEED=8.0` lands): straight to `75–85 km/h` on wide straight → **`throttle=0.0` (coast)** → `steer +0.6` (`0.35 s`) → snap reversal `steer -0.8` (`0.8 s`) so `0.5*steer_max*u1` and `-0.1*yaw_rate` add (`|e|≈0.18–0.25 >> 0.08 rad`). (inferred from code)

## Update 2026-12-23d (worker residual diagnosis after `120546f` GTR2 mode fix)

- **Unified GTR2 mode landed (`120546f`):** `g_gtr2_mode` gates GTR2 TC level 2 -> High (lam 0.90),
  tyre `SLIP_MIN_SPEED=8.0`, TC UI top 2/labels, netreplay propagation, `rfmap.c` pos at CG
  (`phys_cg_world`). CI quick green; RF1 quick smoke PASS. (tested)
- **Arm 1A after fix (repeatable):** cm46b/c slip -3.913..-3.948° (was -5.118..-5.174°), R
  9.190-9.273 m (was 9.280-9.332 m), rear-force anchor chatter gone; original (242/243) remains
  slip -2.195..-2.400°, R 8.642-8.862 m. Gap reduced but not closed. (tested)
- **Low-speed 24-28 km/h pair now matches force/radius:** orig241 n=11 v=25.84 slip -4.044° R=9.097
  latF/loadF -0.601 latR/loadR -0.543; new lowg_v27b n=11 v=26.06 slip -5.121° R=8.920 latF/loadF
  -0.583 latR/loadR -0.541. Residual slip 1.08° matches a ~0.17 m fore-aft velocity reference-point
  offset (`atan(w*d/v)`, w=0.81 rad/s, v=7.24 m/s -> 1.08°), so likely telemetry point convention,
  not tyre physics. (tested; hypothesis on point)
- **Reference point RESOLVED (fit C, `evidence/an2/step1_residual_diag_20261223.md`):** mismatch=
  C*yawrate/v gives orig C=+0.00..0.03 m (pos==localVel point, 5 runs), port-old C=+0.18..0.20 m
  (origin vs vel point), port-post C=-0.05..-0.09 m (bm vs pl_cg). Low-speed +1.08° slip gap =
  orig point ~0.17 m opposite side of port vel point from origin — **telemetry convention**.
  Fix: `phys_vel_point_world` + rfmap pos at vel point (C~0.000, slip/R unchanged). Arm1A radius/
  force residual attributed 2026-12-23: tyre alphas match at matched force (lowg within 0.1 deg);
  bicycle-implied original delta ~14.5-14.6 deg vs port logged 14.04 deg — `mb_rack_gains`
  under-delivers ~4% vs intended 14.92 deg. Trial x1.04 overshot lowg; x1.03 kept (GTR2 mode
  only): Arm1A R 8.898 vs orig 8.894, delta implied 14.56 vs 14.58 deg; RF1 smoke PASS. (tested)
- **High-speed (>13 m/s) matched coast pair unusable:** port cm50h stays dry (47-52 km/h slip
  +0.047° R=14.81 path_g=1.29g latR/loadR -1.27) but orig248 left dry surface immediately
  (surf 2020/2220/2222, valid=NO). Full-lock coast at 50 km/h not viable on Imola grid line. (tested)
- **Body-travel consistency:** orig243 0.26° / orig241 0.62°; old cm46 (pos origin, vel CG) 3.63°;
  new lowg_v27b (pos CG, vel CG) 0.75° — `120546f` fixed the port's internal consistency. (tested)
- Details: `evidence/an2/step1_residual_diag_20261223.md`. Next: resolve GTR2 shared-map velocity
  point convention before touching rfmap again; separate steering/rack or tyre residual for the
  remaining 30-44 km/h radius/force gap.
