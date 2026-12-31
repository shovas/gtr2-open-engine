# Card99h: duplicate profile identity

**Result:** a controlled host fixture reproduces ambiguous selection and a
wrong deletion target. It uses production `profile_scan`, `profile_open`,
`profile_get` and `profile_delete`, with deterministic directory-enumeration
seams, real reads of two disposable PLRs, and interceptors for **all** remove
and rmdir calls. It performs no filesystem deletion, game launch, or original
install access. This establishes the source behavior in the fixture, not actual
Windows/VFS directory order or original GTR2 behavior.

The fixture lists `UserData/A/Alex.plr` with marker `ALICE` and
`UserData/B/aLEX.PLR` with marker `BOB`, and selects each displayed stem in turn.
With enumeration A then B, both opens resolve to A and read ALICE; deletion
requested using the second stem calls the intercepted remove on A. With
enumeration B then A, both opens resolve to B and read BOB; the second stem's
intercepted deletion targets B. The interceptor returns failure yet the current
`profile_delete` returns success. Both original fixture files are hashed before
and after and remain unchanged. The equal-name sort result is an observation of
this host's `qsort`, not a guaranteed tie order on other platforms.

The private bundle `../open-gtr2-evidence/duplicate-profile.wicd3wyf/`
contains the harness, runner, normalized output, source hashes, and a four-file
SHA-256 manifest verified 4/4. Reproduce from repository root with
`python3 ../open-gtr2-evidence/duplicate-profile.wicd3wyf/run.py`; the runner
builds and destroys only its private disposable fixture. Compare source pins
before reusing it.

## Source boundaries and candidate policy

- `profile_find` returns the first case-insensitive match; `profile_open` uses
  it and falls back to the canonical `UserData/<name>/<name>.plr` path on a
  negative lookup. Simply hiding duplicates can therefore reopen an ambiguous
  identity through the fallback. `profile_create` uses a negative lookup as
  permission to create, so an ambiguous sentinel must be treated as occupied.
- `profile_delete` rescans and repeats the name lookup. The fixture covers its
  single-file branch only; the same first-match rule can select the recursive
  branch when a matching directory name is involved. Card101's no-follow and
  partial-failure stop remains in force.
- `load_profile` clears/replaces the active player before returning and has no
  success result. Dropdown/list callers must reject an ambiguous selection
  **before** calling it, preserve the previously active identity and expose a
  clear status. Startup must avoid selecting an arbitrary duplicate; a safe
  first-profile flow for that case is not yet implemented.
- A candidate first slice is an explicit `AMBIGUOUS` lookup outcome, checked
  by open/create/delete and by transition callers. It must retain both files,
  avoid automatic renaming, and test each enumeration order. This alone only
  rejects duplicates **observed by the scan**. Current scanning stops recording
  after 64 profiles and silently skips inaccessible directories, entries past
  depth six, overly long paths and hidden names; the directory APIs can also
  obscure enumeration failures. Absence from that list cannot establish global
  uniqueness. A production safety contract needs explicit incomplete/error
  handling and a decision about direct/dedicated-server fallback before this
  candidate can be treated as complete.

The observed source selection and deletion target are independent of the
Driving School registry design. No production behavior was changed.
