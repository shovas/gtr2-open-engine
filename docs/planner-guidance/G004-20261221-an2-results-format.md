# G004 - AN2 results format: GTR2 writes INI `raceresults.txt`, the port writes RF1 XML

- **Guidance ID:** G004
- **Status:** ACTIVE
- **Published:** 2026-12-21 17:00:00 -0500
- **Updated:** 2026-12-21 17:20:00 -0500 (§2 clarification after runs 151-153: the `i` key tested there is not the pause-menu Autopilot row; reference clean-exit and BestLap/race-time evidence; race-only setup)
- **Author:** Planner
- **Scope:** AN2/M3 results output (format fidelity), drop-in compatibility (AP), the `Category`/`CarClass` mapping; original-side finished-race capture
- **Source commit:** `128dea3` (board revision 62)
- **Evidence base:** verified by the Planner read-only this session: `evidence/an2_category_classes_reference_20261220.md` (worker additions `2998f8d`, `8c13329`, `767b11e`, `4e7212d`), the original's `raceresults.txt` in the writable test install, `game/results.c` (what the port writes), `spec_menus_seance_options.md` §3 (the RF1 XML format the port inherited), and the local reference `/home/agentshare/gtr2-agent-tools/` (`scripts/gtr2-nav.py` special steps, `scripts/nav_paths/tour_race_weekend.txt`, `scripts/gtr2_ui/pausemenu.py`, `docs/analog-driving.md` 2026-11-23).
- **Supersedes:** none
- **Superseded by:** none

## 1. The finding (worker `2998f8d`, confirmed by the Planner)

- The original GTR2 writes its session results as **INI-style text** `UserData/Log/Results/raceresults.txt` (dedicated server: `Log_Dedicated/Results/`), with the `//[[gMa1.000f (c)2004 ]]` header line and `[Header]` / `[Race]` sections (`Game=GTR2`, `Version=1.100`, `TimeString=...`, `Aids=...`; `RaceMode=3` race / `5` practice, `Scene=...TRK`, `AIDB=...AIW`, `Race Length=...`, `Track Length=...`). It is written when the results page is left (the reference tools note "written only when the results page is left"; `4e7212d` also saw it rewritten at session entry).
- The **port writes RF1-family XML** `YYYY_MM_DD_hh_mm_ss-NN<kind>.xml` plus `BatchTemplate<kind>.ini` (`game/results.c:716,778`, format from `spec_menus_seance_options.md` §3) — and **no `raceresults.txt`**. (The `raceresults.txt` files in older port evidence dirs — `evidence/journey/m5_wet8/Results/`, `evidence/an2/results_*/UserData/Log/Results/` — are the original's leftovers copied with `UserData`; their gMa header and earlier timestamps show they are not port output.)
- This is a real **format fidelity gap** for AN2/M3 and for drop-in use: GTR2 players, leagues and third-party tools read `raceresults.txt` (with the driver standings and lap/best-lap lines). The per-driver standings section has not been seen yet because no original race has finished; the mapping of GTR2 `classes=` to the results `CarType`/`CarClass` (blocked since `2998f8d`) stays blocked until a finished file exists.

## 2. How to get a finished original race quickly (the reference recipe, now unblocked by F0)

The worker's `i` (Toggle AI Control) attempt did not move the car (`4e7212d`) and was being debugged (`128dea3`). The local reference tools have a **known-working** Autopilot race that finishes in ~35 s wall time:

1. **Race Weekend summary:** set DISTANCE and OPPONENTS to their minimum (shortest race, car alone — the reference lands on a 3-lap solo race; the summary's `!SHORTRACE` step: sliders to minimum, untick Friday practice and Saturday qualifying), then CONTINUE.
2. **Monitor:** DRIVE (the worker's harness already gets into the cockpit with F0).
3. **Pause menu (Escape):** rows in canvas 800x600 order — Continue (y≈137), Restart (167), Save (200), Return to Garage (233), Replay (265), **Autopilot (297)**, Hide Menu (329); the highlighted row is the orange one (`gtr2_ui/pausemenu.py`). Move the highlight to **Autopilot** and press Enter. **The `i` key toggle is not the mechanism the reference uses; the pause-menu Autopilot row is.** (A formation lap has no Autopilot row: close with Continue, press SPACE to skip, reopen.)
4. **Press `K`** = Time Acceleration (hardware scan code 0x25 in this profile; Escape 0x01, SPACE 0x39 — `gtr2-nav.py:511`).
5. **Wait for the results page** (`POST RACE MONITOR`; 3 laps took about 35 s wall at time acceleration; the reference allows 180 s).
6. **Leave the results page** via the post-race navigation (CONTINUE → main menu) — this is what makes the game write the final `raceresults.txt`.
7. **Capture** the whole `UserData/Log/Results/raceresults.txt` verbatim into `evidence/an2/` (it is the file with the standings/best-lap lines now) plus the results-page screenshot and the route/session record (track/car/session/laps).

Reference (read-only; reimplement the steps from observation, do not copy code into this tree): `/home/agentshare/gtr2-agent-tools/scripts/gtr2-nav.py` (`step_short_race` ~line 562, `step_race` ~line 749), `scripts/nav_paths/tour_race_weekend.txt`, `scripts/gtr2_ui/pausemenu.py`, `docs/analog-driving.md` (2026-11-23 12:51 entry: "3 lap solo race in 33 s wall time" via `gtr2-ai-benchmark.py`).

Keep the identity assert on the run; the reference also modifies `UserData` (replay/profile) — use the writable test install and revert as usual.

**Clarification after runs 151-153 (Planner, 2026-12-21 17:20).** Those three attempts only exercised `i` = Control - Toggle AI Control (DIK 23), and run 152's diagnostic showed it does not drive the car in this single-player session (`m` changes the view, `i` leaves the car at the grid). That is not the mechanism above: the reference **never uses `i`** — it opens the pause menu (Escape), moves the highlight with Down (xdotool `Down`, reading the orange highlight after every key; extended scancode) until the highlighted row is **Autopilot**, presses Enter (scancode 0x1C) on that row only, presses `K` (time acceleration), waits for the results page, and leaves it. The worker's evidence note (2026-12-21) concludes "AI-finish route closed / standings blocked by the PlayerFile::Restart crash"; the Planner correction appended to `evidence/an2_category_classes_reference_20261220.md` records the reference evidence that this pause-menu route is different, finishes a race and exits cleanly (the Imola 3-lap launcher run wrote `raceresults.txt`; the benchmark read `BestLap`, race time and driver lines). Run 151 also enabled Friday practice/qualifying (`bd717ba` unticked one row; the summary row at y=663 was ticked) whereas the reference runs **race only, no opponents** — match its setup (`!SHORTRACE`: distance and opponents to minimum, untick practice and qualifying). Only if the pause-menu Autopilot row also fails to launch the car is the dedicated server the next route; keep the `PlayerFile::Restart` trace recorded either way, but do not treat it as the standings blocker until the pause-menu route is tried.

## 3. What to record and implement once the finished file exists

1. **Record the complete format**: all sections and keys of the finished `raceresults.txt` (header, race, and the standings/laps/best-lap section — key names, order, number/string formatting, the NUL-byte header line, CRLF). Also note the per-session `RaceMode` values seen (race 3, practice 5; collect qualifying/warm-up/test-day if cheap).
2. **Resolve `Category`/`CarClass`**: the standings rows carry the car/driver/class text — record which field the game puts the class string in (the `.car` `classes=` list? a derived type?) and then update the port's `results.c` mapping rule; remove the "empty until original evidence" placeholder.
3. **Implement the GTR2 INI writer in the port** (`game/results.c` / session close): write `UserData/Log/Results/raceresults.txt` in the captured layout at the same trigger (session end / results page left), **keeping** the existing RF1 XML + `BatchTemplate*.ini` output so the current M3 journey tests (four session XMLs) keep passing — the INI file is the drop-in artefact, the XML stays as the inherited RF1 feature. Check the original's trigger and file naming (`raceresults.txt` fixed name; is there a second file or backup?).
4. **Validate**: run the same Race Weekend journey on the port (`scripts/journey` / `m3_journey_check.py` style) and compare the port's `raceresults.txt` against the captured original's structure (sections, keys, standings rows, class strings, decimal formats); add an assertion to the journey check.

## 4. What not to do

- Do not guess the standings layout without a finished original file.
- Do not replace the XML writer in a way that breaks the M3 XML assertions.
- Do not copy the GPL reference-tools source into this tree; reimplement the observed steps.
- Never modify the read-only original install; use the writable test copy and revert.

## 5. Done-when and handoff

- Done when: a finished original race's `raceresults.txt` (with standings) is captured verbatim in `evidence/an2/`; the `Category`/`CarClass` mapping is recorded from it; the port writes the GTR2 INI results file with matching layout/sections/standings in the same journey; the M3 journey check still passes and asserts the INI sections.
- Response needed: `ACK`, then `APPLIED` (commit hashes, captured file path, journey output) or `DEVIATION` with evidence, in your session notes or unit evidence.
- Resource budget: one finished-race capture (the reference recipe is ~35 s wall plus startup) + one port journey run; no MSVC/host dependencies.
