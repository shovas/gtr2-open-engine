# AO2 run7 position/surface diagnosis (#40 step 1/4)

Source: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run7/telem.csv` (4Monza, port, am_brake coast, nveh=1, Porsche GT3-RS). `log.txt` confirms: `tdf: no TerrainDataFile found; using default terrain for ground`, `1 terrains`, ship HAT `HAT_Dedicated/4Monza.hat` loaded as fallback.

## Finding: surf 2 rows are tied to one fixed off-track position, interleaved with grid/track positions

CSV position scan (rounded): 306 unique positions; two dominant fixed points:
- `(-44.07, -24.51, -334.11)` — 787 rows — **all surf (2,2,2,2)**, speed 0, gear 0 (stationary)
- `(322.54, -26.56, -363.63)` — 98 rows — **all surf (0,0,0,0)**, speed ~0 (grid/start area)

The trace alternates between these two fixed positions (and real moving track positions during the coast, which are surf 0). Examples:
- et 0.750 spd 0.07 surf (0,0,0,0) pos (322.54,-26.56,-363.63) (grid)
- et 0.868 spd 0.00 surf (2,2,2,2) pos (-44.07,-24.51,-334.11) (fixed off-track)
- et 38.050 spd 40.90 surf (0,0,0,0) pos (-476.49,-21.95,-290.21) (moving on track)
- et 38.117 spd 0.00 surf (2,2,2,2) pos (-44.07,-24.51,-334.11) (fixed off-track)

Conclusion for #40 contradiction:
- The 787 surf==2 rows are **not** "normal track driving returning GRASS on a no-TDF default terrain". They are samples at one fixed off-track position (-44.07,-24.51,-334.11) interleaved into the trace.
- This also explains `BAND_MISSING`/failed coast metric: the telemetry stream is contaminated by position-jumping samples (nveh=1 but position oscillates between grid, moving track, and fixed point B).
- The question narrows: why does fixed point B return terrain sound GRASS (2)? On the traced ground path both scene HAT and ship HAT assign ter=0 (`terrain_for` returns 0 when no TDF; `ship_leaf` hardcodes ter=0) and `terrain_of(0)` returns g_ter[0]/default DRY. Possible remaining causes: non-ground terrain source, stale/shared-memory interleaving artifact, or a code path outside hat_surface/ship_hat. Needs step-3 bounded diagnostic (log terrain pointer/index/sound at transition) on a repro to resolve definitively.

## Not claimed
- Not a confirmed physics defect.
- Not evidence that no-TDF terrain is mapped to GRASS generally (the normal track/grid samples in this same run are surf 0).
