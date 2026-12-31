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

## Two-profile host baseline and remaining lifecycle gate

An isolated host fixture in
`../open-gtr2-evidence/an2-ds-profile-lifecycle.VebebcJg/` now exercises
the actual port progress recorder/cache and `profile_open` with two
disposable PLRs and the existing POSIX file shim. It records Alice's PASS,
opens Bob in the same process, then opens Bob in a fresh process against
the same temporary run directory. Bob reads grade 1 in both cases (expected
0); both isolation assertions fail. The fixture writes only its disposable
temporary run directory. It calls the internal recorder directly and does
not exercise a visible lesson, player input, or Wine.

`python3 ../open-gtr2-evidence/an2-ds-profile-lifecycle.VebebcJg/run_baseline.py`
from the repository root reproduces the result. Its private `SHA256SUMS`
SHA-256 is
`cee6abe8a9e1d13270c2d6bf205b72e6e7b4b5af2b95a7d9a5663512e05191a3`
(7/7 verified), pinning fixture, output and source inputs.

Implementation remains stopped at the ownership boundary. In particular,
the existing `profile_delete` ignores removal errors in its shared-directory
branch; removing a sidecar after an unverified PLR deletion risks deleting
progress while the profile still exists. Conversely, deleting the PLR first
and failing to remove its sidecar can make a recreated profile inherit old
progress. The existing recorder also mutates its in-memory cache before
`ds_prog_save`, whose failure is not returned to the recorder. A complete
change must define and test recovery for both operations; a profile path
alone is not a lifecycle generation, and a long app-name prefix is not a
unique identity. An encoded PLR design remains unselected pending format and
clone evidence. No ownership of the legacy shared file may be inferred from
this synthetic fixture.

## Namespaced PLR design experiment (offline)

Private synthetic experiment `../open-gtr2-evidence/an2-ds-plr-design.Aiwf1KIk/` encoded 256 distinct 127-byte titles into a 68,612-byte value; ten malformed/overflow/duplicate cases were rejected by the Python codec. The production profile parser/setter/writer round-tripped the synthetic value using a POSIX file seam. Production `profile_create` copied it to the new profile, failing the intended isolation check; a private source-copy variant clearing the namespaced value on clone passed while preserving other settings and a separate legacy file. Independent rerun reproduced both results; `SHA256SUMS` SHA-256 `9c3cc216f08380014dab4123756397cd4782c8c8dc379adcc9bba6a7082a86b4` verified 8/8.

This establishes only host format feasibility. The codec and clone change are not production code; original-GTR2 behavior with a 68 KiB PLR line, float/legacy time equivalence, duplicate keys, malformed-state recovery, profile generation, in-flight switching, delete/recreate and write/rename fault recovery remain unverified. The unknown-owner shared legacy file remains untouched. No game or Wine was run.

A further private **in-memory state model**, `../open-gtr2-evidence/ds-token-model.226di1_h/`, exercises a proposed random-token/owner-marker lifecycle. It passes synthetic A→B→A isolation, clone clearing, copy to a different path rejected by owner mismatch, failed/empty open, attempt generation invalidation including A→B→A, non-downgrade, dirty-switch refusal, simulated reservation/write/close/PLR-save failures and retry, recreated path with new token, malformed marker rejection, and unchanged legacy sentinel. It uses counter-generated test tokens and dictionaries, not production RNG, platform files, the PLR codec, actual serialization or a crash/restart simulation. Its injected grade flush failure models a retained dirty flag, not real I/O durability.

The candidate design reserves an exclusive marker bound to a validated full selected PLR path before saving its token, clears the token in clones, and fails closed on missing, malformed or mismatched markers. Marker/PLR save failures must not award a grade; failed dirty-progress flush must prevent a switch or provide explicit retained recovery. Copied PLRs at a different exact path fail marker ownership, while legitimate profile moves also stop pending a separately defined recovery procedure. This design still cannot distinguish an older copied PLR restored **at the identical path** with the same token from its former owner; deleting and recreating an original-format PLR while retaining a marker can recreate that ambiguity. Case aliases, hardlinks, symlinks, path normalization, cross-process access and filesystem failure/concurrency semantics have not been established. Original handling of additional keys, authoritative lifecycle hooks and safe user-facing recovery remain unknown. The synthetic model does not justify production edits or assigning the legacy file; no game or Wine was launched.

## Existing port options are not yet a token store

`settings_load` builds `UserData/<player>/rfvita_options.ini` from the app player name rather than the selected PLR path (`game/settings.c:767–798`, `game/apps.c:940–964`); nested/shared paths and truncated names may not map uniquely. Settings save does not return write failure, and the options parser (`settings.c:635–680`) treats a quoted value starting with a digit as numeric before the text branch. A bare hexadecimal token can therefore be converted to a float. Existing profile moves/recreation and copied options also need explicit ownership and recovery semantics. Do not use this file as a durable identity store without path, serialization and error-handling changes. Source review only; no game was run.

A private **persistent-snapshot state model**, `../open-gtr2-evidence/ds-registry-restart.i25vyrzz/`, tests a port-owned path-to-token registry without PLR changes. Starting from an already valid registry, it models explicit enrollment of an existing profile to a new token, managed same-path recreation to another token while retaining old progress, grade non-downgrade, and a flush-before-switch gate. It simulates crashes immediately before and after every modeled transaction step: 6 enrollment, 8 create, 6 progress-save, and 6 nested switch/save snapshots. Restart accepts the old or committed state only when no intent is present; a remaining intent fails closed. Simulated malformed and duplicate registry entries are rejected, and the legacy sentinel is unchanged. No legacy ownership or original-game parity is inferred.

This is an abstract model, **not** an implementation or filesystem crash test. Each dictionary mutation is assumed atomic and durable; the model's journal ordering and storage format, atomic replace/failure semantics, checksums, synchronization, recovery UX, random identity generation, and cross-process locking are not implemented. A grade still only in memory before a durable intent can be lost on process death. Missing versus corrupt registry and safe first-time bootstrap remain unspecified; no silent reset is justified. Real `profile_create` writes the PLR before returning, and `load_profile` currently closes career and clears app identity before opening; the model requires a new checked pre-switch hook before these effects and a create intent before PLR write. `profile_delete` currently cannot reliably report completion. External same-path restoration/replacement and path aliases remain outside this model. No game, Wine, production code or profile was modified.

A separate private **real-file prototype** (`../open-gtr2-evidence/ds-registry-files._2bon8l2/`) links the actual shared `game/fsutil.c:write_file` to a POSIX open/write/close/rename fault seam. Across 136 fresh process invocations in disposable directories, explicit empty bootstrap was distinguished from missing and malformed registry; simulated process exits immediately after completed intent, registry/progress replacement, and intent removal were followed by fresh-process checks. Outstanding intent stopped further work, while a cleared intent allowed reopening. Injected open, short-write, close and rename failures at both intent and registry/progress boundaries preserved the prior target bytes in this POSIX seam; an intent-write failure allowed retry and a later-stage failure required recovery. The synthetic legacy sentinel stayed byte-identical. Full source, test driver, actual shared-writer source/header copies, executable and SHA-256 manifest are private.

This prototype uses a fixed synthetic token and one hard-coded profile/grade; it does not integrate production profile lifecycle, randomized identities, recreation, dirty switching, registry schema, malformed-intent recovery, symlink defense or multi-process coordination. Its test bootstrap is an explicit command and its example requires a synthetic legacy sentinel; this is not a proposed production prerequisite. `_exit` tests occur only after a completed call, not during kernel writes; POSIX fake rename failures are assumed not to alter the destination, and no fsync/power-loss/crash-durability or Windows/Wine behavior is established. Failures after a durable-looking intent leave it for recovery but that recovery procedure remains undefined. No game, Wine, production code, proprietary profile or legacy file was modified.
