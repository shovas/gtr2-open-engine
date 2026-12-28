# Current-session remaining blockers after B8 TRAIN probe (2026-12-27)

## Mission state

The mission remains open. This report records remaining dependencies after completing one port-side B8 journey; it does not mark the mission, gates, or workstreams complete.

## Plans reviewed and dispositions

- **B8 Driving School original score / activation:** the latest mission explicitly says to stop repeating Return, mouse-click, Enter-scancode, Space and staged-click cycles. The WineDbg trace saw no mouse-range message at the registered GTR2 window procedure for the bounded XTest route, and static/import traces do not identify a distinct event recipient or mouse-state consumer. No new GTR2-specific route evidence arrived. A distinct event-target/source observation is still required before the original score matrix can resume; do not repeat the tried cycles. Separately, the port-side A1 Level 1 TRAIN-without-grade path is now verified as `TRAIN COMPLETE (13.98s)` with no PASS/GOLD/FAIL verdict or `drivingschool.ini`; see `evidence/an2/ds_train_no_grade_20261227.md`.
- **B2 matched wet-brake comparison and AO5 original visual comparisons:** AO4 weather-tyre behavior is closed; the remaining B2 item is the cross-engine cold-disc wet-brake comparison. It needs an original session with matched start conditions/temperatures, and AO5 needs its original relevant page. Race Weekend activation has not succeeded through the tested Wine input routes. Existing partial evidence is not a substitute for matched runtime captures. Resume after a genuinely distinct activation route and, for B2, a proven start-time control/readback are available.
- **AO3/M6 fresh MSVC reproducibility:** a normal build passed the real-header selection and zlib/Lua stages, then the turn-bound foreground job ended at 77/354 engine objects. A detached `nohup` retry also ended on tool return. The newest mission recovery instruction requires a persistent background facility and forbids further foreground/nohup retries or infrastructure workarounds. This runtime exposes no persistent `background: true` job facility. The specific committed report is `evidence/ao3/execution_channel_blocker_20261227.md` (`564dfbe`). Resume only in a session with persistent background jobs.
- **Other port-side slices in the current queue:** the TRAIN-without-grade journey is complete. B8 score/GOLD semantics remain behind the mission's original-runtime rule, while the other listed comparisons depend on missing original observations. The only source change this session enables the test-only follower in TRAIN; it does not alter ATTEMPT scoring or ordinary TRAIN input.

## Resume order

1. Obtain a distinct, observable GTR2 menu activation/event-target route; then complete the registered Driving School score matrix and unblock B2/AO5 captures. Do not repeat the input cycles already ruled out.
2. Continue B8 only when its next result can be interpreted without guessing the original score rules; the TRAIN no-grade journey is complete.
3. Complete AO3/M6 only with a persistent background-job facility, retaining the existing build → header/DLL provenance → empty shader cache → bounded runtime criteria.

No acceptance gate was weakened, no proprietary install was modified, and no push was performed.

## Reassessment after latest mission read (2026-12-27)

No new route evidence or persistent-job facility is available in this session. The latest queue
still gates B8 original score boundaries on reaching the original Driving School page. B2's next
matched-temperature step is explicitly deferred until the installed start-time key mismatch is
resolved or a runtime time-of-day readback exists; the mission says not to make another direct
PLR edit in the meantime. AO5's remaining windscreen active-branch and start-light red/green
comparisons require original page activation; static asset/material correlations do not authorize
an engine mapping change. The B8 TRAIN-without-grade path is already completed and recorded in
`evidence/an2/ds_train_no_grade_20261227.md`. No further source change is justified by the evidence
currently available. Resume on a materially distinct menu-event route, start-time readback, or a
persistent build-job facility; do not repeat ruled-out input cycles or infer parity from static
materials.

## AO5 start-light recheck (2026-12-27)

Re-read the binary-reverse evidence and the current `track_scn.c` signal-name mapping. The
existing evidence already establishes the STLITE/PTLIT asset-to-instance links and that the port
signal path currently recognizes different generic names. It does not establish the original
signal semantics or the visible red/green effect. The mission explicitly gates a mapping/frame
change on a red-countdown/green comparison, and the original Race Weekend activation route is
still blocked. This review found no new runtime observation or safe source change; the correct
next step remains the distinct original activation route, not speculative renaming.

## B8 field-consumer check (2026-12-27)

A source search confirmed `SuggestedStats` is parsed into `g_lesson.suggested_stats` and logged,
with no other source consumer; `MaxGhostCollisionImpulse` is likewise parsed/logged, and no
consumer/enforcement path is present. This matches the existing Driving School topic. It does not
identify what original GTR2 should do with either field, so wiring a behavior now would be a guess.
The mission orders this semantic work after original score rules and identification of an
observable ghost-contact source. No implementation change is justified by this source-only check.

## AM2 cornering queue recheck (2026-12-27)

The mission's comparison-set row remains open, and the latest stored cornering review still
classifies the original arm as invalid (off-road/grass samples and the wrong-direction pulse
harness in earlier runs). The continuous-hold harness correction and axis sign are already
recorded; do not repeat the old pulse or circle-fit method. A useful next comparison needs a
fresh original session and matched 20 Hz telemetry through a DRY window, plus the port's shared-map
capture. The current original page/session route and turn-bound tool runtime do not provide a safe
way to complete and preserve that longer paired run here. No new AM2 measurements were collected;
resume only when a persistent run channel and a valid DRY original arm can be captured.

## AM2 harness capability check (2026-12-27)

The existing `scripts/am_diff.sh --engine port --mode corner` path already writes `rfmap` data
through `build/telemread.exe` at 20 Hz and runs the shared corner parser; this was verified by
reading the runner rather than changing it. Thus no tooling work is required for the port arm.
Running that arm alone would not make the AM2 comparison row classifiable. The dependency is a
valid original DRY arm under the same input/direction/speed/path protocol. Preserve the existing
runner and the documented continuous-hold/sign corrections; do not revive the old pulse or
legacy `hr` analysis.

## AM2 fixed-gear queue correction (2026-12-27)

The earlier note in this report was wrong: it treated fixed-gear analysis as an uncaptured
future row and overlooked T22's already registered matched SafetyCar data. The original
captures at `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run{13,16,17,18}/telem.csv`
and port captures at `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run{1,2,3}/telem.csv`
were present and readable. Re-running `scripts/am_diff.sh --analyze` confirmed four valid
original and three valid port gear-3 windows, matching T22's slopes and validity gates. T22's
outcome remains (b): the 95% interval includes zero, so no measurable in-gear powertrain delta
was found. The mission queue is corrected to mark T22 complete; AM2's still-blocked original
cornering arm remains separate. No new game run or capture infrastructure was needed.

## Open-task census (2026-12-27)

A scan of remaining unchecked mission task headers found AM2, AO5, and legacy P3 AR4. AM2's
fixed-gear T22 row is complete and revalidated above; its remaining cornering differential needs
a valid original telemetry arm as recorded above. AO5's current
prioritized discriminators need the original activation/active-branch evidence before any mapping
or renderer change. AR4 is a PowerShell portability/test-infrastructure audit; the user's stage rule
says not to spend a session on test infrastructure unless it directly unblocks engine development,
so it is outside this active gameplay/fidelity work unit and was not run. AL1/AL2 and AO4 are
already closed in the mission. No additional active, dependency-free implementation or measurement
was identified in the current queue.

## Queue reassessment after T22 correction (2026-12-27)

Re-read the mission status and current AL–AQ queue after correcting the T22 record. No newer
plan or locally actionable dependency-free item has appeared. AM2's gear-3 T22 and standing-start
T23 evidence are already present; its remaining original-vs-port cornering row still needs a
valid original dry arm. AO5 already has the port-side material/stage investigations recorded,
but the original active windscreen branch and red/green light behavior remain unavailable behind
the unresolved original menu transition. AR4 remains the scoped-out portability/test-infrastructure
audit. Do not repeat the tried original menu input routes, run a port-only cornering arm as if it
were a comparison, or change mappings from unpaired evidence. No source or harness change is
justified; resume these rows only when their missing original-runtime observation is available.

## Active rolling-queue reassessment (2026-12-27)

The current mission's `2026-12-27bm` queue was reread, including its newer B8/B2/AO5 steps.
B8 is still first: its original scoring matrix is required before follower tuning or classifier
changes, and the mission records the attempted input routes as exhausted. The subsequent B8
steps either depend on those score semantics or are explicitly not to be repeated/injected
without a concrete support guarantee. B2 follows B8 and remains gated on resolving the start-time
readback mismatch or obtaining runtime time-of-day evidence; the mission explicitly pauses
direct PLR edits. AO5 permits parallel work while B2 waits, but the port-side slice and static
shader follow-ups are already recorded; the remaining discriminator is the original active glass
branch, and the mission says not to make a renderer fix from unpaired diagnostics. AM2's original
cornering arm remains invalid. Thus the broader current queue does not expose an additional
safe, dependency-free step in this session. Resume on materially new original-page route evidence,
the B2 time/temperature discriminator, or a genuinely new AM2 original capture opportunity.

## Queue recheck after AL2 disposition (2026-12-27)

Re-read the latest active mission queue and checked the worktree at HEAD `611a238`. AL2 is
now complete with its renderer matrix measured and dispositioned. The active queue still
prioritizes original Driving School scoring, but its required original runtime observations
are gated on a materially different page-activation route; the mission explicitly closes the
tried input paths. B2 remains gated on a start-time/readback discriminator and forbids further
PLR edits in the meantime. AO5's remaining glass-active-branch and start-light comparisons
need an original comparable scene; port-only follow-up or a mapping change would not answer
those comparisons. AM2's remaining cornering row still lacks a valid original dry arm.

I checked for an independent runnable item among the current queue and relevant open workstream
rows. The remaining candidate outside these gates is AR4, a PowerShell portability/test-infra
audit; it does not directly unblock engine development and is excluded by the stage rule.
No other concrete dependency-free implementation or measurement with a decision-quality result
was identified. No ruled-out input, PLR, or unpaired renderer experiment was repeated, and no
source change was made. This is a scoped queue blocker, not project completion. Resume when a
new original-page activation route, readable start-time contract, comparable original visual
state, or valid original cornering capture is available, or when the Planner supplies a new
concrete local engine task.
