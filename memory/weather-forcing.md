# Forcing weather on the original GTR2 (wet comparisons)

2026-12-22. Read when the original side needs rain/wet track (queue 3, AO4).

- **The mechanism is `weather.txt` inside the install + `Weather="0"`**, not the
  rFactor PLR values `Weather="2"`/`Rain Amount`. GTR2 reads
  `<install>/UserData/LOG/weather.txt` (case-insensitive on Windows; the scratch copy
  has `UserData/Log/`) when the mode's `Weather` key is 0 for `FRACE`, `CURNT`,
  `PRACT`, `TIMET` and `CHAMP`; 24 Hour uses FRACE/CURNT. Documented live in the local
  read-only reference `/home/agentshare/gtr2-agent-tools/docs/ui-navigation.md`
  (weather-forcing section) and `scripts/gtr2-weather.py`: their sunny file gave
  monitor track/ambient 42/40 (default 20/20); rainy/stormy gave 33/31 with a rain
  forecast icon. (observed there; tested their harness)
- **Why the worker's 214/215 runs showed dry times:** they edited PLR `Rain Amount` and
  `FRACE Weather="2"` (rFactor 1.255 semantics, from spec_meteo) - the wrong GTR2
  mechanism. The scratch PLR's `CURNT Weather` ended as `2` while the backup had `1`
  (the game wrote it during a run), so never trust PLR values alone: verify effective
  conditions from the telemetry map's `ambient,tracktemp` and a monitor/weather-icon
  screenshot. (observed: runs 214/215 telemetry ambient 20.0/track ~27, no wet brake
  effect; `evidence/an2/planner_review_20261222b.md` §4)
- **Weather file format** (our own generated file; do not copy a file from agentshare
  into the repo; keep it in the scratch install and restore/remove after):
  `Weather { TestDay { Conditions=.. AmbientTemp=.. Minute=0.00 { ... } ... } ...
  Race { Conditions=.. AmbientTemp=.. Minute=0.00 { ... } ... } }` (percent
  conditions; high = rain). The rFactor-family law is `h = min(1,(c-0.70)/0.30)` so
  Conditions 95-100 gives full wet; GTR2's mapping may differ slightly - verify with
  the positive control (temperatures + weather icon + brake effect). (observed:
  agentshare format; spec_annexes_physique 6.2-6.3 for the law)
- **Action:** add `ORIG_WEATHER_FILE` (or generated conditions) to `scripts/am_diff.sh`:
  back up the scratch install's `weather.txt`, install the generated one, set all five
  mode Weather keys to 0 byte-preservingly, run, restore both; record effective
  ambient/track temps and a weather screenshot. Then rerun the original dry/wet brake
  at 100 with cold discs (port wet/dry = 1.124 already) and later the AO4 wet evidence.
  (planned, worker unit)

## Update 2026-12-22c — percent units, not fractions; mode 0 read the seeded file

- The worker's forecast attempt (`ORIG_WEATHER_FILE=1`, mode 0, run 217) **did** read the
  seeded file: telemetry ambient/tracktemp = **21.2 / 30.3** vs every dry run's
  20.0 / 26.8-27.1. The brake stayed dry because the seeded values were fractions
  (`Conditions 0.97`, wetness `1.00`): GTR2's weather.txt uses **percentages**
  (`Conditions=79.59` in the agentshare rainy file; `Conditions=10.53` in the game's
  own `UserData/Log_Dedicated/weather.txt`; our `game/weather.c` writes `100*`).
  `0.97` -> c=0.0097 -> rain h=(c-0.70)/0.30 = 0 -> dry and sun-heated track.
  (tested: run217 telem.csv vs dry runs; observed after run: the game rewrites its own
  forecast file at some point - that does not prove the seed was not read at load)
- Mode 4 runs regenerate their own forecast (run 216: ambient 20.0) - mode **0** is the
  one to use in GTR2. The `ORIG_WEATHER_FILE` PLR edit exists in `scripts/am_diff.sh`;
  the forecast file generation/install/backup/restore was **not committed** - add it.
- Retry: all 8 session blocks, `Conditions=98.00` (or 100), `OnPathWetness=100.00`,
  `OffPathWetness=100.00`, AmbientTemp/TrackTemp ~20, minute sub-blocks same; install
  as scratch `UserData/Log/weather.txt`, record hash, restore after. Positive control:
  ambient/track shift + wet brake ~1.12x (3.09 vs 2.75 s). (`evidence/an2/
  planner_review_20261222c.md` §3)
