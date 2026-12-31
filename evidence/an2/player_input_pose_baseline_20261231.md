# Card81 player input-to-pose baseline: first mapping guard

## Scope and result

One Card81 port run was authorized to measure a copied-profile zero-AI Race's physical A, rolling-steer, and Z input response using the port shared telemetry map. It reached Race green on the pinned NVIDIA Vulkan renderer, then stopped before `measure.py` and before any key input. The precise first failed check was a test-harness string mismatch: the reader's filled map reported the GDB `TrackName` display value `Imola, 2004 FIA GT Championship Round 8`, while the controller demanded the file/stem spelling `4Imol` in that field. This run gives no input-to-motion, steering, yaw or stop measurement and does not establish a player pit route.

## Run sequence and retained manifests

The first sealed private bundle, `../open-gtr2-evidence/an2_player_input_pose_baseline_20261231.eFRydI`, consumed **zero game launches**. Its PREPARE manifest SHA-256 is `f8d67fdf4b854a578c7b9f5091bb7a97a1268b93e827f2bed8c60675fc258249`. The wrapper acquired the runtime lock, then the controller stopped at `runtime lock already present` before creating Xvfb, starting the port or reader, or sending input. `cleanup.txt` records no cleanup issue. Its inner RUN manifest SHA-256 is `afa97220f0ca97121e1f0328a3f9664f8225db1600c89f9b79ab211580f171ff`; verification has one mismatch, `wrapper.log`, because the outer lock wrapper appended its exit line after the inner manifest was sealed. Preserve this failed prelaunch bundle as-is.

A separate corrected private bundle, `../open-gtr2-evidence/an2-player-input-pose.zdzHQE`, received the one authorized game launch. PREPARE manifest SHA-256: `7cb754042d9a6cec737d732e90dacfa22d922d1ee35548e7fb25bf01371d19da`. The inner RUN manifest SHA-256 is `1b6340739c8c83a61d51dee55cda7022fa13417e2f51aa842f99045e55b3c2f1`; the complete post-wrapper RUN.FINAL manifest SHA-256 is `f96a4ee1c24269129a6924533a231323d7da3880542ec689b303d7c43e7bb372`. Both verify. The final manifest covers the wrapper's post-command log and return-code record as well as the inner run evidence.

## Observed stop and source interpretation

The runtime log records `render: PC, Vulkan 1.4 (NVIDIA GeForce GTX 1060)`, `session: Race begins (type 7, 0 AI)`, and `green: Race at 10.35 s`. `telemread.stderr` then records `mapped+filled, track=Imola, 2004 FIA GT Championship Round 8`, `numVehicles=1`, and `veh[0] control=0 isPlayer=1 ... vehicle='03064_NGT_PORSCHE_GT3'`. The controller's check instead required literal `mapped+filled, track=4Imol`, and emitted its first failure at `shared map not filled for exactly one player vehicle`. The count and player/car identity conditions were present; the display-name comparison caused the combined guard to reject a populated one-car map.

This is source-backed by the port data path and the pinned writable test-copy GDB. `GameData/Locations/Imola/4Imol.gdb` (SHA-256 `49e3e70df317d7c5dc264774f9f40572219cfc33c3993e59f20fbd7e6ab091f8`) declares `TrackName = Imola, 2004 FIA GT Championship Round 8`. `game/physics_load.c:617,1406–1407` identifies `g_track_name` as the GDB TrackName and copies the parsed field into it; `game/rfmap.c:230` copies that value into the shared map's `trackName`; `tools/telemread.c:71–73` prints the map field as `track=...`. `game/content.c:656` also uses GDB TrackName as the track's visible label when nonempty. The observed string is therefore the expected display name for the requested `4Imol` content, not evidence that map creation failed. A later controller should compare the telemetry field with the pinned GDB TrackName or validate selection through a separately identified field, not expect the file stem in this display-name slot.

`telemetry.csv` contains reader rows captured before the guard stopped the run. Its first row reports gear `0`, speed `0.00`, and zero throttle, brake and steering. This is only a pre-input observation: the controller had not sent A, comma or Z, so gear 0 is not attributed to any command and no gear interpretation is claimed. The measurement helper did not run; no signed pulse response or sampling-delay estimate exists.

## Cleanup and limits

The second run records `cleanup_issue=` empty and runtime rc 2, with the first stop at the shared-map guard. Runtime growth in the private staged directory was 27,743,172 bytes against the separate 100 MiB cap. The owned X :77 lock and staged private runtime were removed; the runtime lock was absent afterward. No retry was run. No original GTR2 install was launched or modified, and no engine code or build was changed for this card.

## Reconsideration

Card81's input-to-pose acceptance remains unmet. This run isolated a narrow controller-guard defect; the bounded Card82 controller must be independently reviewed and receive the coordinator's GO before any follow-up launch. Do not infer a physical steering calibration or extrapolate an input sequence to XPITIN from this run.
