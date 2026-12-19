# AO2 offline surface-code analysis (#39)

## 1) Provenance (manifest covers full GTR2Steam install)

- Manifest `evidence/ao2/track_terrain_manifest.json` was generated from `GameData/Locations/*/*.gdb` (34 GDBs). Rechecked 2026-12-19: `find GTR2Steam -iname "*.tdf"` => **0 files** (whole install, not just Locations). No non-Location TDF exists. The 34-track "all no-TDF" conclusion holds for the full installed GTR2Steam corpus.

## 2) Surface-code source mapping (code evidence)

- Telemetry/export field `surface`/`surf_*` comes from `w->terrain->sound` (`game/physics_state.c:411`: `out->surface[i] = w->contact && w->terrain ? w->terrain->sound : -1;`; FFB path same at `:445/:533`).
- `TrackTerrain.sound` enum (`game/track.h`): `TERRAIN_SOUND_DRY=0, WET=1, GRASS=2, DIRT=3, GRAVEL=4, RUMBLE=5` (+ own-collision variants 6-8). `ter_sound()` sets rolling/skid/hit sound ids from this enum (`game/track_gdb.c`).
- Physics uses the `TrackTerrain*` object itself (`game/physics.c` keeps/uses `w->terrain`), not the sound code. Distinct sound code does **not** by itself prove distinct grip/rolling resistance/legality; distinct physics would require different `TrackTerrain` property values (dry/wet/resistance/roughness/bump/collFrict/legal etc., see `docs/specs/spec_circuits.md` §3.2 and `spec_pneu_joueur.md`).

## 3) No-TDF port behavior (code evidence)

- `tdf_load()` (`game/track_gdb.c`): when no `TerrainDataFile` resolves and no `terrain.tdf` exists, installs **one** default terrain (`dry=1.0 wet=1.0 legal=1 wear=1.0 bump_len=0.1 top_speed=1/104 sound=DRY`) into `g_ter[0]`, sets `g_ter_count=1`, logs `tdf: no TerrainDataFile found; using default terrain for ground`. No FEEDBACK/material matches (`g_ter_match_count==0`).
- `terrain_for()` returns `0` for all materials when `g_ter_count>0 && g_ter_match_count==0`; returns `TER_NONE` when no terrain. `track_build.c` assigns per-material `terrain_for(name)` to each triangle. Therefore, for the 34 no-TDF tracks the port maps **all mesh materials to the same default terrain object (index 0, DRY sound)**.

## 4) Existing telemetry surface codes (scratch evidence)

Files with any non-zero surf code (scan of `${TMPDIR:-/tmp}/open-gtr2/evidence/**/telem.csv`):

| file | codes (count) | n rows |
|---|---|---:|
| am_brake/port/run7/telem.csv (4Monza port) | 2:3148, 0:1620 | 1192 |
| am_diff/original/run1/telem.csv | 0:1779,5:8,2:501 | 572 |
| am_diff/original/run2/telem.csv | 0:1777,5:5,2:502 | 571 |
| am_diff/original/run3/telem.csv | 0:1783,5:6,2:503 | 573 |
| am_diff/original/run13/telem.csv (T23 4Imol) | 0:495,2:412,4:25 | 233 |
| am_diff/original/run16/telem.csv (T23 4Imol) | 0:477,2:318,4:93 | 222 |
| am_diff/original/run17/telem.csv (T23 4Imol) | 0:483,2:471,4:42 | 249 |
| am_diff/original/run18/telem.csv (T23 4Imol) | 0:478,2:384,4:26 | 222 |
| am_diff/original/run19/telem.csv | 0:1943,2:753 | 674 |
| am_diff/original/run20/telem.csv | 0:2626,2:246 | 718 |
| am_diff/original/run21/telem.csv | 0:2564,2:336 | 725 |
| am_diff/original/run22/telem.csv | 0:2281,2:631 | 728 |
| am_diff/original/run26/telem.csv | 0:2159,2:1393 | 888 |
| am_diff/original/run27/telem.csv | 0:3005,2:415 | 855 |
| am_diff/original/run28/telem.csv | 0:2982,2:382 | 841 |
| am_diff/original/run29/telem.csv | 0:2667,2:669 | 834 |
| am_diff/original/run30/telem.csv | 0:2897,2:451 | 837 |
| am_diff/original/run32/telem.csv | 0:2668,2:672 | 835 |

Observed non-zero codes: 2,4,5 (grass/gravel/rumble by enum name).

## 5) What this means / contradiction to resolve

- Original runs on 4Imol/other no-TDF tracks show non-zero surface codes (2/4/5). This proves original distinguishes surface *categories* on these no-TDF tracks.
- Port run7 (4Monza, no TDF) also shows surf==2 for 787 rows (all wheels 2) while stationary at et~157s, speed 0, gear 0 (late in run; result `BAND_MISSING peak=186.0 coast=11`). This contradicts the naive expectation from (3) that every port no-TDF triangle maps to terrain 0 / sound DRY. Possible explanations (NOT resolved): a non-ground/HAT-ship surface path supplies a different terrain object; the wheel is on a surface whose terrain index is not 0; or a non-default terrain exists despite no TDF. **Unresolved — needs a targeted debug/read of the actual terrain pointer/sound at that contact, not inference.**
- Because of that contradiction, existing run7 surf codes cannot be used as "port maps all to DRY" evidence without explanation.

## 6) Comparisons that can be trusted (per #39)

- **Not trusted for no-TDF terrain semantics:** any conclusion that "port is wrong because it uses DRY for everything" based only on code reading — port run7 shows non-DRY codes, so the actual runtime mapping is not yet understood.
- **Trusted as observation:** original emits surf 2/4/5 on no-TDF tracks; port emits surf 2 on 4Monza run7. Both sides distinguish at least some non-road surface categories at the telemetry-surface level.
- **Not trusted for physics parity:** surface code alone (sound enum) does not prove grip/rolling/legality differences; and run7 was a failed/coast run (BAND_MISSING). T23 original 4Imol runs contain surf 2/4 but were accel/brake timing captures, not controlled same-surface A/B.
- **No runtime A/B available:** original harness start/input regressed (3/3, `engine still dead after starter S`; repro with T23-like 5Hz cmd also fails). Port 4Imol grid-start gear-stuck (am_brake brake mode). So no new controlled comparison runnable now.

## 7) Next experiment required (smallest, pre-registered)

Prereq: a working capture path (fix original starter/ignition stall OR use port-only plus a separately captured original trace on a working harness).

Smallest falsifying test (one surface, one condition):
- Track: 4Monza (known-good port start). Locate a reproducible grass/gravel contact point (surf code 2 or 4) by driving off-track at low speed with telemetry.
- Control: same car/setup, same speed band, same surface code confirmed by telemetry on both sides.
- Measure: longitudinal decel (coast-down) and/or lateral slip response on that surf code vs on surf 0 at matched speed; record surf/grip/wheel_load/slip channels.
- Pass/fail (pre-registered): if port surf==2 uses default DRY terrain properties (same grip/rolling as surf 0 within noise), that confirms the no-TDF default-terrain collapse is a real physics defect on no-TDF tracks; if surf==2 shows materially different grip/rolling matching original, the defect is narrower (mapping/sound only).
- **Blocked by:** original harness regression (#38 step 6 repro failed) and need for a controlled off-track maneuver script. No engine change proposed until this is measured.
