# GTR2 car selection and the SafetyCar fallback

**Subject:** how the original GTR2 (ISI/SimBin 2006) selects the player's car for a session,
why automation lands on the `2003 SafetyCar`, and how the port's harness selects an ordinary
GT car with a runtime identity assert. Consolidated during T21 (2026-12-18);
the underlying facts were established by T2 (the profile pair), T7/T17 (the Restart crash and
its bisect) and T17's fix stack (the working automated path).

## The mechanism chain (source facts, each with its evidence)

1. **The profile's `[ DRIVER ]` pair is the selection of record.** `UserData/Shovas/Shovas.PLR`
   carries `Vehicle File` + `Driver Name` as a *consistent pair*; the game validates the pair
   and **rewrites an inconsistent one back to its default** on exit — the default being
   `2003 SafetyCar` + `Driver Name="Safety Marshal"` (T2 attempt 1: run13 edited only the car,
   the game restored the pair; `GAMEDATA/TEAMS/TRACKVEHICLES/SAFETYCAR/SAFETYCAR.CAR` in
   `vehicledata.spt` is the third independent source recording the session's car —
   the session evidence, 2026-12-17 00:01).
2. **Editing both keys makes the pair stick.** With `Driver=` read from the target `.car`
   (e.g. `Renato Premoli` for the SafetyCar) the pair stays consistent and the selection
   survives the session (T2's follow-up; runs13–15 re-run).
3. **A real-class car in the pair with the dummy-class state elsewhere is rejected at
   runtime.** The profile's other car state — the setup gallery's `AutoLoadEntry`
   (`Classes="2009, NotAI"` pinned) and the carried series (`24H_Hock.bch` GT3 +
   `SIM_OFFICIAL.bch`) — was not updated with the pair; the session then dies in
   `PlayerFile::Restart()` (`plrfile.cpp 3833`), crash `GTR2.exe+0x11D61F`
   (`mov eax,[edx+0x54]` with edx=0), preceded in the trace by
   `season.cpp 964: No vehicles exist that satisfy filter passed to GenerateOpponents`
   and `VehGraphics::Init(...SAFETYCAR.CAS)` (T17 bisect, `knowledge/topics/
   gtr2-binary-reverse.md` §"PlayerFile::Restart crash"; five-config matrix — any real-class
   pair crashes, the SafetyCar pair works).
4. **The game's own consistent path is the CAR-tab.** A player selecting through the UI
   updates pair + gallery + class state together; our CAR-tab navigation attempts flaked to
   the main menu and left no reusable flow (`evidence/telemetry/cartab_*`) — so automation
   cannot use the game's own selector today.
5. **The working automated path is `scripts/am_diff.sh`'s fix stack** (T17): the `[ TRACK ]`
   triplet revert (`plrfile.cpp:3833`'s other trigger), the three-key `[ DRIVER ]` revert,
   the comma steering key (DIK 51 — ArrowLeft is unbound), the steer-anchored onset and the
   start-slot wall margin. With it, **an ordinary GT car runs on the original**: T17's 8/8
   valid runs raced `03064_NGT_PORSCHE_GT3.car` with the runtime telemetry identity
   `vehicle='Porsche GT3-RS' class='FULL, 2003, NG_2003, 996GT3-RS,'` and `control=0`
   (`evidence/am_brake/t17_preregister.md`).

## Candidate causes for the fallback (#15.5's list, evidence status)

| candidate | status | evidence / why |
|---|---|---|
| profile (the `[ DRIVER ]` pair) | **CONFIRMED** (as the *vehicle* of the fallback) | T2 run13's revert + `vehicledata.spt`; the pair edit makes selections stick (fact 1–2) |
| runtime (`PlayerFile::Restart`'s validation) | **CONFIRMED** as the failure site for a GT pair; the *exact check* **OPEN** | the decoded crash + the trace (fact 3); the bisect's open question: gallery/class state, the `GenerateOpponents` filter, or the `plrfile.cpp:3833` check |
| series/class filters | **CORRELATED, not isolated** | the `GenerateOpponents` warning precedes every crash (fact 3) — never varied independently of the profile state |
| championship (the `.bch` series files) | **OPEN** | the profile carries `24H_Hock.bch` + `SIM_OFFICIAL.bch`; never varied independently |
| CAR-tab | **OPEN** (as a flow) / CONFIRMED as the game's own consistent selector | the UI updates all state together (fact 4); the nav attempts flaked, no reusable flow |

**Operational status (review #27.1):** the OPEN rows above are *documentation depth, not
blockers* — the operational path (fact 5, am_diff's fix stack) already races an ordinary GT
car with a runtime identity assert on both sides; nothing in the queue waits on the exact
`PlayerFile::Restart` check, the championship variants or a reusable CAR-tab flow. They stay
open so a future reader knows what was and was not observed.

**The open probe** (from T17's bisect): a profile whose driver block matches the dummy class
while the car stays a GT car — it separates the gallery/class state from the series filter;
it needs the game's own selection flow to build a consistent state (blocked on item 4).

## The identity assert (how to use it)

`am_diff.sh --veh <file.car> --veh-name "<telemetry display name>"` — after the original's
run, `build/telemread.exe` reads the session's shared map and the run **fails** unless the
player car's `vehicleName` contains `--veh-name` (and `control=0` is always asserted; without
`--veh-name` the identity is only recorded). For the GT car: `--veh-name "Porsche GT3-RS"`
(T2 demonstrated the assert path with `"2003 SafetyCar"`, 3/3; T17 recorded the GT3-RS
identity). Per-experiment metadata (vehicle/track/mode, the PLR's assists + race conditions,
the gallery, the initial fuel/tyres) is emitted into each run's `result.txt` as the `meta:`
block (T21).

## Source facts vs interpretation

Facts 1–5 and the table's pointers are observed (logs, dumps, rewrites, telemetry). The
"exact check" behind `PlayerFile::Restart` and the series/championship candidates remain
**hypotheses** — no parity or cause claim is made for them. The SafetyCar fallback for a
plain (non-automated) player selection is not claimed either: a human's CAR-tab selection is
unobserved in our runs.

## Cross-references

- `knowledge/topics/gtr2-binary-reverse.md` — the Restart crash RE (offsets, dumps, bisect).
- `knowledge/topics/gtr2-shared-telemetry.md` — `vehicleName`, the identity read, telemread.
- Related runs: T2 (the pair), T17 (the fix stack + the GT runs), T21 (this record + the meta block).
- `scripts/am_diff.sh` — the fix stack, `--veh`/`--veh-name`, the identity assert, the meta block.
- Evidence: `evidence/am_brake/t17_preregister.md`, `evidence/telemetry/cartab_*`, and the T2 session notes.
