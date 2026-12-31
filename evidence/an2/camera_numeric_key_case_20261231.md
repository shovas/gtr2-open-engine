# Camera numeric key case, 2026-12-31

## Finding and change

`game/race_cameras.c` uses case-insensitive gates for camera keys, but `floats_of` used a case-sensitive substring search. Synthetic lowercase and mixed-case numeric fields could therefore retain defaults. The fix uses a case-insensitive first-substring search, retaining the existing empty-key, substring, delimiter and numeric behavior. Full key-boundary and whitespace rules are not addressed. Corpus incidence and original numeric-key parsing parity are unknown; `docs/specs/spec_cameras.md` describes camera names but does not establish this numeric-key behavior.

## Evidence

- `python3 tests/test_camera_numeric_key_case.py`: pass. The fixture exercises production `parse_cams`, `parse_cockpit` and `floats_of` bodies with real camera type definitions and an inert mirror stand-in. It covers mixed and exact case, LocalCam, TrackingCam and cockpit fields, empty-key listener fields, missing and malformed values, partial values, and substring behavior. The implementation agent observed the baseline fail the mixed-case LocalCam assertion.
- Independent source review checked substring, empty-key and numeric behavior; there was no earlier focused camera fixture identified.
- `./scripts/check_limits.sh`: pass at preflight. `./scripts/build_pc_linux.sh --mode release --jobs 4`: pass, Windows x64 target.
- No Wine, game, original runtime or network test was performed; camera appearance and original parity remain unverified.
