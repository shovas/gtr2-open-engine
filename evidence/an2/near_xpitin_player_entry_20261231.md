# Near-XPITIN player entry: reader and one physical attempt

## Scope and result

Card87 added an opt-in `--pit-state` column to the telemetry reader, then ran
one bounded port session from a test-only near-entry placement. No engine code
or original installation was changed. The player did not reach XPITIN: 80
short physical A pulses left the car effectively stationary, and the controller
stopped at its pulse-count cap. This does not establish a pit-lane transition.

The default CSV header and row remain the existing 61-field schema. With
`--pit-state`, the reader appends one 62nd field, `inPits`, selected from the
unique vehicle whose `isPlayer` is exactly 1 and `control` is exactly 0. A
missing or ambiguous player, invalid vehicle count, or invalid pit-state byte
is reported as an error; the reader does not substitute a false zero. The
selection is checked before each output row, so an invalid mid-stream sample
does not emit a misleading row.

Source context: `game/rf_shared.h` defines the player/control/pit fields;
`game/rfmap.c:278-285` exports the physical player's `hud.in_pits` state to
vehicle zero; and `game/race_results.c:456-496` sets that state on the physical
player's `TRIGGER_PITIN`/`TRIGGER_PITOUT` events.

## Offline checks

Focused synthetic test:

```sh
TMPDIR="${TMPDIR:-/tmp}/open-gtr2" gcc -D_GNU_SOURCE -std=c11 -O2 -Wall -Wextra -Werror tests/test_telemread_pit_state.c -lm -o "${TMPDIR:-/tmp}/open-gtr2/telemread-pit-state-test" && TMPDIR="${TMPDIR:-/tmp}/open-gtr2" "${TMPDIR:-/tmp}/open-gtr2/telemread-pit-state-test"
```

Result: `PASS pit-state selection, 0->1, default 61-column compatibility,
opt-in 62-column output, no/ambiguous/invalid rejection`.

The fixture checks exact default-header compatibility, opt-in header and row
field counts, a synthetic 0-to-1 state change, a player in a nonzero slot,
`--pit-state` before the output path, and missing, duplicate, malformed, and
out-of-range player/state cases. Rejected states produce no row bytes.

Reader-only Windows-target build:

```sh
python3 -m ziglang cc -target x86_64-windows-gnu -O2 -Wall -Wextra -Werror -o build/telemread.exe tools/telemread.c
```

The build succeeded. SHA-256: source `tools/telemread.c`:
`d03dde34cf527ed483d6bcca7eb5ebff5b0895969ae912c98874d75e63cf1782`;
reader `build/telemread.exe`:
`5a978be6de0423f015ec323b441f071c8292bc8a694cf3fb86476b4d9a86cca2`;
focused fixture `tests/test_telemread_pit_state.c`:
`d28a102c19bbad37b37b675c747476a402dbd2c0715402098828a435f23eeb16`.

## One guarded port attempt

The independently reviewed private PREPARE is at
`../open-gtr2-evidence/an2-near-xpitin-player-entry.trY8sz` (PREPARE manifest
SHA-256 `170b5f80f630d5f81ddeb3e758dde59eb2dc2d51d5d1b768520fa55e4e687dd7`).
Its fresh 812,037,106-byte owner-only stage contained the pinned port build,
copied profile, and direct zero-AI Imola Race input with `putwp=965`; 36/36
offline protocol, parser and accounting cases passed. Active S/Shift Up/A/Z
bindings, 59 absent runtime output destinations, test-copy/source pins, GPU,
free space and runtime ownership were checked before the one launch. The
ordinary `runtime_with_lock.sh` wrapper ran the exact private `run_locked.sh`
once; no retry or original-game run occurred.

The port logged `Race begins (type 7, 0 AI)` on NVIDIA GeForce GTX 1060 Vulkan
and placed the player's car at parsed AIW waypoint 965, point R
`(8.5,-27.80,395.3)` with heading 1.624 rad. The first 20 opt-in telemetry rows
gave neutral gear, `inPits=0`, zero speed, lower-XPITIN-plane distance
`-20.149 m`, and branch-centerline distance `0.004 m` for the reported CG.
One physical S pulse yielded exactly one `msg: Pitstop Requested` and a
`pitobj` line with `ai=0 in_pits=0`; physical Shift Up then read back gear
0→1. No AI handover, `pittest`, `pitdrive`, `lanefollow`, or steering was used.

The controller sent 80 nominal 60 ms A pulses, each with fresh telemetry before
the next. Measured down-to-up spans were 90.378–93.499 ms (mean 91.131 ms),
below the 100 ms acceptance cap. In 402 saved CSV rows the maximum reported
throttle was 0.556, maximum sampled speed 0.01 m/s, and the reported CG x
changed only 10.75→10.74 m. Every `inPits` field was 0; brake and steering
readbacks remained 0 because the speed never reached the Z threshold and no
steer was commanded. The first controller failure was `A pulse count cap 80`.
It is a bounded no-motion result for this *intermittent* throttle protocol,
not evidence that XPITIN failed or that continuous throttle would not move.

The controller stopped before its success-path reader wait and complete-file
validator, so `telemetry_validate.txt` does not exist. After cleanup, the copied
CSV was separately checked with:

```sh
python3 ../open-gtr2-evidence/an2-near-xpitin-player-entry.trY8sz/validate_telemetry.py ../open-gtr2-evidence/an2-near-xpitin-player-entry.trY8sz/telemetry.csv
```

That offline `parser.feed` plus `parser.finish` check passed: 402 complete
62-column rows, first and last `inPits=0`, 148,457 bytes. It does not change
the controller's rc 2. Cleanup reported an empty `cleanup_issue`, removed the
owned stage, game/reader/Xvfb PIDs and `:77` display, and released the exact
runtime lock. Runtime growth was 27,908,273 bytes, below the 100 MiB cap.
Both RUN and RUN.FINAL manifests independently verify; the final manifest SHA-256
is `54178937fecc80a94a9bf7c8121674e2bb7b64ef8fcb782eb7e502419fe2bdf2`.
The raw CSV, log, input-edge timestamps, controller actions, source readback and
cleanup record remain in the private bundle. No second Card87 run is warranted
under the one-launch card.

## Limits

The synthetic reader checks establish the default/opt-in schema and fail-closed
player selection; the live run establishes one unique-player `inPits=0` baseline,
physical request and shift input, and no motion under its 80 short A pulses.
It does not test a driven XPITIN crossing, pit service, a full player journey,
or original-game parity. A distinct next task would need a source-reviewed
motion strategy and renewed speed/focus controls, not another run of this
intermittent-pulse controller.
