# Scratch root, limits, and the two moves: `/tmp` → `$HOME/tmp` → `/tmp`

The durable record of the disk incident, the policy it produced, and where everything
lives now — so a future session knows the rules, the history, and what may (and may not)
be deleted without re-deriving it.

## The rule now (2026-12-15, second move — back to `/tmp`)

- **Everything machine-local derives from the standard `TMPDIR`; empty or unset → `/tmp`.**
  - **State** (writable game installs, evidence, Wine prefixes, kept build inputs):
    **`${TMPDIR:-/tmp}/open-gtr2`** — 12.7 GB moved there on 2026-12-15. It must have a
    *stable* name, because the next run and the citations in `docs/`/`knowledge/` have to
    find it, so it cannot be a `mktemp` name; it is created `0700` and re-validated on every
    use (symlink / not-a-directory / other-owner → hard error).
  - **Per-run work** (verify work dirs, build work dirs, pycache): the standard
    **`mktemp -d "${TMPDIR:-/tmp}/<name>.XXXXXX"`** — random, `0700`, no collision with the
    other accounts on this host.
  - Both come from **`scripts/lib_scratch.sh`** (`open_gtr2_scratch`, `open_gtr2_tmpdir`);
    `OPENGTR2_SCRATCH` overrides the state root. No tool may hard-wire `/tmp` or `$HOME/tmp`.
- **Limits apply to that root:** soft **32 GB** → begin reviewing what can be safely deleted
  and what should be moved (very small files → the repo, other assets → the project's `../`);
  hard **64 GB** → STOP everything and review immediately, same policy. The rule is carried
  in `AGENTS.md` ("Scratch root and its limits") and `DEPENDENCIES.md` (environment notes).
- **Three host facts that shape it:**
  1. `/tmp` is a **separate, shared 64 GB xfs loop mount** (a loop image named in `/etc/fstab`,
     not a tmpfs) — not on `/home`, so a repeat of the incident below would fill a mount the
     whole host uses, not just this account's quota.
  2. `systemd-tmpfiles` runs daily with **`q /tmp … 10d`**: anything in `/tmp` older than
     **10 days is deleted recursively**, and there is no root here to add an `x` exemption.
     Acceptance-critical evidence therefore has to be copied into the repo or `../` in the
     same task that produces it. **The standing backstop (AG1, 2026-12-15):** the whole
     evidence tree is mirrored to **`$HOME/open-gtr2-backups/evidence-YYYY-MM-DD/`** (8,043
     files / 1.5 G, SHA-256 manifest verified) by **`scripts/sync_evidence_backup.sh`**
     (incremental copy + manifest + verify; `--check` verifies only), and `sanity.sh`'s
     `backups` step runs `--check` on every suite run — so a stale or missing mirror fails the
     suite instead of quietly expiring. (The mount itself survives reboots — it is a loop image,
     not a tmpfs.)
  3. **`/tmp/opencode` already belongs to another account** (mode 700, `Permission denied`),
     which is exactly why the root is the project-specific `open-gtr2` rather than a generic
     name — a generic `mktemp`-style name cannot be cited in docs anyway.

## Living with a shared, capped `/tmp`: monitor, clean as you go, fail gracefully

The rules are in `AGENTS.md` ("The scratch filesystem is a hard, shared ceiling") and
`DEPENDENCIES.md` (environment notes); this is how they are carried out, and what has
already gone wrong without them.

**1. Monitor.** `scripts/check_limits.sh` (run it before any heavy launch) now prints:

```
scratch fs /tmp                     31% used, 44.0 GiB free of 63.9 GiB
scratch state /tmp/open-gtr2        11.9 GiB (policy: soft 32 / hard 64 GiB)
```

and fails (exit 1) when the **mount is ≥ 90 % full** or the **state root is over the hard
64 GiB limit**, warns at ≥ 75 % / ≥ 32 GiB. `ci_preflight.sh` surfaces the same lines as
part of its informational limits report. The mount percentage is the shared number that
matters: another account's fill-up is visible here before it becomes our ENOSPC.

**2. Clean your own files as you go.**
- `open_gtr2_gc [days]` (`scripts/lib_scratch.sh`) removes **this uid's** abandoned
  per-run directories — `msvc-full.*`, `msvc-build.*`, `verify-release.*`,
  `gtr2-ui-smoke.*`, `pycache.*`, `fuzzclang.*`, `assets.*` — older than N days (default 3).
  It never touches the state root and never another account's files (uid-checked).
- The MSVC builds call `open_gtr2_gc 1` before they start, because their keep-N prune only
  ever runs **after a successful** build — a crashed run would otherwise accumulate forever
  (W14's incident: 100 dirs / 14 GB).
- `extract_sdk7_x64_libs.sh` drops its ~1 GiB of cab intermediates on exit (trap), keeping
  only the ISO (so a re-run does not re-download it) and the produced libs.
- The smokes already remove their work dirs in `EXIT` traps; `sanity.sh`'s suite reports
  usage every run so growth is visible rather than discovered.

**3. Check before writing, and treat ENOSPC as normal.** `open_gtr2_check_free <bytes>
[label]` is a pre-flight: it refuses **before** any work when the need plus a 512 MiB floor
does not fit, or when the mount is ≥ `OG2_FULL_PCT` (default 90) full — with an actionable
message (need, free, capacity, what to clean) and exit 2, never a mid-run
`No space left on device` cascade. Wired into all three smokes, both MSVC builds and the
SDK7 extractor. `df` unreadable → warn and proceed (blocking on a missing tool would be
worse than an honest ENOSPC later). Recovery is always the same three steps: **stop, delete
your own stale files, resume** — and never delete someone else's data to make room.

**4. Secure random names, because the filesystem is shared.** Every temporary file and
directory gets a `mktemp` name (`open_gtr2_tmpdir`); the state root is the single fixed
name, and only because citations must resolve — it is `0700` and owner-validated. This is
not theoretical: `/tmp/opencode` on this host **belongs to another account**
(`Permission denied`), which is why the root is `open-gtr2`.

### What has already gone wrong here (2026-12-15, measured)

- **A co-tenant pushed `/tmp` from 40 % → 81 % in a few minutes** (49.8 GiB used, 14.1 GiB
  free) while a suite was running — with no monitoring, that is discovered only as ENOSPC.
- **The UI smoke spent 36 GB of the shared mount for nothing:** `smoke_gtr2_ui_wine.sh`
  copied the whole `dist/rfpc` (37 GB, of which `run/` = 36 GB of per-case caches from past
  sweeps) into its `mktemp` work dir and then deleted `run/` three lines later. Fixed by
  excluding `run/` from the copy and seeding only the shipped SPIR-V cache: **37 GB → 154 MB
  per run**. (The same accumulation still sits in `dist/rfpc/run` on `/home` — regenerable
  runtime state, `dist/` is gitignored; left alone deliberately because the race smokes run
  from there.)
- **A smoke FAILED during that I/O storm and did not reproduce:** `gtr2_slots` in the
  sanity suite hit `ai_path=1892/1897` against its ≥ 2000 m gate (150 s timeout, `perf=11`)
  — a 5 % distance shortfall from a starved host, not a functional break (green=1, no
  crashes/NaN, tracks loaded). Two-run rule: **PASS twice after** (`ai_path=5278/5230`,
  then a clean `result pass=2 fail=0`, exit 0). Evidence:
  `evidence/sanity/sanity_gtr2_slots.log` vs `evidence/sanity_rerun2/`.
- **Editing a script while it runs corrupts it** — bash re-reads the file as it executes,
  so inserting 3 lines mid-run shifted the read offset and the script died at EOF with
  `unexpected EOF while looking for matching '"'` (exit 2) *after* writing correct
  verdicts. Never edit a script that is currently running; `bash -n` afterwards.

### Card82 scratch guard and recovery (2026-12-31)

A private 879,804,060-byte zero-AI telemetry stage pushed the shared mount to the 90% `check_limits` refusal threshold; it was removed before any game launch. Six inactive owned AO4 port runtime copies (about 1.38 GB) were then copied with metadata into `../open-gtr2-evidence/ao4-scratch-archive.hovw0dyc/`, verified by sorted SHA-256 regular-file and symlink-target inventories (5,880 entries), and removed only after equivalence. The new private archive manifest is SHA-256 `0cb3f8ad4a398ad72fd3ee279aab386bff4569f616a5d8a1f9255de07bb655f3`; the tracked evidence is [Card82 resource stop](../../evidence/an2/player_input_pose_corrected_20261231.md). `check_limits --mode quick` then passed at 86% shared-mount use and 29.0 GiB project state. This is a resource recovery, not an input-response result.

## The history

**Move 1 (`/tmp` → `$HOME/tmp`)** predates the incident: scratch and evidence were moved out
of `/tmp` into `$HOME/tmp/opencode/`, which is what the AGENTS soft/hard limits were written
against.

**The incident (2026-12-14/15):** `$HOME/tmp` reached **192 GB** with `/home` at
**100 % (14 G free)** — the hard limit, three times over. Cause: **RF1's per-case wine
prefixes** — the roster sweep created one ~625 MB wine prefix per car
(`wineprefix-gtr2-cases/car_*`, 280 dirs = 178 GB). GTR2's sweep had moved to **per-slot
prefixes** with the roster tooling (`bcd2c62`), but RF1 still carried V6's per-case style
until it was ported the same day (tested 2/2 PASS, only `slot0`/`slot1` created). Lesson:
**a N-case sweep with per-case prefixes is an N × 625 MB multiplier** — per-slot (3 prefixes)
is the design.

**The clean-out (2026-12-15):** deleted the regenerable caches (178 G of per-case prefixes,
1.9 G one-shot test prefix, the 161 M verify clone, 1.2 G SDK extract scratch, two llvm-mingw
tars) and moved the three scrub-backup mirrors to `$HOME/open-gtr2-backups/` —
**192 G → 9.8 G**, `/home` 14 G → 195 G free.

**Move 2 (2026-12-15, later the same day, user decision):** temp/scratch went back to `/tmp`
under the `TMPDIR` rule at the top of this file. Migration: 12.7 GB copied and verified
file-for-file (34,399 files / 12,732,952,944 B, 259 symlinks, the 32 absolute
`GTR2NoUserData` links rewritten to the new root), old root deleted, **no compatibility
symlink** — hence every current-state citation in `docs/` and `knowledge/` was repointed in
the same change, while `CHANGES.md`, `docs/MISSION_ARCHIVE.md` and past
`knowledge/CHANGELOG.md` entries keep their historical paths. Proof it works: GTR2 quick
smoke PASS from the new root (`evidence/z_scratch_move_gtr2_quick.txt`).

## What lives where now (do not delete casually)

Under `${TMPDIR:-/tmp}/open-gtr2` (i.e. `/tmp/open-gtr2` with `TMPDIR` unset):

| Path | ~Size | Why it stays |
|---|---|---|
| `game-installs/` | 7.5 G | the smokes' `ROOT_DEFAULT` — writable GTR2/RF1 test copies |
| `wineprefix-gtr2-cases/slot{0,1,2}` | ~1.9 G | the **per-slot** prefixes both smokes share sequentially |
| `evidence/` | 1.5 G | the never-committed evidence directory (discipline §9); **mirrored to `$HOME/open-gtr2-backups/evidence-2026-12-15/` by `scripts/sync_evidence_backup.sh` (AG1)** |
| `wineprefix-gtr2` | 642 M | the shared **serial** (gate) wine prefix for both smokes |
| `msvc-full-*` (now `msvc-full.*`) | 332 M | keep-2 build work dirs (pruned after a successful build) |
| `reference/` | 119 M | the Open-rFactor reference checkout |
| `vulkansdk`, `glslang`, `spirv`, `sdk7-*`, `sdl3`, `gcc14`, `winp`, `rpms` | ~1.9 G | kept build inputs |

Never delete: `game-installs`, `evidence`, and `$HOME/open-gtr2-backups/` (the recovery mirrors
**and the evidence mirror**, outside tmp entirely). Safe to delete: any `wineprefix-*-cases/*`
(recreated on demand — expect wineboot time), `msvc-full.*` work dirs, one-off verification
clones, `*.tar.*` whose extraction exists elsewhere. Move (not delete): recovery mirrors,
reference checkouts, anything the mission cites.

`$HOME/tmp` itself held only stray litter (clang/zig crash dumps, bun temp files, an old
smoke work dir — ~25 MB) and was **cleared on 2026-12-15**: it is now empty. The `/tmp`
root likewise holds nothing of ours but the state root — our per-run `mktemp` dirs are
removed by their own `EXIT` traps, and `open_gtr2_gc` sweeps any a hard kill leaves
behind.

## How to review when the soft limit approaches

```
du -sh "${TMPDIR:-/tmp}/open-gtr2"/* | sort -rh | head   # what is big in the root
du -sh "${TMPDIR:-/tmp}"/open-gtr2.* 2>/dev/null | head  # stray per-run dirs at the top
df -h "${TMPDIR:-/tmp}"                                  # the shared mount
```

## Cross-references

- The rule: `AGENTS.md` → "Problem solving / tooling defaults" → scratch root and its limits.
- The implementation: `scripts/lib_scratch.sh` (both helpers, and why state cannot be `mktemp`).
- The event + numbers: `docs/MISSION.md` → "Disk policy + hard-limit clean-out" and
  "Temp/scratch moved back to `/tmp`".
- The environment contract: `DEPENDENCIES.md` → "Environment notes".
- Path hygiene that keeps it portable: discipline **§14** (no machine-absolute paths).
- The structural fix for the incident: `scripts/smoke_rf1_wine.sh` per-slot prefixes
  (2026-12-15), matching `bcd2c62` in `scripts/smoke_gtr2_wine.sh`.
- CPU sibling rule (same class of limit): `scripts/check_limits.sh` (NPROC / `--jobs`).
