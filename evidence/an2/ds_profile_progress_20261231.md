# Card99: Driving School progress identity boundary

**Pre-implementation stop:** source review establishes that the port's
Driving School progress is shared across profiles, but does not yet establish
a safe, compatible migration and deletion contract for profile-scoped
storage. No production code, profile data, game installation, Wine process or
game was changed or launched for this review.

## Observed port behavior

- `game/drivingschool.c:431–445` keeps one process-global progress cache
  and loads `drivingschool.ini` from `plat_port_dir()`, without a profile
  key. `platforms/pc/src/platform/plat_pc_fs.c:212–213` returns the shared
  run directory for that path. `ds_prog_record`, `ds_best_grade` and
  `ds_best_time` at `game/drivingschool.c:484–525` use that same cache.
  Two profiles sharing a run directory therefore have no source-level
  separation of these grades.
- `game/apps.c:940–951` clears the app's current player name on every
  `load_profile` but calls `profile_open` only for a nonempty name.
  `load_profile("")` can thus leave `profile_current_path()` returning
  the prior PLR even though the app has no active player. The active app
  name is `g_player_name[48]`, while profile names are stored in a
  64-byte field; naïve full-string equality would reject valid longer names.
- `ds_start` at `game/drivingschool.c:395–420` does not capture the
  starting profile. Its completion branch at `game/drivingschool.c:637–650`
  records the grade using the current global context. A profile switch
  during an active attempt therefore needs an explicit identity rule before
  changing where the result is written.
- `game/profile.c:461–480` removes a whole player-named directory in one
  branch but removes only the PLR for a profile in a shared or nested
  directory. A sidecar derived from that PLR's path would be orphaned in
  the second branch; a subsequently recreated PLR at the same path could
  inherit the old grade. The existing 16-bit, time-derived `Unique ID`
  (`game/profile.c:429–430`) is not an established collision-free
  persistence identity. Existing evidence in
  `knowledge/topics/gtr2-driving-school.md` describes a one-file,
  fresh-process persistence test, not two-profile isolation.

These are source observations of the port. Original GTR2 progression and
storage semantics have not been established; no original-parity or runtime
two-profile result follows.

## Design alternatives and unresolved decisions

1. **PLR-adjacent sidecar:** append a dedicated suffix to the exact successfully
   opened PLR path, retain the old shared file untouched, reset the cache on
   real profile identity changes and bind each attempt to its starting
   identity. This avoids collisions between two differently named PLRs in
   one directory, but requires deletion/recreation handling for shared
   directories, a defined result if PLR deletion succeeds and sidecar removal
   fails, and a policy for externally replaced PLRs. The existing
   `fopen(...,"w")` temp-and-rename path is not a hardened symlink or
   concurrent-writer boundary.
2. **Namespaced PLR value:** store a bounded encoded progress value in the
   active PLR via its existing profile API and clear it when `profile_create`
   clones settings. This follows deletion of the PLR, but changes the
   user-facing profile format and clone behavior. Original compatibility,
   line-length limits, recovery on write failure, and a safe encoding for
   custom lesson titles require evidence before choosing it.

Neither alternative should automatically assign the legacy shared
`drivingschool.ini` to a player: its owner is unknown. A future approved
design needs tests for A→B→A in one process, fresh-process A/B readback,
empty and failed profile switches with stale PLR state, long names,
attempt completion after switching players, nested/shared-directory
delete and recreate, preservation of unrelated files and the legacy
file, and failures during save/delete. Out-of-band replacement and
untrusted/symlinked directories must be explicitly bounded rather than
claimed safe by a string comparison.

The next decision is the intended storage and migration contract for the
experimental port feature, supported by local format/lifecycle evidence.
Until then the existing shared implementation remains unchanged; Card99
is not complete.
