# Card106: disposable mount-namespace canary

`bwrap` 0.6.3 was available. One no-game/no-Wine invocation used a securely created temporary source and work directory, a read-only root and source bind, and a writable bind for work. It exited 0 in 0.01 s, wrote and read the work output, left the source sentinel SHA-256 unchanged (`6dfded6d2c387bfcaa64aebac8f94e0c5ce2567b477e79e872954294aa8dad86`), and the owned temporary root was removed. No original install was read.

**The negative read-only test is inconclusive.** The shell printed `canary: line 1: /dev/null: Permission denied`: the subshell's stderr redirection to `/dev/null` failed before its attempted sentinel write. The script incorrectly emitted `PASS_WRITABLE_AND_READ_ONLY` and its machine verdict says `pass`; neither is a valid read-only verdict. Namespace entry and the writable branch ran, but denial of a write to the source was not tested. The single planned canary was consumed; no second invocation was made. A future separately authorized test must remove that redirection, independently assert the write syscall was attempted and failed on the sentinel path, retain its exit status and error, and verify positive/negative controls before interpreting containment. This result does not establish Wine, prefix, GPU, X or game isolation, and does not change Card105's metadata condition.

The owner-only private bundle `../open-gtr2-evidence/stage-containment.hcqlsped/` retains the exact test script, raw JSON and SHA-256 manifest. The Python `TemporaryDirectory` removed its own scratch root; no unrelated cleanup or process signalling occurred.

## Separately bounded correction

The mission subsequently authorized one corrected attempt. The new child process called `os.open` on the sentinel with `O_WRONLY|O_TRUNC`; it recorded `attempted=true`, `write_open_succeeded=false`, and errno 30 (`EROFS`) to the writable work directory. It also wrote/read `WORKS` in that directory. The child returned 0 in 0.027 s; the host verified the sentinel's original SHA-256 and removal of the secure temporary root. This demonstrates the scoped read-only and writable branches in this one host namespace, not Wine, prefix, GPU, X, game isolation, or Card105 metadata restoration. No game, Wine, original install or process cleanup by name was involved.

The corrected exact script, result and manifest are retained separately in `../open-gtr2-evidence/stage-containment-corrected.equtg71u/`; the first failed-control bundle remains unchanged. No further attempt was made.
