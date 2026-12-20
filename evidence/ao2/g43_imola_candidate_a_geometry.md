# AO2 #43: Imola candidate A geometry/continuity cross-check (offline)

Guidance: #43 (2026-12-19 15:40:00 archive, "AO2 validation protocol" steps 1-7).
No original harness run. No engine change.

## Step 1 — identity (verified)

Source: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run{13,16,17,18}/telem.stdout`

| run | track (telemetry) | vehicle | driver | numVehicles |
|---|---|---|---|---|
| 13 | Imola, 2004 FIA GT Championship Round 8 | 2003 SafetyCar | Shovas | 1 |
| 16 | Imola, 2004 FIA GT Championship Round 8 | 2003 SafetyCar | Shovas | 1 |
| 17 | Imola, 2004 FIA GT Championship Round 8 | 2003 SafetyCar | Shovas | 1 |
| 18 | Imola, 2004 FIA GT Championship Round 8 | 2003 SafetyCar | Shovas | 1 |

Track file: `.../Locations/Imola/4Imol.gdb` / `4Imol.AIW` present. Coordinate cluster confirms Imola (x -417..-724, z 365..419).

## Candidate A (frozen)

First contiguous all-4-wheels surf==2 episode per run (from `nonroad_episodes.md` / raw telem.csv):
run13 n=38 et=36.41-43.89; run16 n=38 et=35.55-43.02; run17 n=39 et=35.74-43.41; run18 n=38 et=35.55-43.00.

## Step 2 — AIW projection (4Imol.AIW, 1124 wp_pos)

Nearest-segment lateral offset (signed, 2D x/z; positive = left of waypoint travel direction; consecutive AIW wp segments, branch-jumps >200m skipped, 1119 segments):

| run | start | q1 | mid | q3 | end |
|---|---|---|---|---|---|
| 13 | -4.84m (x=-417.86 z=418.51 spd=145.3) | -6.65m | -9.48m (-575.45,401.57,151.3) | -8.63m | -12.40m (-718.51,368.57,116.1) |
| 16 | -4.92m | -6.68m | -9.36m (-579.98,400.85,151.2) | -9.62m | -15.08m (-722.68,369.46,114.3) |
| 17 | -4.81m | -6.59m | -9.50m (-574.26,401.74,150.7) | -7.93m | -12.07m (-723.72,365.45,113.3) |
| 18 | -4.95m | -6.67m | -9.35m (-578.90,400.98,151.5) | -8.51m | -12.70m (-721.80,367.23,114.7) |

y vs nearest waypoint y: +0.21 to +0.23m consistently (on surface, not airborne/reset).

**Interpretation:** all four runs follow the same continuous trajectory, 4.8m to ~12-15m off the AIW racing line on the same side, moving along the track direction (Imola main straight/approach; x decreasing -418 -> -723, z decreasing 419 -> 366) at 114-157 km/h, gear 4->3. This is NOT 300m into grass and NOT a teleport/reset path. It is a lateral-offset line near/along the racing corridor (possible road edge / curb / runoff / grass depending on local track width — material unknown).

## Step 5 — temporal continuity

Position finite-difference speed vs telemetry speed (km/h, per-sample intervals):

| run | min | median | p90 | max | samples >25 km/h diff |
|---|---:|---:|---:|---:|---:|
| 13 | 0.2 | 6.9 | 26.7 | 31.6 | 6 |
| 16 | 0.0 | 5.9 | 29.6 | 44.5 | 4 |
| 17 | 0.6 | 6.6 | 21.1 | 33.0 | 2 |
| 18 | 0.2 | 5.3 | 22.1 | 32.9 | 3 |

The >25 km/h diffs occur at isolated samples with variable dt (0.13-0.24s) and 6-11m steps at ~150 km/h; they are consistent with 5Hz sampling interval jitter / coarse finite difference, not position jumps (no dt>2s, no dist>20m, monotonic track-direction progress, no session/reset boundary). Median 5-7 km/h diff is small. **Path is continuous.**

## Steps 3/4 — material/triangle (partially blocked)

- Port ground query (evidence/ao2/point_query.md, temp probe): `imola_t23_candA x=-568.00 z=393.00` (mid-episode, ~9.5m off AIW) -> hit=1, y=-26.914, ter_num=2 (g_ter[0] default), sound=0 DRY, dry=1.0 wet=1.0 res=0 bump=0 legal=1. Same default DRY for control point (-300,420).
- This confirms the port classifies that point as default DRY (no-TDF single terrain). It does NOT identify the original material name/triangle at that point (GMTs are packed in MAS; no MAS/GMT material inspector used here).
- `mTerrainName[16]` / GTR2 v2 shared-map field: not verified (would require confirming GTR2 shared-map layout; #43 notes "do not assume rF1 InternalsPlugin layout is byte-identical to GTR2's shipped map"). Not extracted.

## Step 6 — bounded conclusion

- The candidate A surf=2 episode is **real, continuous driving** (not reset/teleport/tainted like run7). It repeats across 4 runs on the same Imola line.
- It is **not "300m into grass"**; it is ~5-15m lateral to the AIW centerline, on-surface, near the track corridor. Material at that offset is unknown.
- Port returns default DRY at the mid-point (consistent with no-TDF single-terrain path). Original reports surf=2 (sound/enum 2 = grass per shared-memory interface) for the same trajectory - but we cannot confirm the original's physical response (grip/slip/load) differed, and we cannot confirm the material/triangle name.
- Therefore: **no confirmed no-TDF physics defect**. The evidence supports a *classification/label discrepancy candidate* (original sound code 2 at a near-track lateral offset vs port default DRY everywhere on no-TDF) but the physical meaning is not validated. A definitive answer needs either (a) material-name identification for that triangle/point (MAS/GMT inspection) showing it is a grass/runoff material, plus an original response measurement, or (b) original `mTerrainName`/surface data at the point.
- AO2 remains **open/unknown**; narrowed: not a run7-style artifact, not 300m-off-track; candidate is a continuous near-track lateral-offset episode with unresolved material identity.

## Additional content evidence (4Imol.gtr = GMOTORMAS10)

Read-only string scan of `4Imol.gtr` confirms the track contains distinct surface-named GMTs: `GRASSEDGES00-25.GMT`, `GRASSROW00-05.GMT`, `KERBS01-23.GMT`, `GARROAD*.GMT`, `DIRTY_WALL.GMT` etc. (128 material/name strings total matching grass/gravel/kerb/road/runoff/wall). 

Implication: the content *does* distinguish grass/kerb/road by material name. The port's no-TDF path (`track_gdb.c:terrain_for` returns 0 when `g_ter_match_count==0`; single default terrain) assigns the same default DRY to all of them. This is a **confirmed no-TDF surface-classification gap mechanism** (code+content evidence). It is still not a "confirmed physics defect at candidate A" because (a) candidate A's specific material is not mapped, (b) original physical response at candidate A is not measured. But it explains why port would report DRY even on grass-named materials when no TDF exists.
