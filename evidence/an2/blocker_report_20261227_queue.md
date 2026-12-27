# Current mission queue blocker report (2026-12-27)

## Scope and conclusion

No additional dependency-free work unit is available in the current top-priority
queue after the read-only B2 PE encoding, `RaceStart` context, shared-telemetry schema, and installed text/config searches. The overall mission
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
   removed on save. Read-only ASCII/UTF-16LE/BE searches found no literal session start-time keys in 17 installed PE files, and no key strings in 703 installed PLR/INI/TXT/CFG files; nearby `RaceStart` strings are grouped with dedicated-server/session/lobby names and are not a demonstrated PLR reader. Resume only with a traced generic key-registration/dataflow path
   or an authorized runtime time-of-day readback. Existing shared telemetry exposes elapsed time and temperatures, not track time-of-day (`game/rf_shared.h`), so it is not that readback. Do not repeat direct PLR insertion.
3. **B8 original Driving School score matrix — blocked.** The original menu
   page activation path remains unresolved. The mission requires new
   GTR2-specific mouse-state dataflow evidence before another input attempt;
   previously tried input variants must not be repeated. Resume when a concrete
   acquisition path or materially different event-recipient hypothesis is
   established.
4. **Time Trial journey — identified, not yet safely bounded for implementation.** A
   source-level check confirms `race_internal.h` defines only eight session kinds
   (`SES_TEST` through `SES_RACE`); session-name storage is also fixed at eight
   entries, and race classification/result/career paths branch directly on those
   kinds. `replay_hotlap()` and `replay_end()` provide existing hotlap persistence,
   but this alone does not establish the original Time Trial's reset, ghost,
   timing, or result contract. More importantly, the local clean-room session
   specification for rFactor 1.255 explicitly says there is no Hotlap session:
   “hotlap” means the best-lap `.Vcr` plus a dedicated-server completion setting
   (`docs/specs/spec_seances.md` §0 item 10 and §6.2). That is evidence against
   assuming a distinct session kind from the word “Time Trial,” but it does not
   settle GTR2's added menu mode. The mission's intended next work proposes a
   distinct kind; first establish whether GTR2 maps Time Trials to the inherited
   test-day session, a custom setup/session flow, or genuinely new session
   semantics. A read-only inspection of the owned install found per-track gzip
   `.GTT` files. The first 1 KiB of four samples share a `GTTF` marker and
   include track, AIW, driver, car, and livery strings. A read-only run of the
   independent local reference parser (`../isimotor/gtr2-agent-conv`, CC BY-NC
   4.0, reference only; no code copied) identified two samples as GTTF v1.0 and
   located 63-byte frame grids: 1,923 records (Imola) and 860 (Anderstorp), with
   sample times 13.848–115.994 s and 61.678–106.962 s respectively. It reports
   reconstructed position and several channels, but its own findings leave
   other frame fields opaque or only correlational; do not treat all channels
   as a proven Time Trial contract. An independent read-only byte scan of the
   two gzip payloads found the seven-byte `01 00 00 34 00 20 00` marker 1,923
   times at 63-byte spacing from offset 17,827 (Imola) and 860 times at 63-byte
   spacing from offset 10,087 (Anderstorp), corroborating frame count/stride
   without using the reference parser's decoder. It does not independently
   decode the frame fields. Separately, interpreting each record's f32 at +20 as
   a candidate time word yields 1,923/1,923 finite strictly increasing values
   from 13.847939 to 115.993874 s in the Imola sample and 860/860 from
   61.677601 to 106.961884 s in the Anderstorp sample; steps are 0.015579–
   0.133812 s and 0.040939–0.125702 s. This supports, but by itself does not
   prove, the time-field interpretation. The `SUMMARY_GHOST` menu exposes Skip Outlap,
   Visible Raceline, and Persistent controls, plus track/class selection and a
   Continue action to `MONITORPAGE`. These observations support a dedicated
   ghost/time-trial data flow, but do not prove its session kind or payload
   semantics. A port source trace shows `APP_BUTTON_GAMEMODESELECT_TIMETRIAL`
   appears in the installed menu but not in `apps.c`'s handled-gizmo list or
   `apps_input.c`'s mode-selection handlers. Generic `APP_BUTTON_CIRCUITSELECT`
   is handled, so the current code has a menu target but no explicit Time Trial
   mode selection. `game/nav.h` currently enumerates `GAME_MODE_NONE` plus
   modes 1–6 only, and `main_session.c` treats Practice as the test-day mode;
   there is no existing Time Trial slot to select. This confirms the port menu
   gap but not the original GTR2 mapping. The original interface notes list
   `Settings Type` labels including Driving School and Replay Playback but no
   Time Trial label (`docs/specs/spec_interface_restante.md` §11); they also
   record that some values are normalized on entry. This is evidence against
   treating the Time Trial page label as proof of a distinct persistent game
   mode, not a mapping of `SUMMARY_GHOST` to any existing mode. Before adding a
   handler or enum value,
   decode the clean-room file
   contract from owned samples/specs and trace the original menu-to-monitor
   setup; the reference parser is research context only, not implementation
   input. Then map every kind-indexed consumer and define ghost, reset, timing,
   and best-lap semantics. Runtime journey evidence remains necessary to claim
   support. This source scan found no isolated one-file change that would be
   safe to call Time Trial support.

These are bounded evidence blockers, not native-Windows requirements or
renderer/scoring defects. No original game files were modified. Completed
source/build findings are recorded in the linked AO5 and B2 evidence notes and
in the mission queue. No tests or runtime captures were performed for this
report.

## Planner action

Choose the next work unit after one of the stated resume conditions becomes
available, or assign a different dependency-free M1–M7 task. The Time Trial
source scan above adds a concrete inventory-first route for that alternative;
it does not close the capability. The latest B2
readback candidate was checked against `game/rf_shared.h`; it contains elapsed
session time and temperatures but no track time-of-day, so it does not remove
the runtime/key-dataflow prerequisite. Keep the mission
open and preserve its acceptance criteria.
