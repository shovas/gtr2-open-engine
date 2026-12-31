# Case-insensitive exact-fit lookup — 2026-12-31

Both cached and uncached `find_ci` branches previously required the output buffer to exceed, rather than equal, the directory, slash, matched entry and terminating NUL length. They now accept equality. This corrects a false miss for a matching path without changing matching or the meaning of other failures.

`python3 tests/test_find_ci_exact_fit.py` passes with production function bodies and fake cached and physical listings: exact fit, one-byte short, larger output, case matching, absent name, read/open error and close controls. The worker reports both modes fail the exact-fit assertion with the pre-change source. `python3 tests/test_controller_path_lifecycle.py` also passes with its corrected exact-fit expectation. Independent review verified the slash/NUL arithmetic and cleanup branches. Fake listings do not establish PC case conversion, complete enumeration, negative-result certainty, physical identity or races.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `3410cab035433bab11264ae5014b378701847204595d33bba808f842c817a3b9`. No game, Wine or network run occurred.
