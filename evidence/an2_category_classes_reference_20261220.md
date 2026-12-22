# AN2: Category/Classes reference investigation (2026-12-20)

## Finding
- `game/results.c` reads `Category` and derives `CarType` = last comma component; `CarClass` = DisplayClassOverride or CarType fallback. Same as `../Open-rFactor/game/results.c`.
- GTR2 `.car` files (sampled NGT Porsche 996 GT3 RS, Ferrari 360) contain `classes="FULL, 2003, NG_2003, ..."` and no `Category=` key.
- RF1 `.veh` contains both `Category="Kodi,2005 ZR"` and `Classes="SRGP 2005 ZR AType"` (different fields/semantics).
- Open-rFactor treats `Classes` as the vehicle class-membership list split at spaces/commas/tabs (apps.c:1187/2426/2472/8040: "VEH Classes", "VehicleClassSetting (the VEH's Classes)"). So GTR2 `classes=` maps to RF1 `Classes` (membership/filter list), not to RF1 `Category` (hierarchy giving CarType).

## Conclusion
No safe mapping from GTR2 `classes=` list to results `CarType/CarClass` without original GTR2 results-file evidence. Leaving empty (current behavior) is honest; guessing would risk wrong values. Blocked on original-format evidence.

## Update 2026-12-21: the original results FORMAT found (INI text, not XML)

The original GTR2 writes its results as INI-style text under `UserData/Log/Results/` (and the
dedicated server's `Log_Dedicated/Results/`), not XML. Available samples after today's original
runs:
- `UserData/Log/Results/raceresults.txt` (today's race, 4IMOL):
  `//[[gMa1.000f (c)2004 ]]` header line, `[Header]` (Game=GTR2, Version=1.100, TimeString, Aids),
  `[Race]` (RaceMode=3, Scene=GAMEDATA\LOCATIONS\IMOLA\4IMOL.TRK, AIDB=...4IMOL.AIW,
  Race Length=0.100, Track Length=4920.2456).
- `UserData/Log_Dedicated/Results/Probe_*_Practice1.txt`: same structure, RaceMode=5.

Consequences:
- The port's results output is RF1-family XML (`evidence/an2/port_quitafter_cleanexit_SR.xml`), a
  different FORMAT from the original's INI text - a real fidelity gap for the results row (AN2/M3),
  independent of the class mapping.
- The per-driver standings section (which would carry the class/category strings) is absent from
  every available original file: the race is killed rather than finished, so the mapping stays
  blocked until an original results file with standings is produced (a finished or properly exited
  original race).

## Update 2026-12-21 later: AI-finish attempt (run 151) - standings still not written

Tried to make the original write a results file WITH standings: `No AI Control=0` in the profile (applied - `[fix] No AI Control="0"`), the summary DISTANCE slider clicked to its minimum (10 % -> 6 %), then key `i` (Control - Toggle AI Control = DIK 23) after entering the cockpit, 240 s wait.

Outcome: the car never moved (finish.png: still at the grid, dash 3:53.5, race running); `raceresults.txt` was rewritten at session ENTRY (16:34:42) with `Race Length=0.060` but still only `[Header]`/`[Race]` - no standings section. The AI toggle did not take (reason unknown; the key press may be ignored outside multiplayer, or the binding differs).

Conclusion: the standings section needs a genuinely finished race (6 % of the race at ~100 s/lap is ~10 min with the AI actually driving) or the dedicated server; both are larger units. The mapping stays blocked with the format gap already recorded (XML vs INI).

## Update 2026-12-21: AI toggle is a dead end (run 152, key-delivery diagnostic)

`ORIG_AI_DEBUG=1`: screenshots before/after `m` (Change View, visibly observable) and after two `i` presses. `ai1_after_m` differs from `ai0` (the m key is delivered and changes the view), while `ai2_after_i` shows the car still stationary at the grid (000 km/h, lap 0:06.6) - the Toggle AI Control key does nothing in this single-player session even with `No AI Control=0`. The AI-finish route to a standings file is therefore closed without further guessing; the remaining routes are the dedicated server (needs AI cars configured) or a finished/or properly exited race (a larger unit).

## Update 2026-12-21: AI-finish route closed (run 153)

Retry with two `i` presses (the sequence that left `control=1` in run 152), 12 distance-slider clicks and a 360 s wait: finish.png at race time 5:51.8 still shows the car stationary at the grid (000 km/h), and the game then ended ("game died after DRIVE"). `raceresults.txt` was rewritten at entry (17:01:18) again with only [Header]/[Race].

Verdict: the AI-control toggle does not put the car under AI driving in this single-player configuration (the control flag flips but the car never launches). The standings-file routes left are the dedicated server with AI cars or a properly exited race - both larger units. The Category/classes mapping remains blocked; the format gap (original INI text vs port XML) is recorded and stands.

## The end-state evidence: the known PlayerFile::Restart crash

After run 153, `UserData/Log/trace.txt` ends at `plrfile.cpp 3833: Entered PlayerFile::Restart()` - the documented restart crash signature already recorded in am_diff's comments (minidumps 06:18:08/06:24:18 from earlier probes). The original cannot complete the session-end restart in this setup, so no standings section can be written until that crash is fixed - which is the real blocker, and a separate unit.

## Review correction (2026-12-21 17:20, AN2 results §2): the `i` key is not the Autopilot route — the pause-menu Autopilot row is untried

Runs 151-153 only exercised `i` = **Control - Toggle AI Control** (`spec_commandes`: DIK 23), which the implementation's diagnostic shows does not drive the car in this single-player session (`m` changes the view, `i` does not launch it). The local reference tools do **not** use `i` at all: their working recipe drives a 3-lap solo race with the game's own autopilot through the **pause menu's `Autopilot` row** and finishes in ~35 s wall, leaving a clean exit and a complete `raceresults.txt`:

- `/home/agentshare/gtr2-agent-tools/scripts/gtr2-nav.py`: `step_short_race` (~562: Race Weekend summary — distance and opponents sliders to minimum, untick Friday practice and Saturday qualifying, race only), `step_race` (~749: press DRIVE, wait for the cockpit, Escape opens the pause menu, `select_pause_row("Autopilot", enter=True)`, press `K` = time acceleration (hardware scancode 0x25; ESC 0x01, SPACE 0x39), wait for the results page (`POST RACE MONITOR`, `RACE_TIMEOUT=180 s`, "3 laps took about 35 s"), then the results page's `APP_BUTTON_POSTRACENAVIGATION` back to the main menu — the results file is written when the results page is left).
- `scripts/gtr2_ui/pausemenu.py`: the pause rows at canvas 800x600 y — Continue 137, Restart 167, Save 200, Return to Garage 233, Replay 265, **Autopilot 297**, Hide Menu 329; the highlighted row is detected by orange pixels (`r>220, 130<g<200, b<60`); a formation-lap menu has no Autopilot row (close with Continue, SPACE skips the lap, reopen).
- `docs/analog-driving.md` (2026-11-23 12:51): `gtr2-ai-benchmark.py` runs that tour for a 3-lap solo race at Imola (Maserati MC12): **BestLap 1:48.565, race time 5:28.8, driver Maserati MC12 of AF Corse** — i.e. the finished file does carry `BestLap`, a race-time line and the driver line (the benchmark prints the `raceresults.txt` lines matching `lap|best|time`).
- `docs/launcher-and-config.md:122`: a whole Imola race through the launcher (3 laps, no opponents, Race Weekend with only the race ticked) then a **clean exit** wrote `UserData\Log\Results\raceresults.txt` and nothing crashed.

So the PlayerFile::Restart trace at the end of run 153 is not established as a blocker for the standings file: the reference setup differs (race only — no practice/qualifying; no opponents; End the race through results-page navigation rather than killing it / toggling AI), and it exits cleanly. Try the **pause-menu Autopilot row** route before declaring the standings blocked. The dedicated server remains the fallback. Category/classes still stays empty until the standings are captured.

## Update 2026-12-21: AI drives, the race still never yields standings (run 157)

After the green (the earlier toggles were pre-green) and a 3 s pre-launch, the AI DOES drive the player car (run 156 identity: control=1 laps=1). A 480 s wait then let it race (run 157): the game exited during the wait ("game died after DRIVE"; no finish.png), trace.txt again ends at `plrfile.cpp 3833: Entered PlayerFile::Restart()`, and `raceresults.txt` still holds only [Header]/[Race] (written at entry, 17:53:12).

So even with the AI driving, the session-end path dies at the documented restart before any standings section is written. The classes mapping stays blocked on that crash; no further AI-toggle runs are planned.

## Update 2026-12-21: dedicated-server probe (100 s)

`GTR2Dedicated.exe` launches under Wine (DXVK/Vulkan init logs, no crash within the 100 s timeout), but the probe produced no hosting output and no new files under `UserData/Log_Dedicated/` - nothing that would yield a standings file without a configured server (AI cars or clients) and a full race. Recorded as attempted; the classes mapping stays blocked on the restart crash / unconfigured dedicated route.

## Resolved 2026-12-21: the original standings have no class field

A finished original race's results file was finally captured (`evidence/an2/raceresults_finished_20261221.md` + `.od.txt`, via the pause-menu Autopilot route of AN2 results): the `[Slot000]` standings carry Driver, Vehicle, VehicleNumber, Team, Penalty, Laps, LapDistanceTravelled, BestLap, RaceTime - and NO Category/Classes/class string anywhere. The mapping question was an RF1-XML artefact of the port's inheritance; there is nothing in GTR2's results to map `classes=` onto. The GTR2 INI writer (AN2 results §3.3) is the fidelity artefact that matters.
