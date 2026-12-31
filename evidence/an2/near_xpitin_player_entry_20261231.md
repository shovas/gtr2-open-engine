# Near-XPITIN player entry: reader slice

## Scope and result

Offline-only Card87 work added an opt-in `--pit-state` column to the telemetry
reader. No engine code, game session, original installation, or live telemetry
was used. This does not establish a physical pit-lane transition.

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

## Limits

These checks establish the reader's opt-in schema and player-selection behavior
on synthetic data only. They do not verify a live map's `inPits` transition,
near-XPITIN placement, input attribution, or original-game parity. Those remain
for the separately guarded runtime investigation.
