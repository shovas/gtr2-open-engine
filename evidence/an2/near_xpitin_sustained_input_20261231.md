# AN2: near-XPITIN sustained player input (Card88)

**Result: bounded partial observation, no pit entry.** One port Race at test-only `putwp=965` accepted a physical Pit Request and Shift Up. Twenty-one held-A/immediate-Z bursts moved the unique player along the pit-entry branch while all observed `inPits` values remained 0. The controller stopped when burst 21 reached its conservative sampled peak of 1.200 m/s. The final sampled position remained upstream of the XPITIN lower-triangle plane. This does not test service, a full-lap manual journey, original-game parity, or a trigger crossing.

## Basis and protocol

- The distinct protocol addresses Card87's 80 short A pulses, which did not move the car, and Card86's longer A hold, which did move it before a late brake. The corrected parser-indexed AIW placement is `putwp=965`; the XPITIN cut lies on linked waypoints 968→969. See `docs/MISSION.md` Card88, `evidence/an2/player_pit_entry_map_20261231.md`, `evidence/an2/imola_pit_trigger_geometry_20261231.md`, and the Card86/87 notes.
- Repository HEAD was `f3bf04674dafea3a3f71887a38b25de9df40a05e` at PREPARE and launch. Port executable SHA-256 `01528178e77858451aef24ef3cab8634c94772359a8c9e0be4ebbb9492b31fad`; opt-in telemetry reader executable SHA-256 `5a978be6de0423f015ec323b441f071c8292bc8a694cf3fb86476b4d9a86cca2`. A fresh private stage used the owned test copy, the pinned profile/controller and 85-byte direct-Race input, not original-install bytes. Its prelaunch baseline was 812,037,106 bytes, 2,215 regular files and 23 symlinks.
- The controller required one player, `inPits=0`, neutral and stopped after placement; the Race log shows `type 7, 0 AI`, `putwp` point 965, green, and the NVIDIA GTX 1060 Vulkan renderer. A physical `S` produced exactly one `Pitstop Requested` message; physical Shift Up read back gear 1. It then held A until fresh sampled speed ≥0.3 m/s or a 0.7 s decision cap, released A, and pressed Z after a fresh focus check. Z was held until five fresh samples were ≤0.15 m/s, followed by a ≥0.5 s rebound watch. Repetition required measured displacement and a stable stop. Offline release/focus/freshness/geometry/accounting/parser checks passed 35 cases; the PREPARE manifest verified 54/54 files.
- During the A hold, the controller rejected a telemetry file older than 0.2 s, no new row for >0.15 s, nonadvancing engine time for >0.2 s, >3 rows of backlog, or >0.15 s engine-time gap. It stopped for focus loss, cross-track >3 m, sampled speed >10 km/h, sampled peak ≥1.8 m/s, or `inPits=0` near signed plane −2 m. A measured A down-to-up span >0.85 s was a failure. These are sampled and host-observed guards; they cannot bound an unsampled speed peak.

## Observations

| Readback | Result |
| --- | --- |
| Race/profile | Zero-AI Race, green; unique player in neutral, initial `inPits=0` and speed 0 |
| Physical control | One Pit Request log message and gear-1 telemetry before any A burst |
| Bursts | 21 completed A/Z pairs; all 21 A and 21 Z actions have begin/return down/up edges |
| A-to-Z gap | 39.3–43.6 ms from A key-up return to Z key-down begin across the 21 pairs |
| Input stop | Burst 21: A released at 0.686 s; 0.611 m burst displacement; sampled peak 1.200 m/s; verdict `sampled_peak_1p2_mps`, no further burst |
| Controller-observed telemetry | 894 rows, engine time 11.017→55.800 s; speed 0→max 1.200 m/s→0, `inPits=0` throughout; cross-track ≤0.019 m |
| Position/plane | Initial x/z 10.750/395.180, signed plane −20.149 m; final x/z 0.990/395.700, signed plane −10.573 m. The closest observed plane value was −10.563 m, still upstream of the −2 m no-edge stop neighborhood. |
| Complete reader output | 1,596 valid opt-in CSV rows, `inPits=0` in every row, maximum sampled speed 1.200 m/s; strict `parser.feed` plus `parser.finish` passed. The reader continued after controller input stopped. |

The conservative sampled-peak stop occurred before the corrected XPITIN cut, so the run does not decide whether player entry triggers at that cut. The moved position and 21 bounded handoffs do establish that sustained physical throttle, immediate physical brake, fresh telemetry, and branch tracking work in this test-only zero-AI route. No steering, AI handover, lane-state injection or full-track drive was used. A further controller variant should not be launched as an automatic retry; reassess the source-side throttle/brake response and entry geometry or pivot to another engine/gameplay item first.

## Raw evidence and cleanup

Private bundle: `../open-gtr2-evidence/an2-near-xpitin-sustained-input.3ZOmD9/`. The final manifest `RUN.FINAL.SHA256SUMS` has SHA-256 `9505adf76c1a78dda9706819ac1ee345b54deb35ec0fded3f73da087c56a2584`; independent recheck verified 112/112 entries. Important raw files: `actions.txt`, `input_edges.tsv`, `burst_outcomes.tsv`, `telemetry_clock.tsv`, `telemetry.csv`, `telemread.stderr`, `run_log.txt`, `measure_stdout.txt`, `cleanup.txt`, `work_growth.txt`, and `telemetry_validate.txt`. The PREPARE manifest SHA-256 is `27c13054a5a802956b284f172f75230859dd9b45f292bd1a1ff343a851cda679`.

The single `runtime_with_lock.sh` launch returned 0 with scoped `PARTIAL` output. Cleanup reported no issue: the exact game, reader and Xvfb process groups exited; the fresh private stage, display `:77`, X lock and named runtime lock were absent at readback. Private runtime growth was 28,527,331 bytes, below the 100 MiB cap. No original installation was modified; no retry occurred. A process-exit and manifest verdict does not convert the observed zero pit state into a negative trigger result because the car did not reach the cut.
