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

Unresolved: manually driven service; original-GTR2 UI parity; other-profile breadth beyond the repaired 560-byte Allowed Vehicles case. Do not infer any of these from the request/unrequest messages alone.
