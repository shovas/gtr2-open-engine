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
     same task that produces it. (The mount itself survives reboots — it is a loop image,
     not a tmpfs.)
  3. **`/tmp/opencode` already belongs to another account** (mode 700, `Permission denied`),
     which is exactly why the root is the project-specific `open-gtr2` rather than a generic
     name — a generic `mktemp`-style name cannot be cited in docs anyway.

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
| `evidence/` | 1.1 G | the never-committed evidence directory (discipline §9) |
| `wineprefix-gtr2` | 642 M | the shared **serial** (gate) wine prefix for both smokes |
| `msvc-full-*` (now `msvc-full.*`) | 332 M | keep-2 build work dirs (pruned after a successful build) |
| `reference/` | 119 M | the Open-rFactor reference checkout |
| `vulkansdk`, `glslang`, `spirv`, `sdk7-*`, `sdl3`, `gcc14`, `winp`, `rpms` | ~1.9 G | kept build inputs |

Never delete: `game-installs`, `evidence`, and `$HOME/open-gtr2-backups/` (recovery mirrors,
outside tmp entirely). Safe to delete: any `wineprefix-*-cases/*` (recreated on demand —
expect wineboot time), `msvc-full.*` work dirs, one-off verification clones, `*.tar.*` whose
extraction exists elsewhere. Move (not delete): recovery mirrors, reference checkouts,
anything the mission cites.

`$HOME/tmp` itself now holds only stray litter (~25 MB: clang/zig crash dumps, bun temp
files, an old smoke work dir) — safe to clear.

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
