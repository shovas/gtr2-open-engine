# Forcing weather on the original GTR2 (wet comparisons)

**Correction from 2026-12-27:** the historical file-forcing claims below do
not reproduce reliably in this Wine test copy. Run 435 installed the exact
rainy forecast file cited below, but the Race monitor showed Dry/Sunny and
the game rewrote the file on load with `Conditions=0` (raw input and after-load
hashes are in `../open-gtr2-evidence/b2_session_checkbox_20261227/run435/`).
Mode 4 is also not a deterministic seed here: run 429 showed Wet despite a
dry-seeded file. A wet-seeded mode-4 file in run 433 requested 22.4/21.0 °C,
but telemetry stayed 20.0/20.6 °C. Do not infer effective wetness or
temperature from those installed file bytes alone.

The current defensible original wet mode is Weather=2: run 419's monitor
showed Wet, and `docs/specs/spec_annexes_physique.md` §§6.2–6.3 specifies
Conditions 0.82, rain 0.40 and initial on/off wetness 0.40. The original map
still has no validated direct wetness field (`surf_*` stayed zero). Port
Weather=2 plus `wcond=0.82` directly read back `w_on=w_off=0.400` in run 437;
the stop was 2.936 s at 19.5/20.4 °C ambient/track. The original Weather=2
wet series averaged 3.207 s at 20.0/20.6 °C (n=3). This is a first,
near-temperature-matched comparison, still provisional. Port runs437/438
averaged 2.938 s with direct 0.400 wetness at 19.5/20.4 °C; same-mode port
dry run439 read 0.000 and stopped in 2.713 s at 19.5/21.4 °C. A temperature-
matched original dry state is still open. Full evidence, rejected attempts
and next steps:
`evidence/am_brake/b2_weather_method_20261224.md`.

Audit note (2026-12-27): the preserved original `run423` monitor visibly says
Wet, its telemetry is 20.0/20.6 °C near 100 km/h, and its result is 3.197 s.
The run folder lacks weather input provenance, so do not add it to the
controlled Weather=2 mean yet. `run422` visibly says Dry at 10.9/20.0 °C.

Weather=1 dry-control result (tested 2026-12-27): original run440 used
Weather=1 / Rain Amount=0; the Race monitor said Dry, telemetry was 20.0/27.0
°C at 100 km/h, and braking was 2.678 s. Port run440 used weather=1 /
wcond=0.65; dryline read zero and telemetry was 22.4/23.0 °C with a 2.735 s
stop. Both are verified dry states, but the 4 °C track-temperature mismatch
means their brake times are not a controlled cross-engine comparison. See
`evidence/am_brake/b2_weather_method_20261224.md`.

Direct PLR start-time insertion is paused after three single-run attempts:
`FRACE RaceStartingTime=600`, unprefixed `RaceStartingTime=600`, and
spec-derived `QUICK RaceStartingTime=600`. All were removed during profile save;
run443 stayed at 20.0/27.0 °C and stopped in 2.683 s. The settings spec says
`GPRIX` copies `QUICK` into `CURNT`, but the installed PLR uses `FRACE` for its
race mode and the owned executable has no literal start-time key. The exact
serialized reader contract remains unresolved; do not repeat direct writes
until it is established or a runtime time-of-day readback is available. See
`evidence/am_brake/b2_weather_method_20261224.md` and the linked run443 bundle.
Port parity remains unverified.

Port probe 440 (tested 2026-12-27): `weather=1 wcond=0.65` read
`w_on=w_off=0.000`, with ambient/track 22.4/23.0 °C and a 2.735 s 100→0
stop. The full crossing was captured before the harness timeout (rfpc rc=124).
This establishes a port dry state, not temperature match to original run422.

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
