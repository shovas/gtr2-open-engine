# Driving School progress I/O failure model

2026-12-31; Card99bq. Source revision `9cc545e8955fc84aade2e56b1db970a84c5a3d71`; `game/drivingschool.c` SHA-256 `97d291f6a6e78c67b244ba188d2a9a4f669b7a73d080713ebfe7ba97d802e3b9`.

Run `python3 tests/test_ds_progress_failure_model.py` on a host with GNU libc `fopencookie`. The fixture compiles the actual `trim_line` and `ds_prog_path`/`ds_prog_load`/`ds_prog_save`/`ds_prog_record` bodies. All files are in-memory synthetic byte arrays. `fopencookie` supplies injected read, write and close callbacks to real libc `fgets`, `fprintf`, `fflush` and `fclose`; `fopen`, `plat_rename` and `plat_remove` are controlled fakes. Separate controls establish that the injected midstream read sets the C stream error indicator, and that an injected buffered write can make `fflush` fail with `ferror` set while `fclose` succeeds. The latter is a modeled host outcome, not a PC/Wine observation. A forked child clears production static progress state and reads a copy of the in-memory published target to check fresh-process behavior of successful controls. The fake does not exercise physical file identity, mappings, persistence, libc/platform error behavior on Windows, concurrent writers or crashes.

## Results

Synthetic initial A is grade 2, time 10.000. The new B record is grade 1, time 20.000. `published` below means the fake rename was attempted; it may fail. The target bytes are represented as synthetic strings for readability; tests assert exact bytes.

| Injected condition | Attempted publications | Target after B | In-memory records |
|---|---:|---|---:|
| Read-open error, A existed | 1 | `B=1,20.000` | 1 (B) |
| Read `ferror` after A, existing A and C | 1 | A then B; C omitted | 2 (A, B) |
| Known synthetic absence | 1 | B created | 1 (B) |
| Immediate output callback error (`fprintf` path) | 1 | empty | 2 (A, B) |
| Buffered output callback error at `fflush`, close succeeds | 1 | empty | 2 (A, B) |
| Output close error | 0 | original A bytes | 2 (A, B) |
| Rename error | 1, failed | original A bytes | 2 (A, B) |

The read-open failure fake uses `EACCES`; the known-absence fake uses `ENOENT`. The production code does not inspect either errno and its `fopen` failure alone does **not** establish whether an actual file is missing. The midstream test models a valid A line followed by an I/O error before C; a separate direct `ferror` check verifies the stream behavior. It does not imply every real libc buffers or surfaces the error at that exact boundary.

For each of the four output failure models, recording B again with the same grade and time causes **zero** additional publication attempts. A later faster B triggers a publication; a fresh child can read B grade 1/time 19.000 in that controlled success case. The grade/time controls show a slower lower grade does not downgrade A or its time; a faster lower-grade result preserves grade 2 but improves its best time; `grade <= 0` does not write. This last synthetic call does not prove the actual TRAIN route.

## Decision boundary

Failure reporting, avoiding publication after a detected write/flush error, and retaining a retryable dirty state can be scoped and tested as an **output-failure improvement**. They would not make full-snapshot persistence safe: `ds_prog_load` marks itself loaded before open, conflates missing with read failure, does not check `ferror`/close, ignores malformed rows, accepts clipped `fgets` fragments, and stops at `DS_MAX_ENTRIES`. A successful later snapshot may already omit old records. A safe general rewrite needs a source-backed physical-open/missing distinction, a completeness policy for recognized data and limits, and a publication/concurrency design; existing separate Card99 profile ownership and restart recovery issues remain open. The existing shared `write_file` can help with some output failures, but its path limits and no-replace/race properties require evaluation rather than an assumed global guarantee. No production change or real game run was made.

Independent source and fixture review found no blocking mismatch. The child is a fork with copied synthetic target bytes and cleared statics, not an exec, physical disk read or crash/restart test.

**Subsequent change:** Card99bs prevents the previously observed rename on reported write/flush failures; the output-failure rows above describe the pre-fix baseline. The fixture now asserts the guarded outcomes while retaining the unchanged read-failure and no-retry observations. See [reported write failures](ds_reported_write_failure_20261231.md).

**Further change:** Card99bv suppresses saves after the previously modeled opened-stream `ferror`; the midstream row above is historical. Input-open failure and incomplete-input risks remain. See [partial-read guard](ds_partial_read_guard_20261231.md).
