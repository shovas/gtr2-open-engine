# Wet-brake clean protocol: port wet/dry factor 1.124; the original's weather cannot be forced (2026-12-22)

Queue row 3 of `docs/MISSION.md` (AO4 decision evidence + the clean brake-at-100 protocol).

## Port arm (clean, cold discs, brake pressed at 100 km/h)

Same recipe both arms (`scripts/am_brake.sh --engine port --mode brake --track 4Monza
--veh 03064_NGT_PORSCHE_GT3.car`), the brake pressed at the 100 km/h crossing:

- dry (recorded 2026-12-21, runs 770-772, `--hold 6.8 --brake-at 14.9`): **2.752 s, spread
  0.012 (n=3)**;
- wet `--wcond 1.0` (runs 784-786, `--hold 9.2 --brake-at 17.1` - the wet car accelerates
  slower, so the press is later but at the same 100 km/h): **3.093 s, spread 0.003 (n=3)**.

**Wet/dry brake factor = 3.093 / 2.752 = 1.124** (the full-wet stop is 12.4 % longer).
Both arms have cold discs at the press and the same peak (~108-110 km/h just after it, the
throttle-release/brake-build transient). The wet acceleration phase is longer, so the gear at
the press may differ - a secondary term not separated here. A pressure-only pilot at the
default brake time (runs 780-782, peak 77.8 km/h) was discarded: the wet car never reached
100 km/h there.

## Original arm: the weather cannot be forced from the PLR (blocked)

Two levers were tried, both on one full brake run each (brake at the live 100 km/h crossing,
same car):

| lever | run | 100->0 |
|---|---:|---:|
| dry baseline (runs 130-133) | - | 2.694 s, spread 0.054 (n=4) |
| `[ Race Conditions ] Rain Amount="1.0"` (`ORIG_RAIN_AMOUNT=1.0`) | 214 | 2.718 s |
| `FRACE Weather="2"` (Raining; `ORIG_WEATHER=2`, spec_annexes_physique 6.2) | 215 | 2.659 s |

Both are inside the dry spread: no wet effect. The race-weekend flow evidently ignores or
re-writes these PLR keys (the same class of behaviour as the vehicle-pair edit the game
reverted at CONTINUE/save). That the game rewrote the PLR mid-run is a hypothesis - the PLR was
restored after each run, so it was not read back during one. The original wet arm needs
another mechanism (the race-conditions UI driven by nav, or the track's Weather block) and is
recorded as blocked for now; no original-side wet number is claimed.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run78{0..6}/`,
`${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/origwetbrake{214,215}.stdout`.

## Planner correction 2026-12-22b — the original wet arm is not blocked

The PLR edits tried (`Rain Amount`, `FRACE Weather="2"`) are rFactor 1.255 semantics,
not how GTR2 forces weather. The local read-only reference
`/home/agentshare/gtr2-agent-tools/docs/ui-navigation.md` (weather-forcing section) and
`scripts/gtr2-weather.py` document the working mechanism, measured live there: put a
weekend forecast file at `<install>/UserData/LOG/weather.txt` and set `Weather="0"` for
`FRACE`, `CURNT`, `PRACT`, `TIMET`, `CHAMP` (Weather=0 reads that file); their sunny file
gave monitor track/ambient 42/40 vs 31/33 + rain icon for rainy/stormy. Implement an
opt-in `ORIG_WEATHER_FILE` in `scripts/am_diff.sh` with our own generated scratch weather
file (Conditions 95-100 for full wet), restore/remove afterwards, and record the
effective ambient/track temps from telemetry plus a monitor/weather screenshot as the
positive control before rerunning the original dry/wet brake at 100 with cold discs.
The scratch PLR's `CURNT Weather` is now 2 (backup had 1) - the game rewrote it, so
verify effective conditions from telemetry/screenshots, not the PLR. Details:
`evidence/an2/planner_review_20261222b.md` §4 and `memory/weather-forcing.md`.

## Forecast-file attempt (2026-12-22)

`ORIG_WEATHER_FILE=1` writes our own 8-session forecast (Conditions 0.97 monsoon, wetness
1.00, Ambient/Track 18 deg C) at `UserData/Log/weather.txt` and sets the five session Weather
keys, restoring both on exit.

- mode 4 (spec_meteo 8: random by that file), run 216: 100->0 = **2.715 s** (dry 2.694) and the
  telemetry's ambient is **20.0 deg C, not the file's 18** - the forecast was not applied (the
  game writes that file itself at a track's load, so a pre-seeded one is probably replaced).
- mode 0 (the planner's documented reading), run 217: pending.
- mode 0 (the planner's documented reading), run 217: 100->0 = **2.683 s**, ambient **21.2 deg C**
  (track 30.3), not the file's 18.

**Root cause observed:** after run 217 the `UserData/Log/weather.txt` present is the GAME's own
freshly generated forecast (15.6 kB, Conditions 0.00, 239 steps, written 18:50 during the run),
not the seeded one. The game regenerates that file at the track's load and reads its own
version, so pre-seeding it cannot force weather. The PLR Weather keys alone do nothing (four
attempts: `Rain Amount=1.0`, `FRACE Weather=2`, forecast mode 4, forecast mode 0 - all gave
dry-spread brake times). The remaining lever would be the generation inputs (the GDB's
Average Rain / Average Day Temp) with mode 4 - noted, not attempted. The original wet arm
stays BLOCKED on this mechanism; the port-side wet/dry factor 1.124 stands on its own.
- generation input (GDB `Average rain` 0.1 -> 1.0) with mode 4, run 218: 100->0 = **2.713 s**
  (ambient still ~20 deg C). No wet effect.

**Closed as BLOCKED (2026-12-22; source attribution corrected 2026-12-29):** five attempts
(Rain Amount, FRACE Weather=2, forecast mode 4, forecast mode 0, GDB Average rain + mode 4)
gave dry-spread brake outcomes. Those observations did not prove that GTR2 always regenerates
the forecast or ignores a seed. A later read-only PE trace found an internal-selector-0
generation/write path during `Game::Init` and a separate internal-selector-0 session-restart
load path; the mapping to result metadata `FRACE Weather=0` and the file consumed by each run
remain unresolved. The port wet/dry factor 1.124 stands alone. The exact source boundary and
current one-session read/write discriminator are in
`evidence/am3/fuel_weather_source_reproducibility_20261229.md` and `docs/MISSION.md`.

## Planner correction 2026-12-22c — superseded by the 2026-12-29 run-input audit

Run 217 (mode 0) is not a dry baseline: its telemetry ambient/tracktemp is
**21.2 / 30.3 deg C** vs **20.0 / 26.8-27.1** in every dry run (130-133, 211-215, 216,
218). The retained run217 files do not include the seed, a before/after hash, or a read
trace, so the seed-read assertion is unsupported. The described forecast used
fraction units (Conditions 0.97, wetness 1.00): GTR2's weather.txt stores
**percentages** (the game's own DoD/dedicated file `Conditions=10.53`, the agentshare
rainy file `79.59`; our `weather_random_text` writes 100x). `Conditions=0.97` would give
c=0.0097 -> rain h=0 if those were the input bytes; the exact run217 bytes are not retained,
so this does not explain its 30.3 deg C track reading. Run 435's input and after-load files
show a rewrite to a dry forecast, but do not distinguish no read from read then
replace/override. The old percent-seed retry plan is paused until one original
file-access trace identifies which candidate files are written and read. The static path and
scope are now recorded in `evidence/am3/fuel_weather_source_reproducibility_20261229.md` and
`memory/weather-forcing.md`.
