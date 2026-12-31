# GTR2 pit HUD lifecycle and player request toggle

## Scope

Knowledge for the port's player-pit state path and native GTR2 HUD overlay. This topic separates logged state, rendered HUD state, AI/test control and player input. It does not establish original-game parity unless a matched original observation is cited.

## Source-backed contract

- `game/controls.c:1134–1138` selects default `Controller.ini` when the player profile has Basic Controls 1 and no explicit Current Control File. `docs/specs/spec_commandes.md` §1.5 maps DIK 31 to keyboard S.
- `game/main.c:1711–1721` lets autotest `race` set Grand Prix, but a following `testday` overrides it with Practice. Direct Race inputs must not include `testday`/`testpriv`.
- `game/main.c:1767–1788` advances a loaded race to Race and invokes `race_start_drive()` when `drive` is present. `game/race_start.c:964` logs `green: Race at ...`.
- `game/main_drive.c:452` forwards the pressed `CTL_PIT_REQUEST` edge. `game/race_pits.c:1745–1758` changes `PIT_NONE`/`PIT_LEAVING` to `PIT_REQUESTED` and `PIT_REQUESTED` to `PIT_NONE`, posting localized Requested/Unrequested messages. `game/race.c:1448–1449` maps the states to RaceHud pit states 1 and 0. `game/race_pits.c:209–218, 375–411` logs `stop_state()` as `pitobj stop=...`; 1 is requested and 0 means no request.
- `game/hud.c:2233–2239` draws PITBOARD for HUD pit state 1 when its texture is available. This source path alone does not prove the texture was visible in a particular screenshot; cockpit visibility/settings and the captured frame still matter.
- `game/race.c:276–284` formats `say()` lines as `msg:` entries. The original game dictionary can fall back to the English key if no translation entry exists; runtime language readback should be preserved when matching message text.

## Verified port evidence

One guarded Card76 direct Race run used `track=4Imol`, the NGT Porsche, `opponents=0`, `race`, `drive`, and `log`, with no `pittest` or AI takeover word. The copied active profile `Shovas` loaded its pinned `Controller.ini`, which mapped Request Pit to `(0,31)`; a numeric X11 focus guard passed before each of exactly two 112 ms S pulses. The log recorded `stop=1` with one `msg: Pitstop Requested`, then `stop=0` with one `msg: Pitstop Unrequested`; `ai=0` and `in_pits=0` throughout the transition. This verifies the copied-profile player's request/cancel input and logged state transition for that port route.

Three full 1280×1024 captures were retained for baseline/requested/unrequested. They differ by only 0.12–0.18% of pixels and did not provide a plainly discernible PITBOARD panel. The copied PLR had `Allow HUD in cockpit="0"`; therefore this run does not verify visual PITBOARD state 1 or the state-0 baseline. The log state is not substituted for the missing visual acceptance.

The copied PLR changed during the run: `HUD="1"`→`HUD="5"`, new `HUD MFD="3"`, and the three `* Allowed Vehicles` fields each shrank from 585 to 279 bytes, ending `...|Enna|BRNO_20`. The copied profile input/source hash remained unchanged, and the controller remained byte-identical. This is a possible profile data-loss defect with no cause assigned. Exact files and hashes are recorded in [`player pit request input evidence`](../../evidence/an2/player_pit_request_input_20261231.md) and the private raw bundle linked there.

Earlier port-only evidence establishes full PITMENU visibility in service/leaving, plus actual XPITOUT then NONE with a separate opt-in AI handover. Those tests do not prove original parity or a normal player-driven pit journey; see the AO5 evidence below.

## HUD-enabled physical-input follow-up

Card78 changed only `Allow HUD in cockpit` from 0 to 1 in a private copied PLR. One zero-AI direct Race repeated the physical S request/cancel route; the log gave adjacent pit-object state 1/requested and state 0/unrequested. Three full frames visibly show the native PITBOARD panel absent/present/absent. The controller's source-coordinate x=760..1016 ROI was incorrectly treated as screen coordinates; `game/hud.c:1963–1964` scales x by 1280/1024, so the actual screen panel is x=950..1270. Wrong-ROI OCR negatives do not contradict full-frame review. The tiny board-area label is not a reliable text-fidelity result. Complete 560-byte vehicle filters survived this run. See [`Card78`](../../evidence/an2/player_pitboard_visual_20261231.md). Manually driven service and original visual parity remain open.

## Evidence and limits

- [Card76 player Request Pit input](../../evidence/an2/player_pit_request_input_20261231.md): active binding, two physical pulses, messages/state logs, visual caveat and copied-profile mutation.
- [Direct-Race service/leaving capture](../../evidence/ao5/pit_hud_direct_race_20261229.md): port-only PITMENU in logged service and leaving.
- [Pit exit-control result](../../evidence/ao5/pit_hud_exit_control.md): opt-in post-service AI handover, actual XPITOUT and later NONE; original parity remains unverified.

## Imola player lane-entry map (static, 2026-12-31)

The writable test-copy `4Imol.AIW` gives the world-space pit topology but not the actual trigger planes. It has one pit lane; main waypoint 870 links to branch-1 wp 947, and branch 1 continues through wp 1067 before returning to main wp 46. The main waypoint polyline from the grid-nearest wp 1 to wp 870 is about 4.52 km; the branch is about 613 m. Fallback/team-0 `PitPos` is `(-241.293, -27.594, 417.535)` with yaw 1.743 rad; branch wp 1016 is nearest at 3.58 m. These measurements are topology, not a driven route or the active player's selected stall. `game/race_pits.c:1805–1832` additionally requires the actual lane trigger, a heading/distance/speed window at the selected `PitPos`, and a near-stop before service.

The test-copy Imola directory does not contain a standalone SCN. `game/track.c:1553–1584` instead selects text `4Imol.trk` as the scene, and its lines 3877–3888 define CollTarget `xpitin`/`xpitout` instances. Both referenced GMT members exist in the writable `4Imol.gtr` (SHA-256 `c50daf455b898cb164ea66d27f532a8af34adba4efbe64ccffb9b7d4cf37e171`). Card80 decoded both under the repository GTR2 GMT 2.10 grammar and verified identity effective scene pose. XPITIN bounds are `x[-11.018,-3.080], y[-28.319,-13.310], z[391.490,422.167]`; its two emitted triangles differ in normal by about 1.2°, so retain both. XPITOUT bounds are `x[-274.290,-271.256], y[-28.779,-14.860], z[414.687,429.777]`; its two faces are effectively coplanar. Corrected AIW branch chords 968→969 and 1021→1022 cross the lower faces toward positive winding-normal side at about 109.80 m and 383.57 m from branch record 947. Card80’s earlier one-record-early labels/distances and two claimed main-loop closing-chord intersections are withdrawn in its erratum: those chords are not linked `WP_PTRS.next` edges. A full linked-edge review is still needed before branch-only semantics can be claimed. See [`Card80 Imola pit trigger geometry`](../../evidence/an2/imola_pit_trigger_geometry_20261231.md) for input hashes, offsets, vertices, per-face planes, exact cut positions and limits. Retained Card76 has only stationary S request/cancel with `inPits=0`; AO5's XPITOUT result used test placement and AI handover and has no human pose/input trajectory. The existing `rfmap` shared-memory record (`game/rfmap.c`, `game/rf_shared.h`) can provide synchronized world position, orientation, speed, pedals, steering and `inPits` on a later port run, but its position is the player's CG while `race_pits.c` compares pit placement against point R; a stall comparison must apply the loaded car's `phys_place_offset` (`race.c:542–550`). The map still does not export the current AIW waypoint/branch or pit-state enum. Do not invent steering pulses. See [`AN2 player pit-entry map`](../../evidence/an2/player_pit_entry_map_20261231.md) for method, exact waypoint table, source references, limits and reconsideration condition.

For a bounded physical entry probe, `wp_pos` begins a waypoint and `WP_PTRS` commits that waypoint (`game/track_aiw.c:223–306,397–400,597–604`). The writable `4Imol.AIW` gives actual index 965 `(8.4846,-27.8011,395.3038)`, 968 `(-6.6294,-27.7718,396.1304)` and 969 `(-11.5462,-27.7650,396.1581)`. The mapped lower-face XPITIN cut near `(-9.8205,-27.7674,396.1484)` is on 968→969, about 18.33 m of branch polyline after waypoint 965. `game/physics_collision.c:887–916` checks vehicle feeler segments, so the car may meet the trigger before its CG reaches that plane. `putwp=965` is the short test-placement candidate, subject to a live `inPits=0` check before input. This is a source/geometry inference, not a driven result.

## Card81 physical input-to-pose baseline (2026-12-31)

One authorized copied-profile port launch reached a zero-AI Race, Race green, and NVIDIA Vulkan render, then stopped before any input pulse. The first failed guard compared the shared map's `trackName` display value to the file stem: the reader printed `Imola, 2004 FIA GT Championship Round 8` while the controller required `4Imol`. The writable test-copy `4Imol.gdb` has that exact TrackName; `game/physics_load.c:617,1406–1407` reads it into `g_track_name`, `game/rfmap.c:230` copies it to `rfShared.trackName`, and `tools/telemread.c:71–73` prints that slot. `game/content.c:656` likewise uses GDB TrackName as the visible track label. This is a controller-guard mismatch, not evidence that the filled map or selected Imola route is absent. The CSV had an initial stationary row with gear `0` and zero pedals/steer, but no command was sent and no input response was measured. The prior zero-launch bundle had a lock-guard error and an inner-manifest `wrapper.log` mismatch; the single launched bundle's post-wrapper final manifest verifies. Full pins, manifests and stop evidence are in [Card81 input-pose baseline](../../evidence/an2/player_input_pose_baseline_20261231.md).

## Card82 resource-preflight stop (2026-12-31)

A new Card82 private stage (879,804,060 bytes) was copied for a corrected display-name guard and a focused Alt_L Shift Up/gear 0→1 readback. The mandatory post-stage `check_limits.sh --mode quick` refused work at 90% shared `${TMPDIR:-/tmp}` use (6.3 GiB free), with the scratch state at 31.1 GiB. The unlaunched stage was removed; no Card82 controller was launched and no input/gear result was obtained. That first `q8f8dtb_` bundle remained unsealed; its exact limits output, staged hashes, and cleanup state are cited in [Card82 resource-stop evidence](../../evidence/an2/player_input_pose_corrected_20261231.md). At that point, reconsider only after the shared-mount guard passes following staging, then require independent PREPARE review and coordinator GO. This resource stop did not revise Card81's observed display-name guard mismatch.

Unresolved: manually driven service; original-GTR2 UI parity; other-profile breadth beyond the repaired 560-byte Allowed Vehicles case. Do not infer any of these from the request/unrequest messages alone.

### Card82 staged input guard (2026-12-31)

After the scratch gate passed, one sealed controller invocation stopped before Xvfb/Wine/game startup because the private stage kept `dist/rfpc/run/dslifecycle.ZLdf3x/autotest.txt` (123 bytes, SHA-256 `82adaecae500e704076932c6954535f42a3b19bebe08e5aa10cc0cf256cb589a`) instead of the pinned 75-byte direct-Race input (SHA-256 `5323c9ec06753250c6ad43f27322b6b40081ef6f893e0782c683d12ddda719d8`). The guard correctly stopped; cleanup and final manifest passed, with no game PID or key input. This was a private staging defect, not input/engine evidence; a later fresh stage verified the intended input byte-for-byte before its single authorized launch. See [`Card82 prelaunch and run evidence`](../../evidence/an2/player_input_pose_corrected_20261231.md).

### Card82 final corrected-stage run (2026-12-31)

The fresh stage and post-stage resource gate passed; a single authorized copied-profile zero-AI Imola run reached Race green with the NVIDIA Vulkan renderer and a filled telemetry map for one player Porsche. The measurement helper stopped before any input because telemetry CSV header row 0 ended in `\r`, which its exact-header comparison rejected. The captured CSV has one header and five sample rows; the first sample was stationary at gear 0. `actions.txt` records the malformed-header rejection and failure; `input_edges.tsv` contains only its header, so no Shift Up/A/steer/Z pulse was issued and no physical control response was measured. Cleanup was clean; the two RUN manifests verified and the stage was removed. This is a CSV parser/controller harness failure, not an input/gameplay defect. The Card82 one-launch allowance is spent and must not be retried. See [`Card82 final run evidence`](../../evidence/an2/player_input_pose_corrected_20261231.md).

### Card83 CRLF parser and input-to-pose result (2026-12-31)

The private streaming parser now strips exactly one terminal CR from CRLF records, retains exact schema/column checks and rejects lone/embedded/doubled CR, blank records, nonfinite numeric values, malformed quoting, and overlong records. Offline coverage passed 16/16 cases against the captured five-row CRLF stream, its LF form, split CR/LF chunks, one-byte chunks, quoted track comma and negative fixtures. The parser tests load no controller/key-dispatch path. See [`Card83 parser and input evidence`](../../evidence/an2/player_pose_crlf_correction_20261231.md).

One authorized copied-profile run reached Race green, filled one player Porsche map and parsed 439 rows. Shift Up read back gear 0→1. A produced throttle input (0.181 rising to 1.000) and RPM response (1,191→2,742), but the A-end speed was only 0.01 m/s and yaw/position were unchanged; first missing edge is throttle-driven movement. Steering was skipped by the speed guard at 0.036 km/h, so no steering input/binding conclusion follows. Z read back brake 0.986 and the controller's five-low-sample in-pulse condition; after release the car transiently reached 0.30 m/s and then settled to zero around ET 13.6. Do not call this a stable post-release stop. Cleanup and RUN/final manifests passed. No pit entry is established and Card83's single-launch/no-retry allowance is spent.

### Card85 census repair and sealed-bundle import stop (2026-12-31)

The private live/cleanup accounting helper accepts only a successful complete numeric `du -sb` result, retries up to three times with 50 ms intervals, separates over-cap from persistent-read failure, and keeps the 100 MiB cap and strict prelaunch baseline checks. Its offline injection and real-`du` suite passed 7/7; the inherited input/guard suite passed 18/18. One authorized port run reached Race green under NVIDIA Vulkan and filled the one-player telemetry map, confirming the accounting repair cleared the earlier live-readiness barrier. It then stopped before telemetry parsing or any key because the new bundle omitted `telemetry_parser.py`, a direct local dependency of `measure.py`; `input_protocol.py` was present. No action/edge/pose files or key input exist, so Card85 adds no control, motion, steering, brake, stable-stop or pit-entry evidence. The 27,684,003-byte growth remained under cap; cleanup was clean, the stage was removed and both RUN manifests verified. The one-launch allowance is spent; do not retry Card85. Future PREPARE must close the local-import manifest over launch-time Python entry points and run a manifest-bound import smoke before staging. See [Card85 census-repair evidence](../../evidence/an2/player_rolling_steer_census_repair_20261231.md).

### Card84 rolling-steer controller stop (2026-12-31)

The controller passed 18 offline safety cases and one authorized port invocation was made. Runtime accounting stopped before the telemetry reader and input controller: a live `du -sb` traversal encountered a disappearing `.spv.tmp` shader-cache file, returned nonzero through the `pipefail` pipeline under strict shell mode, and terminated the run. The raw log reaches player-car loading/pipeline readiness but does not directly prove Race green. No telemetry or input-edge file was produced, no key was sent, and no player-motion or pit-entry conclusion follows. Cleanup completed with no reported issue; the stage was removed and both inner and final run manifests verified. This is a harness accounting race, not evidence of an engine/control defect. Card84's single launch is spent. Card85 later added and tested a bounded retry of complete size traversals while preserving the cap, but its one run stopped before keys because the sealed measurement bundle omitted `telemetry_parser.py`; it produced no control result. See [Card84 rolling-steer stop evidence](../../evidence/an2/player_rolling_steer_20261231.md) and [Card85 census-repair evidence](../../evidence/an2/player_rolling_steer_census_repair_20261231.md).

### Card86 final rolling-steer calibration (2026-12-31)

A fresh package passed 16 parser, 18 controller and 7 accounting offline cases. AST closure plus a no-side-effect import smoke confirmed that the exact Card83 parser and all six input-controller symbols resolve from the sealed bundle. Shell helper and output-destination closure passed after adding the two inherited omissions for staged-autotest and clean-stage reports. One final copied-profile zero-AI port run reached Race green, read back gear 0→1, reached 1.0 m/s under A, and logged throttle-driven displacement. At 8.244 km/h and 257 m from XPITIN, the pre-pulse guard admitted a 250 ms comma pulse; telemetry showed steering 0.533 and yaw +1.20°. Speed rose to 5.60 m/s (20.16 km/h) by ET 13.600 across and after the pulse, so the 10 km/h precondition was not continuously enforced and does not establish a safe longer drive. Z read back brake 1.000; 22 fresh post-release rows remained 0–0.01 m/s over ET 14.833–15.900. Cleanup was clean, the 830,709,749-byte stage was removed, 27,900,799 bytes of run growth stayed below cap, and both RUN manifests verified. This closes only the rolling-steer calibration line: no pit entry, service, original parity, or complete player pit journey was attempted. See [Card86](../../evidence/an2/player_rolling_steer_import_closure_20261231.md).


### Card87–88 near-XPITIN physical approach (2026-12-31)

Card87's opt-in telemetry reader retains the default 61-column schema and adds
a unique-player `inPits` readback when requested; synthetic 0→1 and ambiguity
checks passed. A live `putwp=965` zero-AI Race read `inPits=0`, one physical
Pit Request and gear 0→1, but 80 separated A pulses did not move the car
(maximum sampled speed 0.01 m/s). This is an input waveform limit, not a
failed XPITIN crossing. See [Card87](../../evidence/an2/near_xpitin_player_entry_20261231.md).

Card88 used a different held-A/immediate-Z controller with advancing telemetry
and a post-brake rebound check. In one zero-AI run, 21 physical A/Z pairs moved
the player's CG from signed XPITIN plane -20.149 m to -10.573 m with maximum
branch cross-track 0.019 m. All 1,596 reader rows retained `inPits=0`.
The planned 1.2 m/s sampled peak limit stopped further input before the mapped
968→969 cut. This verifies controlled movement along the test-placed branch
but **does not** test whether the physical feeler triggers entry. No pit stall,
service, full-lap journey or original parity follows. See
[Card88](../../evidence/an2/near_xpitin_sustained_input_20261231.md).


### Card89 guarded player XPITIN edge (2026-12-31)

One source-mapped `putwp=968` zero-AI Imola Race produced 20 advancing
post-placement neutral/stopped, unique-player `inPits=0` rows before input.
Physical S produced `pitobj stop=1 ai=0 in_pits=0`, and Shift Up read back
gear 1. During the seventh bounded held-A burst, telemetry changed
`inPits=0` at ET25.400 to 1 at ET25.433, with throttle 1.000, CG
lower/upper plane distances -2.384/-2.419 m and branch cross-track 0.005 m.
The first 1 row was observed after A key-down return and before its key-up
began; the log independently records `pitobj stop=2 ai=0 in_pits=1` at
25.43 s. This is a verified **test-placed, physical-input port pit-entry
slice**. CSV observation does not identify the exact feeler/contact instant
or prove a normal full-lap journey or original parity.

After the controller's final brake, its read-only reader continued and
recorded stop states 3→4→0, refuel and XPITOUT without further commanded
keys. The pinned PLR has `Autopit=1`; `game/physics.c:1098–1104,1148` selects
Autopit inside the lane and calls `autopit_drive`, while `rfmap.c:238–240`
reports unfiltered *driver* input. Speed rose to 21.46 m/s after the last key,
then the car stopped/refuelled/exited with `ai=0`. This is strongly
source-consistent with Autopit control, though its internal throttle was not
directly instrumented. Do not call it manually controlled service/exit. Cleanup and the final 116/116 private
manifest passed. See
[Card89](../../evidence/an2/wp968_player_xpitin_boundary_20261231.md).


### Card90 manual-service route (read-only, 2026-12-31)

With the player in the lane, `Autopit=0` disables the port's internal
throttle and `autopit_drive` path but leaves pit request, trigger, service
and exit rules active (`game/physics.c:1098–1104,1148–1151`,
`game/race_pits.c:1743–1857`, `game/race_results.c:458–496`).
Card89's `garages: player 0/0` selects pit0/spot0. Static Imola branch
distance from wp968 to pit0's nearest centerline station is ~245.50 m;
the station is ~3.159 m across from the stall axis, so centerline following
misses the ≤1.5 m across service window. The car must also meet point-R
distance/heading and ≤0.2 m/s stop gates. XPITOUT is ~31.46 m past that
station. This is a source/content route, not an Autopit-off drive. A
safe 245 m manual run first needs measured low-speed steering, point-R
lateral and stop-distance response. See
[Card90](../../evidence/an2/manual_pit_service_route_20261231.md).


### Card91 near-stall right-steer guard (2026-12-31)

A pinned private `Autopit=0`, zero-AI `putwp=1012` run read back one
physical period/right steering pulse. It reached sampled steer 0.108,
yaw 79.18→79.02°, and modeled point-R stall-across -3.361→-3.328 m
(+0.033 m toward pit0). The 69.773 ms key interval followed an A hold
that had already reached 0.750 m/s. Residual post-A acceleration carried
sampled speed to **2.93 m/s (10.55 km/h) during Z**, violating both the
1.2 m/s calibration and 10 km/h safety guard. Z subsequently stopped
with no rebound; `inPits` stayed 0. This establishes a small directional
response, **not** a safe low-speed steering/control envelope. The one
launch was exhausted; do not repeat its waveform. See
[Card91](../../evidence/an2/near_stall_steer_calibration_20261231.md).

### Card92 keyboard handoff limit (2026-12-31)

Read-only alignment of sealed Cards86/88/89/91 key edges and observer-stamped
telemetry found 28 straight low-speed A→Z pairs with about 55–59 ms from A-up
return to Z-down return. A Card88-fit sampled-peak envelope of last observed
pre-A-up speed +0.90 m/s covered Card89's seven held-out pairs, but missed
Card91's A→period→Z peak by 1.42 m/s. Card91 had a 165 ms handoff and a
higher pre-release RPM; the data do not isolate which difference dominates.
`game/main_drive.c:308–350` captures main-frame pressed state;
`game/stepin.c:322–326,398–425` ramps keyboard pedals during physics passes,
while `game/controls.c:987–991` says the fixed-rate input thread does not read
keyboard hardware. Axis-bound pedals bypass the digital ramp. The 20 Hz
asynchronous readback cannot certify a continuous peak or safe manual stall
approach. The same keyboard waveform is ruled out; analog physical-input
feasibility is the next local discriminator. See
[Card92](../../evidence/an2/low_energy_handoff_model_20261231.md).

### Card93 analog feasibility and test controller (2026-12-31)

`game/controls.c:456–495,940–984` maps JOY1 axis half bindings into
calibrated values; `game/stepin.c:398–412` takes axis-bound brake directly
and axis-bound steering directly only when both steering halves are on
axes. Separate steer and brake axes can overlap. The local host had no
joystick node or accessible `uinput` device node, and Card91's Wine log
enumerated no DirectInput game controller. This is a local physical-input
gap, not a native-Windows requirement. The port's test-only `joysim.txt`
and `window.txt` commands (`plat_pc_dinput.c:808–1000`) can feed analog
axes for a port control experiment, but do not prove physical input or
original parity. Failed device reads preserve last axis state with `lost`
set (`plat_pc_dinput.c:1336–1354`), so a future controller must explicitly
guard loss/freshness. See
[Card93](../../evidence/an2/analog_control_feasibility_20261231.md).
