# Season tree inline-brace string termination (2026-12-31)

`tree_load` parses event GDB and rFm text into nodes whose names and values point into its owned text buffer. When a name or value abutted a brace, the parser temporarily replaced the brace with NUL while adding a node, then restored it; restoration destroyed the node's string terminator. This is a source-derived parser defect; an affected shipped file or live gameplay failure has not been established.

The parser now leaves the delimiter NUL in place and performs the saved opening or closing brace's existing parent/last transition immediately before continuing after it. Tree text ownership and reload/free behavior are unchanged. The test compiles the actual `game/season.c` parser and public lookup functions with fake in-memory input files and normal `game/common.c` allocation helpers; no game asset or live file is modified.

- `python3 tests/test_season_inline_brace.py --baseline 2931dfa` — PASS: pre-fix `Event{X=1}` corrupts the stored event name and child value.
- `python3 tests/test_season_inline_brace.py` — PASS: adjacent opening/closing braces, GDB and season public lookup, nested and sibling nodes on one line, empty value/block, quoted braces and comment markers, comments, CRLF, whitespace/multiline controls, and tree clear/reload. The run measured 0.18 s / 28,800 KiB maximum RSS including compilation before the added nested control; the final test rerun passed.
- `python3 tests/test_opponent_cap_identity.py` — PASS with the actual season parser, 0.24 s / 28,952 KiB maximum RSS including compilation; rerun after the final fixture change also passed.

Scratch preflight reported 7,948,640 KiB available on `${TMPDIR:-/tmp}`; temporary compiler outputs use a securely named `TemporaryDirectory`. Peak compiler scratch was not separately measured. Independent source and fixture review found no blocking issue. The coordinator reran the baseline and focused regressions; `./scripts/build_pc_linux.sh --mode release --jobs 4` linked the Windows x64 executable successfully.

No original syntax/parity, stock-content prevalence, malformed-input completeness, gameplay or runtime claim follows. No game, Wine, original runtime, network or full suite was run.
