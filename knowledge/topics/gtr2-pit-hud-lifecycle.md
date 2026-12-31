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

The test-copy Imola directory does not contain a standalone SCN. `game/track.c:1553–1584` instead selects text `4Imol.trk` as the scene, and its lines 3877–3888 define CollTarget `xpitin`/`xpitout` instances. Both referenced GMT members exist in the writable `4Imol.gtr` (SHA-256 `c50daf455b898cb164ea66d27f532a8af34adba4efbe64ccffb9b7d4cf37e171`). Card80 decoded both under the repository GTR2 GMT 2.10 grammar and verified identity effective scene pose. XPITIN bounds are `x[-11.018,-3.080], y[-28.319,-13.310], z[391.490,422.167]`; its two emitted triangles differ in normal by about 1.2°, so retain both. XPITOUT bounds are `x[-274.290,-271.256], y[-28.779,-14.860], z[414.687,429.777]`; its two faces are effectively coplanar. AIW branch chords record 967→968 and 1020→1021 cross the lower faces toward positive winding-normal side at about 104.72 m and 378.5 m from branch record 947. Two unusually long main-loop closing chords also intersect XPITIN, so neither branch-only semantics nor a physical main-road crossing is established. See [`Card80 Imola pit trigger geometry`](../../evidence/an2/imola_pit_trigger_geometry_20261231.md) for input hashes, offsets, vertices, per-face planes, exact cut positions and limits. Retained Card76 has only stationary S request/cancel with `inPits=0`; AO5's XPITOUT result used test placement and AI handover and has no human pose/input trajectory. The existing `rfmap` shared-memory record (`game/rfmap.c`, `game/rf_shared.h`) can provide synchronized world position, orientation, speed, pedals, steering and `inPits` on a later port run, but its position is the player's CG while `race_pits.c` compares pit placement against point R; a stall comparison must apply the loaded car's `phys_place_offset` (`race.c:542–550`). The map still does not export the current AIW waypoint/branch or pit-state enum. Do not invent steering pulses. See [`AN2 player pit-entry map`](../../evidence/an2/player_pit_entry_map_20261231.md) for method, exact waypoint table, source references, limits and reconsideration condition.

Unresolved: manually driven service; original-GTR2 UI parity; other-profile breadth beyond the repaired 560-byte Allowed Vehicles case. Do not infer any of these from the request/unrequest messages alone.
