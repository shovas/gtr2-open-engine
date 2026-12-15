# $HOME/tmp: the limits, the 2026-12-15 clean-out, and what lives there now

The durable record of the disk incident and the policy it produced — so a future session
knows the rules, the history, and what may (and may not) be deleted without re-deriving it.

## The policy (AGENTS.md, user instruction 2026-12-15)

- **Soft 32 GB** in `$HOME/tmp` → begin reviewing it for what can be safely deleted and
  what should be moved to a more permanent directory (**very small files → the repo, other
  assets → the project's `../`**).
- **Hard 64 GB** → **STOP everything** and review immediately, same policy.

`AGENTS.md` carries the rule; the enforcement is judgment + this record (there is no
automatic monitor).

## The incident (2026-12-14/15)

`$HOME/tmp` reached **192 GB** with `/home` at **100 % (14 G free)** — the hard limit,
three times over. Cause: **RF1's per-case wine prefixes** — the roster sweep created one
~625 MB wine prefix per car (`wineprefix-gtr2-cases/car_*`, 280 dirs = 178 GB). GTR2's
sweep had moved to **per-slot prefixes** with the roster tooling (`bcd2c62`), but RF1
still carried V6's per-case style until it was ported the same day (commit after
`bfc92d6`; tested 2/2 PASS, only `slot0`/`slot1` created). Lesson: **a N-case sweep with
per-case prefixes is an N × 625 MB multiplier** — per-slot (3 prefixes) is the design.

## What the clean-out did (evidence: `docs/MISSION.md`, "Disk policy + hard-limit clean-out")

**Deleted** (regenerable caches and one-shot artifacts — all safely re-creatable):

| Item | Size |
|---|---|
| `wineprefix-gtr2-cases` (all per-case prefixes) | **178 G** |
| `wineprefix-rf1test` (W13's one-shot test prefix) | 1.9 G |
| `verify_scrubbed_clone` (one-shot push verification) | 161 M |
| `extract/` (SDK scratch; re-runnable from the ISO) | 1.2 G |
| `llvm-mingw-20.tar.xz` + `llvm-mingw.tar.xz` (extracted copies live in `$HOME/opt`) | 166 M |

Result: **tmp 192 G → 9.8 G; `/home` 14 G → 195 G free** (393 G after co-tenants'
cleanups).

**Moved** (the policy's `../` destination): the three scrub-backup mirrors →
**`$HOME/open-gtr2-backups/`** — `backup_before_path_scrub.git` (pre-first-scrub,
`6d1509a`), `backup_before_tmp_scrub.git` (`93216f5`), `backup_before_home_norm.git`
(`32faefa`). Recovery-only; verified readable after the move.

## What stays in `$HOME/tmp` (and why — do not delete casually)

| Path | ~Size | Why it stays |
|---|---|---|
| `opencode/game-installs/` | 7.5 G | the smokes' `ROOT_DEFAULT` — writable GTR2/RF1 test copies |
| `opencode/evidence/` | 1.1 G | the never-committed evidence directory (discipline §9) |
| `opencode/wineprefix-gtr2` | 642 M | the shared **serial** (gate) wine prefix for both smokes |
| `opencode/wineprefix-gtr2-cases/slot{0,1,2}` | ~1.9 G | the **per-slot** prefixes both smokes share sequentially (`WINEPREFIXES` overrides) |
| `opencode/msvc-full-*` ×2 | 332 M | W14's keep-2 work dirs |
| `opencode/reference/` | 119 M | the Open-rFactor reference checkout |
| `opencode/glslang`, sdk/vs2010-class inputs | ~1 G | kept build inputs (yesterday's cleanup decision) |

## How to review when the soft limit approaches

```
du -sh "$HOME/tmp"/* | sort -rh | head          # what is big
du -sh "$HOME/tmp"/opencode/* | sort -rh | head # inside opencode
```

Safe to delete: any `wineprefix-*-cases/*` (recreated on demand — expect wineboot time),
`build`-style scratch, one-off verification clones, `*.tar.*` whose extraction exists
elsewhere. Move (not delete): recovery mirrors, reference checkouts, anything the
mission cites. Never delete: `game-installs`, `evidence`, `open-gtr2-backups`.

## Cross-references

- The rule: `AGENTS.md` → "Problem solving / tooling defaults" → `$HOME/tmp` limits.
- The event + numbers: `docs/MISSION.md` → "Disk policy + hard-limit clean-out (2026-12-15)".
- Path hygiene that keeps tmp clean: discipline **§14** (no machine-absolute paths; `$HOME/xxx`).
- The structural fix: `scripts/smoke_rf1_wine.sh` per-slot prefixes (2026-12-15), matching
  `bcd2c62` in `scripts/smoke_gtr2_wine.sh`.
- CPU sibling rule (same class of limit): `scripts/check_limits.sh` (NPROC / `--jobs`).
