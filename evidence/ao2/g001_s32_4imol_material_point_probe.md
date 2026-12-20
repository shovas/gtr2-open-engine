# G001 §3.2 — 4Imol named-material ground points (pre-fix, port probe)

Method (bounded, temp, reverted): added a temporary probe in `ground_gather` (`game/track_gdb.c`) logging first centroid per surface-family material name (grass/green/gravel/sand/kerb/curb/rumble/road/asphalt/tarmac/concrete/pit) with its `terrain_for()` result. Built linux normal, loaded 4Imol (`track=4Imol veh=03064_NGT_PORSCHE_GT3.car race drive hatdump`) under Wine/Xvfb with `--root Z:$GTR2Steam --run Z:$RUNDIR`. Captured 37 `AO2_MAT` lines from stdout. Probe reverted and dist rebuilt clean after capture.

Track: Imola 4Imol (no TDF; `track_terrain_manifest.json` confirms 4Imol has no .tdf). Log also shows `tdf: no TerrainDataFile found; using default terrain for ground`.

## Sampled points (all ter=0 = g_ter[0] default no-TDF terrain)

| material name | family (name) | ter | cx | cy | cz |
|---|---|---:|---:|---:|---:|
| ROADGAR | road/pit | 0 | -228.662 | -27.651 | 422.907 |
| ROADGRD1 | road | 0 | -241.853 | -27.645 | 398.009 |
| ROADPITCEMENT | road/pit/concrete-named | 0 | -173.113 | -27.720 | 408.091 |
| ROADPITYELLOW | road/pit | 0 | -180.662 | -27.711 | 404.089 |
| ROADPITARROW1 | road/pit | 0 | -184.381 | -27.708 | 397.115 |
| B3ROAD | road | 0 | -300.706 | -27.578 | 406.889 |
| ROADGRD2 | road | 0 | -274.714 | -27.628 | 403.355 |
| ROADPITYELLOW1 | road/pit | 0 | -274.101 | -27.627 | 416.543 |
| ROADPITARROW | road/pit | 0 | -314.348 | -27.534 | 416.270 |
| ROADPITPLAIN | road/pit | 0 | -250.982 | -27.639 | 417.673 |
| GRASSA | grass | 0 | -221.718 | -27.663 | 386.409 |
| GRASSD | grass | 0 | -292.410 | -27.597 | 396.511 |
| GRASSE | grass | 0 | -183.289 | -27.714 | 379.333 |
| ROAD | road | 0 | -374.530 | -27.381 | 410.942 |
| ROAD4 | road | 0 | -434.019 | -27.238 | 406.541 |
| ROAD2 | road | 0 | -394.318 | -27.335 | 410.349 |
| ROAD3 | road | 0 | -397.112 | -27.328 | 410.191 |
| B2ROAD | road | 0 | -496.886 | -27.085 | 399.385 |
| B1ROAD | road | 0 | -661.894 | -26.680 | 371.045 |
| GRASSB | grass | 0 | -619.563 | -26.793 | 394.272 |
| GRASSC | grass | 0 | -683.586 | -26.634 | 384.422 |
| ROADGRIDBLEND | road | 0 | -30.332 | -27.928 | 365.650 |
| SANDO | sand/gravel-family name | 0 | 453.326 | -28.630 | 473.428 |
| LGROAD | road | 0 | 630.670 | -26.872 | 413.766 |
| B1ROAD3 | road | 0 | 584.021 | -25.118 | 361.027 |
| LGROAD4 | road | 0 | 634.790 | -26.915 | 397.034 |
| ROADPATCH | road | 0 | 48.351 | -0.071 | 17.825 |
| ROADGREEN | road | 0 | 21.823 | 0.322 | -8.488 |
| ROADWHITE | road | 0 | -442.847 | -12.593 | 9.612 |
| LGROAD3 | road | 0 | -564.433 | -17.656 | -103.453 |
| GRASSEDGE4 | grass | 0 | -34.043 | -27.926 | 354.302 |
| GRASSEDGE5 | grass | 0 | 3.102 | -0.038 | 8.989 |
| ROADPIT | road/pit | 0 | -1077.472 | -27.021 | -349.063 |
| GRASSTERRA | grass | 0 | -403.255 | -28.242 | 485.013 |
| GREENWATER | green-named (non-road) | 0 | -419.291 | -30.187 | 504.549 |
| GRASSVA | grass | 0 | -405.329 | -26.982 | 427.696 |
| GRASSVB | grass | 0 | -419.428 | -27.159 | 463.408 |

## Terrain properties (ter=0, default no-TDF)

From code (`game/track_gdb.c` no-TDF fallback): `sound=0 (DRY) dry=1.0 wet=1.0 resistance=0 bump_amp=0 bump_len=0.1 coll_frict=0 legal=1` (also confirmed by prior `evidence/ao2/point_query.md` ground queries). Since every sampled material resolves to ter=0, every one gets these identical road-like properties.

## Conclusion (G001 §3.2 pre-fix)

- Real 4Imol ground materials spanning road, pit, grass, sand/gravel-name, and green-named families all resolve to **ter=0 default DRY** on the no-TDF track.
- This is the measured pre-fix state requested by G001 §3.2 (named material points + same default terrain). No kerb/curb-named HAT triangle appeared in the first-200-name sample; kerb family exists in MAS names (inventory) and would map to ter=0 by the same code path.
- Confirms §3.1 mechanism on real loaded geometry: no-TDF -> `terrain_for` returns 0 for all materials -> uniform road-like physics.

## Post-fix (G001 §3.3 name-based no-TDF fallback) — same points

Same probe method, after §3.3 code (`track_gdb.c`: no-TDF creates 4 terrains road/grass/gravel/kerb; `terrain_for` uses name-family classification when `g_ter_match_count==0`; TDF path unchanged).

| material name | ter (pre) | ter (post) | class |
|---|---:|---:|---|
| ROADGAR | 0 | 0 | road/default |
| ROADGRD1 | 0 | 0 | road/default |
| ROADPITCEMENT | 0 | 0 | road/default |
| ROADPITYELLOW | 0 | 0 | road/default |
| ROADPITARROW1 | 0 | 0 | road/default |
| B3ROAD | 0 | 0 | road/default |
| ROADGRD2 | 0 | 0 | road/default |
| ROADPITYELLOW1 | 0 | 0 | road/default |
| ROADPITARROW | 0 | 0 | road/default |
| ROADPITPLAIN | 0 | 0 | road/default |
| GRASSA | 0 | 1 | grass |
| GRASSD | 0 | 1 | grass |
| GRASSE | 0 | 1 | grass |
| ROAD | 0 | 0 | road/default |
| ROAD4 | 0 | 0 | road/default |
| ROAD2 | 0 | 0 | road/default |
| ROAD3 | 0 | 0 | road/default |
| B2ROAD | 0 | 0 | road/default |
| B1ROAD | 0 | 0 | road/default |
| GRASSB | 0 | 1 | grass |
| GRASSC | 0 | 1 | grass |
| ROADGRIDBLEND | 0 | 0 | road/default |
| SANDO | 0 | 2 | gravel/sand |
| LGROAD | 0 | 0 | road/default |
| B1ROAD3 | 0 | 0 | road/default |
| LGROAD4 | 0 | 0 | road/default |
| ROADPATCH | 0 | 0 | road/default |
| ROADGREEN | 0 | 0 | road/default |
| ROADWHITE | 0 | 0 | road/default |
| LGROAD3 | 0 | 0 | road/default |
| GRASSEDGE4 | 0 | 1 | grass |
| GRASSEDGE5 | 0 | 1 | grass |
| ROADPIT | 0 | 0 | road/default |
| GRASSTERRA | 0 | 1 | grass |
| GREENWATER | 0 | 1 | green (no road marker) |
| GRASSVA | 0 | 1 | grass |
| GRASSVB | 0 | 1 | grass |

Result: grass-named materials -> ter 1 (grass, sound=GRASS dry=0.6 wet=0.35 res=2.0 bump_amp=0.02 bump_len=2.0), SANDO -> ter 2 (gravel/sand, sound=GRAVEL dry=0.55 wet=0.35 res=6.0 bump_amp=0.03 bump_len=1.5), road/pit names remain ter 0 (default DRY). ROADGREEN stays road (contains "road"). GREENWATER classified as green/grass (no road marker) - heuristic assumption.
Values are explicit assumptions (PARTIAL, not original parity). TDF path untouched.

## G001 §3.4 gate (post-fix)

- GTR2 normal gate: `scripts/smoke_gtr2_wine.sh --mode normal --timeout 150 --jobs 1` => **PASS 3/3** (donington_viper, barcelona_bmw, dubai_porsche), `result pass=3 fail=0 total=3 elapsed_s=451`, EXIT 0. Track logs show `4 terrains` on no-TDF tracks (was 1). Log: `${TMPDIR:-/tmp}/open-gtr2/evidence/ao2/g001_s33_gate.stdout`.
- Drive-check (pre-registered direction: grass/sand should show higher resistance/lower effective grip than road after fix): not run in this session (would need a dedicated off-road drive setup). Mechanism evidence is in place (grass ter=1 res=2.0 dry=0.6 vs road ter=0 res=0 dry=1.0; gravel ter=2 res=6.0 dry=0.55); physical response difference is implied by terrain coefficients but not measured as a timed drive here.
