# GTR2 car physics files (`.car` / `.hdc` / `.eng` / `.tyr` / `.grb`) — K12

## The chain
- `GameData/Teams/**/<car>.car` — the vehicle file (no sections): `HDVehicle=<stem>.hdc`, `Graphics=*.CAS`,
  `Sounds=*.aud`. The physics is the **`.hdc`** ("high-detail Car parameter file", plain ASCII text, CRLF):
  sections `[GENERAL] [FRONTWING] [REARWING] [BODYAERO] [DIFFUSER] [SUSPENSION] [CONTROLS] [ENGINE]
  [DRIVELINE] [FRONTLEFT] [FRONTRIGHT] [REARLEFT] [REARRIGHT]`.
- The `.hdc` points onward: `Normal=<engine stem>` in `[ENGINE]` -> engine file; `TireBrand=<stem>` ->
  tyre file ("references *.tyr file" — the hdc's own comment); `GearFile=<name>.grb` (has a dot, used as-is).

## Extensions differ per game (the K12 bug)
| reference | rFactor 1 | GTR2 |
|---|---|---|
| engine (`Normal=`) | `Form06_Engine.ini` | `Viper_V10_655.eng` |
| tyres (`TireBrand=`) | `*.tbc` | `*.tyr` (`Dunlop_NGT.tyr`) |
| gears (`GearFile=`) | `.INI`-style | `.grb` (already dotted) |

The formats are the **same families**: `.eng` carries `RPMTorque=(rpm, ...)` lines exactly like rFactor's
engine `.ini` (64 points in the Viper's); `.tyr` carries `[SLIPCURVE] Name=/Step=/Data:` exactly like
`.tbc`; `.grb` carries `[GEAR_RATIOS] ratio=(a,b)` which `load_gears()` already parses.

## Symptoms when the extensions don't match (before commit `f3a64fb`)
- `physics, reading notes: engine not found (X.INI); engine: no RPMTorque point; tyres not found (…);
  tyres: the port's default compound; the port's fallback: EngineInertia`
- vehicle sheet: `engine …:0.0 kW at0 rpm,0.0 N m at0 rpm` -> **no torque**: after the green the field
  launches (`st=4`, `thr=0.99`, `brk=0`) but every car stays at `v=0`, rpm pinned, until Vehicle Removal
  retires them (`ret=2`); the player's `fxdrive` shifts gears but never moves. Catalog shows `0 TBC`.
- RF1 on the same build races normally (AI paths 3.4-4.8 km, `ai_lap_max=1`) — that contrast isolated it.

## The fix (commit `f3a64fb`)
- `game/physics.c` `engine_text()`: the engine lookup tries `.INI` then **`.eng`** (same `find_from_hdv`).
- `game/content.c` `visit_vehicles()`: the TBC registry collects `*.tbc` **and `*.tyr`** (same
  brand-name match in `vref_tbc_find`, `game/vehrefs.c`).

## Other GTR2 layout facts (same investigation)
- **No `.rFm` files anywhere in GTR2Steam** — series are `SIM_*.gdb`/`Championships` + `KnownRFMs.ini`;
  tools that iterate `g_rfms` (e.g. `upsurvey`) survey **0 cars** on GTR2 (use the catalog scan line
  `rFm scan:145 VEH …145 accepted` instead).
- Catalog reference counts differ by format: GTR2 `43 HDV,0 GEN, …0 TBC` (GTR2 has no `.gen`/`.tbc`;
  the "VEH missing a file" count is the `.gen` reference, benign). After the fix the registry also
  picks up `.tyr`.
- GTR2 `GameData/` has no `Vehicles/` folder: cars live under `GameData/Teams/**`.

## Evidence
- `evidence/k12_gtr2_after_fix.txt` (GTR2 quick PASS: `ai_path=3361 player_path=67 green=1`),
  `evidence/k12_rf1_regression.txt` (RF1 unchanged), `evidence/k12_gtr2_normal.txt`,
  `evidence/k12_upsurvey_gtr2{,b}.stdout`, `k12_catalog_rf1.stdout`, `k5_logprobe.stdout`,
  `k12_rf1_logprobe.stdout` (RF1 ai0 `st=4 v=8.1→40.4 wp 42→398` vs GTR2 frozen).
