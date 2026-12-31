# AN2: wp968 player XPITIN boundary (Card89)

**Scoped result: a test-placed player entered the port pit lane during physical throttle.** One zero-AI Imola Race placed the player at AIW waypoint 968. Twenty advancing post-placement telemetry rows were stationary, neutral and `inPits=0` before any key. Physical Pit Request then produced `stop=1 ai=0 in_pits=0`, and Shift Up read back gear 1. The first observed `inPits` 0→1 occurred during held A in burst 7, before A was released, at engine time 25.433 s. A matching pit-object log line at 25.43 s changed to `stop=2 ai=0 in_pits=1`. This is a **port, zero-AI, test-placement entry slice**; it does not establish a normal player-driven lap, service control, or original-GTR2 parity.

## Prepared boundary and guards

- The writable test-copy `4Imol.AIW` SHA-256 `1d07b91f69120400c7cf9974e32db2a07a3728702e6a1c83ac4cc276aa4d50a4` yielded 1,124 parser-indexed waypoints. The linked 965→969 route places point R at wp968 `(-6.6294,-27.7718,396.1304)` with next wp969 `(-11.5462,-27.7650,396.1581)`. Source-derived `putwp` yaw is 90.323°, and the retained same-car telemetry convention predicts 89.677°. The point-R distances to the decoded lower/upper XPITIN triangle planes are −3.093/−3.128 m. These values were checked offline against the pinned source before launch; see [Card80 geometry](imola_pit_trigger_geometry_20261231.md) and its waypoint-index erratum.
- The car's telemetry position is its CG, while `putwp` places point R (`game/race_pits.c:608–625`, `game/physics.c:711–743`, `game/rfmap.c:194–226`). Card88's wp965 same-car placement gave about 2.27 m point-R to CG offset along this near-straight branch. The preregistered wp968 baseline window was therefore lower-plane −7 to −3 m, heading 80–100°, branch cross-track ≤3 m, height within 2 m and stopped/neutral/`inPits=0`. A 20-row window had to advance in engine time after placement and a current telemetry file had to be ≤0.2 s old. A pre-input `inPits=1` would have stopped without a key. This window is a bounded inference from port placement and Card88, not a measured original-car feeler location.
- The fresh controller reused Card88's physical A release at fresh speed ≥0.3 m/s or a 0.7 s decision cap, immediate focus-guarded Z, five fresh ≤0.15 m/s rows and ≥0.5 s rebound watch. It kept sampled peak ≥1.2 m/s, sampled ≥1.8 m/s and >10 km/h stops, advancing engine time, ≤3-row/0.15 s A backlog, lateral/heading/plane guards and unconditional key release. The Card89 limit was eight bursts/20 s. Forty offline parser, state, release, geometry and resource/accounting cases passed; the PREPARE manifest verified 56/56 files. No steering, AI handover, lane-state injection, engine edit or original-game launch occurred.

## One-run chronology

| Stage | Readback |
| --- | --- |
| Race readiness | `session: Race begins (type 7, 0 AI)`, green, `putwp: ... point 968 ... heading 1.576`; NVIDIA GTX 1060 Vulkan renderer |
| Baseline | First 20 telemetry rows engine time 10.950–11.917 s: speed 0, gear 0, `inPits=0`, heading 89.68°, CG x/z −4.360/396.110, lower/upper planes −5.292/−5.334 m, cross-track 0.123 m |
| Request and gear | One physical S request: `pitobj: ... stop=1 ... ai=0 in_pits=0`, one `Pitstop Requested` message; physical Shift Up read back gear 1 before A |
| Approach | Six complete held-A/Z bursts moved along the branch with stable stops. Burst 6 ended at lower plane −2.413 m and `inPits=0`. Seven A and seven Z actions have complete down/up begin/return key edges. A-up return to Z-down begin ranged 39.1–42.6 ms. |
| First edge | A7 key-down returned at monotonic ns `302893247106482`. A fresh 0 row at ET 25.400 was observed at ns `302893846865695`, with throttle 1.000. The next row, ET 25.433, was observed at ns `302893877483297`: `inPits=1`, throttle 1.000, speed 0.370 m/s, CG x/z −7.360/396.130, lower/upper planes −2.384/−2.419 m, cross-track 0.005 m. A7 key-up began at ns `302893877681145`, about 0.198 ms after that row was observed. The Race log separately records `pitobj: t=25.43 stop=2 ... ai=0 in_pits=1`. |
| Safe stop | A7 actual held interval 0.646 s; Z engaged after release. Burst 7 sampled peak 0.810 m/s, ended after five fresh ≤0.15 m/s rows, with no rebound. Controller stopped on the first entry verdict; no eighth burst. |

The observer timestamps place a sampled 0→1 edge after A7 key-down returned and before its key-up began. The preceding sampled row was 0 while throttle was read back at 1.000. The CG was still on the negative side of both triangle planes, consistent with the port's feeler-segment trigger implementation (`game/physics_collision.c:887–916`); this does not measure which feeler hit first. CSV generation and observation are asynchronous, so the monotonic readback alone cannot prove the exact physics contact instant or general causality beyond this guarded run.

The input controller inspected 317 rows through ET 26.783 s; maximum sampled speed was 1.07 m/s and maximum cross-track was 0.123 m. The independent read-only telemetry reader continued to ET 85.917 s after the last physical key. Its complete 1,497-row CSV passed `parser.feed` and `parser.finish` and has two pit-state transitions: 0→1 at ET 25.433 and 1→0 at ET 53.583. The later log shows pit-object states 2→3→4→0, a fuel change and motion up to 21.46 m/s. Those **passive later observations are outside the controller's speed/input phase**; no physical control or service action was commanded or validated for them. They must not be called a player-controlled pit stop or exit. A source-led review of the automatic post-entry behavior is the next useful discriminator; another waypoint/input rerun is not justified by this result.

## Reproducibility and cleanup

Launch HEAD was `a77df8a75e661555e02c152d597c00b0ea0dc0bc` with a clean tree. Port executable SHA-256 `01528178e77858451aef24ef3cab8634c94772359a8c9e0be4ebbb9492b31fad`; opt-in reader SHA-256 `5a978be6de0423f015ec323b441f071c8292bc8a694cf3fb86476b4d9a86cca2`. The one fresh private stage had 2,215 files, 23 symlinks and 812,037,106 baseline bytes; all 23 source/test-copy/seed pins passed. The runtime wrapper held the named lock for one launch only. No proprietary install content was read as a rollback source.

Private raw bundle: `../open-gtr2-evidence/an2-wp968-player-boundary.l6OrCZ/`. Important files are `PREPARE.READBACK.txt`, `PREPARE.geometry_check.txt`, `input_edges.tsv`, `telemetry_clock.tsv`, `entry_summary.txt`, `actions.txt`, `burst_outcomes.tsv`, `run_log.txt`, `telemetry.csv`, `telemread.stderr`, `telemetry_validate.txt`, `cleanup.txt` and `work_growth.txt`. The PREPARE manifest SHA-256 is `51f33178edf92e9127523411e5fa929710e8e8e44766c64d8ea525a386b456c4` (56/56 verified). The final `RUN.FINAL.SHA256SUMS` SHA-256 is `84b81c94ae999b0cbff53a56032d8c0f4bbb36301e19b8e17cb99d8f3a7c0b34` (116/116 verified).

The wrapper and controller returned 0 with `ENTRY_OBSERVED`. Cleanup reported no issue: the exact game, reader and Xvfb process groups exited; the fresh stage, display `:77`, X lock and runtime lock were absent at readback. Runtime stage growth was 28,471,314 bytes against the 100 MiB cap. No retry occurred. The later passive pit-service/exit trace does not extend the scoped player-input acceptance beyond the first guarded 0→1 edge.


## Source-led classification of later movement (postrun review)

The later movement is consistent with the port's **Autopit aid**, rather than
unpowered coasting. The pinned seed and postrun PLR both have `Autopit="1"`
and `No AI Control="1" // AI never has control over car (except autopit)`.
In `game/physics.c:1098–1104`, the player in the pit lane with
`PHYS_AID_AUTOPIT` substitutes internal throttle `1 - brake`;
`game/physics.c:1148` then calls `autopit_drive`
(`game/physics_line_aids.c:582+`). The shared reader exposes the driver's
*unfiltered* `g_throttle_in/g_brake_in/g_steer_input`
(`game/rfmap.c:238–240`), so its zero pedal columns after the last key do
not show the internal Autopit command.

After controller input ended at ET26.783, the read-only CSV speed rose from
0.14 m/s to 21.46 m/s at ET32.200, stopped around ET43–44 while
`pitobj` advanced to service and fuel rose from about 49.77 to 65.00 L,
then moved again before XPITOUT at ET53.583. `game/race_pits.c:207–220`
maps stop states 2/3/4 to approach/service/leaving. The exit log's `ai=0`
excludes the normal AI takeover at that point; it does **not** exclude
Autopit. This source/profile/timeline combination strongly supports Autopit
control of the post-entry service and exit, but the run did not directly
instrument `g_pass_autopit` or internal throttle. It is still a port-only
test-placed observation, not manually controlled service or original parity.
