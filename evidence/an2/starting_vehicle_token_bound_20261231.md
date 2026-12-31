# Starting vehicle token bounds — 2026-12-31

`grant_starting_vehicles` previously stopped reading a word at its 47-byte buffer limit and resumed the same word as another candidate. It now consumes the entire delimited word before rejecting an unsupported overlong token. Supported names, case-insensitive `.veh` handling, candidate order and draw count remain unchanged in the host fixture.

`python3 tests/test_starting_vehicle_token_bound.py` passes with the production selection body, production structure types and fake ownership/randomness. It covers 47/48-byte words, 43+`.veh` and 44+`.veh` boundaries, both false prefix and suffix matches, a following valid token, separators, case, deterministic choice and already-owned selection. Independent baseline comparisons failed both false-match cases. `python3 tests/test_load_profile_clear.py` passes. The rFm input field itself may truncate data before this function; long words remain unsupported. No real career, corpus or original-game parity is established.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `ef3321838d199aa6f905a86674bad52be2c2eb518fc86d5b75a9e6b00a1c4c2e`. No game, Wine or network run occurred.
