# Card96: long opponent filter selection and save

**Result:** the port no longer truncates a long opponent filter while deciding
which class ticks are selected. This is a source-level and host-test result;
the opponent screen and original-GTR2 behavior were not run or compared.

The earlier [long-filter roundtrip](long_filter_roundtrip_20261231.md) verified
that a retained copied CCH filter has 560 bytes and survives save, but did
not exercise opponent class ticks. The retained seed contains F550, SALEEN,
and 996GT3RSR at zero-based character offsets 421, 484, and 527. Read-only
inspection of the writable test copy's stock Ferrari, Saleen and Porsche
`.car` files found those exact class tokens. The active rFm's acceptance of
those cars was not established by this source check.

Before this change `game/apps_field.c:class_listed` copied at most 255
characters into a local buffer. It therefore missed later tokens and could
mistake the truncated prefix of a crossing token for a whole class. The new
scan walks the original string without modifying it, compares full token
lengths case-insensitively, and retains the same delimiters: space, tab,
comma, pipe, ampersand and exclamation mark.

`tests/test_opponent_filter_ticks.c` builds a 562-byte synthetic filter with
a token starting at offset 249 and crossing byte 255, a later mixed-case
token and a final token. It checks those selections, rejects substring and
truncated-prefix matches, invokes the production `classes_ticks` and
`classes_to_filter` path, and reopens the saved temporary profile to compare
all four player filter keys. `tests/opponent_filter_file_shim.c` supplies
POSIX read/write and path seams; the profile parser, setter and writer are
the production `game/profile.c`. This does not exercise the PC platform's
actual atomic file replacement.

The focused test was compiled with `cc -std=c99 -O0 -DREAL_PROFILE
-ffunction-sections -fdata-sections -Igame` against `game/apps_field.c`,
`game/profile.c`, `game/common.c`, the file shim and test, linked with
`-Wl,--gc-sections`, in a fresh temporary directory. Replacing only
`apps_field.c` with the `HEAD` pre-fix version compiled successfully and
failed the test (rc 1) on selection, false truncated-prefix match, and
tick-to-filter conversion. The changed source compiled and passed (rc 0),
including reopening the temporary PLR. The existing
`tests/test_str_unquote.c` compiled with the same section flags and passed.
All tests used disposable synthetic data; no Wine, original install or game
launch was involved.

An incremental Windows-target `./scripts/build_pc_linux.sh --mode release --jobs 4` completed successfully with patched `apps_field.c`; the resulting `dist/rfpc/rfpc.exe` SHA-256 is `ffb02ccc002b93e4be83943788b12610fe133ef6feeeb529a70f2e66642ba039`. No runtime UI run was performed on this executable.
