# Multi-Agent Cooperation Protocol (Open-GTR2)

_Status: **binding** for concurrent agent sessions in this checkout. v7, 2026-12-20. Owner: the user. Live state: [`agent-board.json`](agent-board.json), updated through [`macp_board.py`](../macp_board.py)._

**Read this at the start of every session, before any task.** Several AI agent sessions (and the human user) may work in this project at the same time, in the same checkout, with separate chats and no visibility into each other's context. This file is the durable shared memory for that: what each role may do, how to claim work, what must not run twice, how to commit, resolve conflicts and hand off. `AGENTS.md` stays the summary; this file is the binding detail.

## 0. Scope and authority

This protocol governs **cooperation mechanics only**. It never weakens, and is always subordinate to:

1. The user's current prompt.
2. `AGENTS.md` (binding rules: clean-room, read-only installs, scratch limits, git/push policy, path hygiene) and [`docs/MISSION.md`](MISSION.md) (mission, six gates, stage rules: no push / tag / `VERSION` change / `--mode full` without explicit authorization).
3. [`docs/AGENT_EXECUTION_DISCIPLINE.md`](AGENT_EXECUTION_DISCIPLINE.md) (how to work: evidence, waiting by ending the turn, resource limits, living plans).
4. This protocol (hats, board, claims, locks, shared-tree commits, conflicts, handoff).
5. [`WISDOM.md`](../WISDOM.md) (judgment, preferences, aspirations).

A conflict with 1–3 is resolved in their favour and noted on the board. Nothing here grants a new authorization: push, full test tiers, deletions, tags and version bumps keep their own gates.

MACP state is cooperative coordination, not access control. The caller chooses
the helper's `actor` session ID, and role records live in the repository; the
helper cannot authenticate the caller, enforce filesystem permissions, or
prevent a participant with repository write access from bypassing it. Never
rely on MACP claims, roles, locks, or reviews to protect secrets or enforce
security boundaries.

### Project map

| Need | This project |
|---|---|
| Live board pointer | [`docs/agent-board.md`](agent-board.md) |
| Live structured state | [`docs/agent-board.json`](agent-board.json), updated with `python3 macp_board.py` |
| Planner guidance | [`docs/planner-guidance/README.md`](planner-guidance/README.md) |
| Mission / plan / queue | [`docs/MISSION.md`](MISSION.md) |
| Execution mechanics | [`docs/AGENT_EXECUTION_DISCIPLINE.md`](AGENT_EXECUTION_DISCIPLINE.md) |
| Knowledge index | [`knowledge/INDEX.md`](../knowledge/INDEX.md) |
| Scratch root | `${TMPDIR:-/tmp}/open-gtr2` through `scripts/lib_scratch.sh`: shared 64 GB mount, soft 32 GiB / hard 64 GiB, entries older than 10 days reaped |
| Evidence convention | `${TMPDIR:-/tmp}/open-gtr2/evidence/<task>_*.log`; durable mirror `$HOME/open-gtr2-backups/evidence-*` via `scripts/sync_evidence_backup.sh` |
| Test tiers | `./scripts/sanity.sh --mode quick\|normal\|full`, `./scripts/ci_preflight.sh --mode quick\|normal\|full`, the smoke scripts |
| Doc checks | `python3 scripts/check_docs.py --mode quick\|normal\|full`, `scripts/check_tracked_assets.sh` |
| Push gate | `.githooks/pre-push` refuses unless `OPENGTR2_PUSH_OK=1`, set only after a fresh explicit push prompt |
| Session launch | Deployment-specific; use separate sessions where available. No repo-level launcher exists. |

### Hot files (single writer at a time; claim before editing, except helper-managed board state)

**Mission and agent instructions** — edit with the smallest possible hunk, never rewrite with `write`:
`docs/MISSION.md`, `AGENTS.md`, `WISDOM.md`, `docs/multi-agent-protocol.md`, `docs/agent-board.md`, `docs/planner-guidance/README.md`.

`docs/agent-board.json` is helper-managed shared state, not a claimable work
file. Never include it in `claim`/`release`; update it only through
`macp_board.py`, which serializes and commits board changes under the shared
primary-worktree lock.

**Indexes, status and changelogs** — keep both entries on conflict; preserve newest-first order where the file already uses it:
`knowledge/INDEX.md`, `knowledge/SUMMARY.md`, `knowledge/SOURCES.md`, `knowledge/CHANGELOG.md`, `CHANGES.md`, `README.md`, `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`, `docs/PLAN.md`, `docs/ROADMAP.md`.

**Generated, counted or manifest data** — never hand-copy numbers; regenerate or cite a dated report:
stocklist output (`tools/stocklist.py`, `game/stocklist_names.c`), physics headers (`tools/gen_physrp.py`), `dist/*.zip` + checksums + `BUILD_INFO`, the knowledge-index size figures (`check_docs` soft limits).

**Shared machinery**:
`scripts/*.sh`, `tools/*`, `.githooks/*`, `.github/workflows/*`, `cmake/*`, `platforms/*`.

**Frozen by policy**:
`VERSION` (shelved by user decision), `LICENSE` / `NOTICE` / `THIRD_PARTY_NOTICES.md` (changes need the user), game assets and installs (never committed).

## 1. Roles are hats, not identities

No session "is" a role; each turn wears one hat. Declare it before working, on the board and in the first response:

```
Role: <role>. Task: <card/review request>. Files I intend to touch: <paths>. Budget/tests: <tier, jobs, runtime attempts>.
```

| Hat | Owns | May edit | Must not |
|---|---|---|---|
| **Reviewer / Planner** | Audits, evidence checks, plans, priorities | Plan/review docs, `docs/MISSION.md` plan hunks, indexes, own session notes and guidance | Implement features, run jobs "to fix", touch another role's WIP, push |
| **Worker / Executor** | Implementation, tests for its changes, runs, status/changelog updates for its work | Code, tests, build files, `docs/MISSION.md` task status, `CHANGES.md` | Rewrite reviewer plans (respond on the board or in cards), revert others' WIP, take held locks |
| **Verifier** | Independent re-runs, audits, re-measurement | Own session notes and verification reports; fixes only after explicitly switching to Worker | Verify its own implementation as "independent" |
| **Integrator** | Merge/conflict resolution, manifest sync, release preparation, push *only* under a fresh explicit user prompt | Conflict-resolution commits, `dist/` manifests, the board | Merge or push without the prompt that authorizes it |
| **Specialist / Explorer** | Bounded research, probes, RE | Scratch scripts, knowledge topics, evidence notes | Implementation commits under this hat |

Rules: one hat at a time; the user assigns roles and arbitrates. If a prompt names no role, an implementation prompt defaults to **Worker**, an audit/plan prompt to **Reviewer**. Every prompt is classified by its implied role before acting (§2).

## 2. Prompt classification and hat switching

Classify the **whole** prompt by what it asks for:

| Prompt asks for | Hat |
|---|---|
| Audit, review, plan, assess, status, set up process/docs | Reviewer / Planner |
| Implement, fix, convert, build, regenerate, update code or docs | Worker / Executor |
| Verify, re-measure, confirm independently | Verifier |
| Merge, resolve, release, push | Integrator |
| Probe, investigate feasibility, explore | Specialist / Explorer |
| Pure explanation, summary or question | **No switch** — answer in the current hat; do not churn hats |

Switch procedure, in order:

1. Announce on the first line: `Hat switch: <old> → <new> (<reason>).`
2. Close out the old hat: commit already-verified coherent work; park genuinely in-flight work dirty with exact files, progress, next step and `HANDED OFF (unverified)` (never `DONE`); release or re-claim locks; close the old board section and open a new one with `Prompt classification:` and `Previous hat:`.
3. Declare new claims after checking `git status` and the board. A switch never revokes another agent's live claim; overlap is flagged or adopted only through the board adoption path (§6).
4. Reset independence accounting: Reviewer→Worker implementing its own recommendation hands verification to another agent; Worker→Reviewer reviewing its own commits is self-review and is labelled as reduced independence. Commit prefixes always reflect the hat worn when the change was made.
5. Work only under the new hat; findings for other roles are recorded, not silently acted on.

Mixed prompts: sequence the hats in the implied order, close/open at each boundary, and fix only what was asked — other findings become recommendations, not scope creep. Ambiguous prompt with materially different rights: adopt the most conservative hat that satisfies it (read-only Reviewer/Verifier/Specialist), state the assumption in one line, let the user correct it; ask one short question only if even that cannot proceed. A switch never expands standing authorizations (fresh push prompt, full test tier, deletion approval).

## 3. Sole-agent mode

An agent that finds no other active agent must not idle waiting for a planner. Use the board's active-session list: any other session with `closed: null` counts as open, even if it has no file claims. Declare sole-agent mode in its session notes through the helper only when no other session is open:

`Sole-agent mode: ACTIVE from <YYYY-MM-DD HH:MM:SS ±HHMM> (no other open session observed)`

An old open session does not expire automatically. If it appears abandoned,
request that its owner or the user close/reconcile it; age or missing claims
alone do not establish that no agent is active.

Then loop: **Planner phase** (select the single highest-value next task from `docs/MISSION.md` with explicit done-when, budget and files; record it in a session/unit; do not manufacture new plan docs) → announce the switch → **Worker phase** (one coherent change, warranted test tier, docs/changelog updates, `[worker]` commit) → labelled self-verification ("self-verified; sole agent; independence limited") → **planner re-audit** and next selection.

Stop only when the objective is met or every remaining item is genuinely user-gated (fresh push prompt, explicit full-tier prompt, missing corpus, deletion approval) and report that short list. Re-check `git status` and the board at every switch: if another session opens, or another agent's fresh claim, commits or dirty WIP appear, exit sole-agent mode immediately, close the session through the helper, yield claims and resume single-hat discipline. A direct prompted task collapses the planner phase to a one-line board selection; never bounce an implementation prompt back as "awaiting planner".

Anti-patterns: waiting for another agent; endless planning without execution; executing without a selection; claiming independent verification; continuing in sole mode after another claim appears; assigning yourself an unbounded task with no done-when or budget.

## 4. Session start checklist

1. Read `AGENTS.md`, this protocol, [`docs/agent-board.md`](agent-board.md), `docs/MISSION.md` (header + current queue), applicable Planner guidance, and `knowledge/INDEX.md` for project facts.
2. Run `git status --short -uall`, `git log --oneline -5`, and `git rev-list --count origin/main..HEAD`. Note unpushed commits; never push without a fresh prompt.
3. Run `python3 macp_board.py status` and inspect active sessions, claims, units, handoffs, locks, reservations, and active guidance. Check whether intended files/resources are claimed.
4. If no other session is open, declare sole-agent mode (§3). An open session without claims is still an open session.
5. Open a session and claim editable files/resources through `python3 macp_board.py update ... --apply` before editing. Do not claim `docs/agent-board.json`; use the helper for every structured board update and never edit the JSON directly.

## 5. Structured board and Planner guidance

The live coordination state is `docs/agent-board.json`. `docs/agent-board.md` is a stable pointer; the prior append-mostly Markdown board is retained as a dated archive. The schema and lifecycle are enforced by `macp_board.py`; the JSON shape alone does not replace these rules.

- Read with `python3 macp_board.py status`, `summary`, `pending`, or `doctor`.
- Make changes with `python3 macp_board.py update <session-id> <revision> '<JSON actions>' --apply`. Omit `--apply` to preview. Updates validate a single revision and commit only the board file under the shared primary-worktree lock.
- Do not claim or directly edit `docs/agent-board.json`. The helper owns its writes and serializes them with the shared primary-worktree lock; claim the files and other resources the task changes.
- Add or adjust scenario accounting with the helper's `budget` action; only a Planner/Reviewer may set the limit and must cite its source. A board budget records an already-authorized ceiling; it never authorizes a test, runtime attempt, or resource spend by itself. Reserve/launch/finish/cancel actions account against that ceiling.
- Open one session per role/turn. Declare role, task, claimed paths, budget, test/runtime plan, and previous hat in session notes. Update claims, units, locks, handoffs, reservations, and outcomes through the helper. Close the session and release claims when done.
- The board is durable and revision-bound. Never hand-edit it, copy source-project state into it, or infer completion from a commit, silence, or elapsed time.
- The helper reads the guidance index at the same committed primary snapshot as the JSON board. Draft guidance is not active. Guidance is advertised only after the complete file, metadata, index row, links, evidence, and knowledge-index entry are committed together.

### 5.1 Work units and completion-gated review

Work units are separate from guidance and bump exchanges. A Worker creates a unit for the task scope; statuses are `in_progress`, `blocked`, `parked`, `handed_off`, and `complete`.

- Use one unit per coherent deliverable, with scope, commits, evidence, and blockers recorded in the board. A unit marked `complete` has a revision-bound verification record and must cite a fresh commit and evidence.
- A Planner/Reviewer records a verdict (`accepted`, `changes_requested`, or `rejected`) against the completed unit and its verified commit. Review only units whose files are committed and clean. Do not issue corrective review for a unit still in progress or blocked.
- Independence is about reviewer context, not distinct session IDs. Per `docs/AGENT_EXECUTION_DISCIPLINE.md` §9, a separate agent or a session with fresh context can provide independent review. Reusing the implementer's context in another session is self-review; label its limited independence in the evidence and do not describe it as independent verification. The helper checks only the submitted session IDs and roles; it cannot authenticate the reviewer or establish fresh context.
- Reopening a reviewed unit starts another verification cycle; preserve the earlier verification/review history.
- Idleness is not completion. A blocked unit remains blocked until evidence supports reopening or handoff.

### 5.2 Versioned forward guidance

`docs/planner-guidance/README.md` is the discovery index. Each guidance file has a globally increasing `GNNN` ID, status, published/updated timestamps, author, scope, source commit, evidence base, and supersession links. The index and guidance file change atomically.

- `ACTIVE` means applicable forward guidance; `CONSUMED`, `SUPERSEDED`, and `WITHDRAWN` preserve history.
- A Worker reads applicable active guidance at each work turn or unit boundary and records `ACK`, `APPLIED`, or `DEVIATION` with evidence in that Worker's own session notes or unit evidence. The Worker retains independent judgment and follows higher-priority instructions and newer evidence.
- Planner strategy/forward guidance is distinct from a formal review of a completed work unit. Do not publish guidance as a proxy for reviewing WIP.
- Publish no duplicate prompt for unchanged state. At most one active guidance item should cover a mission focus unless scopes are explicitly disjoint.

### 5.3 Worker–Planner bump loop

A bump exchange helps a blocked Worker make progress; it is not a work-unit completion or review cycle.

1. A blocked Worker commits a concise blocker report with the exact failed path, evidence, attempts, constraints, and the smallest decision or diagnostic needed. Update the unit to `blocked` when applicable and add a board note linking the blocker report commit/path.
2. The Planner checks for meaningful new evidence or progress. If there is none and the Worker could benefit from direction, the Planner commits a responsive, bounded bump plan. It must address the reported blocker or identify a changed diagnostic, state done-when/budget/files, and use versioned Planner guidance when it gives forward instructions. The board note links the report and response.
3. The other role reviews the response and records a substantive reply: the Worker acknowledges/applies it or deviates with evidence; the Planner reviews that response and updates/supersedes guidance as warranted. Keep every exchange in committed notes/files.
4. Do not repeat a bump on unchanged state, silently assign work, or mark a unit complete because the bump exchange finished. Unit completion and independent review remain governed by §5.1.

No agent edits or commits another agent's unclaimed work. A board claim coordinates access; a dirty-tree check remains mandatory.

## 6. File claims, dirty WIP, worktrees

One writer per editable file at a time: claim before editing, release by commit + board update. The helper-managed board JSON is excluded from file claims. Claims are advisory; the dirty-tree check is the real signal — always `git status -uall` here (untracked files are hidden by default in this environment).

- Hot files are listed in §0. Changelogs keep both entries newest-first on conflict; status docs get the smallest hunk (never a full rewrite); counts are never copied between docs (re-measure or cite a dated report; the integrator re-measures at merge).
- **A dirty file you did not create:** work elsewhere first. A missing or released claim does not transfer ownership. Leave it untouched unless the owner explicitly hands it off or the user directs reassignment. After that authorization, record the exact diff and reason, claim the path through the helper, and own finishing or reverting it. Never silently overwrite or commit another agent's unclaimed work.
- **Worktree mode** is preferred with ≥3 agents or parallel work on the same subsystem: `git worktree add ../project-<role> -b <role>/<task>` (same directory depth, so `../Open-rFactor` and `../isimotor` still resolve), one branch per role/task, integrator merges after the warranted tests, branch deleted after merge. The scratch root and the locks are shared across worktrees.

## 7. Committing in a shared tree

- Path-scoped staging only: `git add -- <your paths>`, then inspect `git diff --cached --stat`. Never `git add -A` / `git add .` while others' changes exist.
- When the index may hold another agent's staged entries, commit with `git commit --only -- <your paths>` (it commits your paths' worktree content and leaves the rest of the index alone) and still check `git diff --cached --stat` immediately before any plain `git commit`.
- One coherent change per commit, message prefixed by the hat for log scanning: `[worker]`, `[reviewer]`, `[verifier]`, `[integrator]`, `[planner]`, `[specialist]`.
- Non-trivial body: task card, tests run (tier, counts, duration, failures, skips), evidence/report paths.
- End every turn with your own verified changes committed. Others' dirty WIP may remain — say so explicitly.
- **Forbidden without explicit user instruction:** `git reset --hard`, `git checkout -- <file>` on others' edits, `git stash` of a shared tree, amending/rewording another's commit, force-push, history rewrites.
- If HEAD moved while you worked: `git log -3` and `git diff HEAD -- <your files>`. Untouched files → commit on top. Same files → conflict procedure (§8). Never rebase shared `main` mid-task.

## 8. Conflict resolution

Types: dirty-tree collision, textual merge conflict, semantic conflict (each side passes alone), generated-count/manifest conflict, resource conflict, claim conflict.

1. **Stop and snapshot:** `git status`, both sides' hashes, the exact conflicting hunks. Never wholesale "ours/theirs".
2. **Attribute each hunk:** commit/blame/diff, backing evidence (tests, reports, timestamps), board entries.
3. **Resolve semantically with a role split:** Integrator owns the merge; Worker validates code-logic hunks; Reviewer/Verifier validates that no evidence, count or negative result was dropped. A single-agent Integrator still gets the other role's check where one is available.
4. **Canonical resolutions:** code → merge compatible behaviour, prefer the stronger current evidence (fresh tests > older report > assertion), record the discarded alternative and why. Docs/counts → re-measure; never average or copy stale numbers; keep both dated evidence entries; newest status wins while older text stays as history. Changelogs → both entries, newest-first. Generated files/manifests → regenerate from sources, never hand-merge. Mission plan → smallest hunk, older evidence preserved. Board → both sections stay; never merge another's section into yours.
5. **Re-verify the merged whole** end-to-end, not just the conflict markers: targeted tests, then the warranted tier (quick minimum; normal for shared/risky code), plus doc checks when docs moved. Pre-merge passes on each side prove nothing about the merge.
6. **Commit the resolution separately:** `[integrator] Merge <hashA> (<role>) + <hashB> (<role>): <what conflicted, how decided, tests>`.
7. **Escalate** via board + final message with the exact hunks when intent is unknowable, evidence contradicts both sides with no discriminator, or the resolution would delete another agent's verified work. Guessing loses evidence.

## 9. Shared-resource locks

Claim locks with the board helper before launching work; release with an outcome note. Stale age is a prompt to inspect, never automatic release. The current lock names are:

| Lock | Guards | Rules in this project |
|---|---|---|
| `TEST` | Full test tier or smoke sweep | One at a time project-wide. GTR2 gate remains `--mode normal --timeout 150 --jobs 1`. Cheap targeted checks may share the host only when no runtime lock is held. `TEST` and runtime locks are mutually exclusive. |
| `RUNTIME_SLOT_<slot>` | Wine game runs, original reference runs, or multiplayer instances on either engine | Slot keys are globally unique across agents and target engines. Each live slot names its engine, X display, and Wine prefix in session notes. Total `--jobs` remains a project-wide cap, not a per-agent allowance. |
| `CONVERSION` | Stocklist/physics regeneration, HAT dumps, extraction, conversion | One writer; project-wide job budget. |
| `RELEASE_DIST` | Release/package/verify and `dist/` manifests | Integrator only; `dist/` is single-writer. |
| `EVIDENCE_MIRROR` | `scripts/sync_evidence_backup.sh` and its destination | One writer; refresh by the script, never hand-edit the mirror. |
| `ARCHIVE` | Shared archive/index mutation | One writer when such a shared archive is being changed. |

Scratch is governed by `AGENTS.md` and `scripts/check_limits.sh`, not an exclusive lock: use random per-run directories under `${TMPDIR:-/tmp}/open-gtr2`, respect 32/64 GiB limits, and clean only your own stale files. The helper supports multiple explicitly named Wine slots; it prevents `TEST` from overlapping any runtime lock. The helper does not allocate the project-wide `--jobs` budget: record the allocation in the session and obey the host-wide cap. A scenario may have one active attempt reservation, while distinct scenarios may reserve attempts concurrently; reservations account against their scenario ceiling and do not allocate host-wide runtime capacity.

Scenario attempt budgets are entered and adjusted through the Planner/Reviewer-only `budget` helper operation, with a source citation in the budget record. The operation rejects a limit below already used or reserved attempts. The `budgets` and `reservations` tables are an audit ledger; they never authorize a test, runtime launch, or resource spend. Mission/user authorization and pre-registration rules remain controlling.

A lock with no board update for **>2 hours** and no corresponding process (`pgrep -u $UID`, exact names only) may be declared stale by another agent with a dated board note and evidence. Age alone never releases it.

## 10. Handoffs

- **Planner → Worker:** commit a complete, evidence-graded forward plan/guidance and link it from the board. Worker executes with independent judgment; assumptions refuted by evidence return to the plan/board as a documented deviation.
- **Worker → Planner:** commit code/evidence/status and a board note asking for specific review. Mark a unit `complete` only when its required evidence is committed; Planner reviews that unit and commit independently (§5.1).
- **Blocked Worker → Planner:** commit a blocker report and mark the unit blocked; the Planner may publish a responsive bump plan under §5.3. The Worker reviews and responds. This exchange does not complete or review the unit.
- **Anyone → User:** blockers, role disputes, unknowable merge intent, push/full-tier/deletion approvals, phrased with the exact decision needed (hunks, hashes, options).
- **Session end:** close the session through the helper with landed hashes, dirty files and owner, released locks, and the next suggested step.

## 11. Push protocol (multi-agent appendix)

Only the **Integrator** hat pushes, and only after a **new, fresh, explicit** push instruction in the current prompt (`.githooks/pre-push` enforces this via `OPENGTR2_PUSH_OK=1`).

1. Confirm the range matches the authorized prompt: `git rev-list --count origin/main..HEAD` and `git log --oneline origin/main..HEAD`.
2. Confirm the working tree state and that no other agent has WIP on the pushed files.
3. Run the project's pre-push check (or cite the latest green `ci_preflight.sh` at exactly this HEAD; never assume it).
4. `OPENGTR2_PUSH_OK=1 git push`, then report check result, commits pushed (state `0` explicitly if up to date), ref range, remote/branch.
5. Any new commit by either agent **consumes** the approval; later fixes, scrubs, rewrites or commits need a new prompt. No commits between the final check and the push. Never reuse an earlier approval.

## 12. Anti-patterns (forbidden)

No editing/committing/reverting another agent's dirty files "to clean the tree"; no `git add -A` in a shared tree; no wholesale ours/theirs; no copying counts instead of measuring; no concurrent use of the same exclusive resource, overlap of `TEST` with runtime, or exceeding the project-wide job cap; distinct runtime slots may run concurrently only when their locks and the shared job cap permit it; no idling in sole mode and no endless planning without execution; no unilateral continuation in sole mode after another claim/WIP appears; no reviewing or "fixing" an incomplete unit; no marking a unit complete while intending to reopen it (or to farm a review); no treating worker idleness as completion; no invented or future timestamps; no silently switching hats, implementing and self-approving, or treating a stale plan paragraph as permission to ignore newer evidence; no advertising incomplete guidance; no repeating a bump without changed evidence; no treating a bump response as formal unit review; no pushing on an approval already consumed by another agent's commit; no leaving verified work uncommitted because the tree is dirty with others' changes (path-scope instead); no committing others' changes as your own.

## 13. Evidence, truth and change discipline

Record verified reality, and label experimental / partial / unsupported / planned distinctly. Never equate format decoding, unit tests, archive generation or an isolated runtime load with broad acceptance. Commit and landing wording must match evidence exactly: disclose known flaky failures with their isolated rerun and baseline status instead of calling a run "clean"; file load-sensitive timing thresholds as test-design fixes, not regressions. Pre-register success/completion criteria for expensive or budgeted attempts (roster sweeps, differential measurements) before spending the last attempt, including observable markers and fallback readings, and distinguish entry-level observations from the actual completion claim. State the measured basis for thresholds. Record negative results and dead ends in the knowledge topics so they are not repeated. Update only impacted indexes, changelogs, and manifests; run `python3 scripts/check_docs.py --mode quick` after documentation changes (normal when docs moved broadly).

## 14. Planner–Worker coordination and automation

The Planner–Worker loop may use two live sessions or bounded scheduled prompts. It must never target one session with both roles or create work on unchanged state. Session and schedule-management capabilities vary by deployment; inspect the tools actually exposed for the current session and do not assume a namespace or a create/update capability from an earlier environment. If automation management is unavailable, coordinate with live sessions and record the limitation instead of promising a schedule change.

- **Planner progress check:** inspect committed board changes, unit status, worker evidence, and the per-unit review baseline. Review only newly complete units. Separately, if a Worker is blocked or lacks meaningful progress and could benefit from help, use the bump loop (§5.3). No new progress and no open need means no post and no commit.
- **Worker guidance check:** read the guidance index and applicable active guidance. Record ACK, APPLIED, or evidence-based DEVIATION in the Worker session/unit. No new guidance means no action.
- Forward guidance is complete and versioned before publication. A response to guidance does not make a unit complete; a review does not substitute for forward strategy.
- Automation is deployment-specific and not tracked in Git. Inspect existing schedules before creating or changing one; use one timer per responsibility, avoid duplicate checks, pause inactive sessions, and delete the loop when its task ends. Scheduled prompts obey all board locks, scratch limits, job budgets, and authorization gates.

## 15. Maintenance

Review this protocol at each milestone or when the repo layout changes. Update the hot-file list and lock table as the project evolves. Promote durable cooperation lessons into `WISDOM.md`; keep one-off incidents on the board instead. Closed sessions, completed units, handoffs, and guidance remain durable in the JSON board/history and committed guidance files unless the user asks to prune. The prior Markdown board is retained as an archive.

## Appendix A — Session and unit templates

Open and claim through the helper. Example action batch:

```json
[
  {"op":"open","role":"worker","task":"bounded task"},
  {"op":"claim","paths":["src/file.c","docs/report.md"]},
  {"op":"start","scope":"one coherent deliverable"},
  {"op":"note","text":"Budget: quick targeted check; runtime lock: none; done-when: ..."}
]
```

The session ID is the helper's actor argument. Use the current board revision from `python3 macp_board.py status`; preview updates first, then apply. Work-unit evidence records commit hashes, verification evidence, blockers, and independent review.

Example scenario accounting action: `{"op":"budget","scenario":"AO2-point-query","limit":1,"source":"Mission card AO2, user-approved attempt ceiling"}`. This records a ceiling and does not grant authorization to launch.

## Appendix B — Planner review and bump records

A Planner review identifies the completed unit, reviewed commit, verdict, evidence, and any follow-up. A bump report/plan is a separately committed document linked from session notes; it identifies the blocker, changed diagnostic, bounded next action, and response. Neither record changes the other lifecycle's status.

## Appendix C — Commit message shapes

- `[worker] <task>: <what changed>`
- `[reviewer] <plan/review>: <decision>`
- `[planner] Guidance #<N>: <short directive>`
- `[verifier] <claim>: <re-measured result>`
- `[integrator] Merge <hashA> (<role>) + <hashB> (<role>): <conflict, decision, tests>`

## Appendix D — The ten-second version

1. Classify the prompt → declare the hat.
2. `git status`, recent log, unpushed count, board.
3. Open a session and claim files/resources with `python3 macp_board.py` before touching anything.
4. One writer per file; never run a shared resource twice at once.
5. Path-scoped commits with a hat prefix; leave others' WIP alone.
6. Push only with a fresh explicit prompt.
7. Close the session through the helper: hashes, dirty files and owner, locks released.
