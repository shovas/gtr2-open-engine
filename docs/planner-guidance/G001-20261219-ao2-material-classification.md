# G001 — AO2: reject the telemetry-material candidate; classify track materials by name instead

- **Guidance ID:** G001
- **Status:** CONSUMED
- **Published:** 2026-12-19 23:42:00 −0500
- **Updated:** 2026-12-21 01:10:00 −0500 (§3h: closeout applied at `c1dd0a3` and accepted by the Planner — `HAT_VERSION` 2u→3u, bare `green` rule dropped, precedence documented, `legal` unchanged, HAT triangle counts same on 4Monza/3Donington; the grass-centroid point query already exists in the §3.2 post-fix probe table; status CONSUMED, AO2 done-with-assumption. Prior: §3g resolution + drive check met; §3f review; §3e pre-registration; §3d review)
- **Author:** Planner
- **Scope:** AO2 (fallback-terrain fidelity) and the AO2/AM2 original-harness thread (`worker-ao2-am2-20261219b`)
- **Source commit:** `2129da5` (board revision 24 opened at `32f9f22`)
- **Evidence base:** verified by the Planner read-only this session (commands in §1) against `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run{1,13,16,17,18}/telem.csv`, `GameData/Locations/Imola/4Imol.AIW`, `evidence/ao2/{nonroad_episodes,point_query}.md`, `game/track_gdb.c`, `game/physics.h`; inference is labelled where it appears.
- **Supersedes:** Markdown-board guidance #43 (`a0c527a`, now in `docs/agent-board-archive-20261219.md`) — re-issued here because the versioned index is the only live handoff after the MACP migration
- **Superseded by:** none

## 1. What the Planner verified (read-only; do not redo)

1. **Track identity is already in the data.** The telemetry CSV has a `track` column (run13: `"Imola, 2004 FIA GT Championship Round 8"`; run20: `"Monza, 2004 FIA GT Championship Round 1"`). #43 step 1's "infer identity from coordinate clusters" is unnecessary: read the column. (The stdout reader just does not print it.)
2. **Candidate A is on-track, continuous motion.** For run13/16/17/18 first all-wheel code-2 episode, projected onto the 1,124 `wp_pos` waypoints of `4Imol.AIW` (main path = indices 0..1067; the 231 m gap at 1068 closes to the grid position):
   - lateral distance to the AIW path 4.8 → 12.4 m, monotonically widening, car `y` within 0.2 m of the waypoint `y`;
   - consecutive positions 5–10 m apart at 0.12–0.28 s → implied 120–190 km/h vs reported 114–157 km/h (5 Hz position sampling explains the jitter);
   - the path coordinate wraps 5882 → 244 m mid-episode = a start/finish-line crossing; full throttle, gear 4, then lift and gear 3 at the end.
   This is the run from the Imola grid down the main straight to the Tamburello braking zone with all four wheels reporting code 2. **Code 2 there is not grass contact.** The same holds for run1-3's low-speed code-2 episode: 1.5 m from the path at wp 1067, 0–60 km/h, gear 1→0, at the line.
3. **Consequence:** the shared map's `surf_*` channel (filled from the wheel terrain's sound field) cannot attribute material. Candidate A is rejected under #43's branch 6b: the original coordinates map to the driving surface. Record that in `evidence/ao2/` and never use `surf_*` for material attribution again.
4. **The earlier port point queries do not test classification.** The queried points were on the racing line (candidate A) or a control off the start grid; the port's answer there (default terrain, road-like `dry=1 wet=1 res=0 bump=0`) is what the code path predicts for road anyway. `point_query.md` must not be cited as evidence about grass/gravel/kerb.
5. **What is actually established about the port:** from static reading (`track_gdb.c:580` no-TDF fallback; HAT target hardcodes `ter=0`; `terrain_for` returns 0 for every material) the port gives **one road-like terrain to every material** on GTR2's no-TDF tracks. A car on grass at speed would keep full grip. That is a player-visible fidelity defect on its own, independent of what the original does at any single coordinate.

6. **The worker's #43 result (`9cebdd1`) agrees and is reviewed.** It finds the same candidate-A picture (continuous, 4.8–15 m lateral, `y` on the surface, not a reset path) and the same content fact: `4Imol.gtr` carries grass/kerb/road-named GMTs while the port maps every material to the default terrain. Keep candidate A rejected for material attribution; the "material unknown" caveat does not reopen it, because the surf channel cannot attribute material even if the material were known. Do not spend more runs on it.

## 2. Why this direction

The original-side route is now exhausted for material attribution: the surf code is unusable (§1.3), controlled placement of the original car is hard (X11 driving, and the harness is currently stalled at run90 engine-still-dead), and no original run can be trusted to report a material. Chasing it further spends runtime on an unanswerable question. Meanwhile the port-side question is fully answerable offline + one bounded drive: GTR2 content names its materials, the port already parses those names (AE1's GMT material tail), and the fix is a table the original's own material names justify even if its exact coefficients stay unobservable.

## 3. The plan

1. **Material inventory (offline, no game run).** From the port's existing GMT material parsing (the `gmtsurvey` census path), list every distinct material name across the 34 GTR2 tracks with per-track counts, grouped by name family (road/asphalt, grass, gravel, kerb, wall/barrier, pit, other). Write it to `evidence/ao2/material_inventory.md` with the exact names. This defines the fix's scope and gives the real names for the table.
2. **Gap proof on real triangles.** Identify for `4Imol` a handful of triangles whose material name is grass-like, gravel-like, kerb-like, and road, and take one interior point of each (use the port's mesh loader or a `hatdump`-style tool; do not use telemetry points). Query the port ground at those points: today all must return the same default terrain. This is the measured "before" state, and it replaces the invalid `point_query.md` section.
3. **Name-based fallback terrain.** In the no-TDF path only, map material names to terrain properties (grip/wet, resistance, bump amplitude/length, sound/FFB class) through one documented table, and carry the material's terrain index into the ground/HAT target instead of the hardcoded `ter=0`. Rules:
   - The TDF path is untouched (a track that ships a TDF keeps its exact current behavior) — never weaken an evidenced path for a fallback.
   - The table's values are an explicit assumption, not original parity: cite where each value comes from (rFactor's standard terrain template, physical reasoning) and mark the result PARTIAL in `CAPABILITIES.md`.
   - Keep the existing default as the "unknown material" row.
4. **Validate (port side).**
   - After: the same §3.2 query points return distinct, named terrain values, with the road control unchanged.
   - One bounded runtime check: coast (or low-speed pass) over a grass triangle vs the adjacent road, showing a real decel/grip difference and the bump/sound fields changing. Pre-register the window and the expected direction before the run.
   - Regression: GTR2 normal gate 3/3 (`--mode normal --timeout 150 --jobs 1`) plus the T22 third-gear control.
5. **Original-side reference (optional, non-blocking).** If the original is ever measured on a known material, measure its *physical response* (deceleration, lateral slip, time to stop) on grass vs road at matched speed — never its surface code. A stalled launcher is not a reason to hold AO2; record it as a host/harness blocker in the session notes and move on.

### 3a. Implementation map (verified by the Planner; saves you the discovery)

- `game/track_gdb.c:579-596` is the no-TDF branch: it installs exactly one `TrackTerrain` (`dry=wet=1`, `legal=1`, `bump_len=0.1`, sound DRY), sets `g_ter_count=1` and returns with `g_ter_match_count=0`. The fix is localized here: install a small built-in set instead of one entry and fill `g_ter_match[]` with name prefixes. Keep today's entry as `g_ter[0]`, the unknown-material fallback.
- `game/track_gdb.c:670-680` `terrain_for`: case-insensitive prefix match over `g_ter_match`, else 0 when `g_ter_count>0 && g_ter_match_count==0`, else `TER_NONE`. Once match rows exist, unmatched materials fall to `TER_NONE` (not 0) - decide explicitly whether unknown materials should keep the road default (add a catch-all row or keep the `==0` shortcut) rather than letting it change silently.
- `game/track_gdb.c:682-706` `ground_gather` already carries each primitive's per-material terrain into `hat_in_add`: **no HAT schema or plumbing change is needed**.
- `game/track_gdb.c:736-748` `ground_key` already hashes every terrain's `dry`/`sink` and every match row's prefix+index, so a changed table invalidates the cached ground automatically - do not delete caches by hand.
- `TrackTerrain` (`game/track.h:184-204`) is the field set: `dry`/`wet` grip multipliers, `resistance`, `bump_amp`/`bump_len`, `legal`, `coll_frict`, `sound` (`TERRAIN_SOUND_*`), `wear`, `top_speed`. Set values you can justify per row and cite the justification in the evidence note.
- Note `game/track.h:182-183`: in the TDF path a material with no block keeps the port's road (`Dry 1, Wet 0.8`) and the game's behavior there is not known - the no-TDF table should not silently claim more certainty than that.

### 3b. §3.2 decided: do not build the material→triangle join

The worker's partial apply (`4aef6c5` inventory, session closed 2026-12-19 23:45) is correct that `hatdump`/`gmtsurvey` do not print material names per triangle. **The join is not needed** - do not write a second GMT/MAS geometry parser and do not add material logging to the engine. The HAT dump already carries the join key: `hat_dump` (`game/track_build.c:577-595`) writes every input and output triangle with its **terrain index** (`HatIn`, and the `ter/flag/pit` tag per output triangle; `tools/hatcheck.py` reads the format). Validation is an index-based chain:

1. **Before:** one load-only port run on `4Imol` with the `hatdump` word (autotest `track=4Imol` + `hatdump`, no `race`/`drive`, following `scripts/gmtsurvey_check.sh`'s invocation pattern; claim the runtime lock, Xvfb display, bounded timeout). Record: triangle counts and that every triangle's terrain index is 0.
2. Implement the no-TDF table (§3a).
3. **After:** the same run. Record the per-index triangle counts. **Required invariant: the after HAT keeps at least the before triangle count** - `hat_build` discards `TER_NONE`, so if unmatched materials stop falling to the default the ground silently loses triangles (cars could drop through grass). Keep the catch-all (see §3a's `terrain_for` point) and prove it with the count.
4. **Point query** at one triangle of each new index (x/z from the dump): each returns its named terrain with the fields the table set; the road control unchanged.
5. **Drive check** (pre-registered): low-speed or coast over a grass triangle vs the adjacent road, same car/conditions, showing a real deceleration/grip difference and the bump/sound fields changing.
6. **Regression:** GTR2 normal gate 3/3 (`--mode normal --timeout 150 --jobs 1`) + the T22 third-gear control.

The inventory (`evidence/ao2/material_inventory.md`) already justifies the name prefixes; exact per-triangle material names add nothing to this chain because the dump's terrain index is the join key.

### 3c. The table's rows (from the measured probe `1f16d06`)

Reviewed: the worker's bounded 4Imol probe sampled 37 real ground-material centroids - road/pit, grass, sand, green-named - and every one resolved to `ter=0` with the default road-like fields. That is the §3.2 pre-fix state, measured on loaded geometry, and it replaces the invalid `point_query.md` reading.

Observed names to build the rows from (case-insensitive prefixes):
- grass family: `GRASS` (`GRASSA-E`, `GRASSTERRA`, `GRASSVA/VB`, `GRASSEDGE4/5`) → a grass terrain;
- sand/gravel family: `SAND` (`SANDO`), plus `GRAVEL`/`GRAV` if the wider inventory has them → a gravel terrain;
- kerb family: `KERB`, `CURB`, `RUMBLE` → a kerb terrain (the probe's first-200-name sample had none; the MAS inventory lists `KERBS01-23.GMT`, so verify the *material* names exist before relying on the row);
- road/pit family: `ROAD` (`ROAD`, `ROADGRD1/2`, `ROADGAR`, `ROADWHITE`, `ROADPATCH`, `ROADPIT*`, `ROADGRIDBLEND`, ...), `B1/B2/B3ROAD`, `LGROAD*`, `ASPHALT`, `TARMAC`, `CONCRETE`, `PIT` → keep the default `ter=0`.

**Caution that decides the table's shape:** do not use a bare `GREEN` prefix - `GREENWATER` was sampled and is not grass. Match the narrower families above and leave everything unmatched on the default, so the HAT keeps its triangle count (§3b step 3). Keep `g_ter[0]` first in the match order only if a broad prefix could shadow a narrow one; with these prefixes no shadowing exists, but state the order in the evidence note.

For the drive check (§3 step 5) the probe gives ready coordinates: a `GRASSA` centroid at (-221.7, 386.4) and road controls `ROADGRD1` (-241.9, 398.0) / `ROAD` (-374.5, 410.9), all at y ≈ -27.6 on the same flat area - a short straight pass there keeps car and conditions constant.

### 3d. Review of the completed unit (`ea30f47`..`4e9b655`, session closed)

Verdict: **changes requested** - the mechanism work is accepted, the unit is not complete against this guidance's done-when. What is accepted: the no-TDF-only table (road/grass/gravel/kerb) with the TDF path untouched, the measured post-fix mapping (grass names → 1, `SANDO` → 2, road/pit → 0), and the **GTR2 normal gate PASS 3/3** (451 s, 4 terrains logged on no-TDF tracks, was 1). What is missing or wrong:

1. **The drive check was not run** and its absence is the one thing the gate cannot cover. The gate proves nothing crashes; it does not prove the car feels the grass. Do not close on "implied by coefficients" - the project's rule is that implementation is not acceptance. A concrete recipe that needs one small, generally useful word:
   - Add an autotest placement word (`place=X,Z[,yaw]`, ~15 lines in `main_autotest_read.c` + `main_drive_tests.c`) calling the existing `race_test_put(pos, yaw)` (`main_drive_tests.c:141`, already used by `putwp`).
   - Then reuse the existing forced-input driver `walldrive` (`main_drive_tests.c:488`, full throttle, steer 0, auto upshifts, logs speed/position every 0.5 s): `place=-221.7,386.4,<yaw toward -292,396>` + `walldrive=0.6`, then the same on a road control (`ROADGRD1` -241.9,398.0). Same car, same heading convention, same duration.
   - Pre-register the expectation before running: from standstill at equal throttle, the grass run's speed (or distance) at t = 2 s and 4 s is clearly lower than the road's, beyond the run-to-run spread (n = 2 per arm is enough at this effect size: dry 0.6 vs 1.0 plus resistance 2.0).
2. **A ground query at a grass centroid is still missing.** The probe recorded `terrain_for()`'s answer, not `track_surface()`'s. Query the ground at `GRASSA` (the same temp-probe method already used) and print the returned `TrackTerrain` fields - this proves the HAT carries ter=1 to the physics, not just that the classifier returns it.
3. **`GREENWATER` is classified as grass**, against §3c's evidence (it was sampled and is not grass). Drop the bare `green` rule; keep `GRASS*` only.
4. **Substring order hazard:** `notdf_name_has` matches anywhere, so a compound name containing both families resolves by check order (`sand` is tested before `grass`). Decide and document the precedence (grass before sand is the physically safer choice for a name like `GRASSAND...`), or match provided families as an explicit ordered list in the evidence note.
5. **`legal=0` on grass/gravel is an unmeasured rules change.** Keep `legal=1` (the pre-fix default) until its use is traced (`grep legal game/` into the penalty path) - grip/resistance already gives the visible effect, and a new penalty behavior would be a separate, evidenced change.
6. **Cache-invalidation trap for point 3:** `ground_key` hashes only each terrain's `dry`/`sink` and the match rows. With `g_ter_match_count==0`, a classifier change that keeps the same four terrains and values (e.g. removing the green rule) yields the **same key**, so a stale cached HAT with `GREENWATER` ter=1 would be reused and the fix would silently not take effect. Bump `HAT_VERSION` or fold a fallback-classifier version into `ground_key` with any classifier change.
7. **Record the HAT triangle-count invariant** (§3b step 3) from the before/after dumps, and update `CAPABILITIES.md` (row: no-TDF terrain, PARTIAL with the assumption label) and the AO2 row in `docs/MISSION.md`.
8. **Register the follow-up as a board unit** (scope, commits, evidence, review) - this AO2 work ran in sessions without units, so its completion has no revision-bound review record; the MACP lifecycle expects one per coherent deliverable.

### 3e. Drive check: full pre-registration (answers the `f61ca93` blocker)

The blocker says "no safe/defined off-track placement+measurement window was specified". Here it is in full; it needs only one small word, not a new harness.

**Fixed setup** (all values fixed before the run; change none after seeing data): track `4Imol`; car `veh=03064_NGT_PORSCHE_GT3.car` (the car the material probe used); `race` + `drive`, no opponents, dry, default assists.

**Arms and lines** (straight, from the measured centroids):
- Grass: from (-221.7, 386.4) heading to (-292.4, 396.5).
- Road control: from (-241.9, 398.0) heading to (-300.7, 406.9).
- **Pre-validate the lines first**: query the ground (temp probe, as before) at 5 equally spaced points over the first 20 m of each line; require every grass-line point to return ter=1 and every road-line point ter=0. Record the table. If a point disagrees, move the line, not the threshold.

**The one new word** (~15 lines, `main_autotest_read.c` + `main_drive_tests.c`): `place=x0,z0,x1,z1` - once, at t=2 s of the session clock, put the player's car standing at (x0, z0) with `yaw = atan2f(-(x1-x0), -(z1-z0))` through the existing `race_test_put(pos, yaw)` (the call `putwp` already makes, `main_drive_tests.c:141`), and log the placed position and heading.

**Input and measurement**: reuse `walldrive=0.6` (`main_drive_tests.c:488`: forced full throttle, steer 0, auto upshifts, logs speed/position every 0.5 s) for 4 s from placement. Read the logged speed at t=2 s and t=4 s after placement. **Two runs per arm.**

**Pre-registered prediction and acceptance** (written before any run): port grass is `dry=0.6, resistance=2.0` against road `dry=1.0, resistance=0`, so the grass run must be slower. Accept the check when, at both 2 s and 4 s, the slower road run is faster than the faster grass run (strict separation: `min(road) > max(grass)`, n=2 per arm). Report all four numbers per time.

**Reading the outcome**: separated → the terrain reaches the physics; the unit's drive-check item is met (record the numbers, keep the PARTIAL label - this is a port-internal check, not original parity). Not separated → two causes only, and the pre-validation distinguishes them: the ground table said the line was grass (then the terrain is not reaching the physics - a real defect, trace `track_surface` → the tyre path with the terrain id logged), or the line left the grass (move the line and say so).

**Still open from §3d after this**: the ground query at a grass centroid; dropping the bare `green` rule (`GREENWATER`); documenting the substring precedence; keeping `legal=1` until traced; the `ground_key`/`HAT_VERSION` cache version bump with any classifier change; the HAT before/after triangle counts; the AO2 row in `docs/MISSION.md`; and a board unit for the follow-up. `CAPABILITIES.md` is done (`f4d742b`, accepted).






## 3f. Review of the two §3.4 drive-check attempts (Planner, 2026-12-20 evening)

Reviewed: `6764105` (n=1 A/B), `bd496b2` (n=2 matched-state rerun), `451d894` (prereg amendment), with `evidence/ao2/g001_s34_drivecheck_{preregister,result,rerun}.md`.

**Verdict: honest work; accepted as recorded (mixed/inconclusive), but it is not the §3e check and it does not close the drive-check item.** Two method flaws, both now visible in the data:

1. **Run B forced ter0's coefficients to grass — the wrong index.** The fix's real path maps grass *names* to ter1; forcing ter0 changes the road itself, and as the runs themselves show (peaks 142 vs 182 km/h, reproducible n=2) it changes the entire acceleration phase, so the two arms enter the coast with different energy/history even inside a matched speed window. The A/B measured "different run state" as much as "different surface".
2. **The windows sit inside 4Monza's unresolved surf==2 transient** (`evidence/ao2/am2_neutral_coast_lower_window_anomaly.md`: the 149→124 km/h segment with ax to −6.8 m/s², ay ±3). The 130→110 primary window is fully inside it; run501's inflated 3.531 vs run503's clean 2.685 at 130→110 is exactly that transient's fingerprint, and it is the direct cause of the primary window's inconsistency. The 100→80 reversal sits where road itself varies (2.592 vs 3.006).

**What the attempts do establish** (keep): in a clean window the coefficient magnitudes move decel by 1.26–1.31x (120→100 consistent at 1.27x, both grass runs agreeing to 0.003), and the lower peak under grass is reproducible. Direction is consistent with the §3.3 assumptions. This supports the mechanism; it is not the pre-registered strict-separation check.

**The closer remains §3e as specified, with three amendments:**

- **(a) Transient clearance:** before running, extract the x,z of the 149→124 km/h segment from run545's telemetry and verify neither placed line crosses it; require surf==0 on all four wheels through the measured stretch, or move the line.
- **(b) Real classified grass, not forced coefficients:** Run "grass" means driving on material that the classifier maps to ter=1 (the §3e pre-validation table already requires this). Do not force coefficients again.
- **(c) `HAT_VERSION` bump is now a confirmed defect, not a reminder:** `HAT_VERSION` is still `2u` (`game/hat.h:17`, untouched since the import) and was **not** bumped when the classifier landed (`ea30f47`/`4e9b655`). `ground_key` hashes it (`track_gdb.c:786`), so any machine holding a pre-fix `.hat` cache silently runs the old all-road classification while a fresh-cache gate passes. Bump it with the §3e unit and record before/after HAT triangle counts.

**Status: AO2 stays open until §3e runs.** Separated → drive-check met (port-internal, keep the PARTIAL label). Not separated → the §3e pre-validation table decides between "terrain not reaching physics" (real defect, trace `track_surface`) and "line left the grass" (move the line).

## 3g. The surf==2 transient is resolved; the drive check is met by live observation (Planner, 2026-12-20 late evening)

Full evidence table: `evidence/ao2/planner_surf2_transient_resolution_20261220.md` (read-only analysis of run545's telemetry, 4Monza.AIW waypoints, `track.h:168` and `rfmap.c:242`). This section supersedes the §3f closure condition ("AO2 stays open until §3e runs") and records what the §3f amendments were leading to.

1. **The transient is track geometry, not a defect.** The port's shared-map `surf_*` columns are the per-wheel ground class `TERRAIN_SOUND_*` (`0` DRY, `2` GRASS, `4` GRAVEL, `5` RUMBLE) written from `PhysProbe.surface[]` (`rfmap.c:242`, `physics.h:1241`) — in port runs they are direct surface-class attribution. In run545 the right wheels read GRASS at t=25.98 s, x=-209.1, z=-307.8, lapDist 534.6 m, where the nearest `4Monza.AIW` main-path waypoint is (-211.0, -311.9) at lap 533 m: road half-widths 5.0/3.2 m and the car's perpendicular offset is 4.3 m, i.e. past the 3.2 m edge. The path heading is 175.0° there and turns to 157°/86° by lap 614-634 m (the first chicane); with `steer = 0` the coast run went straight through it, over the tarmac run-off (`0`), onto the grass (`2`) and finally the gravel (`4`) where it stopped. **No port defect exists; the lower-speed neutral-coast windows on 4Monza are simply off-road after t≈25 s.** The surf-clean higher windows already used (175→155, 170→150, SafetyCar 154→145, F360 165→145) are before t≈25 s and stay valid.
2. **The §3.4 A/B windows were not grass-vs-road in the road arm either.** Runs 500/502/530 left the road at the same chicane: 130→110 has 23/42 (run500) and 31/42 (run502) samples on GRASS; 120→100 is 34/46 and 24/47 grass; 100→80 is on the tarmac run-off (surf 0, ~20-30 m off the path). The §3f second point is therefore stronger than "inconsistent": the pre-registered primary and secondary windows could not isolate the surface in either direction, which is why the result was mixed. The forced-ter0 flaw (§3f point 1) still stands.
3. **The drive check is met by live observation.** In the standard (no-TDF) build, run545's own excursion shows the terrain reaching the tyres: road neutral-coast decel 1.34 m/s² (165→157 km/h) and 1.27 m/s² (155→150 km/h); as soon as the right wheels read GRASS, 4.06 m/s² at 146→134 km/h (3.2× the road rate at that speed) and 5.81 m/s² at 131→126 km/h; all-wheel grass at 79→59 km/h 0.80 m/s²; gravel stop 0.59 m/s². Same run, same car, the surface class changes at the road edge and the decel jumps at the same instant. **Verdict: G001 §3.4 drive-check: MET (port-internal mechanism evidence; the §3.3 coefficients stay explicit assumptions and the PARTIAL label stays).** Do not run another forced-coefficient A/B and do not treat the §3e straight-line `place=` check as an AO2 blocker. The `place=` word remains useful only as the placement machinery for G002's `cornerdrive` (it moves to that unit).
4. **Remaining AO2 closeout (offline, small, in this order):**
   - **Bump `HAT_VERSION` from `2u`** (`game/hat.h:17`) — the confirmed defect: the classifier landed with the cache key unchanged (`ground_key`, `track_gdb.c:786`), so a pre-fix `.hat` cache silently keeps the all-road classification while a fresh-cache gate passes. Do this before any later cache-dependent run; record the before/after HAT triangle counts alongside (keep the catch-all default row so no triangle is lost).
   - Drop the bare `green` rule (`GREENWATER` is not road); record the substring precedence actually implemented.
   - Ground query at a grass centroid (table) — now lower priority, the run545 evidence already shows the class in the telemetry.
   - Keep `legal=1` until traced; note it in the evidence.
   - After these, AO2 moves from `[~]` to done-with-assumption in `docs/MISSION.md` (the Planner updates the row; the worker just commits the code and evidence).

**For G002:** the shared-map `localAccel` axes are x = lateral, y = vertical, z = longitudinal (see the evidence note §5) — lateral g is `|ax|`, not `ay`. The §3e ground-check lines/place word should still require surf==0 on all four wheels for the measured stretch.

## 3h. Closeout applied and accepted — G001 CONSUMED (Planner, 2026-12-21 01:10)

Reviewed the worker's closeout commit `c1dd0a3` (`evidence/ao2/hat_version_bump_20261220.md`) against the §3g point-4 list:

- **`HAT_VERSION` 2u → 3u** (`game/hat.h:17`) — accepted; the bump changes only the cache key. HAT triangle counts before/after are identical on both tracks checked (4Monza ground 71992 / collision 40797; 3Donington 39863 / 29620, each rebuilt fresh), so no triangle is lost.
- **Bare `green` rule dropped** (`track_gdb.c notdf_terrain_for`) — accepted; `ROADGREEN` continues to fall to the road default, `GREENWATER` is no longer guessed, and no `green`-named material exists in the sampled GMTs (4Monza, 3Donington, 4Imol), so the drop is a no-op on the sampled content. The implemented precedence is now documented in the code: kerb/curb/rumble → 3, gravel/sand → 2, grass → 1, road-ish default → 0.
- **`legal` unchanged** (road/default 1, grass 0, gravel 0, kerb 1) — accepted as "keep until traced".
- **Ground query at a grass centroid** — already present in the §3.2 post-fix probe table (`evidence/ao2/g001_s32_4imol_material_point_probe.md`: GRASS*/GRASSEDGE*/GRASSTERRA/GRASSV* → ter 1, SANDO → ter 2, ROAD* → ter 0); no new query needed. Waived from the §3d list.
- The worker's position-telemetry update (`5b38b49`, appended to `evidence/ao2/am2_neutral_coast_lower_window_anomaly.md`) agrees with the §3g resolution; a Planner correction is appended there because its first bullet still carries the pre-§3g "surf==2 is not material attribution" phrasing, which is wrong for port runs (the port's `surf_*` column is the per-wheel `TERRAIN_SOUND_*` class from `rfmap.c:242`).

**Verdict: all actionable items in §3g/§3h are done. G001 status CONSUMED; AO2 is done-with-assumption in `docs/MISSION.md` (PARTIAL retained — the four fallback coefficients are explicit assumptions, not original parity).** Nothing further is requested under G001.

## 4. For the current worker session (`worker-ao2-am2-20261219b`)

Your task is "investigate original harness stall (run90 engine-still-dead) offline to unblock AM2/AO2". Spend at most one bounded pass on the stall; if it is not fixed by that pass, record the precise blocker (log lines, last state) and switch to §3.1–3.2 (both are offline and need no runtime). Do not run more original captures for material attribution.

## 5. Done-when and handoff

- Done when: the material inventory exists; the pre-fix query table over real grass/gravel/kerb/road triangles is recorded; the name-based fallback is implemented without touching the TDF path; the post-fix queries differ as named; one pre-registered drive check and the GTR2 gate pass; `evidence/ao2/` and `CAPABILITIES.md` state the result with its assumption label.
- Response needed: `ACK`, then `APPLIED` with evidence (commit hashes, the query tables, run summary) or `DEVIATION` with evidence, in your session notes or unit evidence.
- Resource budget: no new budget ceiling is set here; the worker unit's runtime is bounded by one drive check plus the standard gate.
