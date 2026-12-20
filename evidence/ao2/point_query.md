# AO2 #42 steps 1-3: original non-road episodes + port point query

## Step 1 (episodes)
See `evidence/ao2/nonroad_episodes.md`. Reproducible Imola T23 code=2 episodes exist (runs 13/16/17/18, ~300m, 114-157 km/h, all 4 wheels surf=2). Also shorter code=4 episodes (runs 13/17/18). Monza episodes exist but run19 ends at the known run7 anomaly fixed point (-44.07,-334.11) and is tainted.

Candidate used for query: Imola T23 run13/16/17/18 first code=2 episode midpoint approx (-568, 393) (all 4 runs). Control: (-300, 420). Monza anomaly point queried too: (-44.07, -334.11).

Caveat: 300m continuous 4-wheel "grass" at 150 km/h is physically suspicious (may indicate original telemetry surface mapping issue, or off-track). Not treated as proof of grass without material confirmation. Track identity inferred from coord cluster (no track field in telem stdout).

## Step 3 (port ground query, temp probe, removed after capture)

4Monza load (run202, port, coast ingear):
- `monza_grid x=322.54 z=-363.63 hit=1 y=-26.643 ter_num=2 sound=0 dry=1.000 wet=1.000 res=0.000 bump_amp=0.000 bump_len=0.100 coll_frict=0.000 legal=1`
- `monza_run7_anomaly x=-44.07 z=-334.11 hit=1 y=-24.823 ter_num=2 sound=0 dry=1.000 wet=1.000 res=0.000 bump_amp=0.000 bump_len=0.100 coll_frict=0.000 legal=1`

4Imol load (run203, port, accel attempt timed out after load; probe from stdout):
- `imola_t23_candA x=-568.00 z=393.00 hit=1 y=-26.914 ter_num=2 sound=0 dry=1.000 wet=1.000 res=0.000 bump_amp=0.000 bump_len=0.100 coll_frict=0.000 legal=1`
- `imola_t23_candA_ctrl x=-300.00 z=420.00 hit=1 y=-27.576 ter_num=2 sound=0 dry=1.000 wet=1.000 res=0.000 bump_amp=0.000 bump_len=0.100 coll_frict=0.000 legal=1`

(`ter_num=2` = g_ter[0] via track_terrain_number encoding; `ter_num=1` would be k_default_terrain.)

## Result / classification
- All queried points (Monza grid road, Monza run7-anomaly point, Imola candidate, Imola control) return the same **default no-TDF terrain**: sound=0 (DRY), dry=1.0 wet=1.0 resistance=0 bump_amp=0 bump_len=0.1 coll_frict=0 legal=1. No surface differentiation.
- This matches static code (#40): no-TDF -> single default terrain, terrain_for returns 0 for all materials, ship HAT hardcodes ter=0.
- The Monza run7-anomaly point is DRY by port ground query but was labeled surf=2 in the contaminated run7 telemetry trace; combined with run7 position oscillation, this supports "corrupted/oscillating trace", not a real grass surface at that point.
- Original telemetry claims surf=2/4 at some Imola/Monza coords, but (a) candidate A is physically suspicious (300m continuous 4-wheel grass at 150km/h), (b) original wheel-code-to-material mapping cannot be confirmed from available evidence, and (c) without original-side runnable harness we cannot do a controlled original response test. So we cannot claim "original had grass physics here and port doesn't" as a measured physics defect.
- What IS evidenced: on all 34 no-TDF GTR2 tracks, port assigns identical default terrain coefficients to every ground material (no grass/gravel/kerb differentiation). Original surface codes vary (2/4/5) on the same track family, but original physical meaning of those codes at these specific points is not independently verified.
- AO2 remains **open/unknown**: likely surface-classification gap on no-TDF tracks, but not promoted to confirmed physics defect without a valid original-vs-port controlled response measurement.
