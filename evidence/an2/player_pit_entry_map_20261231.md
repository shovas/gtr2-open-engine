# AN2 player pit-entry map — 2026-12-31

## Scope and result

Read-only source/content/evidence review for a possible later player-driven Imola pit run. No game was launched, no build or code change was made, and no original-install file was read or written. The writable test-copy AIW gives a useful topology and stall reference, but it does not locate the XPITIN/XPITOUT trigger planes or supply a retained human pose trace. Independent review found the named trigger meshes in the writable track archive; their geometry and effective pose have not yet been decoded. This is a partial static map, not a validated drive route or service result.

## Method and source

Read the writable test-copy `4Imol.AIW` at `${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/GameData/Locations/Imola/4Imol.AIW` as bytes, decoded Latin-1 (the file has an initial NUL-containing comment), removed `//` comments for numeric fields, and parsed each `wp_pos` record through its `WP_PTRS`. Followed the second pointer (`next`) to measure the main and branch polylines in 3D Euclidean metres. File size was 383,903 bytes; SHA-256 was `1d07b91f69120400c7cf9974e32db2a07a3728702e6a1c83ac4cc276aa4d50a4`.

Source cross-checks:

- `game/track_aiw.c:302–324, 597–604` treats the third `WP_PTRS` value as a branch link and the second as `next`; `wp_finish` follows branch links and determines where a lane joins the lap path. `track_line_xz` returns the parsed waypoint coordinates without a map transform (`:775–789`).
- `game/track_aiw.c:53` and `:628–633` retain only the yaw component of AIW `PitOri`; `game/race_pits.c:251–258` uses forward `(-sin(yaw), 0, -cos(yaw))` for the stall axis.
- `game/race_start.c:72` selects the assigned player pit, falling back to team 0 if no spawn pit is assigned. The map below therefore labels team 0 as the fallback/example, not as a runtime readback of the selected stall.
- `game/race_pits.c:1805–1832` gates arrival on being in the lane and green, then compares the car reference point with the selected `PitPos`: ≤5 m 3D distance; along-stall offset −1.5 to +5 m; across ≤1.5 m; heading dot ≥0.85; speed ≤0.2 m/s before the mark (≤2 m/s if already past it), then ≤0.2 m/s to begin service.
- `game/track_scn.c:768–773` identifies XPITIN/XPITOUT as named scene trigger instances whose CollTarget mesh triangles form the planes; `game/physics_collision.c:887–905` tests car segments against those triangles. The writable test-copy Imola directory has no standalone `4Imol.SCN`, but `game/track.c:1553–1584` selects text `4Imol.trk` as the scene. Its lines 3877–3888 declare `xpitin`/`xpitout` with `XPITIN.GMT`/`XPITOUT.GMT`; both named members exist in `4Imol.gtr` (SHA-256 `c50daf455b898cb164ea66d27f532a8af34adba4efbe64ccffb9b7d4cf37e171`). The AIW alone cannot give either exact trigger plane or its crossing direction; the locally available GMT geometry is Card80's next discriminator.

## Static route table

Coordinates are AIW/world metres `(x,y,z)` in the port's left-handed, `+y`-up frame (`game/rf_shared.h:25–27`). `distance` is only an AIW waypoint polyline measurement, not a trigger-plane distance or a steering-path guarantee. Waypoint line numbers refer to the writable test-copy file above.

| Route landmark | AIW/content evidence | Position / heading | Interpretation and limit |
|---|---|---|---|
| Race grid slot 0 | `[GRID]` `GridIndex=0` | `(-270.250,-27.581,401.583)`, `Ori.yaw=1.737 rad` | Start reference. Nearest main-path point is wp 1 (`4Imol.AIW:763`), `(-271.5555,-27.5305,404.8653)`, 3.53 m away. |
| Main path approaching pit split | wp 1 following `WP_PTRS.next` to wp 870; wp 870 at line 11191 | wp 870 ` (101.0218,-27.9362,389.2804)`, `WP_PTRS=(869,871,947,0)` | Approximately 4,520.45 m along the waypoint polyline from wp 1. Third pointer opens lane branch 1 at wp 947. This is a long approach, about 92% of the AIW lap length 4,920.246 m; it is not a physical control plan. |
| Pit branch join / branch start | wp 947 at line 12115 | `(99.8197,-27.9338,390.4380)`, `WP_PTRS=(870,948,871,1)`; tangent to wp 948 implies yaw ≈1.646 rad using the stall-forward convention | Lane branch 1 begins at the main-path split wp 870, then continues through `next`; its link points to main wp 871. AIW says `pitlanes=1`. |
| Example/fallback stall | `[PITS] TeamIndex=0`, file lines 436–438 | `PitPos=(-241.293,-27.594,417.535)`, `PitOri=(-0.004,1.743,0.002)`; nearest branch waypoint wp 1016 at line 12943 is `(-243.4958,-27.5426,414.7164)` (3.58 m) | wp 947→1016 is about 353.79 m along branch 1; the point-to-stall offset is not a target error because lane waypoints need not sit on the stall marker. Actual player `stall_pit()` can use another assigned team. |
| Lane endpoint / lap rejoin | wp 1067 at line 13555 | `(-501.7364,-26.9754,403.8583)`, `WP_PTRS=(1066,46,46,1)`; tangent to wp 46 implies yaw ≈0.337 rad | Branch chain ends by linking to main wp 46 at `(-502.7383,-26.9718,400.9927)`. Branch 947→1067 is about 612.95 m total; this endpoint tangent is not the XPITOUT plane. |
| XPITIN and XPITOUT planes | Not present as coordinates in this AIW; text `.trk` names both CollTarget GMT members in the writable `.gtr` | **Not yet decoded** | Exact geometry and effective pose are the next local question. No branch waypoint is a safe substitute for either trigger plane. |

## Existing physical bindings, feedback, and evidence gap

Card76's retained copied `Controller.ini` confirms the active keyboard preset bindings: Accelerate `(0,30)` / A, Brake `(0,44)` / Z, Steer Left `(0,51)` / comma, Steer Right `(0,52)` / period, and Pit Request `(0,31)` / S (`evidence/an2/player_pit_request_input_20261231.md`; `docs/specs/spec_commandes.md:822–825`). Card76 actually exercised only two S request/cancel pulses, and remained `in_pits=0`; it has no approach or steering trace. The retained AO5 service/exit route used `pittest` positioning and then AI ownership. Its logs confirm service/leaving/XPITOUT/NONE but do not preserve the player's position, yaw, pedal inputs, or route into the lane (`evidence/ao5/pit_hud_exit_control.md`, especially its first-run and follow-up results).

The port already has a route-relevant readback channel: enabling `rfmap` makes `game/rfmap.c:189–226, 280–305` publish once per frame. The player record contains world `pos`, `oriX/Y/Z`, `speed`, and `inPits`; top-level fields include current input throttle/brake/steering and gear. `rf_shared.h` documents the world axes. Important frame caveat: shared-map `pos` is the player's CG (`rfmap.c:194–196, 226`), while the pit-arrival window uses point R (`race.c:542–550`, `race_pits.c:1822–1832`). A precise stall comparison must apply the loaded car's `phys_place_offset` through the exported orientation, not compare CG directly with `PitPos`. This is enough to correlate a later bounded manual approach with input and pose, and to observe entry via `vehicle[0].inPits`; the shared map does **not** export current AIW waypoint ID/branch or pit-state enum. Existing `pitobj` lines can show stop-state transitions; actual XPITOUT is separately logged by `game/race_results.c:456–494` when the player was in the lane and leaving.

No steering pulses are specified here: there is no evidence-derived mapping from a physical command duration to Imola world displacement/heading, and the locally available trigger meshes have not yet been decoded into a safe stop margin. A later route run would first need a read-only, low-rate pose/input baseline on the grid and enough samples while approaching the split to establish displacement and heading response; then it can be stopped before the decoded trigger or explicitly use `vehicle[0].inPits` as the entry edge. The first unresolved local geometry observation is the effective XPITIN polygon transform (and corresponding XPITOUT transform for a complete service/exit route), followed by the missing player pose/input trajectory. Do not claim lane entry or service from this static map.

## Reconsideration condition

Reopen route planning after Card80 decodes or precisely bounds the locally available XPITIN/XPITOUT scene/mesh transform, and a separately scoped port run can capture synchronized RF shared-map pose/input samples. Until then, retain the table as topology only; do not infer an open-loop input sequence from AI-owned AO5 evidence.
