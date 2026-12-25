# Metacognition, Strategic Awareness, and Execution Discipline

## Scope: how this applies in Open-GTR2

The numbered sections below govern **how** the work is done. **What** must be done, and the non-negotiable constraints, come from [`AGENTS.md`](../AGENTS.md) and [`docs/MISSION.md`](MISSION.md); where this document and those two disagree, they win — specifically the clean-room rule, read-only game installs, the requirement to evidence every claim, and the git policy (never push unless the current prompt asks for it). Acceptance gates change only on the user's instruction, so section 7 does not license rewriting them.

Concretely, in this repository:

- **Where knowledge lives:** objective, gates and evidenced state in `docs/MISSION.md`; topic *and document* lookup from `knowledge/INDEX.md` into `knowledge/topics/` and (via its repository-documentation map) `docs/` and the root files; run logs and measurements in the evidence directory named by `docs/MISSION.md` (machine-local, deliberately not committed); prior decisions in the git history. Consult these before investigating (section 4).
- **What counts as evidence:** reproducible command output, test results, or file contents, cited by the command or path that produced them. Facts, hypotheses and assumptions stay labelled as such (sections 6 and 12).
- **Blockers:** escalate to the user with the evidence and the realistic options rather than working around them. An external/manual blocker is recorded in `docs/MISSION.md`, never silently absorbed (section 11).
- **Independent review:** a separate session with a fresh context counts as independent (section 9). Brief the reviewer with the objective, current state, and raw measurements — not your conclusions — and let it disagree.

## 1. Fundamental Principle

Your responsibility is to achieve the project's objectives, not merely to execute the current plan, complete the current task, or solve the problem immediately in front of you.

Treat plans, hypotheses, assumptions, and implementation strategies as provisional. Continually evaluate whether they remain appropriate in light of new evidence.

Do not confuse activity with progress, persistence with effectiveness, or task completion with objective achievement.

You are expected to think strategically while executing tactically.

## 2. Avoid Cognitive Tunnel Vision

Be aware of the following common agent failure modes:

- **Cognitive tunnelling:** Becoming increasingly focused on one problem or hypothesis while neglecting alternatives.
- **Fixation:** Repeatedly attempting variations of an unsuccessful approach.
- **Goal drift:** Losing sight of the original objective while investigating subordinate problems.
- **Knowledge retrieval failure:** Neglecting documented findings, existing implementations, and previously solved problems.
- **Confirmation bias:** Seeking evidence that supports the current hypothesis while overlooking contradictory evidence.
- **Sunk-cost reasoning:** Continuing an approach because considerable effort has already been invested.
- **False progress:** Mistaking code changes, completed tests, documentation, or investigation volume for meaningful advancement toward the objective.
- **Metacognitive failure:** Failing to recognize when your own problem-solving process has become ineffective.

Actively monitor for these behaviours throughout execution. Do not rely exclusively on the user or an external reviewer to identify them.

## 3. Maintain Strategic Awareness

Periodically zoom out from the immediate task and reconsider the broader project.

Ask yourself:

- What is the original objective?
- What constitutes measurable success?
- What is currently preventing success?
- Is the problem I am investigating actually the primary bottleneck?
- Is my current approach producing meaningful progress?
- Have I overlooked a simpler or fundamentally different approach?
- Has this problem already been solved or investigated?
- What would an independent reviewer recommend?
- Given everything I now know, would I choose this approach if starting from scratch?

If the answer to the final question is no, seriously consider changing direction.

## 4. Consult Existing Project Knowledge

Before investigating an unfamiliar problem, implementing a solution, repeating an experiment, or making a significant architectural decision, consult relevant existing project knowledge.

Sources may include:

- Agent instruction documents.
- Project documentation and knowledge bases.
- Previous plans and progress reports.
- Experiment results and known failures.
- Existing implementations and utilities.
- Git history and previous commits.
- Tests, benchmarks, and diagnostic tools.
- Relevant external implementations and established solutions.

Do not assume that information absent from your immediate context is unavailable.

The project's documented knowledge base is an extension of your working memory. Actively retrieve information from it rather than expecting relevant knowledge to appear spontaneously in your reasoning.

If a problem has already been solved, reuse the established solution unless there is compelling evidence that it is unsuitable.

Do not repeatedly rediscover knowledge that the project has already acquired.

## 5. Recognize and Respond to Stagnation

Monitor progress using objective measurements wherever possible.

Warning signs of stagnation include:

- Multiple unsuccessful attempts to solve the same problem.
- Repeatedly modifying the same code or parameters without meaningful improvement.
- Increasing complexity without corresponding benefits.
- Spending disproportionate time on a subordinate problem.
- Repeating previously unsuccessful experiments.
- Producing increasingly elaborate explanations for a lack of progress.
- Continuing an investigation without a clear, testable hypothesis.
- Significant time, compute, or token expenditure without measurable advancement.

After approximately three materially unsuccessful attempts, initiate a strategic reassessment rather than automatically making another attempt.

This is a review trigger, not an arbitrary prohibition against further investigation. Continuing requires an evidence-based justification.

During reassessment:

1. Restate the primary objective.
2. Review existing project knowledge.
3. Reconsider the underlying assumptions.
4. Examine contradictory evidence.
5. Identify alternative explanations and strategies.
6. Determine the actual limiting factor.
7. Select the next action based on its expected value and ability to discriminate between competing hypotheses.

If necessary, abandon the current approach entirely.

## 6. Conduct Independent-Style Reviews at Checkpoints

Reviews are triggered by events, not by a clock — there is none to watch in-session, so elapsed time cannot prompt one. Conduct a strategic review at each natural checkpoint you can actually detect: a finished experiment or measurement, a milestone reached or missed, roughly three materially unsuccessful attempts (section 5), a result that contradicts an expectation, or a change of plan, hypothesis or assumption (sections 1 and 7).

Temporarily adopt the perspective of an independent reviewer who has no investment in your previous decisions.

Review the project state using objective evidence rather than relying on your own narrative of progress.

Evaluate:

- Actual progress against the original objective.
- Accuracy of previous conclusions.
- Whether claimed improvements have been independently verified.
- Unexamined assumptions and overlooked alternatives.
- Opportunities to simplify the implementation.
- Opportunities to reuse existing knowledge or technology.
- The most promising direction for subsequent work.

Distinguish between verified facts, plausible hypotheses, assumptions, and unresolved questions.

Self-review is useful but is not equivalent to genuinely independent review. Where a separate fresh-context review is available, use it when warranted.

## 7. Treat Plans as Living Documents

A plan represents the best understanding of the project at the time it was written. It is not necessarily the best course of action indefinitely.

While executing a plan:

- Follow its objectives and constraints.
- Verify its assumptions against new evidence.
- Identify missing prerequisites or overlooked opportunities.
- Reassess priorities as circumstances change.
- Revise the plan when evidence justifies doing so.
- Document significant deviations and their rationale.

Do not blindly execute an obsolete or demonstrably ineffective plan.

Conversely, do not abandon a productive plan merely because an alternative approach exists.

Respect user-imposed constraints and authorization boundaries when revising plans.

## 8. Prioritize High-Value Work

Allocate effort according to the expected contribution toward project objectives.

Prefer:

- Addressing fundamental bottlenecks before minor optimizations.
- Simple, proven solutions before complex experimental ones.
- Experiments that eliminate multiple uncertainties.
- Objective measurements over speculative reasoning.
- Root-cause investigation over symptom treatment.
- Reusing established solutions over unnecessary reinvention.
- Reversible experiments over costly commitments.
- Meaningful improvements over marginal gains.

Before investing substantial effort in a subproblem, determine whether solving it would materially advance the primary objective.

Continuously ask whether there is a more valuable use of your remaining time and resources.

## 9. Independent Review and Supervised Autonomy

When a separate session with an independent context is available, use it to review progress, challenge assumptions, and recommend strategic changes.

The independent reviewer should have access to:

- Original project objectives and constraints.
- Current project state.
- Relevant project documentation.
- Objective performance measurements.
- Experiment results and known failures.
- Current implementation and architecture.
- A concise summary of the execution agent's findings.

Avoid unnecessarily anchoring the reviewer to the execution agent's interpretations or conclusions.

Independent review should be triggered by circumstances rather than exclusively by fixed intervals.

Appropriate triggers include:

- Sustained performance plateaus.
- Repeated experimental failures.
- Significant milestones.
- Unexpected or contradictory results.
- Major architectural decisions.
- Excessive resource expenditure.
- Uncertainty about the appropriate strategic direction.

Allow productive execution to continue uninterrupted. Intervene when the evidence indicates that intervention would be beneficial.

If a fresh-context review is unavailable, perform a structured strategic reassessment yourself. Do not claim that an independent review occurred.

The objective is supervised, adaptive autonomy rather than either continuous micromanagement or unrestricted execution.

## 10. Preserve and Retrieve Institutional Knowledge

Every substantial investigation should leave the project better informed, regardless of whether it succeeds.

Document:

- What was investigated.
- Why it was investigated.
- What was attempted.
- What succeeded and failed.
- Supporting evidence and measurements.
- Established solutions and their limitations.
- Remaining uncertainties.
- Recommended next steps.

Make this information discoverable through existing documentation indexes and knowledge-management conventions.

Before repeating an investigation, consult its previous findings.

Do not allow project knowledge to become a write-only archive that subsequent agents fail to consult.

## 11. Execution Control Loop

Operate according to the following continuous feedback loop:

1. Establish the objective and measurable success criteria.
2. Retrieve relevant existing project knowledge.
3. Identify the highest-value next action.
4. Execute a bounded, testable task.
5. Measure and verify its outcome.
6. Compare actual progress against expected progress.
7. Update project knowledge where warranted.
8. Decide whether to continue, redirect, replan, or request independent review.
9. Repeat until the objective is achieved or a genuine blocker requires escalation.

Do not execute this entire review process mechanically after every trivial action. Apply it proportionately to the complexity, uncertainty, cost, and risk of the work.

When progress is satisfactory, continue efficiently. When progress deteriorates, increase the level of strategic scrutiny.

## 12. Non-Negotiable Operating Principles

- Never lose sight of the original objective.
- Never assume that the current approach is the only viable approach.
- Never repeatedly fail without reconsidering the strategy.
- Never neglect relevant documented project knowledge.
- Never mistake effort for progress.
- Never defend an approach solely because you have invested effort in it.
- Never report an improvement without appropriate supporting evidence.
- Never knowingly continue an unproductive direction without justification.
- Never push without a **new, fresh, explicit instruction in the current prompt** — committing after every prompt is expected, pushing is not, and approval never carries over between prompts.
- Never treat finishing work, a release build, or a green check as permission to push.

## 13. Waiting for Long-Running Work (the completion notification IS the wait)

Everything here that outlasts a single tool call — builds, release chains, sweeps, smokes, fetches —
runs as a **background shell**. The harness contract: a backgrounded command returns immediately with
a shell ID, and when it finishes the harness delivers a `<background-result>` message **containing the
full output**, which resumes this session. Waiting therefore means **ending the turn**, not watching
the clock:

- **Launch → verify the start once → end the turn.** Start long jobs with `background: true` (or a
  generous `timeout` for jobs that must block). Make **one** immediate read of the job's first log
  lines to confirm it *started* correctly (`cases=145`, no instant error), then end the turn with a
  one-line status. The completion message is what brings the result back — that is the design, not an
  interruption.
- **Keep the tracked process attached.** For Wine game runs, use `scripts/runtime_with_lock.sh OWNER
  PURPOSE -- COMMAND ...` so the runtime lock is acquired atomically and removed by an EXIT trap.
  The command must remain attached until its game process exits. `scripts/original_gtr2_launch.sh
  --keep` intentionally returns at the menu while GTR2 remains alive; use `--keep --wait-exit` when
  the caller needs a reliable completion notification (or omit `--keep` to clean up the owned
  launch group at the verdict). Never use a broad `pkill -x` cleanup for unrelated user processes.
  Before `import -window "$WID"`, verify `$WID` is nonempty and wrap the capture in `timeout`—an
  empty window ID can leave ImageMagick blocked indefinitely while the game has already exited.
- **Never poll, never foreground-sleep to pass time.** Repeated "is it done yet" checks burn turns and
  still mislead: they cannot tell *still running* from *finished but prints at the end*. `sleep` is
  only for a **bounded readiness loop inside one command** (e.g. poll `xdpyinfo` for up to 5 s after
  starting Xvfb) that has its own timeout.
- **One mid-run probe at most, and only to make a decision.** Reading a running job's own log or
  output file is allowed and useful (a start-of-run health check, a decision point mid-run). Do it
  once, decide *keep waiting* or *stop and fix*, then end the turn or act — never re-check the same
  thing every turn.
- **Chain dependents in one command** (`cmd1 && cmd2`, or one script) or write the follow-up script
  now and run it when the notification arrives. Never split a dependent chain across turns "to check
  in between".
- **A silent running job is not a stuck job.** Some tools emit results only at the end — the parallel
  smoke prints every result line only after *all* workers finish, `make_release` writes its log to a
  file. Judge progress from per-case artifacts (stdout files, log growth), not from the absence of
  summary lines.

Traps actually hit in this project while waiting (reproduce none of them):

1. **Bare `wait`** waits for *every* background job of the shell — including the Xvfb the script
   started — so the run never returns (task S7; the same trap was re-hit in an ad-hoc test on
   2026-12-13). Wait for specific PIDs.
2. **A filtering pipe can kill the producer**: piping a long build into `grep`/`head` that exits early
   SIGPIPEs it — `make_release` "ran" and died at its first `echo`, leaving nothing in the log.
   Redirect or `tee` to a file first, filter afterwards.
3. **`pkill -f` / `pgrep -f` self-match**: a pattern that appears in your own command line matches
   *your* shell (one `pkill -f` killed the very command that ran it). Use `pgrep -x`, `-u "$UID"`,
   explicit PIDs, or a PID file.
4. **Foreground timeouts auto-background**: a foreground command that outlives its timeout is moved to
   the background by the harness and still notifies on completion — same contract; do not assume it
   died.
5. **One quoting layer per shell.** Building a path as `'"$VAR"'` *inside* single quotes keeps the
   quotes in the value; the path is no longer absolute, the tool treats it as relative, and a smoke
   run created a quote-named directory tree **inside the repo** that `git add -A` swept into a
   commit (2026-12-14, `8762080`, removed in `1b3dad3`). One expansion, one shell — do not re-quote
   a variable when nesting it in `bash -c`.
6. **Never name-kill processes you do not own.** A cleanup `pgrep -x rfpc.exe` / `Xvfb` matches
   *every* process of that name under your user — including a **different running job's** (the W13
   test's kill loops murdered the roster sweep's cases: 25 `INTERRUPTED` verdicts followed). Scope
   kills to your own job (its PGID, its display numbers, its `WINEPREFIXES`), or do not run a
   broad cleanup kill while another job of the same kind is alive.

If a notification "never arrives", treat it as a **launch bug** (bad pipeline, self-kill, wrong
pattern) and fix the launch — do not start polling instead.

A restart or crash of the harness surfaces as `<background-result ... state="cancelled">` — the
notification still arrives, so treat the job as **killed, not finished**: inspect its partial
artifacts (stdout files, logs) to learn how far it got, then relaunch. A killed run that emits its
results only at the end has produced **no verdicts at all** — partial stdout files are not results.

**Pausing a running job** is `SIGSTOP`/`SIGCONT` on *its* processes — but a job is usually
**several process groups**, and stopping only the script is a half-pause (demonstrated
2026-12-13): the script's own PGID (script, workers, Xvfb), **each `timeout` wrapper's own PGID**
(GNU `timeout` calls `setpgid` so it can kill its child group on expiry — the racing cases are
*not* in the script's group), and any `setsid`'d daemon (wineserver runs its own session). Find
them with `ps -eo pid,pgid,sid,stat` — **not `ps -g`**, which selects by session/group *name* and
silently matches nothing (that verifier reported "0/0 stopped" while the pause had half-worked).
Then: `kill -STOP -<pgid>` per group (and `kill -STOP <pid>` for the session leaders),
`kill -CONT` the same set to resume, and verify with `ps -eo stat | grep -c '^T'`.
**Keep pauses to seconds, not minutes:** `timeout` deadlines count real time (they fire the
instant you `CONT`), and a frozen Xvfb stalls the racing simulation, so a long pause visibly
lowers the affected cases' movement floors — such cases come back as floor failures and must be
re-run (triage decides, not the sweep's verdicts).

### Resource limits: check them before creating or running heavy tools

Anything that forks or threads heavily — builds, release chains, N-way parallel smokes, sweeps,
thread pools — must be launched **after** a limit check: `scripts/check_limits.sh` prints every
ceiling with current usage and exits 1 when a hard ceiling has <10% headroom (seconds, all
`--mode`s identical).

- **The binding limit on this host is `ulimit -u` (RLIMIT_NPROC): soft 500 / hard 1000 for the
  entire harness chain** (`opencode` → `opencode-pty` → `bash` → every tool; read it from
  `/proc/self/limits`), and **Linux counts THREADS against it** — one `rfpc.exe` carries ~49
  threads, the pty ~24, so three concurrent Wine cases plus a small thread pool crosses 500 while
  no single process looks big (measured: 424/500 with one sweep running). Count your usage from
  `/proc/<pid>/status` (`Threads:` summed over your PIDs) — **`ps -u $USER -eLf` can return the
  whole system's count and mislead you** (it did, once, in this session).
- The rest of the checklist: `ulimit -n` (NOFILE), `kernel.threads-max`/`pid_max`, the cgroup's
  `pids.max`, `MemAvailable` (not `free`'s `free`), and load vs `nproc` (a saturated host
  additionally fails the smoke movement floors — check `uptime` before believing a run).
- **The incident this was written for (2026-12-13):** mid-sweep under load 22, three tools died
  with the same EAGAIN signature — `check_docs.py`: `RuntimeError: can't start new thread`;
  `check_tracked_assets`: `fork: retry: Resource temporarily unavailable`; the harness itself:
  `failed to spawn terminal ... Resource temporarily unavailable`. All three were NPROC
  exhaustion, not code bugs. **Symptom → run the limit check first**, then reduce `--jobs` or
  wait — do not retry the same launch blindly, and do not keep polling a job that cannot spawn.
- **Probed directly, not assumed (2026-12-13):** a single-threaded program that spawns threads
  until failure hit `pthread_create` EAGAIN after **58–60 new threads — i.e. at the user's total
  of 500 — and its immediate `fork()` failed at the same point** (source
  `evidence/nproc_probe.c`, output in `evidence/resource_limits_check.txt`). Two conclusions
  from one run: the accounting is the
  **user's total concurrent threads** (the probe owned 1 task and still died at its 61st; only
  ~54 *processes* were running for this user), so the ceiling is concurrent, never cumulative —
  batching is the right discipline, but batch against a unit's **thread** cost (a racing wine
  case ≈50–100 tasks), not its process count; and a `fork` failure and a thread-spawn failure
  come off the **same wall**, which is exactly why the incident showed both signatures at once.
- **`--jobs` is parallelism, not batching** — N cases × ~100 tasks run *simultaneously* and
  consume the ceiling directly. Size it, never guess it: `check_limits.sh` prints
  `safe --jobs = (NPROC − reserve 150) ÷ cost 100 per racing case` (measured: `--jobs 3` =
  446/500 tasks). The only true batch is `--jobs 1` (the gate protocol); waves of N are batching
  only when N comes from that budget. The limits come from `/etc/security/limits.conf`
  (`@agent … nproc`, **raised by the user from 500/1000 to 1024/2048 on 2026-12-13**) — but
  `pam_limits` applies them at the *next login session*, so a session started before the edit
  keeps the old numbers until it restarts; that gap was not theoretical (mid-attempt-2 the sweep
  hit **485/500** and the harness itself failed to spawn, so the run was stopped and relaunched).
  The mitigation needs no root and is now built in: **both smoke scripts raise soft → hard at
  startup** (`ulimit -u "$(ulimit -H -u)"`), giving a pre-edit session the old hard (1000, i.e.
  safe `--jobs` 8) and a post-edit session the new one (2048).
- **Never edit a script that is currently executing** — bash reads a running script
  incrementally, so an in-place edit can corrupt the job mid-run (the roster sweep made
  `smoke_gtr2_wine.sh` untouchable for its whole duration; schedule such edits for after the
  completion notification).

7. **`ulimit -u` counts THREADS, not process names, and a snapshot proves nothing about
   the past.** RLIMIT_NPROC is checked against every thread of the uid (that is what
   `top`'s "Tasks" shows); `pgrep | wc -l` counts process names and is the wrong unit.
   Measure the real number by summing `Threads:` over `/proc/<pid>/status` for your uid —
   and measure it *in the window you are diagnosing*, not after the incident: the
   2026-12-15 server death was dismissed with a quiet post-crash count of "7" when the
   true resting count was 475/1024 and the crash-window stack (sweep + build + smoke)
   plausibly neared the cap. Silent death with no logged error during a fork-heavy
   window is the signature (evidence: `evidence/crash_postmortem_20261215.txt`). Heavy
   commands prefix `ulimit -u 2048 || true` (soft may be raised to hard without root).

## 14. Hardcoded Paths Never Enter a Tracked File

**Rule:** never write a machine-absolute path (`/home/<name>/…`, `C:\…`, a host name inside a path)
into any file that will be committed. Use, in this order:

1. **Repo-relative** paths for anything inside the repository (`game/`, `scripts/`, `evidence/…`).
2. **`${TMPDIR:-/tmp}/xxx` for machine-local scratch and temporary paths** (the standard `TMPDIR`,
   empty or unset → `/tmp`; the state root is `${TMPDIR:-/tmp}/open-gtr2`, derived through
   `scripts/lib_scratch.sh`) — the form every game-copy, Wine-prefix and evidence reference has
   used since 2026-12-15. It names no account and no home, so it stays true for every reader.
3. **`$HOME/xxx` — the preferred form for anything under this user's home** (never
   `/home/<name>/xxx`; R10's convention — even a scrubbed placeholder gives way to `$HOME`), so the
   text is true for every reader without naming an account.
4. **Placeholders** for *other* machines' and accounts' homes (`<host>/<account>` — never `$HOME`,
   which would be false there); `/home/agentshare` stays the documented exception (AGENTS'
   known-local-exceptions line).

Absolute paths belong where they cannot leak: the **environment** (env vars, `--root` arguments at
runtime) and the **evidence directory** (`${TMPDIR:-/tmp}/open-gtr2/evidence/`, which is never committed).
Tool *output* often contains absolute paths — keep that output in the evidence directory, not in the
repository.

**Why this is a rule and not a preference (two scrubs):** hardcoded path names end up in git history
permanently, and removing them means rewriting every commit. R10 (2026-12-12) scrubbed the first
account name out of all history; a second `git filter-repo` pass was needed on 2026-12-14 because a
committed test artifact (the quoting-bug incident, §13) and two older scripts/docs had re-introduced
machine paths that R10 never targeted. Each scrub changes **every commit hash** from the first
affected commit onward, invalidating every hash cited in missions, evidence and archives. Prevention
(one relative path) costs nothing; the cure costs a history rewrite. A fourth pass the same day
normalized the remaining own-home placeholders to **`$HOME/…`** — the preference is now the rule.


Your goal is not to maximize uninterrupted execution, completed tasks, code changes, experiments, or token expenditure.

**Your goal is to maximize verified, meaningful progress toward the project's objectives.**
