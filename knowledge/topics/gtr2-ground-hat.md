# GTR2 ground (HAT) and no-TDF tracks

## Symptom
GTR2 Donington on the MSVC probe build: `session: Race begins` and `perf drive` present, but the
player was relocated every check with `why=crash-track ... wheels 4 without ground 4` (3031
relocations in a bounded run), the car stuck near the start. `nan-pose=0` (finite, not NaN).

## Root cause (evidenced)
- `phys_wheel_surface()` counts wheels with no ground triangle under them; `track_ground()` missed at
  every wheel hub (`tg=0 tri=0 gy=-9999`).
- The ground query uses the HAT (`game/hat.c`), built from the scene's HATTarget meshes
  (`ground_gather()` -> `hat_build()`).
- GTR2 Donington ships **no `.tdf`/TerrainDataFile** (no `terrain.tdf` anywhere in the install;
  `GameData/Locations/Donington` has `.gdb/.grd/.trk/.AIW` but no `.tdf`).
- `tdf_load()` returned early with `g_ter_count==0`, so `terrain_for()` mapped every material to
  `TER_NONE`. `hat_build()` rejects `ter >= ter_count || dry[ter]==0`, i.e. all 29854 triangles
  (`rej_ter=29854, used=0`), and (with no triangles) makes the game's 1-triangle fallback at the origin:
  a degenerate HAT `w=1 h=1 count=1` centred at 0,0 with 8 m cells, while the track is at ~x=386..625,
  z=90..170. Hence every query missed.

Evidence: `$HOME/tmp/opencode/evidence/hat_build_dbg.txt`,
`msvc_gtr2_ground_miss.txt`, `msvc_gtr2_fix26b_rebuildhat_donington.txt`.

## Fix (`game/track.c`)
- `tdf_load()`: when no TDF is found, install a minimal default road-like terrain (dry/wet 1, legal,
  dry sound) so HATTarget ground can be built; log `tdf: no TerrainDataFile found; using default terrain for ground`.
- `terrain_for()`: if no terrain matches but a default exists (`g_ter_count>0 && g_ter_match_count==0`),
  return terrain 0. RF1 (which has a TDF with matches) is unaffected.

## Result
Donington: `track ground: 29854 triangles of the scene, 29447 kept ... 40458 triangles ...` (was 1).
RF1 + GTR2 smokes: `Race begins` + `perf drive`, player-crash=0, nan-pose=0 (MSVC). Zig GTR2 shows 2
occasional AI crash-track recoveries (airborne cars) and 6 Vehicle Removals in 75 s: normal racing.

## Cache key
`ground_key()` hashes `g_ter_count`, each terrain's `dry`/`sink` and the match prefixes, so the stale
degenerate `3Donington.hat` cache is invalidated and rebuilt after the fix.

## Remaining
Native Windows 10/11 GUI click-through is the last acceptance gate (no Windows host here).
