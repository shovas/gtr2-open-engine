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
