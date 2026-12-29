# Forcing weather on the original GTR2 (wet comparisons)

**Tested 2026-12-29:** a bounded original WineDbg run observed `APP_SLIDER_WETNESS` during one held drag: slider 0→FRACE mode 1/NONE; 1..10→mode 2 with Rain Amount=value/10; 11→mode 0/CHANGEABLE, preserving the last Rain Amount. Hardware watches saw selector 1→2→0 and Rain Amount 0→1. The PLR was unchanged immediately after drag but saved FRACE1→0 and Rain Amount0→1 after Continue. The first two watch launches stopped on harness guards and did not provide a save verdict; the final run did. Exact raw evidence and limits: `evidence/ao4/original_wetness_watch_final_20261229.md`. A scoped port adapter now binds the stock Grand Prix slider; held-menu checks verified 50% and CHANGEABLE previews, unchanged PLR until Continue, exact FRACE/Rain Amount saves and reached mode-2/mode-5 Race sessions. Generic OPTIONS and Back to Main Menu preserved the unsaved PLR in guarded runs, but OCR stopped before summary reentry; live cancellation readback and physical rain-intensity parity remain unverified. See `evidence/ao4/gtr2_stock_rainfall_binding_20261229.md`.

**Tested 2026-12-29 (historical negative boundary):** the first controlled
stock slider drag changed NONE to CHANGEABLE, but the PLR remained
byte-identical immediately and after BACK. This located the later Continue
save boundary found above; see `evidence/ao4/original_rainfall_slider_20261229.md`.
The stock Grand Prix control is a slider, not the weather spinner.

**Tested 2026-12-29:** a controlled original Race Weekend saved-FRACE 0→1
one-byte contrast, with QUICK=1 and CURNT=0 at input, changed the reached
Qualify2 session from generated/read weather (30.0/38.3 °C) to no observed
target-path weather access and Dry 20/20 °C; CURNT became 1 by monitor. This
supports the behavioral FRACE mode choice but does not identify the internal
copy instruction. The port's scoped FRACE binding then produced a generated
Practice1 block at 19.79/18.42 °C, read back as monitor 20/18 °C, for
FRACE0/QUICK1; FRACE1/QUICK0 used fixed dry 25/24 °C without a generated file.
The port sessions used a different track/session from the original comparison;
temperature parity remains untested. Exact evidence:
`evidence/am3/weather_mode_contrast_20261229.md` and
`evidence/ao4/gtr2_weather_mode_binding_20261229.md`. Avoid repeating plain
`gtr2nav+carlog`: it does not set telemetry stage 2; `journey carlog` did.

**Correction from 2026-12-29:** weather-file input attribution remains
unresolved. Run 435 installed a rainy forecast file, but the Race monitor
showed Dry/Sunny and the game rewrote the file on load with `Conditions=0`
(raw input and after-load hashes: `../open-gtr2-evidence/b2_session_checkbox_20261227/run435/`).
This proves a rewrite and no observed effective rainy state; it does not
distinguish “seed not read” from “read then replaced/overridden.” Mode 4 is
not a deterministic seed in these observations: run 429 showed Wet despite a
dry-seeded file. Run 433 requested 22.4/21.0 °C from a wet-seeded mode-4 file
but telemetry stayed 20.0/20.6 °C. Do not infer effective wetness or
temperature from installed bytes alone.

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

## Correction 2026-12-29 — run 217 seed input was not captured

- Run 217 telemetry ambient/track = **21.2 / 30.3 °C**, unlike cited dry runs,
  but its retained bundle has no input file, pre/post hash, or read trace. It is
  an observed shift correlated with the old seed attempt, not proof that the
  seed was read. Its described `Conditions=0.97` / wetness `1.00` are fractions
  under a percentage file format; if those were the actual bytes they would
  encode a dry condition. The exact input bytes are not preserved.
- A 2026-12-29 read-only PE trace found an internal selector-0 path that can
  generate and write `weather.txt` during `Game::Init`, plus a distinct
  selector-0 session-restart path that loads a `Weather` block. The mapping
  from result metadata `FRACE Weather=0` to the internal selector's exact copy
  instruction and the file content consumed by 217/435/453/454 remain unresolved.
  A later session did observe generated-file write/read with FRACE0, and the
  controlled FRACE1 contrast above followed it. Do not repeat weather seeds
  or fuel comparisons without an independently controlled effective-weather plan.
  Evidence: `../evidence/am3/fuel_weather_source_reproducibility_20261229.md`.
- 2026-12-29 historical negative attempt: one guarded original launch reached the
  verified main menu, but the previously used Race Weekend click / Return /
  click sequence did not advance. The filtered trace had no candidate
  `weather.txt` event before a session, and no session telemetry/result exists.
  Saved Config.ini, PLR and install weather hashes matched before/after. Do not
  repeat that route; a later focused-hover/OCR-guard-repaired route did reach
  Qualify2 and observe write/read. The menu-only attempt was never a no-read
  conclusion.
  Evidence: `evidence/am3/fuel_weather_runtime_read_trace_20261229.md` and
  `../open-gtr2-evidence/am3_fuel_weather_read_trace_20261229/SHA256SUMS`.
