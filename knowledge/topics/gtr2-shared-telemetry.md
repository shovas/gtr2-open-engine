# GTR2 shared telemetry — the common schema (AR5/AP2 PoC, 2026-12-16)

**What this is:** GTR2 ships `Plugins/rFactorSharedMemoryMap.dll`, a plugin that exports the
session's telemetry/scoring into a named shared-memory block. That block is the natural
**common schema** for Open-GTR2's differential testing: one reader can capture structured
sim data from *both* engines (the original fills it via the plugin; our port can emit the
identical layout natively — `game/rfmap.c`, test word `rfmap`) — replacing speedo-screenshot
reading for AM2's future rows.

## Interface facts (verified first-hand, 2026-12-16)

| Fact | Value | Evidence |
|---|---|---|
| Mapping name | `$rFactorShared$` (try `Local\$rFactorShared$` first) | DLL strings + live `OpenFileMappingA` success under Wine |
| Layout version | **v2.0.0.0** of dallongo/rFactorSharedMemoryMap — DLL `PE TimeDateStamp = 2016-05-12 00:28 UTC` (one day after the v2 release, commit `93f68e2`) | PE header parse + repo commit history |
| Who fills it | the plugin: created at game **Startup**, `memset`+filled at **StartSession/UpdateTelemetry/UpdateScoring** — a map read before a session loads is all zeros (caught: the first capture finished before the nav reached the session) | public source read for facts; live zero-then-filled observation |
| Under Wine | **works cross-process**: GTR2.exe (Wine) creates it, a separate Wine process (`build/telemread.exe`, win64 zig build) opens it read-only and streams CSV | `evidence/telemetry/` captures |
| Size/packing | `#pragma pack(1)`, `rfShared` = **39,647 B**, `rfVehicleInfo` = 304 B (×**128** vehicles), `rfWheel` = 67 B, `rfVec3` = 12 B | `game/rf_shared.h` static asserts (tripwires) |

### The shipped layout ≠ the repo's current master

The GitHub master of `dallongo/rFactorSharedMemoryMap` (GPL-2.0) evolved after GTR2's DLL was
built: master added `char version[8]` at offset 0 (commit `3643cf2`, 2016-07-25), dropped
`vehicleName[64]`/`plrFileName[64]`, and cut the vehicle array 128 → 64. Reading master's
layout against the shipped map produces **garbage CSVs** — the forensic signature was
`track=` reading `"etyCar"` (bytes 8.. of `vehicleName = "2003 SafetyCar"` at offset 12) and
`trackName` actually landing at offset **76** (`"Imola, 2004 FIA GT Championship Round 8"`).
**`game/rf_shared.h` implements the SHIPPED (v2) layout** — that is what readers of this
install see, so it is what our port must emit. Layout facts were taken from the published
interface (headers/spec, not code); no GPL code was copied — flag for **AQ1** (a factual
layout in an MPL-2.0 tree; attribution in the header).

### Position origin used by the port

The top-level `rfShared.pos` and player `rfVehicleInfo.pos` written by `game/rfmap.c`
come from `phys_vel_point_world()` and represent the player physics CG. They are not
the front AIW reference point used by `phys_place_aiw()` / `race_test_put()`. A fixture
that accepts shared-map XYZ therefore needs to convert CG to the AIW point before
placement. The `putpose` test word now does so through `race_test_put_cg()` and
`phys_place_aiw_cg()`. `tools/telemread.c` derives the original heading as
`atan2(-oriZ.x, -oriZ.z)`. The port placement matrix gives that same expression as
`180 degrees - placement_yaw` (wrapped), so the original run-300 `168.91 degrees`
sample maps to port placement yaw `11.09 degrees` (`0.193557` rad). The Imola
capture used `0.193560` rad, within the displayed telemetry precision, and rendered
the pit wall, grandstand, and garage opening seen in the paired original pit-out
frame. This supports both the position-origin and yaw conversions. The original
active cockpit camera record is still unknown, so cockpit pixel/material comparison
remains unvalidated. Detailed capture and image hash:
[`evidence/an2/ao5_camera_pose_probe_20261227.md`](../../evidence/an2/ao5_camera_pose_probe_20261227.md).

### v2 `rfShared` field order (offsets, pack(1))

`deltaTime@0 f32 · lapNumber@4 i32 · lapStartET@8 f32 · vehicleName@12 char[64] ·
trackName@76 char[64] · pos@140 · localVel@152 · localAccel@164 · oriX@176 · oriY@188 ·
oriZ@200 · localRot@212 · localRotAccel@224 · speed@236 f32 · gear@240 i32 ·
engineRPM@244 · engineWaterTemp@248 · engineOilTemp@252 · clutchRPM@256 ·
unfilteredThrottle@260 · unfilteredBrake@264 · unfilteredSteering@268 · unfilteredClutch@272 ·
steeringArmForce@276 · fuel@280 f32 (litres) · engineMaxRPM@284 · scheduledStops@288 u8 ·
overheating@289 · detached@290 · dentSeverity@291 u8[8] · lastImpactET@299 f32 ·
lastImpactMagnitude@303 · lastImpactPos@307 (12) · wheel@319 (4×67=268) · session@587 i32 ·
currentET@591 · endET@595 · maxLaps@599 i32 · lapDist@603 · numVehicles@607 i32 ·
gamePhase@611 u8 · yellowFlagState@612 i8 · sectorFlag@613 i8[3] · startLight@616 u8 ·
numRedLights@617 · inRealtime@618 u8 · playerName@619 char[32] · plrFileName@651 char[64] ·
ambientTemp@715 f32 · trackTemp@719 · wind@723 (12) · vehicle@735 (128×304) → 39647`
(Each field's byte position is asserted by the shared header's `sizeof` tripwires; the two
string anchors above were confirmed against a live hex dump — `evidence/telemetry/telemread_hex.stdout`.)

## Tooling

- **`tools/telemread.c`** → `build/telemread.exe` (win64, zig): waits for the map *and* for
  `trackName` to fill, streams CSV at `--hz`, `--hex N` dumps raw bytes for layout forensics.
  Build: `python3 -m ziglang cc -target x86_64-windows-gnu -O2 -o build/telemread.exe tools/telemread.c`
- **Opt-in player pit-state reader (Card87, offline checked):** `--pit-state` appends `inPits`
  after the existing 61 CSV columns. It accepts only one vehicle with `isPlayer==1` and
  `control==0`, and rejects absent/duplicate players, an invalid vehicle count or a
  non-boolean `inPits` byte before writing a misleading row. Without the flag, the
  established 61-column output is retained. `game/rfmap.c:278–285` writes the port's
  `hud.in_pits` into this slot, and `game/race_results.c:456–496` sets that state on
  physical trigger events. `tests/test_telemread_pit_state.c` verifies only synthetic
  0→1/readback, schema and rejection behavior. A live zero-AI Imola run read back
  the unique player at `inPits=0` across 402 opt-in rows, but short A pulses did
  not move the car; a driven 0→1 entry remains untested.
  See [`Card87 reader evidence`](../../evidence/an2/near_xpitin_player_entry_20261231.md).
- **Reader validation criteria** (defined before the first validated run):
  known track anchor; stationary baseline (idle rpm, 0 speed); monotonic 0–100 with in-range
  rpm/gear/throttle; 47 columns per row; `vehicleName` recorded and compared to the selected car.
- **Port side (implemented — `game/rfmap.c`, `plat_telem_map()` in `platforms/pc/src/platform/plat_pc.c`):**
  The `rfmap` autotest word fills the exact 39,647-byte v2 `rfShared` block once per frame.
  When **`OPENGTR2_TELEMAP_FILE`** is set in the environment (Win32 `Z:\...` or POSIX `/...` path),
  `plat_telem_map()` backs the **same** `$rFactorShared$` named section with that file (sized to
  39,647 bytes, cached once, unmapped/closed at `plat_exit()`), so Wine readers (`tools/telemread.exe`)
  and native Linux `mmap()` readers observe live changing telemetry simultaneously. When unset or
  invalid, it falls back cleanly to a pagefile-backed `$rFactorShared$` named mapping with no file
  created (`evidence/telemetry/ap1_file_backed_telemap_20261224.md`).

## Fuel measurement precision and AM3 pilot (2026-12-28)

The v2 `rfShared.fuel` field is a float in litres at offset 280. `tools/telemread.c`
now emits the CSV fuel field with three decimal places; the field name, order and
remaining columns are unchanged. This resolves the old reader-format limit of 0.1 L
for short-window measurements. The AM3 report records three original and three port
Imola/SafetyCar windows, their exact row-selection rule and per-run statistics:
[`evidence/am3/fuel_burn_pilot_20261228.md`](../../evidence/am3/fuel_burn_pilot_20261228.md).

Observed losses were 0.450–0.471 L original (mean 0.4573, sample SD 0.01185) and
0.406–0.472 L port (mean 0.4480, sample SD 0.03650) over roughly 14-second,
phase-5 full-throttle intervals. Maximum within-window upward step was 0.000 L at
the displayed precision. Ambient/mean track temperatures differed (20.0/27.11 °C
original, 22.4/22.78 °C port), and the port sample spread is larger. These data are
a bounded measurement pilot; **fuel parity is not established**. Fuel, damage and
mechanical failures remain capability `INH`.

The port's `.eng` `FuelConsumption` source path is a test lead, not a runtime
explanation. The next planned work is a bounded, read-only trace of original and
port formula inputs, especially any direct temperature dependency. Do not infer
that dependency from these six runs or use the secondary MoTeC guide as an engine
specification. The guide's Fuel Level and Fuel Used per Lap channels remain only a
possible independent readback if logger output exists.

## AM2 T24 endpoint and acceleration-version audit (2026-12-29)

The offline audit at [`evidence/am_brake/am2_endpoint_tail_audit_20261229.md`](../../evidence/am_brake/am2_endpoint_tail_audit_20261229.md)
reproduced `scripts/am_diff.sh --analyze-coast` on T24 port runs 4/5/8 and original
runs 29/30/32. The saved sample means remain 3.311 s and 3.303 s (+0.24%). Linear
interpolation is only sensitivity: +0.79% when replacing the sampled 145 km/h endpoint,
+1.30% when interpolating both 165 and 145 crossings. Do not replace the pre-registered
metric or infer parity from these point estimates.

The port CSVs were captured on Dec. 18, before `677c77d` changed `localVel` to the
current body transform and changed acceleration from a local-velocity difference to
world-velocity differentiation projected on current axes; `bb9adfb` then changed the
estimate to a 0.10 s least-squares window. Consequently the old port `ay` threshold is
reproduced as an analyzer rule but its axis meaning is not established by later Dec. 22
straight/turn evidence. The current implementation's axis/window evidence remains valid
for its own revision. The six straight coast traces cannot resolve the old channel
mapping; the smallest discriminator is a same-revision known straight and signed turn
with world velocity, body rotation, and exported map values. T24's historical result is
unchanged and no physics/analyzer change was made.

## AM2 SafetyCar shift telemetry limits (2026-12-29)

The first high-rate subset (`evidence/am_diff/am2_shift_transient_20261229.md`, original 452/454 versus port 447–449) was not input matched: original FRACE Weather 0 at hours 3/15 versus port Weather 1 at hour 13. The historical ~0.25 s shift plateau in `evidence/am_diff/REPORT.md` was mixed-car visual history explicitly superseded by its same-SafetyCar results. Neither supports a shift-timer correction.

The later six-run offline audit (`evidence/am_diff/am2_shift_matched_20261229.md`, original 443–445 versus port 447–449) matched 32 recorded assist and 78 race-condition keys, but original startup elapsed-time resets had to be segmented **before** duplicate-time removal; globally sorting elapsed time would merge acquisition epochs. All measured shifts/crossings lie in the continuous post-reset epoch. Original and port neutral-duration sample bounds overlap, as do 80→100 km/h brackets. Original shift-zone ambient/track were 20.0/27.1 °C versus port 22.4/22.8 °C; per-run effective setup, fuel, tyres and upgrades remain unknown. Port shift onset is descriptively about 150 RPM and 3 km/h higher, but the data cannot isolate threshold, gearing, setup or weather. Verdict: shift-duration defect unknown, no physics change supported. The 12 raw files, analyzer and metrics are permanently hashed in `../open-gtr2-evidence/am2_shift_matched_20261229/` (manifest SHA-256 `ab6194e2c4d320c6b7f53946a1261291e8ec99269525f4f5b8da30f8ea31f4ea`). A controlled follow-up needs verified effective inputs and realized weather with finer synchronized shift telemetry.

## Open questions

- **Wetness observability for AO4/B2 (2026-12-27):** Original GTR2 run 265 had the wet inputs
  `FRACE Weather=2`, rain amount 0.7, and a 3.208 s 100→0 stop, but all four wheel `surfaceType`
  values were 0 at the 100 km/h crossing and throughout the 64-row braking window. The field
  therefore did not expose wetness in that positive control. At the same crossing the original
  tread-zone raw values were 294.2, while the port dry control run760 reported 21.3; their scale or
  offset relationship is not verified. Ambient and track temperatures are present, but snapshots
  differed between those runs. Do not use these fields to claim equivalent wetness until their
  semantics are calibrated. Details: `evidence/am_brake/b2_weather_method_20261224.md`.

  **New same-side replication (runs419–422, 2026-12-27):** wet runs 265/419/421
  had `surf_* = 0` through the brake windows, with original tread-zone values
  around 294; dry runs420/422 also had `surf_* = 0` and tread readings 292.6–295.9.
  Wet runs had 20.0/20.6 °C ambient/track at the 100 km/h crossing. Dry runs
  varied (20.4/27.3 and 10.9/20.0 °C), so the measured stop-time difference
  establishes an original-side weather effect but is not temperature-controlled.
  The raw tread scale still cannot be aligned to port telemetry. No
  cross-engine wetness match is claimed.

  **Weather-control reassessment (runs424, 429, 433–439; 2026-12-27):**
  original Weather=4 runs 424/431 (seeded wet) and 429/432 (seeded dry) are not
  a controlled pair: run429's monitor also said Wet. Run433's attempted mode-4
  temperature override did not reach telemetry. Mode 0 also failed with the
  exact local rainy forecast in run435: the monitor showed Dry/Sunny and GTR2
  rewrote the file to a Race block with Conditions=0. Original weather-file
  bytes alone do not establish runtime state. The defensible original wet mode
  is Weather=2: its run419 monitor said Wet, and the owned weather spec maps
  that mode to Conditions=.82 and initial wetness .40; original `surf_*`
  fields remain zero, so there is no direct map readback. Port Weather=2 with
  `wcond=.82` directly logged `w_on=w_off=.400` in run437; t100 ambient/track
  was 19.5/20.4 °C and braking was 2.936 s. The original Weather=2 wet runs
  265/419/421 averaged 3.207 s at 20.0/20.6 °C (n=3). This first
  near-temperature-matched wet comparison is provisional. Port Weather=2 plus
  `wcond=.65` in run439 read zero wetness and stopped in 2.713 s at 19.5/21.4
  °C; this is a same-mode port dry control, not a cross-engine dry match. Port
  run436's .400 wet observation used Weather=1 and is separate. Raw inputs,
  overwritten file, screens and telemetry are under
  `../open-gtr2-evidence/b2_session_checkbox_20261227/`.

- **M2 car identity:** the map's `vehicleName` reads `2003 SafetyCar` while the
  Race Weekend summary says `GrayMTR GT3 RS` (OCR) — both strings exist ONLY inside `GTR2.exe`
  (string table near `UnlockPass`/`*.GDB`/`PORSCHE`), `SafetyCar` is a track vehicle
  (`Teams/TrackVehicles/`, in no class gdb). If the original really drove the SafetyCar, M2's
  0–100 content match is invalid and the original side must be re-run with a forced car (needs a
  CAR-tab nav step — the original side never selects a car today). Until resolved, M2's
  "same content" claim for the ORIGINAL side is **unverified**. Evidence:
  `evidence/telemetry/cartab_*` (the CAR-tab nav attempt flaked to the main menu),
  `evidence/am_diff/original/run9_summary.png` (class line), `telemread_hex.stdout` (vehicleName).
- Does the plugin fill `vehicleName` from the player's car or a track-vehicle slot? (One live
  capture with a *known* selected car settles it — the pre-registered criterion.)
- gtr2-agent-tools' `gtr2_driving/telemetry.py` (mode 600, not readable here) reads this same
  map on Windows — our reader is the Linux/Wine-side equivalent; field parity with their CSV
  columns is worth checking when their tooling is accessible.

## Sources

- `dallongo/rFactorSharedMemoryMap` (GPL-2.0, public GitHub): README + `rfSharedStruct.hpp`
  @ master and @ `93f68e2` (v2 release), commit history for the `version[8]` addition —
  **read for layout facts only; no code copied** (AQ1 note above).
- The shipped DLL: `strings -a`, PE `TimeDateStamp`, export table (`GetPluginName`,
  `GetPluginObjectCount`, `GetPluginObjectInfo`, `GetPluginVersion`) — read-only observation of
  a legally owned install (same basis as the crash catalog in `gtr2-binary-reverse.md`).
- Live captures: `evidence/telemetry/` (CSVs, hex dump, cartab screenshots).

### `lap` / `lapDist` vehicle fields are NOT live position (observed 2026-12-17, T9)

In every original-side run captured so far (`evidence/am_diff/original/run{1,2,3,13,16,17,18}/telem.csv`
— Monza AND Imola, 20 Hz and 5 Hz), the CSV's `lap` stays `0` and `lapDist` stays **frozen at
its initial value** for the whole capture while the car moves 540+ m (e.g. Monza run1:
`lapDist 5782.6` constant, path 542 m; Imola run13: `4920.2` constant, path 558 m). The fields
therefore reflect scoreboard/timing state (or a snapshot taken once), **not** the car's live
track distance — do not use them to verify lap timing or line crossings. `x/y/z/speed/gear/rpm`
in the same rows are live and correct. Open: the exact refresh rule (event-driven vs written
once) — settle it by RE of the telemetry writer when a run with a confirmed scoring line
crossing is available.
