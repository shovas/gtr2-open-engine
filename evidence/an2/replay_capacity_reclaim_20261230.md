# AA2 prefix archive and replay scratch capacity (2026-12-30)

## Scope and preflight

This resource task archived only the two idle AA2 Wine prefixes at
`${TMPDIR:-/tmp}/open-gtr2/wineprefix-aa2-{host,client}`. It did not run a game,
build, or replay parser. Both directories were owned by this account (uid 1028),
mode 0700, and occupied 639,944 KiB each. They contained 3,634 regular files
in total and 16 symlinks. No Wine, GTR2, rfpc, or AA2 process was active at
the preflight or immediately before removal. The home filesystem had
340,740,060 KiB available. The tracked tree was clean at HEAD `66d69b2`.

`scripts/two_instance_smoke.sh:52–55` recreates either prefix with `wineboot -u`
if absent. Its separate outcome evidence in `evidence/two_instance/` is present
in the external evidence backup and SHA-256 manifest. The archived prefixes
are reusable environments, so a later two-instance run will pay Wine warmup
time and may need any undocumented per-prefix registry customizations restored.

## Copy, verification, and exact cleanup

The destination `../open-gtr2-evidence/aa2_prefix_archive_20261230/` was new
and mode 0700. A sorted relative-path plus SHA-256 source manifest was written
before copying. `cp -a` preserved both directory trees. An independently
generated destination manifest matched the source byte for byte with `cmp`:
3,634 lines each, and both manifest files have SHA-256
`627ed3794a20fbc525f0d0eb395c15d9d552ba5751edaf734a127036e535f46c`.
The two destination directory sizes each matched 639,944 KiB; both retained
16 symlinks in total, mode 0700 ownership and readable `system.reg`/`user.reg`.
The coordinator independently checked tree equality before authorizing cleanup.

After a fresh no-writer and ownership check, the two exact scratch directories
were removed with guarded `shutil.rmtree`; no other path was removed. The
archive's `source.SHA256SUMS` still verified all 3,634 destination files after
removal, and `destination.SHA256SUMS` remained identical. The two registry
files in each prefix remained readable. The archived directory occupies
1,280,804 KiB including manifests and the postcheck log.

## Capacity and boundaries

| Measure | Before | After |
|---|---:|---:|
| Scratch state root | 34,563,532 KiB | 33,283,644 KiB |
| Scratch evidence tree | 20,770,528 KiB | 20,770,528 KiB |
| Serial GTR2 prefix | 658,204 KiB | 658,204 KiB |
| GTR2 case prefixes | 1,919,832 KiB | 1,919,832 KiB |

`scripts/check_limits.sh --mode quick` exited 0 after cleanup. It reported the
shared scratch filesystem at 88% used with 7.5 GiB free, and the state root at
31.7 GiB, below its 32 GiB soft review threshold. It still reported *tight*
shared-mount headroom, so future launch plans must perform their own free-space
and runtime-lock checks. The complete postcheck output and both manifests are
in the external archive. This capacity change does not validate an original
Replay Studio route or a Vcr stream cursor.
