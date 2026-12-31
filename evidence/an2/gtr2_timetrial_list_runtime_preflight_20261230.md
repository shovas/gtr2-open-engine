# Original Time Trial FILES-list runtime readback preflight (2026-12-30)

## Decision and scope

**Preflight result: READY for one separately prepared, guarded original-GTR2
WineDbg observation; no launch occurred in this task.** Existing evidence
supports a bounded plan to distinguish (a) no list call reached, (b) the
enumerator's first/next result being null, (c) candidates rejected by the
observed predicate, and (d) a later empty-stem rejection. It cannot guarantee
a reason if the route does not reach the list routine, a pointer cannot be
read safely, or the owner/render path remains opaque. Those outcomes must be
reported narrowly, not converted into a zero-file or compatibility claim.

This report reviews only retained card59, card60/61, and WineDbg evidence and
existing controller procedures. A single target window around the list caller
was also checked with `objdump` via an `O_RDONLY|O_NOATIME` descriptor to
confirm instruction boundaries for the proposed return breakpoints; no PE
copy or disassembly output was retained. It did not launch GTR2 or WineDbg, copy game
files, read original-install content, change an install, build, or alter engine
code. The next executor must use a new private one-shot bundle; card59's used
bundle is spent.

## Evidence and confidence

- **Observed, high confidence:** card59 reached a fresh original
  `SUMMARY_GHOST`, then the monitor, and after one approved TIMETRIAL-tab click
  showed the active local selector with empty FILES and disabled LOAD. It did
  not click LOAD or DRIVE. The exact images, challenge-bound approvals and
  route are recorded in
  [`gtr2_timetrial_select_page_20261230.md`](gtr2_timetrial_select_page_20261230.md).
- **Observed, high confidence:** a prior GTR2 WineDbg/GDB run established the
  preferred `.text` start `0x00401000`, read this run's distinct runtime
  `.text`, computed a fresh delta, and hit all eight planned breakpoints. The
  exact-PID cleanup and restoration also passed. See
  [`gtr2_vcr_live_gate_readback_20261230.md`](gtr2_vcr_live_gate_readback_20261230.md).
  A separate run proves the proxy-launch correction after removing redundant
  `preexec_fn=os.setsid`; do not reintroduce that argument
  ([`gtr2_vcr_proxy_launch_correction_20261230.md`](gtr2_vcr_proxy_launch_correction_20261230.md)).
- **Source-backed, high confidence:** cards60/61 identify the dynamic-root
  enumerator call and bounded candidate gates. At `0x004975a7` the caller reads
  global `0x00b697e4`; its null case substitutes `0x0066bc50`. The final root
  is passed at the `0x004975b9` call to `0x00625f30` with `*.GTT`. The caller's
  enumerator-next calls are at `0x004975ce`, `0x004975d8`, and `0x004975e2`.
  Candidate text reaches predicate `0x00529740` via `0x00497620`; its returned
  AL is tested at `0x0049762b`. Even true AL can be skipped when the derived
  display-stem length is zero at `0x00497660`; the later owner call is at
  `0x00497676`. The static root's runtime writer, root/member identity,
  recursion semantics, and predicate field roles remain unknown. Sources:
  [`gtr2_timetrial_filelist_predicate_20261230.md`](gtr2_timetrial_filelist_predicate_20261230.md)
  and [`gtr2_timetrial_list_root_source_20261230.md`](gtr2_timetrial_list_root_source_20261230.md).
- **Not established:** the prior WineDbg replay trace proves a debugger route,
  not that this Time Trial route will reach these sites. A missing predicate
  breakpoint alone does not prove zero enumerated files. No existing evidence
  proves the enumerator's recursion, a required track/car/profile rule, or the
  meaning of its arguments.

## One-run observation plan

Use a fresh, private, challenge-bound controller/manifest. Before launch it
must pin current HEAD and the owned writable-copy `GTR2.exe` hash, exact input
and UI pins, active test-copy inventory, full rollback sources, renderer,
Wine prefix, display and lock. Refuse if any pin changed, another same-user
GTR2 instance/window or runtime lock exists, display ownership is ambiguous,
`check_limits.sh --mode quick` fails, renderer readback differs from the
manifest, or capacity cannot fit the full rollback plus the agreed reserve.
Do not read original-install content. Prepare a complete 4,229-path / 3,999-file
private backup using the card59 coverage model (selected and outside paths,
metadata, launcher outputs, and removal of new paths); manifest-check it before
any mutation. Preserve both fresh image approvals: `SUMMARY_GHOST` before
Continue and monitor/TIMETRIAL-tab visibility before the single tab click.

1. Launch only the owned writable-copy game under the already established
   WineDbg GDB-proxy recipe and the per-run lock. Use pexpect's existing session
   behavior; do **not** supply `preexec_fn=os.setsid`. Wait for the GDB prompt,
   disable paging, set the already-proven signal policy, and issue fresh
   `info files`. Require preferred `.text` start `0x00401000` and a parseable
   runtime `.text` start. Compute `delta = runtime - 0x00401000` for this run;
   zero is valid if the image is not relocated. Never reuse a prior run's
   relocation. Abort before navigation if parsing, mapping, or breakpoint
   verification fails.
2. After the main-menu readiness guard and **before the first TIME TRIALS
   click**, install and verify breakpoints at preferred PE addresses below, each
   relocated by the fresh delta. Then follow the card59 route with its two
   independent fresh image approvals: SUMMARY_GHOST before Continue and the
   visible monitor/TIMETRIAL tab before its click.
   - root load/fallback/call: `0x004975ac`, `0x004975b5`, `0x004975c3`;
   - enumerator-next return sites: first `0x004975e7`, subsequent
     `0x0049768f` (record the exact site and EAX at every post-arm hit);
   - candidate buffer/predicate return: `0x00497620`, `0x0049762b`;
   - display-stem length gate: `0x00497660`.
   Keep the GDB proxy serviced while the UI/controller runs; every breakpoint
   stop must be logged, inspected within a fixed timeout, then continued. A
   breakpoint that cannot be armed, serviced, or continued is a stop-before-
   first-route-click failure.
3. Click the approved TIMETRIAL tab exactly once, allow the page to settle, and
   capture a fresh selector screenshot. Do not click LOAD, DRIVE, or another
   route. Tag every hit by route phase from the event log (breakpoints are armed
   before the first TIME TRIALS click); record exact breakpoint, thread, EAX/AL,
   and only bounded memory needed to classify
   the state. At root sites record raw global pointer and final argument
   pointer separately, including whether null fallback occurred. Read pointed
   strings only if the pointer is mapped/readable, with a 128-byte maximum and
   a required NUL within that bound. Compare only a normalized category such as
   “covers the pinned test-copy Imola GTT parent / disjoint / unreadable”; do
   not call a spelling wrong without proving enumerator semantics. At candidate
   entry, read at most 128 bytes from the bounded candidate buffer; do not
   write original path contents into tracked evidence. Raw paths, if necessary,
   remain in the private 0700 bundle; tracked report gives redacted category
   and count.
4. Interpret only the captured control flow:
   - No post-arm root/call hit: the list call was not reached in the observed
     interval; say so, and do not claim zero candidates.
   - Root/call reached, then the **first** iterator-return EAX is zero before
     any candidate/predicate hit: the enumerator returned no entry for that
     observed invocation. Do not infer why from root text alone.
   - A later iterator-return EAX of zero after one or more nonzero entries is
     ordinary termination of a nonempty enumeration; it cannot support a
     zero-candidate claim. Preserve the number of prior nonzero entries.
   - Iterator return nonzero and candidate reaches `0x0049762b` with AL zero:
     that candidate was rejected by the observed predicate.
   - AL true followed by zero stem length at `0x00497660`: the observed later
     stem gate rejected that candidate.
   - Nonzero stem reaching the owner call or an empty final page leaves owner
     population/rendering semantics unresolved; do not claim the candidate was
     accepted into FILES.
   EAX=0 must be read at the enumerator's first/next return site and
   interpreted with the count of prior nonzero returns/candidate hits. Predicate
   misses, lack of screenshots, or a breakpoint timeout are not substitutes for
   that observation.
5. Terminate only the exact verified game PID/start-time/UID/cmdline and the
   exact debugger child/group owned by this runner. Do not use GDB `kill` while
   the target is running (a prior run hung there). Wait for game/window and
   debugger exit, then restore every selected and outside file, metadata,
   launcher output, and remove newly created paths from the full manifest.
   Verify all 4,229 paths directly and hashes with no-atime reads; stop the
   owned Xvfb only after restoration and verify no owned process/window/lock
   remains. Restoration has no output/deadline cap that can abandon rollback.

## Bounds, acceptance, and stop conditions

- One original-GTR2 launch, no retry; same route as card59 and no LOAD/DRIVE.
- Hard UI/trace budget 270 seconds, with 450 seconds reserved for cleanup;
  720 seconds is the total reporting cap after cleanup, never permission to
  skip rollback. At most five root screenshots, 20 MiB debugger transcript,
  100 MiB run-output evidence cap **excluding** complete private rollback
  sources (about 6.4 GB in card59), and 128 candidate events. Before prepare,
  measure free space on the actual bundle filesystem and require the current
  full rollback size plus a 10 GiB reserve; also run the repository
  scratch-limit check. Never apply the 100 MiB cap to rollback bytes. Stop
  collecting at a cap; report censored evidence and do not claim a complete
  enumeration.
- Stop before launch on PE/HEAD/input/backup mismatch, lock/process/display
  ambiguity, failed capacity/renderer/manifest check, or inability to install
  and service breakpoints. Stop the trace at first opaque or unreadable pointer,
  debugger timeout, route ambiguity, unexpected breakpoint storm, or any
  cleanup ownership ambiguity. A cleanup ambiguity leaves the durable backup
  intact and requires manual recovery; never relaunch.
- Acceptance is a reproducible report linking the fresh PE relocation,
  pre-click breakpoint verification, fresh approved route images, observed
  root, iterator return values/hit counts, predicate/stem outcomes, output caps,
  and a verified full restore—or a precise preflight/route/debugger boundary.
  This observation can identify the first runtime boundary; it cannot by itself
  justify a port loader or a track/car eligibility rule.
- Evidence destination for the one future execution is a new external private
  bundle with hash manifests; tracked closeout goes in
  `evidence/an2/gtr2_timetrial_list_runtime_readback_20261230.md` (or the next
  dated filename if the run occurs later). This preflight is tracked here.
  No implementation/build/full-suite work is authorized by this card.

## References

- [`../../docs/MISSION.md`](../../docs/MISSION.md), card 62.
- [`gtr2_timetrial_select_page_20261230.md`](gtr2_timetrial_select_page_20261230.md),
  [`gtr2_timetrial_filelist_predicate_20261230.md`](gtr2_timetrial_filelist_predicate_20261230.md),
  and [`gtr2_timetrial_list_root_source_20261230.md`](gtr2_timetrial_list_root_source_20261230.md).
- [`gtr2_vcr_live_gate_readback_20261230.md`](gtr2_vcr_live_gate_readback_20261230.md)
  and [`gtr2_vcr_proxy_launch_correction_20261230.md`](gtr2_vcr_proxy_launch_correction_20261230.md)
  establish only the previous debugger/cleanup mechanics, not this route.
- Existing retained controller: `../open-gtr2-evidence/ao4_original_wetness_watch_final_20261229/watch_runner.py:196-219`.
  The retained live-gate controller in the private bundle that produced the
  tracked `gtr2_vcr_live_gate_readback_20261230.md` demonstrates relocation,
  breakpoint servicing, and cleanup for another route, not this Time Trial
  list route. No private runner code is copied into this report.
