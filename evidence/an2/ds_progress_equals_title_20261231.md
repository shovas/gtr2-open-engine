# Driving School progress titles containing equals (2026-12-31)

The progress loader now splits a line at its final `=`. The existing writer emits `title=grade,time`, with numeric grade and time after the delimiter, while `add_entry_from_ds` constructs titles from category and lesson filename stems that may themselves contain `=`. This change leaves the writer and ordinary engine-generated rows unchanged. Some malformed or hand-edited ambiguous rows containing additional `=` in their values may be interpreted differently; no compatibility claim is made for them.

The fixture compiles the actual extracted writer/loader and recorder against the existing synthetic GNU libc cookie-stream storage seam. It resets the in-memory progress statics before reloading the fake saved bytes; this models a fresh cache, not a fresh executable or physical disk. The optional pinned historical source control demonstrates the former mismatch after writing `School - Turn=2` with grade 1: the old loader recovers `School - Turn` with grade 2 instead of the original name and grade.

- `python3 tests/test_ds_progress_equals_title.py --baseline 10eb11b` — PASS; historical mismatch reproduced in the synthetic seam.
- `python3 tests/test_ds_progress_equals_title.py` — PASS: ordinary title, one and multiple `=`, commas, and 127-byte title round-trip; grade/time update and subsequent non-downgrade use one record; no-comma malformed lines remain ignored. Measured 0.10 s / 29,240 KiB maximum RSS including compilation.
- `python3 tests/test_ds_progress_capacity_guard.py` — PASS, 0.11 s / 28,788 KiB maximum RSS.
- `python3 tests/test_ds_progress_failure_model.py` — PASS, 0.10 s / 26,888 KiB maximum RSS; its input-open failure still reproduces the pre-existing overwrite risk.

Scratch preflight reported 7,948,640 KiB available on `${TMPDIR:-/tmp}`; compiler outputs use a securely named `TemporaryDirectory`. Compiler scratch peak was not separately measured. Independent source/fixture review found no blocking issue. The coordinator reran the focused tests and pinned baseline, and `./scripts/build_pc_linux.sh --mode release --jobs 4` linked the Windows x64 executable successfully.

This is a source-derived custom-content case; no stock or live failure was established. Malformed or clipped input, leading/trailing whitespace handling, locale, title collisions, input-open failure, temporary-path ownership, profile isolation and live/original parity remain outside the change. No game, Wine, original runtime, network or full suite was run.
