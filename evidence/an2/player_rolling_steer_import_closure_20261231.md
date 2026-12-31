# Card86 import-closed rolling-steer calibration

## Scope and offline closure

Card86 was the final bounded calibration run for the rolling-steer line. Card85 cleared its live size-accounting gate but stopped before any key because its fresh measurement bundle omitted `telemetry_parser.py`. Card86 reused the exact validated Card83 parser and input sequence; it did not change the engine, telemetry reader, or original GTR2 installation.

The new owner-only private bundle passed the 16-case Card83 CSV parser regression, 18-case fake-callback input controller suite, and 7-case size-accounting suite. The retained raw CRLF fixture remained 2,218 bytes, SHA-256 `830722786f968a75f3d2636649e21e7c4cdf5e1b50e2c58e9e1c55ff3f517744`; parser SHA-256 `9fd6c7614477563e9d144b4ca0ac446ac1d69f5e8058b0a92553328f31ab425f`; parser-test SHA-256 `c1b252a623671c4571cb390e70f2d53f6b56c2efd4c3053b6b4245c666baea68`.

An AST closure check found `measure.py`'s non-standard local imports to be `input_protocol` and `telemetry_parser`; both files were present. A no-side-effect import smoke confirmed `TelemetryCSVParser` and all six used controller symbols (`hold_until`, `pulse_for`, `steer_guard`, `classify_post_release`, `route_after_a`, `post_release_label`) resolved from the exact bundled files. It did not import or execute `measure.py`'s top-level input path. Shell references to `act.sh`, `focus_guard.sh`, `lock_recovery.sh`, `output_census.sh`, `run_port.sh`, and `work_size.sh`, and all eight directly invoked bundle Python helpers, resolved. The shell-write destination audit exposed two omissions inherited from Card85's census: `stage_autotest_check.txt` and `stage_clean_check.txt`; both were added to the new inventory. The resulting prelaunch census passed with 58 runtime destinations absent.

## Sealed PREPARE and run integrity

The sealed PREPARE manifest SHA-256 was `d7a8133859be73d59287e90e5f3a1ff33d9688afab9eb8a2c185d3c8d5b2d3ed` (58 entries; all verified). It pinned clean HEAD `5723feb7c946ec6a7e6cb21a18b2bc8f1b42b27c`, the current post-build path allowlist, executable/build/source/reader/profile/controller/content inputs, and runtime-tool identities. No original-install content was read. The direct-Race autotest was exactly 75 bytes, SHA-256 `5323c9ec06753250c6ad43f27322b6b40081ef6f893e0782c683d12ddda719d8`.

The fresh private stage contained 2,221 regular files, 30 symlinks and 830,709,749 bytes. Its complete file manifest and symlink map passed. Profile/controller binding passed; all 23 source-equivalence rows plus five seeded inputs and five runtime-tool pins passed. Post-stage limits reported 8,168,493,056 bytes free, above the 1 GiB reserve. Runtime lock and X lock were absent and display `:77` unavailable before launch.

One authorized `run_locked.sh` invocation completed with wrapper rc 0. The port log recorded an Imola Race with zero AI, green at 10.35 s, under Vulkan on NVIDIA GeForce GTX 1060. The telemetry reader reported one player-controlled `03064_NGT_PORSCHE_GT3` on display track `Imola, 2004 FIA GT Championship Round 8`. The parser accepted 439 rows from ET 10.967 through 32.900.

`RUN.SHA256SUMS` SHA-256 was `230fc7e943b9ab741ea2bdc27b378bd1128a0986a77350021dd9fb32870ea25f` (112 entries; verified). `RUN.FINAL.SHA256SUMS` SHA-256 was `5d138e21ff5799a92e90383651c99fe435cd22da373b8b6615865456fd4c40ad` (117 entries; verified). The inner sealer reported 1,407,588 bytes and the finalizer 1,422,672 bytes, both below the 100 MiB evidence cap. Cleanup rc was 0 with an empty cleanup issue; measured stage growth was 27,900,799 bytes. The owned stage was removed; game, reader and Xvfb were gone; runtime lock and X lock were absent and display `:77` unavailable after cleanup.

Private PREPARE and raw RUN evidence are retained at `../open-gtr2-evidence/an2-player-rolling-steer-import-closure.2rdl3xnw`.

## Measured input and telemetry result

The controller's first pre-input sample was stationary at gear 0, ET 11.950. A focused 100 ms `Alt_L` Shift Up pulse read back gear 0→1 (samples 22→26). A remained held under fresh-speed feedback for 0.975 s until its 1.0 m/s target. Peak speed was 1.73 m/s (6.23 km/h), peak throttle was 1.000, and displacement from A start to A end was 0.283 m. A-end yaw remained 80.48°.

The steering guard accepted the pre-pulse row at 8.244 km/h and 257.402 m from the XPITIN AABB. The controller sent one 250 ms comma pulse. Telemetry read back peak absolute steering 0.533 and yaw rose from 80.48° at ET 13.283 to 81.68° at ET 13.600 (+1.20°). This is a bounded observed response in one port run, not a matched-original result or proof that the pulse alone caused the yaw change.

There is an important safety limitation: `pulse_for` checks focus and releases the key on schedule, but it does not continuously recheck speed while the steering key is held. Telemetry rose from 2.29 m/s at ET 13.283 to 5.60 m/s (20.16 km/h) by ET 13.600, spanning and following the 250 ms pulse. The controller proves the pre-pulse eligibility sample was below 10 km/h; it does not prove the speed stayed below 10 km/h throughout the pulse. A future longer physical drive needs a continuously monitored speed guard and a short fail-safe key release. The rise also follows A throttle release, and 20 Hz telemetry does not isolate the pulse's contribution.

The controller then held Z for 1.098 s until its low-speed target; peak brake readback was 1.000 and keyup succeeded. It collected 22 fresh post-release rows from ET 14.833 to 15.900; speed ranged from 0 to 0.01 m/s, passing the controller's 0.15 m/s one-second criterion. The remaining capture stayed at zero speed after ET 15.9. The controller reported `PASS` with `first_missing_response=none`, under its declared criteria; that result does not waive the steering-speed limitation above.

The complete measured sequence and key edges are in `actions.txt`, `input_edges.tsv`, `pose_summary.txt`, and `telemetry.csv` in the private bundle. Total position change from baseline to the end of the Z phase was 4.636 m. The car remained roughly 257 m from the mapped XPITIN region when steering became eligible and never attempted a pit-lane approach. No pit entry, stall, service, pit exit, original-game behavior, or original parity was tested.

## Result boundary and follow-up

Card86 closes the rolling-steer calibration line: the prior harness omission was repaired, and this one final run recorded gear selection, throttle-driven movement, telemetry steering/yaw response, braking input, and a bounded post-release stationary interval. It also exposed that a fixed steering pulse can outlast the 10 km/h precondition as the car accelerates. Do not create another package-repair or repeat-launch card for this sequence. Any future pit-entry/service work must be a separate evidence-led task with a continuous speed guard and its own risk, route, and acceptance contract.
