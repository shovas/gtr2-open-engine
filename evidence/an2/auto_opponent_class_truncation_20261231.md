# Automatic opponent class truncation — 2026-12-31

`auto_opponents` previously copied the selected vehicle's class list into 256 bytes before tokenization, omitting late words and potentially selecting a boundary fragment. It now scans complete original words, accepts those fitting the 1024-byte working filter, and skips longer words without clipping. Nearest-to-four, first-on-tie, delimiter and fitting upgrade-score precedence remain in the host fixture; an overlong upgrade score falls back to vehicle classes. The existing 400-byte diagnostic log can still truncate long text.

`python3 tests/test_auto_opponent_class_truncation.py` passes with production selection/filter-count bodies and matcher, fake catalog, settings and persistence calls. It covers boundary-prefix decoy, later class, 300-byte and 1023-byte words, 1024-byte rejection, tie, upgrade and no-change controls. The worker reports the old source fails the crossing-token case. The rFm filter regression also passes. Fake persistence does not establish actual profile saving; no corpus or original parity claim follows.

The combined Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed with Card99ar present; `dist/rfpc/rfpc.exe` SHA-256 `b187a359ca1bc5add681aeeeac3e980d68f4d5d991b8a133b367fe26ef4199ac`. No game, Wine or network run occurred.
