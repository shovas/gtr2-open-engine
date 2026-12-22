# Planner review 2026-12-22b: cornering row verified; shared-map orientation + accel-window defects; original wet arm unblocked

Reviewed worker commits `999dbcd..39dd52e` (after the previous planner review `2d6f4cf`),
with independent recomputation from the raw CSVs. Scope: the corrected cornering row
(original 200-213 vs port cornermatch2-17), the new `yaw_deg`/`slip_deg` CSV columns and
`rfmap` orientation write, `cornerdrive` aid/wheel-angle logging, and the wet-brake work
(`evidence/an2/wet_brake_clean_protocol_20261222.md`, `scripts/am_diff.sh` weather edits).

## 1. Verified: the right-turn full-lock pair and the direct slip result

Independent recomputation from the raw CSVs (dedupe `et`, strict `|steer|>=0.95`,
75-85 km/h, all four wheels `surf==0`, whole-window circle fit + mean absolute map `ax` +
mean `slip_deg`):

| side | run | n | span s | v km/h | R m (rms) | path g | map \|ax\| g | slip mean (range) deg |
|---|---|---:|---:|---:|---:|---:|---:|---|
| orig | 211 | 11 | 0.82 | 79.8 | 38.64 (0.009) | 1.296 | 1.233 | +4.67 (+3.0..+5.6) |
| orig | 212 | 9 | 0.72 | 81.5 | 39.88 (0.005) | 1.310 | 1.250 | +4.84 (+3.3..+5.7) |
| orig | 213 | 8 | 0.70 | 81.4 | 39.69 (0.007) | 1.313 | 1.244 | +4.80 (+3.1..+5.7) |
| port | 15 | 5 | 0.25 | 78.2 | 37.60 (0.002) | 1.280 | 1.084 | +5.93 (+4.6..+7.0) |
| port | 16 | 7 | 0.37 | 78.7 | 37.58 (0.002) | 1.296 | 1.103 | +6.44 (+4.7..+7.7) |
| port | 17 | 8 | 0.43 | 78.6 | 38.52 (0.001) | 1.261 | 1.112 | +6.57 (+4.7..+7.8) |

This reproduces the worker's right-turn n=3 numbers: path g original 1.306 vs port 1.279 g
(port 2.1 % lower, indistinguishable from equal at the speed difference); measured body
slip original 4.77 vs port 6.30 deg (~1.5 deg more on the port, growing across the port's
short window). The left-turn "port ~10 % tighter / path g +8 %" reading is withdrawn by
the worker on reliability grounds and is not used here.

Checks supporting the slip result and its limits:

- **Sign consistency:** in the right turn both engines' map `localAccel.x` is negative
  (centripetal acceleration to the right) so local +x is the car's left in both maps;
  both slip columns are positive for velocity to the left of the body (body yawed right
  in a right turn). The slip comparison does not depend on `oriZ` (see §2).
- **Aids are active at equal levels on the port:** the new `cornerdrive` log reads
  `aid tc2 abs2 sc1 ol1 sh0 bh1` (cm15 stdout), the same values as the original's PLR
  `[ DRIVING AIDS ]`. Settings equality is confirmed; the *action* of the aids (SC `k`,
  TC cut) is not logged, so an implementation difference is still possible in principle.
- **Not yet checked - car setup parity.** Neither side records the effective setup
  (tyre pressures, camber, ARB, wing, brake bias, diff). The original writes
  `UserData/Shovas/tempGarage.svm` and has `Shovas.gal` (no `AutoLoadEntry` per
  `emit_meta`); the port loads the car/series default. If the two setups differ, the
  1.5 deg slip gap could be setup balance rather than tyre-limit physics. This must be
  checked before attributing the slip gap to GTR2's tyre model.
- **Window asymmetry:** the port's full-lock window is only 5-8 samples (0.25-0.43 s)
  because `cornerdrive` stops at 3 m off the path, while the original's right-turn
  window is 8-11 samples (0.7-0.82 s); the port's slip still rises (+4.6 -> +7.7 deg)
  across it. One track point, one car, n=3. Not a grip verdict.

## 2. Shared-map orientation parity regression in `999dbcd`

`999dbcd` changed `rfmap.c`'s `oriX/Y/Z` from the old rows-of-A mapping
(`oriX=(r0,r3,r6)`, `oriY=(r1,r4,r7)`, `oriZ=(r2,r5,r8)`) to the local-axis columns
(`oriX=(r0,r1,r2)`, ...). That is the transpose of what the original GTR2 plugin actually
writes. Evidence from the same reader formula `yaw_deg = atan2(-oriZ.x, -oriZ.z)`:

- At the Imola grid pose (same x≈-268.0, z≈401.2): original `yaw_deg = +80.48`,
  port `yaw_deg = -80.48`.
- On the right-turn march (travel heading from positions `h_pos`):
  - port cm15: `yaw_deg = -64.48` at `h_pos = -68.07`, and `yaw_deg - h_pos = +3.6` =
    the slip column (+4.6 to +7.0) - the port yaw equals **+body heading**;
  - original run211: `yaw_deg = +62.33` at `h_pos = -66.50`, and
    `yaw_deg ≈ -(h_pos + slip) = -(body heading)` - the original yaw is the **negative**
    body heading.
- Flat-car algebra: with body heading h, old `oriZ = (sin h, 0, -cos h)` gives
  `atan2(-sin h, cos h) = -h` (matches the original); new `oriZ = (-sin h, 0, -cos h)`
  gives `+h` (the port's new output). The old mapping was the original plugin's
  convention; the new comment ("the axis vectors ... are the rows") confuses
  `mb_to_local`'s rows (columns of A = local axes in world) with what the original
  plugin writes (the transpose: world axes expressed in local components).
- Consequence: the shared-map contract (one reader, both engines) is broken for
  `oriX/Y/Z` on the port, and `yaw_deg` is not comparable across engines. The `slip_deg`
  and `localVel` fields are unaffected (they use the physics `r` directly; see the sign
  check above). Fix: restore the old row mapping in `game/rfmap.c:194-196` and add a
  regression check that the same static grid pose gives the same `yaw_deg` on both
  engines (both should read the sign the original plugin produces).

## 3. The map `localAccel` window is ~0.35-0.4 s (the *oldest* ring sample), not 0.15-0.2 s

`rfmap_accel_step` scans the ring from the head (oldest) and breaks at the **first**
sample with age >= 0.15 s. In steady running the ring keeps up to 0.4 s of samples, so
the head is ~0.35-0.4 s old and the function always differentiates against it; the
0.15 s floor only matters after a reset. Direct check on cm15 at t=13.900 (reconstructing
world velocity from speed, yaw_deg and slip_deg, then projecting `(v(t)-v(t-age))/age`
on the current body axes):

| age s | body (left, fwd) g | angle from fwd |
|---|---:|---:|
| 0.13 | -1.204, +0.461 | -69.0 deg |
| 0.22 | -1.168, +0.516 | -66.2 deg |
| 0.27 | -1.146, +0.551 | -64.3 deg |
| 0.35 | **-1.099, +0.606** | **-61.1 deg** |
| 0.42 | -1.051, +0.643 | -58.5 deg |
| map `ax, -az` | **-1.098, +0.606** | **-61.1 deg** |

The map vector equals the ~0.35 s backward difference to three decimals (in g). The
original plugin matches a near-zero-lag difference: run211 at t=78.235 has map
(-1.305, +0.323) vs finite differences over 0.12-0.25 s (-1.24..-1.29, +0.36..+0.39) and
no 0.35 s chord match. Therefore the -11.4 % map `ax` gap in the right-turn pair is the
port estimator's ~0.35 s lag while speed rises ~8-9 km/h/s (`dg/dt ≈ 0.23 g/s`), not a
suspension/tyre force difference.

This is a **shared-map parity defect** as well as a cornering-analysis confound: any
external tool reading the port's `localAccel` gets a ~0.35 s old, direction-rotated
vector during transients, where the original plugin provides the game's instantaneous
`mLocalAccel`. Recommended fix (worker unit): estimate instantaneous acceleration with a
short-window slope (least-squares linear or quadratic fit of world velocity over the
last ~0.05-0.10 s, projected on the current axes) or a physics-state acceleration if one
is available; validate on a new corner run that the map vector matches the finite
difference at lag <= ~0.05-0.1 s (and the original's zero-lag behaviour) and keeps noise
reasonable. The original's 0.15-0.4 s window is safe only as a documented limitation if
telemetry is judged sufficient; it should not be called "the original's behaviour".

## 4. Original weather forcing is documented and verified - queue 3 is not blocked

The worker tried PLR `Rain Amount` and `FRACE Weather="2"` (rFactor 1.255 semantics) and
concluded the race-weekend flow ignores the keys. GTR2's forcing mechanism is different
and is documented (with live measurements) in the local read-only reference workspace:
`/home/agentshare/gtr2-agent-tools/docs/ui-navigation.md` (weather-forcing section) and
`scripts/gtr2-weather.py`:

- GTR2 reads `UserData\LOG\weather.txt` **inside the install** (the scratch copy's
  `UserData/Log/weather.txt`; LOGDIR is relative) when the mode's `Weather` key is
  **0** for `FRACE`, `CURNT`, `PRACT`, `TIMET` and `CHAMP` (their tool sets all five;
  24 Hour uses FRACE/CURNT). `Weather` values were not rFactor's "2 = raining" in this
  GTR2 flow; the worker's PLR 214/215 runs did not exercise this path (`CURNT` is now
  `2` in the scratch PLR while the pre-run backup had `1` - the game rewrote it during a
  run, so verify the effective condition from telemetry/screenshots, not the PLR alone).
- The weather file is a plain key-value weekend chronology (`Weather { <Session> {
  Conditions=.. AmbientTemp=.. Minute=.. { Conditions=.. AmbientTemp=.. } ... } }`
  for TestDay/Practice/Qualify/Warmup/Race); their measured effect: sunny file gave
  monitor track 42 / ambient 40; rainy/stormy gave track 33 / ambient 31 with the rain
  forecast icon. Source is a game-generated user file, not proprietary content; generate
  our own scratch weather file from the documented format (Conditions percentage, e.g.
  95-100 for full wet since `h = min(1,(c-0.70)/0.30)` in the rFactor-family law; GTR2's
  values may map slightly differently - verify with ambient/tracktemp and the monitor
  weather panel). Do not commit a copied weather file from `/home/agentshare` into the
  repo; write it in the scratch install for the run and restore/remove it afterwards.
- Action for `scripts/am_diff.sh`: add an opt-in `ORIG_WEATHER_FILE` (or generated
  name/conditions) that copies our generated scratch weather file to the install's
  `UserData/Log/weather.txt`, sets `Weather="0"` for FRACE/CURNT/PRACT/TIMET/CHAMP
  byte-preservingly, restores both afterwards (and backs up any existing weather.txt),
  and records the effective ambient/track temps and a monitor/weather screenshot before
  and during the run. Positive control before the brake measurement: ambient/track temps
  change from the dry baseline and the weather icon shows rain. Then rerun the original
  brake-at-100 with cold discs (n>=3) for wet and dry on the GT3, and the second car /
  wetness steps; the port's clean factor is 1.124 (`wet_brake_clean_protocol_20261222.md`).
- This unblocks not only queue 3 but AO4's original-side wet evidence (wxtyre decision,
  wet handling, weather display) and the original wet coast/corner.

## 5. Suggested order for the next worker units

1. **Quick shared-map fixes (small, unblocks clean measurements):** fix `oriX/Y/Z`
   parity (§2) with a same-pose yaw regression check; tighten `rfmap` `localAccel` to a
   short-window slope and validate (§3). These are telemetry/consumers parity, not
   physics changes.
2. **Cornering closeout:** verify setup parity (effective `.svm`/default settings on
   both sides; record per-wheel loads/lateral forces by appending map wheel fields to
   the CSV if needed) and, if equal, record the right-turn full-lock n=3 result with the
   ~1.5 deg slip candidate as the row's current limit; do not chase it as a physics
   defect without setup parity + a second corner/car.
3. **Wet brake original arm via weather.txt (§4)**, then queue 3's second car and AO4.
4. **T25 20 Hz original launch** (unchanged), then **HUD/MFD** (biggest user-visible
   MISS) and the AO5/Driving School/Time Trial choice.

Strategic notes for the overall goal (recorded, not a new queue item):

- **Shared-map field parity test:** the orientation and accel-window findings show the
  v2 map must be validated field-by-field against the original plugin (a static pose, a
  straight-line pull, braking, left/right turns, gears, wet weather). Add this as a
  standing check for the telemetry capability (drop-in tools read these fields); extend
  `tools/telemread.c` (append-only) with wheel load/lateral force/longitudinal force,
  which turns the limit-slip candidate into a force-vs-slip comparison.
- **Weather as a reusable harness capability:** once `ORIG_WEATHER_FILE` works, capture
  a small reference matrix (sunny/rainy/stormy temperatures, wet brake, wet corner,
  weather HUD/monitor) and record it in knowledge; it supports AO4, AN weather UI, and
  rendering comparisons.

## 6. Commits after the main review (up to `4286730`)

- `7d344e4` adds the wet-brake evidence note; its "original blocked" conclusion is
  superseded by §4 above (the PLR levers were the wrong mechanism). The port factor
  1.124 (3.093 vs 2.752 s, n=3 each, spread 0.003/0.012) is cleanly isolated.
- `4286730` adds `tools/launch_compare.py` (T25 shared 0-100 from 20 Hz telem.csv) and
  the worker starts the original 20 Hz launch captures. Review of the tool: it defines
  t0 as the first sample with `thr>=0.95` and `speed>=0.3 m/s` and t100 as the linear
  interpolation of the 100 km/h crossing, so the 0.3 m/s-to-100 interval is a
  consistent cross-engine method; it is NOT the same interval as T23's metric, so quote
  it only as the shared-method pair and report n/spread. Watch that `thr` is the raw
  input on both sides (original map unfilteredThrottle vs port g_throttle_in) and that
  the original's 20 Hz map latency does not shift t0/t100 relative to the port (both
  are sampled by the same reader at 20 Hz, so the comparison is fair if both maps are
  updated at frame rate; record t0 and t100 per run, not just durations).
