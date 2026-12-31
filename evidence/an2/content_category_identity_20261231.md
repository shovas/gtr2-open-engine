# Content category identity — 2026-12-31

Content tree building formerly compared category components clipped to 159 bytes while team ranges compared the complete category; same-prefix categories could merge and make a vehicle unreachable. It now compares complete component spans and stores row labels in the existing stable intern pool. Team rows also compare the complete raw category consistently with `team_end`, covering distinctions in whitespace and below displayed depth four. Vehicle comparisons remain case-insensitive and venue comparisons case-sensitive.

`python3 tests/test_content_category_identity.py` passes with production pool/tree/range/selection bodies and synthetic catalogs: long common-prefix categories and reachable cars, same category/multiple teams, raw-space and depth-five distinctions, empty components, ordinary depth changes, long venues and large pool blocks. The worker reports the old source fails the first missing-row assertion. Independent review verified pool lifetime and hierarchy controls. No live catalog, corpus coverage or original parity is established.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed with Card99ao present; `dist/rfpc/rfpc.exe` SHA-256 `09786222635e6933c6f977fb2c8a6c02f9a244ba6915b352d3ac19781b43b73b`. No game, Wine or network run occurred.
