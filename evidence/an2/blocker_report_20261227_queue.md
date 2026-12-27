# Current mission queue blocker report (2026-12-27)

## Scope and conclusion

No additional dependency-free work unit is available in the current top-priority
queue after the read-only B2 PE encoding, `RaceStart` context, and shared-telemetry schema investigations. The overall mission
is not complete; the following decisions remain open and require new evidence.

## Blocked items and resume conditions

1. **AO5 windscreen alpha diagnostic — PARTIAL.** The opt-in shader variant
   compiles in the debug Windows-target build, but its named-material runtime
   capture has not been run under the current instruction not to run tests or
   runtime verification unless explicitly requested. Resume with a Wine capture
   at the fixed Imola pose and record the diagnostic's selected program/level,
   alpha-test state, and pre-blend meaning. Original active glass branch remains
   independently unobserved.
2. **B2 PLR start-time setting — unresolved.** Three direct PLR forms were
   removed on save. An ASCII search of all installed PE executables and DLLs
   found no ASCII or UTF-16LE/BE literal session start-time keys in 17 installed PE files, and no key strings in 703 installed PLR/INI/TXT/CFG files; nearby `RaceStart` strings are grouped with dedicated-server/session/lobby names and are not a demonstrated PLR reader. Resume only with a traced generic key-registration/dataflow path
   or an authorized runtime time-of-day readback. Existing shared telemetry exposes elapsed time and temperatures, not track time-of-day (`game/rf_shared.h`), so it is not that readback. Do not repeat direct PLR insertion.
3. **B8 original Driving School score matrix — blocked.** The original menu
   page activation path remains unresolved. The mission requires new
   GTR2-specific mouse-state dataflow evidence before another input attempt;
   previously tried input variants must not be repeated. Resume when a concrete
   acquisition path or materially different event-recipient hypothesis is
   established.

These are bounded evidence blockers, not native-Windows requirements or
renderer/scoring defects. No original game files were modified. Completed
source/build findings are recorded in the linked AO5 and B2 evidence notes and
in the mission queue. No tests or runtime captures were performed for this
report.

## Planner action

Choose the next work unit after one of the stated resume conditions becomes
available, or assign a different dependency-free M1–M7 task. The latest B2
readback candidate was checked against `game/rf_shared.h`; it contains elapsed
session time and temperatures but no track time-of-day, so it does not remove
the runtime/key-dataflow prerequisite. Keep the mission
open and preserve its acceptance criteria.
