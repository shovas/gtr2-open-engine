# Driving School progress unrecognized-fragment guard (2026-12-31)

Below the progress-entry cap, the loader previously discarded fragments with
no `=` or no comma after the delimiter. A later changed result could publish a
snapshot omitting that source content. The existing capacity and read-error
guards did not cover this case. This is a source-derived and synthetic-fixture
result; no live loss has been established.

The loader now marks the existing process-local unsafe-read flag for a
nonblank no-`=` fragment or any no-comma fragment and continues reading later
rows. Blank detection uses `isspace` on unsigned bytes, not `trim_line`, which
would remove comment-like `//` text before detection. Whitespace-only rows below
the cap remain benign; a later successful save can still normalize them away.
A flagged cache suppresses saves before any output open; in-memory results can
still change without being saved or reported to the player. Once the entry cap
is reached, the earlier capacity guard still treats any additional line as
unsafe, including whitespace.

The host fixture extracts actual production progress bodies and uses the
existing GNU libc cookie-stream synthetic storage and counters; no real
progress file is changed. The optional pinned pre-fix baseline shows that
unknown text before, between and after valid records, a comment-like line,
missing comma and high-byte fragment disappear in the published fake snapshot.
The updated body keeps later valid records readable, and repeated changed
results preserve the exact old fake bytes with zero output opens, renames or
removals. Whitespace/CRLF and ordinary valid input still save.

- `python3 tests/test_ds_progress_unrecognized_guard.py --baseline 885c517` —
  PASS, historical omission reproduced; 0.11 s / 26,880 KiB max RSS including
  compilation on the final run.
- `python3 tests/test_ds_progress_unrecognized_guard.py` — PASS; 0.11 s /
  27,008 KiB max RSS including compilation on the final run.
- `python3 tests/test_ds_progress_capacity_guard.py` — PASS; 0.14 s / 27,136 KiB.
- `python3 tests/test_ds_progress_equals_title.py` — PASS; 0.13 s / 27,520 KiB.
  Its malformed-control expectation now reflects the sticky flag; the earlier
  Card99ct record described historical behavior before this change.
- `python3 tests/test_ds_progress_failure_model.py` — PASS; 0.12 s / 27,140 KiB.
  The previously observed input-open failure can still overwrite old data.

Scratch preflight reported 7,948,640 KiB available on `${TMPDIR:-/tmp}`;
compiler outputs use securely named `TemporaryDirectory` instances. Peak
compiler scratch was not separately measured. Independent source/fixture review found no blocking issue; the coordinator reran
the baseline and focused regressions, and the Windows-target release build linked.

A comment-like fragment containing both `=` and a later comma can still be
parsed as a recognized row; this guard does not preserve it. Recognized-looking
malformed numeric values and trailing content, clipped or
embedded-NUL fragments, failed input-open classification, temp ownership,
profile isolation, retry, UI notification, real filesystem behavior and original
or live parity remain unresolved. No game, Wine, original runtime, network or
full suite was run.
