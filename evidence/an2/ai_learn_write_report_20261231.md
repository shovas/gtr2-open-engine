# AI learning write reporting — 2026-12-31

`lrn_lap` formerly emitted written/success events even when `lrn_write` failed, potentially reporting the previous successful path. `lrn_write` now reports its result; the lap still stops learning but sends written/success events only on reported success. Failure sends a new, hardcoded English chat message and leaves the last successful path unchanged. This does not add retry or establish correct physical target identity.

`python3 tests/test_ai_learn_write_report.py` passes using production serializer, lap and race reporting bodies with fake writer and UI: write/mirror/format/precondition failures, previous-path sentinel, successful event order, ordinary unfinished lap and inactive slot. The worker reports the prior source fails the failure-event assertion. `python3 tests/test_ai_learn_serialization_bounds.py` also passes. Storage, UI and AI are faked; no live or original parity claim follows.

The combined Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed with Card99am present; `dist/rfpc/rfpc.exe` SHA-256 `e3bd5c1b4e3e6512c10f69ce9e1ab71328cfe0bf7864640ab03eeedb084fac77`. No game, Wine or network run occurred.
