# AO2 terrain classification inventory (step 1-2, read-only)

## Corpus (local GTR2Steam install)

- Scanned: `GameData/Locations/*/*.gdb` (34 GDBs, 34 track variants).
- `TerrainDataFile` in GDB: **0/34** (no key present).
- `.tdf` files anywhere under `GameData/Locations`: **0**.
- Manifest: `evidence/ao2/track_terrain_manifest.json` (per-GDB relative path, tdf name/exists, blocks/materials).

Result: **all 34 installed GTR2 tracks are no-TDF**. There is no explicit-match / unmatched-material / TDF-present split in this corpus; the only case present is no-TDF.

## What the spec establishes (source: `docs/specs/spec_circuits.md` §3.1-3.2)

- GDB names TDF via `TerrainDataFile` (relative to GDB folder; extension replaced by `.tdf`); default name `terrain.tdf` in TracksDir.
- `[FEEDBACK]` blocks define terrain properties (`Dry`, `Wet`, `Resistance`, `BumpAmp`, `BumpWavelen`, `Sink`, `Wear`, `Legal`, `CollFrict`, sparks/scraping/sound/reactions). Material match: first FEEDBACK block (file order) whose `Materials` prefix begins the material name (case handling as in code). 
- Spec notes observed defaults/examples but does not define original behavior when **no TDF file exists** (no-TDF case is not evidenced in spec text quoted here).

## What the port does (source: `game/track_gdb.c` `tdf_load`/`terrain_for`)

- `tdf_load`: if no `TerrainDataFile` resolves and no `terrain.tdf` found, installs a single default road-like terrain (`dry=1.0, wet=1.0, legal=1, wear=1.0, bump_len=0.1, top_speed=1/104, fx_block=-1, ter_sound dry`) and logs `tdf: no TerrainDataFile found; using default terrain for ground`. No FEEDBACK/material matches (`g_ter_match_count==0`).
- `terrain_for`: when `g_ter_count>0 && g_ter_match_count==0` returns terrain 0 for all materials; otherwise `TER_NONE` when no match.
- Effect: on all 34 GTR2 tracks every material maps to the same default terrain (road-like grip/rolling/legality/sound) — a port fallback to keep HAT ground buildable (see `knowledge/topics/gtr2-ground-hat.md`), **not evidence of original no-TDF semantics**.

## What original binary has demonstrated

- Not observed in this session. `knowledge/topics/gtr2-ground-hat.md` records the port-side Donington no-TDF symptom/fix only.
- Because all 34 installed GTR2 tracks are no-TDF, original GTR2 necessarily runs these tracks under its own no-TDF handling; observing original wheel/surface response on a known non-road material (grass/gravel/curb) on any of these tracks would directly evidence original no-TDF semantics.

## Next (per #38 step 3, runtime, not done)

- Pre-register one discriminating test on a no-TDF track with accessible non-road regions (candidate: 4Monza or 4Imol, both have valid runtime recipes; 4Monza known-good for port start). Identify a specific material/region via track geometry/material inspection + telemetry (not appearance alone). Compare original vs port for grip/rolling resistance/legality/sound on same surface with controls from #38.
- Blocker: original harness start/input flake (3/3) and 4Imol port grid-stationary (gear stays 0) must be resolved/avoided; 4Monza port path works.
