# Track sort key truncation — 2026-12-31

The track comparator previously formatted venue plus event into 320-byte buffers and compared the clipped strings. It now compares the full concatenated streams as unsigned bytes, preserving case-sensitive `strcmp` sign and equality when the venue/event boundary differs.

`python3 tests/test_track_sort_key_truncation.py` passes with the production comparator, tree and pool bodies: 318/319/320 boundaries, long shared prefixes, case and non-ASCII bytes, empty/prefix/cross-boundary keys, event override and synthetic qsort/tree controls. It also compares 1,296 short synthetic combinations to actual concatenated `strcmp` signs. The prior source fails an isolated 319-byte prefix case. The category hierarchy fixture also passes. Full concatenated-key order does not guarantee every identical venue is contiguous when another venue's key interleaves; no live catalog or original parity claim follows.

The combined Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed with Card99aq present; `dist/rfpc/rfpc.exe` SHA-256 `b187a359ca1bc5add681aeeeac3e980d68f4d5d991b8a133b367fe26ef4199ac`. No game, Wine or network run occurred.
