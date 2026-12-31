# Card83 telemetry CRLF correction and player input pose result

## Scope

Card82's one authorized launch reached Race green and filled the one-player map, then its private measurement controller rejected the CSV header because the complete CRLF line retained a terminal carriage return. Card83 corrected only the private streaming parser and tested it offline before one new port launch. No shared reader, engine source, or original GTR2 installation was changed.

## Offline parser correction and regression

The pinned Card82 capture used as the fixture is 2,218 bytes: one header plus five data rows, all CRLF, including the quoted track value `Imola, 2004 FIA GT Championship Round 8`. Its SHA-256 is `830722786f968a75f3d2636649e21e7c4cdf5e1b50e2c58e9e1c55ff3f517744`. The old parser compared the header including its terminal `\r` against the LF-only expected header and stopped at row 0.

The new private `telemetry_parser.py` normalizes exactly one terminal CR for a complete LF-delimited record. It keeps the exact header and 61-field row requirements, strict CSV quoting, numeric parsing, rejects embedded/lone/doubled CR, blank post-header records, non-finite selected values and records over 8,192 bytes. The controller imports this parser; the offline tests import only the pure parser module and have no controller, `subprocess`, xdotool or key-dispatch path.

`PYTHONDONTWRITEBYTECODE=1 python3 -m unittest -v test_telemetry_parser` passed 16/16 cases: retained raw CRLF, LF equivalent, CR/LF split across chunks, one-byte chunks, quoted commas, malformed header, embedded/doubled/lone CR, blank row, missing/extra columns, invalid/nonfinite numbers, unmatched quote and oversized record. Full output and hashes are in private bundle `../open-gtr2-evidence/an2-player-pose-crlf.E09jOz` (`offline_regression.txt`, `offline_input_hashes.txt`).

## PREPARE and run integrity

The sealed PREPARE manifest SHA-256 is `64cfc09bbc87c8d048786d06ec27349964634f4b40e4c0395cb0a3c6895dc554` (53 entries; all verified). It pins clean repository HEAD `98c694f3b3003fed4466551b829aab9c3132c851`, build source `67c1af5c6b127f5af483af5e34f9e3addaa1a35d`, the exact 15-path post-build delta, executable/BUILD_INFO/reader, owned test-copy inputs and copied-profile seeds. Source, profile/controller binding, runtime tools and syntax checks passed.

The fresh private stage contained 2,221 regular files and 30 symlinks, with `du -sb` baseline 830,719,564 bytes. The complete file manifest SHA-256 is `8a75abd202937306bf9909c7b4176d309910b3b85135ad03db09c87eba6c123d`; symlink map SHA-256 is `bc140327f0d982305a0832cc8c928d083d6315c190718c6d748a406cf05028d6`. The staged direct-Race autotest was exactly 75 bytes, seven lines, SHA-256 `5323c9ec06753250c6ad43f27322b6b40081ef6f893e0782c683d12ddda719d8`. Clean-stage checks found no prior log, shader, telemetry, cache, replay or UserData-log outputs and exactly four pinned Shovas inputs. The 2,218-byte telemetry fixture existed in the bundle only for the offline parser tests, not in the game stage.

The post-stage `scripts/check_limits.sh --mode quick` passed at 87% use of the shared scratch filesystem with 8.2 GiB free and scratch state 29.7 GiB; the 1 GiB reserve held. The output census found all 56 runtime destinations absent. The runtime lock and display :77 were absent before launch. No original game was launched.

## One authorized port launch

The single `run_locked.sh` invocation returned rc=0. The log reached the zero-AI Imola Race and recorded Race green at 10.35 s under NVIDIA Vulkan. The shared map reported exactly one player-controlled `03064_NGT_PORSCHE_GT3` and the pinned GDB display name `Imola, 2004 FIA GT Championship Round 8`.

The parser accepted 439 telemetry rows from ET 10.883 through 32.850. Baseline at ET 11.833 was gear 0 and stationary. A focused 100 ms `Alt_L` Shift Up produced a gear 0→1 telemetry readback at ET 12.117. A 300 ms A pulse produced throttle readback rising from 0.181 at ET 12.200 to 1.000 at 12.383; RPM rose from 1,191 to 2,742 by ET 12.433. At the A-end sample speed was 0.01 m/s, position and yaw were unchanged, and the run's maximum post-baseline displacement across the 439 rows was about 0.091 m. The first unmet in-window threshold is therefore `A_motion_response`; throttle input was observed, while the short A-end window did not establish useful rolling speed. The later creep cannot by itself separate delayed propulsion from residual simulation motion.

The steering safety guard examined the ET 12.433 sample at 0.036 km/h, below the minimum rolling threshold, and skipped steering. No comma/steer pulse was sent; this is a safety-skip, not an absent steering binding result. Z produced brake readback up to 0.986 and five consecutive low-speed samples during the bounded in-pulse window. After Z release, speed later reached 0.30 m/s at ET 13.067 with throttle/brake zero, then decayed to zero around ET 13.6 and remained there through the capture. Thus the in-pulse stop check is not evidence of a stable post-release stop. No pit-entry or service inference follows.

Cleanup recorded rc=0 and an empty cleanup issue; the owned stage was removed and the runtime lock, game, reader and Xvfb were cleaned up. The copied profile, Controller.ini and CCH remained byte-identical to their seeds. `RUN.SHA256SUMS` SHA-256 is `3fcac07298a7dbd70e48001a0dd9b889fc1e24c6e0fc12380da17e19e7158605`; `RUN.FINAL.SHA256SUMS` SHA-256 is `f649c698961f33b59c4c55b4742fe467d85cb94d86dd4327cb729a6088a9e883`. Both manifests verify; the finalizer reports 107 files and 1,395,041 bytes, below the 100 MiB cap. Raw telemetry, actions, edges, summaries and cleanup are retained in the private bundle above.

## Result and boundary

Card83 is **partial**: gear selection, throttle input readback and brake input readback were observed, but useful rolling speed was not reached by the A-end guard; steering was correctly withheld by the speed guard. The test does not identify why the car did not move and does not establish stable stop behavior after brake release. The one-launch/no-retry allowance is spent. Do not repeat this route under Card83; any follow-up needs a distinct, source/evidence-led task and a new mission scope.
