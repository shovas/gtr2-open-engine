# Local test installs (GTR2 / rFactor 1)

## Most pertinent game folders (verified present)
- `../isimotor/GTR2Steam` — primary GTR2 target reference.
  - Top-level observed: `GTR2.exe`, `GTR2Config.exe`, `GTR2Dedicated.exe`, `GameData/`, `UIData/`, `UserData/`, `Plugins/`, `ReplayData/`, `TimeTrial/`, `Music/`, `MovieFiles/`, `net.dll`, `net_dedicated.dll`, `Config.ini`.
  - No `Version.txt` or `MoTeC/` dir observed (unlike GTR1Vanilla).
- `../isimotor/RF1Vanilla` — rFactor 1 reference.
  - Top-level observed: `rFactor.exe`, `rF Config.exe`, `GameData/`, `Plugins/`, `MovieFiles/`, `Music/`, `Config.ini`.

## Constraints
- Originals are read-only reference installs on external mount; do not mutate.
- Never commit game assets/binaries to this repo.
- Open-rFactor-style rule applies: engine reads user-owned install; keep installs read-only.

## Runnable-copy workflow (in use; path-configurable)
When testing needs writable runs, copy to a local path outside repo (example pattern, not hardcoded):
- Source: `../isimotor/GTR2Steam` or `../isimotor/RF1Vanilla`
- Destination: user-selected local dir (e.g. under `$HOME` or `${TMPDIR:-/tmp}/open-gtr2/` staging area) with enough free space.
- Method: `rsync -a --info=progress2 <src>/ <dst>/` (or equivalent) then run against copy; keep source untouched.
- Validation: key executable + `GameData/` + `UIData/`/config present; record copy path and hash/size summary in a local log (not in git).

## Open questions — answered 2026-12-15 (measured, not assumed)
- **Full-copy sizes (was: exact free-space requirements):** `du -sh` → **GTR2Steam 6.0 G, RF1Vanilla 1.5 G**
  (≈7.5 G for both, plus headroom; the copies under `${TMPDIR:-/tmp}/open-gtr2/game-installs/` are exactly these).
- **Mods/custom content (was: does GTR2Steam hold mods beyond stock):** the stock install has **no `Mods/`
  directory at all** (checked 2026-12-15) and `UserData/` holds only a profile + logs — nothing custom is
  installed; a full GameData-vs-stock diff stays impossible (no pristine-stock reference), which is the honest
  remainder.
- **Minimal boot subset (partly answered):** menu loads need `GameData` + `UIData` + the root config
  (`topics/gtr2-menu-profile-flow.md`); since full writable copies already exist and are cheap on this host,
  the subset question is no longer pressing — recorded as answered-by-practice with the pointer above.
