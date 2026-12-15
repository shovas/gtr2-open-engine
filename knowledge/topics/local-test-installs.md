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

## Open questions
- Exact free-space requirements for full copies (measure before copy).
- Minimal subset for engine boot tests (avoid full copy if possible).
- Whether GTR2Steam has mods/custom content beyond stock (inspect before using as baseline). 
