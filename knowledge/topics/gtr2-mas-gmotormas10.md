# GTR2 UIData archives: `GMOTORMAS10` type-0 (H1)

## What
GTR2's menu/UI assets live in `UIData/*.mas` archives whose magic is `GMOTORMAS10` with **type 0** —
a different directory layout from rFactor's classic MAS. `mas_load()` in `game/mas.c` dispatches on the
magic and reads them with a dedicated type-0 loader (commit `1c5b630`); the classic rFactor loader is
untouched (RF1 regression: `archives 6 files 629` stays as before).

## Format (as implemented; clean-room, from the files themselves)
- Magic `GMOTORMAS10` at offset 0; member count at `+16`; directory at `+24`.
- Data area starts at `24 + count*0x100` (directory records are 0x100 bytes each).
- Per record: data offset `+4`, unpacked size `+8`, stored size `+12`, name `+16`.
- Names are lowercased for lookups. Members stored raw (`stored == 0` case) keep pointers **into the
  archive blob** (`MasFile.raw`): the blob is owned once and `mas_release()`/`mas_free()` must never
  free those member pointers — regression-tested against RF1's classic MAS.

## Observed results
- GTR2Steam menu load: `archives 5 files 394` (six archives exist on disk; `ListAssets.GTR` is not
  referenced by `gtr2ui.mnu`). RF1: `archives 6 files 629`.
- With archives loading, the menu definition reads whole: `layers 51 attrs 204 fonts 31` (the old
  fixed 16-layer cap silently dropped 35 layers — see `gtr2-menu-profile-flow.md`).

## Source / evidence
- Code: `game/mas.c` (`mas_load()` dispatch + type-0 loader).
- Commits: `1c5b630` (loader), `2c0d894` (layer cap).
- Evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/` — GTR2 UI smoke logs (`h5_ui_smoke_*.txt`),
  menu screenshots `gtr2_ui_menu_{quick,normal}.png`.
- Read-only menu definition: `${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/UIData/gtr2ui.mnu`.
