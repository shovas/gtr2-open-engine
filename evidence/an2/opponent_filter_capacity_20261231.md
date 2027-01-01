# Card97: opponent filter capacity and unchecked rows

**Scoped result:** an unchecked opponent class no longer stops reconstruction
of a filter before a later selected class that fits. The test uses synthetic
class names; whether a real stock or mod field reaches this capacity was not
established. No game or original installation was run.

`classes_to_filter` formerly tested the next class name's length in its loop
condition before checking whether that class was selected. The focused fixture
uses 21 selected distinct 47-byte class names, one unchecked 20-byte name,
and a selected one-byte `Z`. These lengths satisfy the class table's
`<48`-byte name and 256-entry limits. The desired 1,010-byte pipe-separated
filter plus NUL fits `g_sp_filter[1024]`. After the first 21 names, the
unchecked name made the old capacity expression 1,030 and ended iteration;
the later `Z` would have produced an expression of 1,011 and fit.

The focused `tests/test_opponent_filter_ticks.c` creates that class table,
populates ticks through production `classes_ticks`, calls
`classes_to_filter`, then reopens a temporary profile through production
`game/profile.c` and checks all four filter keys. The POSIX filesystem seam
is `tests/opponent_filter_file_shim.c`; it does not exercise the PC platform's
atomic replacement implementation. The old `apps_field.c` compiled and
failed (rc 1), losing the final selection and all four reopened-key checks.
The changed source compiled and passed (rc 0). The same test retains the
Card96 long-input and token-matching checks; the earlier
`tests/test_str_unquote.c` also compiled and passed.

The fix checks capacity only for a selected class and preserves the previous
stop on a **selected** class that does not fit. The regression explicitly
checks that selected-overflow behavior; `classes_all` and the pre-existing
exact-boundary policy are unchanged. No claim about a changed overflow
policy or real game UI follows from this test.

The incremental Windows-target `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; resulting executable SHA-256 `efbce8efb33d87d258e6ac079a714fa6a82fa120da3ca2bbd36c28a948fd221e`. No runtime UI was run.

**Subsequent change:** Card99ck permits the previously unchanged exact-fit boundary in both class builders while retaining selected-overflow stop. See [exact-fit evidence](opponent_filter_exact_fit_20261231.md).
