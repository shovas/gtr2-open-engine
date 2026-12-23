# Step 2 TC/SC A/B (planner_review_20261223a) — port-side partial (2026-12-23)

## TC A/B (port, coast maneuver) — not a discriminator
Same maneuver as Arm 1A dry-window (30 km/h entry, throttle 0 after entry = coast, full lock right, hold 2s, offpath 20m, 4Imol/996 GT3, setup_orig.svm). Only TC varied; all other aids 0.

- cm48_tc2 (`Throttle Control=2`, aid `tc2 abs0 sc0 ol0 sh0 bh0`): full-lock 30.4->25.3 km/h, lat 0.49->0.68->0.56 g, lon ~-0.21 g, surf 0. Log `/tmp/open-gtr2/evidence/an2/cm48_tc2/log.txt`.
- cm49_tc3 (`Throttle Control=3`, aid `tc3 abs0 sc0 ol0 sh0 bh0`): full-lock 28.0->23.0 km/h, lat 0.49->0.57->0.46 g, lon ~-0.20 g, surf 0. Log `/tmp/open-gtr2/evidence/an2/cm49_tc3/log.txt`.

Result: no meaningful difference in this coast maneuver (TC has no throttle to cut). A TC discriminator needs throttle applied (planner's Arm 1A throttle-held case), but the 60 km/h throttle-held aids-off Arm 1A went off-surface on both engines (see step1 note). A lower-speed throttle-held TC A/B remains to be designed.

## SC A/B
Not run (port SC level 1 vs 2 needs a maneuver that triggers SC; not executed this turn).

## Original side
Not run (would require fresh original runs 245/246 per plan). ORIG_AIDS_OFF exists in am_diff; TC/SC level override would need small harness extension.

## Context
Step 1 aids-off showed the radius/slip gap persists with all aids off (Arm 1A dry-window: port R +7.4% wider, slip 2.9° more negative at matched 34 km/h; repeatable). So TC/SC level mismatch is a real code-level parity issue (see planner review) but not the sole cause of the observed gap.

## Throttle-held TC discriminator probe (port, 20 km/h entry, steer 0.4, throttle 1.0) — messy
Attempted a dry throttle-held discriminator: `cornerdrive=4,20,1.0,0.4,2.0,2,1,0.15,20.0`.
- tcdisc_tc2 (aid tc2): stayed on dry surf through hold but slid/spun (lat flipped to -1.65 g). Log `/tmp/open-gtr2/evidence/an2/tcdisc_tc2/log.txt`.
- tcdisc_tc3 (aid tc3): similar, ended "wheel off the dry surface" (surf -1) at t=13.50. Log `/tmp/open-gtr2/evidence/an2/tcdisc_tc3/log.txt`.

Not a clean discriminator. Both messy at this point/steer; TC level did not produce a clearly interpretable steady-state difference in this probe. The code-level TC mapping mismatch remains evidenced by planner review (`physics_assembly.c` maps GTR2 TC 2 -> RF1 medium 0.60, GTR2 expects high 0.90) — not re-proven by this runtime probe.

## SC A/B (port, dry-window maneuver) — SC2 intervenes strongly vs SC1 (ABS confound)
Same maneuver as Arm 1A dry-window (30 km/h entry, coast, full lock right, hold 2s, offpath 20m, 4Imol/996 GT3, setup_orig.svm). SC varied; TC/OL/BH/SH/SR set to 0. **Confound:** both runs logged `abs2` despite intended ABS off (PLR key mismatch suspected) — ABS was constant across both, so SC comparison is still directional.

- cm50_sc1 (`Stability Control=1`, aid `tc0 abs2 sc1 ol0 sh0 bh0`): full-lock 35.1->30.7 km/h, lat 0.99->0.81 g, lon -0.24->-0.19 g, surf 0. Log `/tmp/open-gtr2/evidence/an2/cm50_sc1/log.txt`.
- cm51_sc2 (`Stability Control=2`, aid `tc0 abs2 sc2 ol0 sh0 bh0`): full-lock 36.8->34.4 km/h then 6.4 km/h, lat 0.95->1.03->0.18 g, lon -0.21->-0.18->-2.38 g, surf 0. Log `/tmp/open-gtr2/evidence/an2/cm51_sc2/log.txt`.

Result (directional): SC2 produced a strong deceleration event at ~t=13.58 (speed collapsed to 6.4 km/h, lon -2.38 g) not seen in SC1 (30.7 km/h at similar time). Consistent with port SC2 being more aggressive than SC1 (planner notes SC1 zone 0.08 / SC2 zone 0.04). Not a clean original-matched verification; ABS confound; n=1.

## SC rerun (cm50_sc1b/cm51_sc2b) and ABS confound explained
Reran with both "Antilock Brakes" and "Anti-lock Brakes" keys set to 0; log still showed `abs2`. Cause (code): `game/physics_drivetrain.c` forces `lv[ABS]=2` when `Stability Control` or `Braking` aid is on (`if (lv[PHYS_AID_STABILITY] || lv[PHYS_AID_BRAKING]) lv[PHYS_AID_ABS] = 2;`). So SC1/SC2 runs necessarily have ABS=2; cm46 (all off) had abs0. The ABS=2 confound is constant across SC1 vs SC2, but means the comparison is SC difference under forced-ABS, not pure SC isolation.

## Toggle HUD / mode-2 original verification (BLOCKED - manual step needed)
No am_diff harness path sends original GTR2 `Control - Toggle HUD` (DIK_2, key `2`, PLR `(0,3)`) during a drive or captures before/after HUD mode. Manual step needed: run original GTR2 (GTR2.exe) on the 4Imol/996 GT3 profile, enter a session, press key `2` repeatedly and record whether HUD cycles `none -> full -> minimal -> none` (and capture frames for each). This is the only way to original-verify the HUD enum/mode-2 semantics.

## TC A/B clean straight-line discriminator (port, standing start, full throttle) — TC2 != TC3
Maneuver: 4Imol/996 GT3, setup_orig.svm, opponents 0, standing start, `cornerdrive=4,5,1.0,0.0,3.0,2,1,0.15,20.0` (straight, full throttle, steer 0), aids off except TC. Telem: `/tmp/open-gtr2/evidence/an2/tcacc2_tc2/telem.csv`, `/tmp/open-gtr2/evidence/an2/tcacc2_tc3/telem.csv`.

3-15 m/s window (thr>0.9):
- TC2 (aid tc2, port "medium" lam=0.60 per code): n=28, mean rpm/v=647.64, mean gripR=0.656, mean az=-8.619 m/s2, peak rpm=8224.
- TC3 (aid tc3, port "high" lam=0.90 per code): n=29, mean rpm/v=633.04, mean gripR=0.760, mean az=-7.767 m/s2, peak rpm=8262.

Read: TC3 intervenes more (higher rear grip, lower rpm/v, lower longitudinal accel) than TC2, expected direction. This confirms TC2 and TC3 produce different behavior on port. Combined with planner code evidence (GTR2 TC "2" = High 0.90, port maps TC "2" to medium 0.60), this supports the parity mismatch hypothesis; an original TC=2 vs port TC=3 A/B is still needed to confirm match.

## Original Toggle HUD hook run (run 244)
Added `ORIG_HUD_TOGGLE=n` to `scripts/am_diff.sh` (presses key '2' n times, 1.5s apart). Ran `... ORIG_HUD_TOGGLE=4 ... --start 244` (exit 0): "HUD toggle done (4 presses)". No per-press frame capture was taken, so the mode cycle remains visually unverified. Next step for a human/agent with image access: rerun with frame captures around each press.

## Original Toggle HUD frame capture (run 245)
Run 245 (exit 0, 4Imol/996 GT3, ORIG_HUD_TOGGLE=4): captured frames after each press:
`/tmp/open-gtr2/evidence/am_diff/original/run245_hudtoggle_1.png` (583561 B)
`/tmp/open-gtr2/evidence/am_diff/original/run245_hudtoggle_2.png` (583181 B)
`/tmp/open-gtr2/evidence/am_diff/original/run245_hudtoggle_3.png` (609357 B)
`/tmp/open-gtr2/evidence/am_diff/original/run245_hudtoggle_4.png` (583176 B)

Tesseract OCR (rough, not definitive): frame 3 yielded "PREVCAR" / "CURRENT LAP" tokens; frames 1/2/4 yielded no HUD keywords. This suggests the HUD was visible on frame 3 and not on 1/2/4, but visual inspection is required to confirm the mode cycle (none/full/minimal) and mode-2 layout. Frames exist on disk for manual/image-capable review.

## run 245 frame diff (top HUD band 1280x300, grayscale, scaled)
Mean abs pixel diff (0-255): 1vs2=0.316, 1vs3=13.173, 1vs4=0.654, 2vs3=13.053, 2vs4=0.509, 3vs4=13.067. Frame 3 differs strongly from 1/2/4; 1/2/4 are near-identical. Combined with OCR (frame 3 only: "PREVCAR"/"CURRENT LAP"), this supports frame 3 = HUD visible, frames 1/2/4 = HUD hidden/same non-visible state. Does NOT by itself prove the full none/full/minimal cycle or mode-2 layout; visual inspection still needed.

## Original TC level A/B (run 246) vs port TC2/TC3 — confirms GTR2 TC=2 == port TC3
Original: `ORIG_AIDS_OFF=1 ORIG_TC=2 scripts/am_diff.sh --engine original --mode accel --n 1 --start 246 --hz 20 --veh 03064_NGT_PORSCHE_GT3.car` (exit 0, aids off except TC=2). Telem: `/tmp/open-gtr2/evidence/am_diff/original/run246/telem.csv`.
Port: tcacc2_tc2 / tcacc2_tc3 (straight accel, aids off except TC). Telems as above.

3-15 m/s window (thr>0.9, standing start, gear 1):
- orig246 TC=2 (GTR2 "High" 0.90 per .hdc): n=30, mean rpm/v=553.75, mean gripR=0.726, mean az=-7.666 m/s2, peak rpm=7531.
- port TC2 ("Medium" lam=0.60 per code): n=28, mean rpm/v=647.64, mean gripR=0.656, mean az=-8.619 m/s2, peak rpm=8224.
- port TC3 ("High" lam=0.90 per code): n=29, mean rpm/v=633.04, mean gripR=0.760, mean az=-7.767 m/s2, peak rpm=8262.

Read: original TC=2 is close to port TC3 (high) and far from port TC2 (medium) on gripR/az/rpm/v. This confirms the planner's mapping mismatch: GTR2 TC=2 (High, 0.90) is mapped by the port to RF1 Medium (0.60); the correct port equivalent is TC=3 (0.90). Code fix (not applied here): map GTR2 2-level TC so level 2 -> 0.90.

## Original SC level A/B (run 247) — SC=1 vs all-off (low-speed coast)
Original: `ORIG_AIDS_OFF=1 ORIG_SC=1 ORIG_KEYBOARD_STEER=0.15 ORIG_CORNER_KMH=30 ORIG_CORNER_HOLD=2 ORIG_CORNER_COAST=1 ORIG_CORNER_KEY=right ... --start 247` (exit 0, aids off except Stability Control=1). Telem: `/tmp/open-gtr2/evidence/am_diff/original/run247/telem.csv`.

30-40 km/h, |steer|>=0.9, dry, Kasa:
- orig247 (SC=1, others off): n=21, v mean 34.30 km/h, slip -2.511°, R=8.855 m, path_g 1.045g, az 3.082.
- orig242 (all aids off): n=19, v mean 34.68 km/h, slip -2.195°, R=8.642 m, path_g 1.094g, az 3.072.

Read: orig SC=1 very close to all-off in this low-speed coast full-lock maneuver (R/slip/az within small delta). This maneuver does not strongly excite SC; a higher-speed or throttle-on oversteer case would be needed to discriminate SC1 vs SC2 mapping.

## SC-exciting probe (port, throttle 0.5, steer 0.8, 25 km/h entry) — not a clean discriminator
Maneuver: `cornerdrive=4,25,0.5,0.8,2.0,2,1,0.15,20.0`, aids off except SC.
- SC2 (aid tc0 abs2 sc2...): 46.9->11.7 km/h collapse, hold done on dry. `/tmp/open-gtr2/evidence/an2/scprobe1/log.txt`.
- SC0 (aid tc0 abs0 sc0...): 46.9->16.8 km/h collapse, hold done on dry. `/tmp/open-gtr2/evidence/an2/scprobe2/log.txt`.
Both collapsed similarly on this point/maneuver; not a clean SC discriminator. A different point/maneuver or original-side matched run is needed.

## run 245 HUD cycle region analysis (objective pixel metrics)
Cropped regions compared (grayscale mean + mean abs diff). Center unchanged (all identical).
- top_left/top_right/bottom_left: frames 1,2,4 nearly identical (diff <1.8), frame 3 very different (diff 19-47 vs others). Frame 3 mean shifts (darker/different overlay content) and OCR only hit frame 3.
- bottom_right: 1==4 (identical), 2 differs from 1/4 (13.39), 3 differs from all (33-41). Suggests 3 states cycling with period 3 (state after press 4 == after press 1).

Interpretation (evidence-based, not visually confirmed): 3-state cycle observed over 4 presses (press4==press1). Frame 3 is the only state with clear top/bottom-left HUD overlay content. Frame 2 differs only in bottom-right. Mapping to GTR2 names `none/full/minimal` requires visual inspection of the 4 PNGs.

## TC mapping fix (2026-12-23) — evidence-backed
Code: `game/physics_drivetrain.c` (aids_read + autopit) maps GTR2 `Throttle Control` level 2 (High) to internal level 3 (tc_lam 0.90) when `g_gtr2_aids` is set; `game/main.c` sets it from `g_gtr2_install`; `game/physics.h` declares `physics_set_gtr2_aids`; `game/physrp_names.h` renames for physrp unity build. RF1 unchanged (default 0, 3-level 0/1/2/3 preserved).

Verification (fixed build, same maneuver as tcacc2: 4Imol/03064_NGT_PORSCHE_GT3, aids off except TC=2, standing-start full-throttle, 3-15 m/s, thr>0.9):
- fixed port TC2 (GTR2 High, now -> internal 3): n=29, mean rpm/v=567.58, mean gripR=0.742, mean az=-8.107 m/s2, peak rpm=8151. Telem: `/tmp/open-gtr2/evidence/an2/tc2fix1/telem.csv`.
- old port TC2 (pre-fix, mapped to medium 0.60): n=28, mean rpm/v=647.64, mean gripR=0.656, mean az=-8.619, peak rpm=8224.
- old port TC3 (high 0.90): n=29, mean rpm/v=633.04, mean gripR=0.760, mean az=-7.767, peak rpm=8262.
- orig246 GTR2 TC=2 (High): n=30, mean rpm/v=553.75, mean gripR=0.726, mean az=-7.666, peak rpm=7531.

Read: fixed port TC2 moves into the high-TC cluster (close to old TC3 and orig246) and away from old TC2. This confirms the mapping fix. Residual rpm/v delta vs orig246 remains (567 vs 554) but is much smaller than the pre-fix mismatch (648 vs 554) and same direction/magnitude as TC3-vs-orig spread.

## SC-exciting probe follow-up (port, 2026-12-23) — still not clean
- scprobe3 point 4 (30 km/h, throttle 0.4, steer 0.6, hold 2s): SC0 and SC2 both stayed dry but collapsed almost identically (46.9->18.4 km/h at ~t=13.5, then 4-10 km/h). SC0 log `/tmp/open-gtr2/evidence/an2/scprobe3_sc0/log.txt`, SC2 `/tmp/open-gtr2/evidence/an2/scprobe3_sc2/log.txt`.
- scprobe_pt0 point 0 (30 km/h, throttle 0.5, steer 0.8): SC2 also went off-path (off 8.9m) and collapsed (51.3->17.3 km/h). `/tmp/open-gtr2/evidence/an2/scprobe_pt0/log.txt`.

Read: on Imola points 0 and 4 this throttle-on full/medium-steer maneuver either collapses or goes off-path before a stable SC discrimination window. A controllable SC-exciting maneuver needs a planner-chosen point/inputs (or a different track section) that stays on-surface and in a recoverable slip regime. Note: GTR2 Stability Control is 0/1 (checkbox) per planner review 1.2; RF1 has 0/1/2.

## SC flick-reversal discriminator (2026-12-23) — port discriminates SC1/SC2; original SC1 shows no brake asymmetry

Maneuver (planner_review_20261223c §3): wide straight, accelerate to ~80 km/h, **throttle=0 (coast)**,
steer +0.6 ramped at keyboard rate K=0.1714 (1.714/s) for 0.35 s, then reverse toward -0.8 for 0.8 s.
Port tool: `cornerdrive` gained optional params 10/11 `FLICK_T,FLICK_STEER` (ramp continues from the
+steer value toward the flick steer at the same rate). Original tool: `ORIG_CORNER_FLICK=1`
(HOLD1=0.35 s one key, HOLD2=0.8 s opposite key, no gap) + `ORIG_CORNER_MONZA=1` (Imola's fixed
keyboard line leaves the dry surface at 80 km/h before any steer; Monza straight used for both).
Launch uses **TC=2** on both (TC=0 launches spin the original car off-line before the steer:
discarded runs 251/252; port masks it as `tc3`). All flick windows dry (`surf=0000`).

### Port results (Monza, TC=2; repeatable with earlier Imola TC=0 runs)

| run | peak steer | neg. phase (steer<=-0.6) | yaw | az | wheel decel FL/FR/RL/RR | bt ΔL/ΔR @+0.5s | bt ΔL/ΔR @+0.8s |
|---|---|---|---|---|---|---|---|
| SC0 (`tc3 abs0 sc0`) | +0.57 @78.2 km/h | v=63.6, az=4.54, ax=10.13, slip=-0.1° | +0.902 | 4.54 | -22/-16/-21/-10 | +0.00/+0.00 | +0.05/+0.05 |
| SC1 (`tc3 abs2 sc1`) | +0.60 @77.8 km/h | v=63.3, az=4.42, ax=11.88, slip=-0.4° | +0.898 | 4.42 | -21/-17/-20/-12 | **+0.40**/+0.00 | **+0.50**/+0.05 |
| SC2 (`tc3 abs2 sc2`) | +0.57 @77.3 km/h | v=64.0, az=4.37, ax=11.45, slip=-0.5° | +0.842 | 4.37 | -21/-15/-21/-11 | **+1.15**/+0.00 | **+1.40**/+0.05 |

(Imola TC=0 repeat: SC1 bt +0.35/+0.35, SC2 +1.30/+1.35 — same pattern.)
Read: port SC1 vs SC2 is cleanly discriminated **only** by left-brake heating (negative k brakes the
left wheels during the reversal); yaw/az/wheel-decel are essentially unchanged by SC level.
Telem: `/tmp/open-gtr2/evidence/an2/scflick_m_tc2_sc{0,1,2}/telem.csv` (Monza),
`/tmp/open-gtr2/evidence/an2/scflick_p{0,1,2}/telem.csv` (Imola TC0).

### Original results (Monza, TC=2)

| run | peak steer | neg. phase | yaw | az | wheel decel | bt ΔL/ΔR @+0.5s | bt ΔL/ΔR @+0.8s |
|---|---|---|---|---|---|---|---|
| run253 SC=0 | +0.65 @85.0 km/h | v=77.3, az=3.23, ax=13.21, slip=-3.6° | +1.030 | 3.23 | -29/-28/-20/-18 | +0.00/+0.00 | +0.05/+0.05 |
| run254 SC=1 | +0.58 @85.8 km/h | v=77.9, az=3.19, ax=12.90, slip=-2.6° | +0.844 | 3.19 | -20/-19/-17/-13 | +0.00/+0.00 | +0.00/+0.00 |

Telem: `/tmp/open-gtr2/evidence/am_diff/original/run253/telem.csv`, `run254/telem.csv`.
Read: original SC=1 shows **no measurable asymmetric brake heating** (L-R stays 295.20/295.20), unlike
port SC1 (+0.35..0.40 K left). Yaw in the negative phase is lower for SC1 (0.844 vs 1.030 rad/s), but
steer trajectories differ (peak +0.65 vs +0.58, both reach -1.00; at matched +0.6 s yaw is 0.79 vs
0.85), az is identical, and wheel decel is uniformly smaller for SC1 — confounded, not a clean SC
signature. Reconstructed `e` (steer_max=23°, beta=-slip) peaks at |e|~0.15-0.17 on both engines with
k1~-0.03 / k2~-0.10 during +0.15..+0.6 s (negative k = left braking, matching port bt timing); the
original's |e|>0.08 window is shorter (+0.15..+0.3 s), so its expected heating under an RF1-L1 mapping
would be small (~0.05-0.1 K, at the 0.1 K channel resolution). Conclusion: **inconclusive-to-weak
evidence against port SC1 == GTR2 SC=1; definitely not L2-strength.** GTR2's UI (`gtr2ui.mnu`
APP_SPINBOX_DRIVINGAID_DRIVINGASSIST, checked in the owned install) is a CheckBox, so SC is 0/1 only.

No code change for SC mapping (evidence insufficient). Next if pursued: match the reversal rate
exactly (original reaches -1.0; port target -0.8) or lengthen the k-active window, then re-test bt.

## SC flick, slow matched reversal (2026-12-23) — original SC=1 shows no asymmetric braking (also with ABS=2)

Slower reversal to lengthen the k-active window: ramp 10*K with K=0.10 (1.0/s) to +0.6, flick at
0.6 s toward -0.8 (port `cornerdrive=4,80,0.0,0.6,2.3,2,1,0.10,20.0,0.6,-0.8`; original
`ORIG_KEYBOARD_STEER=0.10 ORIG_CORNER_FLICK=1 HOLD1=0.6 HOLD2=1.7`, Monza, TC=2, coast). The original
reaches -1.00 (its ramp continues past the port's -0.8 target) and its reversal is faster (~dt+0.3
steer already -0.13 vs port +0.3), but peak steer, speeds and dry windows are comparable.

| run | peak | max\|e\| (steer_max=23°) | t>\|e\|0.08 | bt ΔL/ΔR @+0.8s | bt L-R @+1.0s | neg yaw |
|---|---|---|---|---|---|---|
| orig255 SC=0 | +0.61 @81.4 | 0.162 | 0.95 s | +0.00/+0.00 | 0.00 | +0.913 |
| orig256 SC=1 | +0.60 @82.0 | 0.166 | 1.08 s | +0.05/+0.05 | 0.00 | +0.922 |
| orig257 SC=1, ABS=2 | +0.62 @76.3 | 0.293 | 0.85 s | +0.05/+0.05 | 0.00 | +1.001 |
| port SC0 slow | +0.58 @72.6 | 0.240 | 0.87 s | +0.05/+0.05 | +0.05 | +0.953 |
| port SC1 slow | +0.58 @72.1 | 0.204 | 0.70 s | **+1.05**/+0.05 | **+1.05** | +0.942 |
| port SC2 slow | +0.58 @72.7 | 0.151 | 0.55 s | **+2.15**/+0.05 | **+2.05** | +0.959 |

Telem: original `/tmp/open-gtr2/evidence/am_diff/original/run{255,256,257}/telem.csv`; port
`/tmp/open-gtr2/evidence/an2/scflick2_m_sc{0,1,2}/telem.csv`.

Read (evidence-backed):
- Original SC=1 is indistinguishable from SC=0 in both slow runs: bt L-R = 0.00 K at every offset,
  neg-phase yaw/az/slip/wheel-decel identical (yaw +0.922 vs +0.913; az 3.98 vs 4.09). This holds
  with ABS explicitly on (run257, ABS=2): still 0.00 K everywhere, even at reconstructed e=-0.25..-0.29
  (slip +8..+9°) where RF1 L1 would give k~-0.03 and L2 k~-0.1..-0.23 for ~0.5 s.
- Port SC1/SC2 under the same maneuver heat the left brakes by +1.05/+2.05 K (SC0: 0.00), repeatable
  across Imola TC0 and Monza TC2. Yaw is unchanged by SC level on the port too — bt asymmetry is the
  only SC observable, and the original does not produce it.
- Conclusion: **GTR2 Stability Control=1 does not brake wheels asymmetrically (RF1 stability_k style)
  in this regime, with or without ABS.** The port's current mapping (GTR2 SC=1 -> RF1 level 1 braking,
  forced ABS=2) is therefore demonstrably different from the original here. No code change made this
  step: possible mechanisms not excluded are a much larger dead zone / different e variables in GTR2,
  throttle-floor-only intervention (coast input hides it; az shows no clear effect), or intervention
  only in larger slides. Candidate fix for planner: in GTR2 mode map SC=1 -> no brake-k in aids_pass
  (keeping the HUD display level), pending a large-slip/spin-regime test. `ORIG_ABS` harness env added
  to `scripts/am_diff.sh` for the ABS=2 run.

## Large-slip SC test + GTR2-mode SC mapping fix (2026-12-23)

Maneuver: Monza straight, 80 km/h entry, **throttle held**, full lock right (ramp 3.0/s, hold 2 s),
TC=2 both engines. Port `cornerdrive=4,80,1.0,1.0,2.0,2,1,0.30,20.0`; original
`ORIG_CORNER_KMH=80 ORIG_CORNER_COAST=0 ORIG_CORNER_KEY=right ORIG_CORNER_HOLD=2
ORIG_KEYBOARD_STEER=0.30 ORIG_CORNER_MONZA=1`. Steady e~+0.11 (k>0 brakes right wheels on the port).

Original (runs 258/259): SC0 vs SC1 indistinguishable — win 0-1.2 s v=92.9/92.1 km/h, az=-3.38/-3.23,
slip 3.6/3.9°, yaw -0.484/-0.468; bt L-R = 0.00 K at every offset through the spin (spin at +1.53 s /
+1.50 s). Telem: `/tmp/open-gtr2/evidence/am_diff/original/run258/telem.csv`, `run259/telem.csv`.
Port pre-fix: SC1 right-brake heating ΔR +0.65 K @+1.2 s (L-R -0.65), SC2 +2.75 K (L-R -3.05);
SC2 delays the spin (+1.68 s vs +1.50 s). Telem: `/tmp/open-gtr2/evidence/an2/scbig_m_sc{0,1,2}/telem.csv`.

Conclusion (with the flick runs above): **GTR2 Stability Control=1 intervenes nowhere measurably —
not in flicks (fast/slow, ABS=0/2) and not in a steady large-slip power slide.** It does not brake
asymmetrically RF1-style at any tested slip. Code fix (`game/physics_drivetrain.c`, aids_pass): in
GTR2 mode `g_run[PHYS_AID_STABILITY] = 0` (HUD display level in g_aid kept, so STAB still lights;
Autopit's forced SC2 also cleared in GTR2 mode). RF1 unchanged (`g_gtr2_mode=0` there).

Verification (fixed build, port Monza SC=1 TC=2 both maneuvers):
- slow flick (`/tmp/open-gtr2/evidence/an2/scfix_m_slow_sc1/telem.csv`): bt L-R = 0.00 K at
  +0.5/+0.8/+1.0/+1.4 s (pre-fix SC1: +0.35/+1.00/+1.05/+1.05 K); log still shows `sc1` (display).
- big slip (`/tmp/open-gtr2/evidence/an2/scfix_m_big_sc1/telem.csv`): bt symmetric (+0.05/+0.05 @+0.6 s,
  +0.10/+0.10 @+1.2 s; pre-fix SC1 R +0.65 K), spin at +1.55 s (pre-fix +1.50 s, SC0 +1.52 s) —
  matching original SC1 (symmetric bt, spin +1.50 s).
