# AI telemetry slot exhaustion — 2026-12-31

`telem_open` previously fell through after all 1,000 numbered paths were reported occupied and opened slot 999 with truncation. It now disables telemetry and returns without opening when the loop exhausts. Ordinary first-free and open-failure behavior remains in the host fixture.

`python3 tests/test_ai_telemetry_slots.py` passes with extracted production opener and fake storage: 1,000 occupied slots, free 000 and 999, flags/header and failed open. The previous source fails the exhausted-slot assertion. No other directly applicable AI telemetry opener fixture was found. A false `fs_stamp` remains ambiguous: cached negatives, errors and concurrent creation can still lead to opening with truncation. This fix establishes neither physical absence nor race/no-follow safety.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `7549efe93fa0557dd8778a528494837ef25ed608fdaa452a8c77f0dc46e01cda`. No game, Wine or network run occurred.
