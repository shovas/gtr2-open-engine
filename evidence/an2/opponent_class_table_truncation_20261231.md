# Opponent class table truncation — 2026-12-31

`classes_build` previously tokenized a 255-byte copy of each class list. A boundary fragment could appear as a false class and later classes were omitted. It now scans complete original words for the table and skips names that do not fit its 48-byte entry, preserving its delimiters, reserved flags, case-insensitive deduplication and 256-entry cap. The shared first-class display tokenizer is unchanged; table and tick tokenization still differ for `&` and `!`.

`python3 tests/test_opponent_class_table_truncation.py` passes with extracted production table, tick and first-class bodies and fake catalog/profile seams: boundary fragment, later class, 47/48-byte names, duplicates, flags, rejected catalog item, cap, ordinary ticks and unchanged first-class control. The old source fails the boundary case. `test_auto_opponent_class_truncation.py`, `test_rfm_filter_token_identity.py` and the C `test_opponent_filter_ticks.c` regression pass. The latter's stale 48-byte fake player buffer was corrected to the current 64-byte declaration. Fakes do not establish live UI or persistent profile saving.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `5b9838b2d7a5be3e38b2e4c877da78b484e94db120ac5b671b87330d25173b97`. No game, Wine or network run occurred. Names of 48 bytes or more remain unsupported in the table; no corpus or original parity claim follows.

**Subsequent change:** Card99ca replaces the separate first-class copied-token traversal with full-source spans; the table behavior in this report is unchanged. See [first class evidence](first_class_full_source_20261231.md).
