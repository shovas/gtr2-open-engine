# Track sibling name bounds — 2026-12-31

`sibling` previously clipped a GDB basename to 95 bytes before finding its last dot, potentially deriving an AIW/SCN/TRK name from an earlier dot. It also rejected a replacement that exactly fit. It now derives the stem from the full basename, validates the replacement length, accepts a 95-byte payload plus NUL and rejects overflow before lookup. Existing slash-based basename and parent behavior are unchanged.

`python3 tests/test_track_sibling_bounds.py` passes with the production sibling body and fake parent/lookup seams: normal AIW/SCN/TRK, no/multiple dots, early-dot decoy, exact/overflow bounds, missing lookup, zero-capacity and input/output aliases. The old source fails independent exact-fit and decoy checks. `python3 tests/test_find_ci_exact_fit.py` also passes. The fakes do not establish actual directory provenance, backslash handling, parent truncation, filesystem identity or live corpus behavior.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `05fb906c2e0a7e1f5865c8abf7dec1c472110b6d2c95ba89a0a8b566a035c490`. No game, Wine or network run occurred.
