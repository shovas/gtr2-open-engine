# Starting vehicle field truncation — 2026-12-31

The rFm parser previously copied a parsed StartingVehicle value into a 96-byte field and could leave a partial final word that matched a known vehicle. It now keeps complete words before the boundary and drops a final word only when the first omitted byte continues it. This addresses parser-surviving input; earlier comment stripping/unquoting and original-game behavior are outside the result.

`python3 tests/test_starting_vehicle_field_truncation.py` passes with the production rFm parser and starting-vehicle selection body, using fake ownership and randomness. It covers 94/95/96/>191-byte values, all three omitted delimiters, complete prefixes, partial-match decoys, ordinary selection and multiple lines. Independent baseline comparison fails the partial-decoy assertion. The Card99al token and rFm scanner fixtures pass. No real career or corpus coverage is claimed.

The combined Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed with Card99an present; `dist/rfpc/rfpc.exe` SHA-256 `e3bd5c1b4e3e6512c10f69ce9e1ab71328cfe0bf7864640ab03eeedb084fac77`. No game, Wine or network run occurred.
