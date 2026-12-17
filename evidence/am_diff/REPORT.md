# AM1/M2 + AM2 row 1 — first differential comparison: 0→100 km/h standing start

**Date:** 2026-12-16 (corrected & classified same day) · **Track:** Imola (`4Imol`) ·
**Car:** `03064_NGT_PORSCHE_GT3.car` (Porsche 996 GT3 RS; team cars diff-verified livery-only) ·
**Runner:** `scripts/am_diff.sh` (`--engine port|original --n N --start I [--press S | --press-offset S]`, `--report`)

> **✅ SAME-CAR RESOLUTION (2026-12-17, unit T2):** the content-match question raised below is
> **settled by re-running BOTH sides on the car the original actually drives — GTR2's 2003
> SafetyCar** (the original's Race Weekend loads its series-default car; the EXE-internal
> "GrayMTR GT3 RS" has no shipped content, so the game substitutes the SafetyCar — four
> independent sources: `veh[0] control=0 vehicle='2003 SafetyCar'`, the top-level map
> `vehicleName`, `vehicledata.spt`, and the profile's `Vehicle File`). Forcing the original to
> the Porsche proved impossible from the profile (the `[ DRIVER ]` block is an *output* — the
> game reverts it; the CAR-tab class/model selection is in-memory and out of scope), so the
> comparison was **standardized on the SafetyCar instead**: the port now races `SafetyCar.car`
> too (verified loaded: `feel_ok=1 parts=56`), identity asserted per original run via
> `--veh-name "2003 SafetyCar"` (3/3 pass).
>
> **Corrected same-car result — engine telemetry both sides (no vision involved):**
>
> | engine | runs | mean | spread |
> |---|---|---|---|
> | port (SafetyCar, carlog) | 3.55 / 3.54 / 3.57 | **3.55 s** | 0.03 |
> | original (SafetyCar, shared map) | 3.71 / 3.70 / 3.69 | **3.70 s** | 0.02 |
>
> **Δ = −0.15 s (port 4.0 % faster).** Curves: identical onset (10.2 km/h at +0.5 s both),
> port +3–5 km/h through the mid-range, converging at the top — shape matched, small consistent
> offset. **The old "launch-phase/clutch structural difference" classification below was a
> MIXED-CAR artifact** (Porsche-vs-SafetyCar launch behaviors) and is superseded; the residual
> is a small physics-parameter difference (powertrain loss / grip / shift timing) for future
> AM2 rows to isolate (fixed-gear rolling accel, coast-down). The original's earlier
> digit-based numbers (mean 3.95) are **superseded by telemetry (3.70)**: the AE-based t0 fires
> ~0.3–0.4 s after the physical onset and the digit reads add ±0.25 s — method bias ~+0.25 s,
> now identified. Everything below the rule stays as the protocol/method record and the
> mixed-car history (it is what triggered this correction).

## Result (standard protocol)

| engine | runs (0→100 km/h) | mean | spread |
|---|---|---|---|
| **port** (Open-GTR2) | 3.73 / 3.74 / 3.76 s (n=3) | **3.74 s** | 0.03 s |
| **original** (GTR2 1.1000, Wine) | 3.97 / 3.98 / 3.94 / 3.91 s (n=4) | **3.95 s** | 0.07 s |

**Δ (port − original) = −0.21 s → the port reaches 100 km/h 5.2 % sooner.**

> **Correction record:** the first report of this comparison said 3.51 vs 3.96 (Δ −0.46 s,
> −11.5 %). **−0.24 s of that was measurement error in the port's t0** (see Iteration log #1) —
> the number above is the corrected one. The original's figure barely moved (3.96 → 3.95) and
> its n grew 3 → 4 with a fifth run as a protocol variant.

### Protocol variants (same content, one condition changed each)

| variant | condition | t0_100 | reading |
|---|---|---|---|
| port run4 | throttle at t=10 (preload ≈0.8 s against the grid hold) | **3.60 s** | less preload → faster |
| port run5 | throttle at t=11.5, **after** green (AI first-move = 10.68) — no hold, no preload | **3.39 s** | no preload → fastest of all |
| original run5 | A keydown at video +0.3 s (default +1.5 s) | **3.97 s** | **invariant to press timing** |

## Classification (the AM2 row) — physics algorithm in the launch phase; content verified matching

1. **Content/top-end: MATCHED.** The two curves coincide from +4.3 s onward: 111 vs 110 km/h
   at +4.3, 121 vs 118 at +4.8, 130 vs 131 at +5.3 (run1↔run1, digit-read resolution ±2–3) —
   torque curve, gearing and aero are consistent between the engines. This is the first
   positive physics-fidelity result of the stage.
2. **The whole delta lives in the first ~3 s (the launch), and it is a clutch/launch-model
   difference, not content.** Under matched *free* conditions (no hold, no preload — port run5
   vs every original run): **port 3.39 s vs original 3.95 s → −0.56 s**. The mechanism is
   visible on both sides' traces: the port **delays motion until revs are built** (its
   no-preload run idles 0.52 s of throttle before the car moves, then launches hard), while the
   original **moves the instant the pedal arrives with revs at idle** (dash arc idle at t0,
   full by t0+0.5) — its clutch bites immediately and slips through the rev build, so the first
   second is torque-limited (0→25 km/h in 1.3 s = 5.3 m/s² vs the port's 8.1 m/s²).
3. **Preload sensitivity runs the *other* way on the port:** more pre-load against the grid
   hold = slower (3.74 at 2.5 s preload, 3.60 at 0.8 s, 3.39 at none) — consistent with a
   clutch dump at the limiter inducing wheelspin. The standard-protocol delta (−0.21 s) is
   therefore *smaller* than the matched-free delta (−0.56 s); neither number should be quoted
   without its condition.
4. **Measurement error, quantified and fixed:** −0.24 s of the original −0.46 s claim was the
   port's t0 estimator (see Iteration #1). With it fixed the port's run-to-run spread collapsed
   0.23 → 0.03 s — the old "variation" was the method, not the physics.
5. **Harness controls that were run and their outcomes:** engine-survival re-probe (run4 —
   no stall effect, refuted the stall hypothesis), press-timing (original invariant; port
   preload-sensitive in the unexpected direction).
6. **Open sub-questions (next AM/RE steps):** (a) the **~1.2 s throttle keydown-to-motion
   latency** on the original under Wine (5 runs, 2 offsets, ±0.05 s; mechanism split
   Wine-input-path vs GTR2-input-processing — needs a non-throttle input timing test; it does
   *not* bias t0_100 because t0 anchors to the motion); (b) the port's visible **1→2 shift
   plateau** at 94–96 km/h (0.25 s of near-zero accel) vs the original's no-visible-plateau at
   its 0.5 s sampling — the gearing/shift comparison row; (c) a *fully* faithful original
   protocol would press the throttle **during** its start countdown (our nav takes ~20–40 s, so
   its start procedure is long over by press time and no hold remains to pre-load against).

## Curve shape (run1 ↔ run1, km/h at matched t−t0)

| t−t0 | +0.3 | +0.8 | +1.3 | +1.8 | +2.3 | +2.8 | +3.3 | +3.8 | +4.3 | +4.8 | +5.3 | +5.8 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| port | 5 | 21 | 36 | 52 | 67 | 82 | 94¹ | 101 | 111 | 121 | 130 | 136 |
| original | 1 | 11 | 25 | 37 | 53 | 67 | 83 | 95 | 110 | 118 | 131 | 141² |

¹ port's 1→2 shift plateau (94→96 over 0.25 s). ² original near its off-track point (no
steering; it leaves the straight ~+6.5, grass plateau 143/145/148/152 after). Curves coincide
within digit-read resolution from +4.3 on.

## Method

**Both sides:** same track, same car, standing grid start (original `Start Mode="0"` profile
edit; port `race`+`drive` place-on-grid), full throttle held, no steering input.

**Port:** `autotest.txt` = `track=4Imol / veh=… / race / drive / carlog / cmd=Accelerate@S+H`
under Wine (`rfpc.exe --root … --loglevel 2`). Speed from `carlog` player lines (`car -1 <m/s>`)
on a **0.25 s session-clock grid** (the carlog gate was fixed this session — see Iteration #1);
**t0 = interpolated 0.3 m/s crossing**, **t100 = interpolated 100 km/h crossing**.

**Original:** UI navigation (menu → Race Weekend → untick extra sessions, pixel-verified →
CONTINUE → monitor session-name must read `race` → DRIVE) → **engine-survival re-probe after
the brake-to-standstill** (run4+: GTR2 can stall there; the control showed no effect, but the
check stays) → view search for the lit dash → ffmpeg x11grab 30 fps while holding A 14 s.
**t0 = scene-motion onset** (first consecutive-frame AE > 5000 px; idle vibration floor
measured at ~125 AE, so the threshold is safe); **t100 = native-resolution digit stacks**
(140×95 crops at explicit times, read visually) with linear interpolation between brackets.

## Validity checks

- **On-track at t100:** full frames at t=6.7 show the cars mid-straight on asphalt
  (`ontrack_r{1,2}_t67.png`); each car leaves the straight *after* t100 (no steering) — the
  0–100 curves show no speed dip (no collision) before t100.
- **Input latency does not bias the result:** the original's A keydown → motion latency is
  ~1.2 s (5 runs, offsets 1.5 s and 0.3 s, ±0.05 s), yet t0_100 is invariant (3.97 at both
  offsets) because t0 anchors to the motion itself (WISDOM: effect timestamps cancel the input
  path).
- **Engine state:** the re-probe control (run4) produced the same curve as runs 1–3 — the
  harness's brake/stall plays no role.
- **No traffic interference:** the original's session had no AI; the port had 15 AI, none touch
  the player before t100 (first player reloc is post-t100).
- **Zero crashes** in all runs (no new minidumps since the ALSA fix at 16:32; the five
  historical dumps all pre-date their fixes — RE catalog in
  `knowledge/topics/gtr2-binary-reverse.md`).

## Iteration log (what failed and what fixed it)

1. **t0 estimator (the big one):** carlog sampled every 15 *frames* (meant to be 0.25 s at
   60 fps) but the Wine runs render ~13 fps → a ~1.1 s grid; "first sample >0.5 km/h" sat up
   to a sample late → the port's t0_100 understated by 0.19–0.38 s and its spread (0.23) was
   pure quantization. Fixed: carlog now gates on the session clock (0.25 s), t0/t100 both
   interpolated crossings; spread → 0.03 s; headline delta −0.46 → −0.21 s.
   (The first fix attempt — bracket *midpoint* — was itself biased 0.11 s late when the last
   sample was already creeping; interpolation against the threshold fixed that too.)
2. **Pit-exit standing start (earlier):** 3/3 attempts died at ~58 km/h (wall/grass, no
   steering in a curved lane) → grid standing start (`Start Mode=0` + untick all extras).
3. **The stylized MoTeC dash defeats tesseract** (every engine/PSM/mask/inversion tried) →
   native-resolution digit stacks read visually; **downscaled montages silently misread digits**
   (a 1420×582 sheet read "0,0,0,58" where native crops showed "57,86,142") → never read
   measured values from images the vision pipeline downscales.
4. **ImageMagick colon crop geometry tiles instead of cropping** → x-form `140x95+X+Y`;
   ffmpeg's crop is the opposite (colons) — each tool's form, not the other's.
5. **Stall hypothesis refuted by its own control:** the original's brake-to-standstill was
   suspected of stalling the engine (dash arc idle with throttle down). The engine-survival
   re-probe (run4) showed the engine alive and the curve unchanged (3.91 vs 3.96 mean) →
   hypothesis dropped; the real finding it uncovered is the 1.2 s input latency.
6. **Press-timing experiments (EXP-A/B/C):** `--press-offset 0.3` (original: t0 1.5 =
   keydown+1.2, t0_100 3.97 — latency confirmed and shown not to bias), `--press 10` (3.60),
   `--press 11.5` after green (3.39 — free launch). One bug en route: `$((22 - 11.5))` is not
   bash arithmetic → hold computed with awk (the malformed run was killed, debris removed).
7. **Navigation flake** (batch 1 run 3) → retry loop with Escape-backout; `--start` for
   partial batches.

## Caveats

- Precision is asymmetric: original t100 ±~0.1 s (0.5 s stacks + interpolation), port ±~0.02 s
  (0.25 s grid + interpolation). Original n=4 standard + 1 variant; port n=3 standard + 2
  variants — the variants are *conditions*, not repeats, and are reported separately.
- Original timebase = wall-clock video; port timebase = simulation steps (the original's lap
  clock was checked ≈ realtime in the first report).
- The original ran with no AI, the port with 15 — the player's straight-line launch was
  verified unaffected (no pre-t100 incidents either side), but it is a residual difference.
- The two engines' standing-start *procedures* differ structurally (port: countdown hold the
  player can pre-load against; original in this protocol: procedure already over at press
  time) — condition (c) under Classification is the fix path.

## Artifacts (`/tmp/open-gtr2/evidence/am_diff/`, text copies in the repo's `evidence/am_diff/`)

- `port/run{1..5}/{log.txt,result.txt,autotest.txt}` — carlog + parsed values + the cmd line
- `original/run{1..5}/result.txt`, `original/stack_run{1,4,5}_{A,B,C}.png` — digit stacks
- `original/run{1..5}.mp4` — full-frame recordings (30 fps); `dashstack.png` /
  `r4dashstack.png` (rev-at-launch reads), `lightstack.png` / `r4lightstack.png` (green-lit
  throughout), `ontrack_r{1,2}_t67.png` (on-track-at-t100 proof)
- `original/sheet_run*.png`, `bx_*.png` — the failed-montage evidence
- `am2_build.log` — the carlog time-gate build
- Profile backups: `Shovas.PLR.before_keys.bak`, `Shovas.PLR.before_startmode.bak`
