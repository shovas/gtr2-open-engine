# Multi-Agent Cooperation Protocol (Open-GTR2)

_Status: **binding** for concurrent agent sessions in this checkout. v1, 2026-12-16. Owner: the user. Live register: [`agent-board.md`](agent-board.md)._

**Read this at the start of every session, before any task.** Several AI agent sessions (and the human user) may work in this project at the same time, in the same checkout, with separate chats and no visibility into each other's context. This file is the durable shared memory for that: what each role may do, how to claim work, what must not run twice, how to commit, resolve conflicts and hand off. `AGENTS.md` stays the summary; this file is the binding detail.

## 0. Scope and authority

This protocol governs **cooperation mechanics only**. It never weakens, and is always subordinate to:

1. The user's current prompt.
2. `AGENTS.md` (binding rules: clean-room, read-only installs, scratch limits, git/push policy, path hygiene) and [`docs/MISSION.md`](MISSION.md) (mission, six gates, stage rules: no push / tag / `VERSION` change / `--mode full` without explicit authorization).
3. [`docs/AGENT_EXECUTION_DISCIPLINE.md`](AGENT_EXECUTION_DISCIPLINE.md) (how to work: evidence, waiting by ending the turn, resource limits, living plans).
4. This protocol (hats, board, claims, locks, shared-tree commits, conflicts, handoff).
5. [`WISDOM.md`](../WISDOM.md) (judgment, preferences, aspirations).

A conflict with 1–3 is resolved in their favour and noted on the board. Nothing here grants a new authorization: push, full test tiers, deletions, tags and version bumps keep their own gates.

### Project map

| Need | This project |
|---|---|
| Live register | [`docs/agent-board.md`](agent-board.md) |
| Mission / plan / queue | [`docs/MISSION.md`](MISSION.md) |
| Execution mechanics | [`docs/AGENT_EXECUTION_DISCIPLINE.md`](AGENT_EXECUTION_DISCIPLINE.md) |
| Knowledge index | [`knowledge/INDEX.md`](../knowledge/INDEX.md) |
| Scratch root | `${TMPDIR:-/tmp}/open-gtr2` through `scripts/lib_scratch.sh`: shared 64 GB mount, soft 32 GiB / hard 64 GiB, entries older than 10 days reaped |
| Evidence convention | `${TMPDIR:-/tmp}/open-gtr2/evidence/<task>_*.log`; durable mirror `$HOME/open-gtr2-backups/evidence-*` via `scripts/sync_evidence_backup.sh` |
| Test tiers | `./scripts/sanity.sh --mode quick\|normal\|full`, `./scripts/ci_preflight.sh --mode quick\|normal\|full`, the smoke scripts |
| Doc checks | `python3 scripts/check_docs.py --mode quick\|normal\|full`, `scripts/check_tracked_assets.sh` |
| Push gate | `.githooks/pre-push` refuses unless `OPENGTR2_PUSH_OK=1`, set only after a fresh explicit push prompt |
| Session launch | Separate OpenCode sessions in this checkout. This deployment exposes `automation.*` tools (see §14); no repo-level launcher exists |

### Hot files (single writer at a time; claim before editing)

**Mission and agent instructions** — edit with the smallest possible hunk, never rewrite with `write`:
`docs/MISSION.md`, `AGENTS.md`, `WISDOM.md`, `docs/multi-agent-protocol.md`, `docs/agent-board.md`.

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
| **Reviewer / Planner** | Audits, evidence checks, plans, priorities | Plan/review docs, `docs/MISSION.md` plan hunks, indexes, its board section | Implement features, run jobs "to fix", touch another role's WIP, push |
| **Worker / Executor** | Implementation, tests for its changes, runs, status/changelog updates for its work | Code, tests, build files, `docs/MISSION.md` task status, `CHANGES.md` | Rewrite reviewer plans (respond on the board or in cards), revert others' WIP, take held locks |
| **Verifier** | Independent re-runs, audits, re-measurement | Its board section and verification reports; fixes only after explicitly switching to Worker | Verify its own implementation as "independent" |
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

An agent that finds no other active agent must not idle waiting for a planner. Declare on the board:

`Sole-agent mode: ACTIVE from <YYYY-MM-DD HH:MM:SS ±HHMM> (no other ACTIVE claim observed)`

Then loop: **Planner phase** (select the single highest-value next task from `docs/MISSION.md` with explicit done-when, budget and files; one board entry; do not manufacture new plan docs) → announce the switch → **Worker phase** (one coherent change, warranted test tier, docs/changelog updates, `[worker]` commit) → labelled self-verification ("self-verified; sole agent; independence limited") → **planner re-audit** and next selection.

Stop only when the objective is met or every remaining item is genuinely user-gated (fresh push prompt, explicit full-tier prompt, missing corpus, deletion approval) and report that short list. Re-check `git status` and the board at every switch: if another agent's fresh claim, commits or dirty WIP appear, exit sole-agent mode immediately, close the sole-mode section, yield claimed files and resume single-hat discipline. A direct prompted task collapses the planner phase to a one-line board selection; never bounce an implementation prompt back as "awaiting planner".

Anti-patterns: waiting for another agent; endless planning without execution; executing without a selection; claiming independent verification; continuing in sole mode after another claim appears; assigning yourself an unbounded task with no done-when or budget.

## 4. Session start checklist

1. Read `AGENTS.md`, this protocol, the board, `docs/MISSION.md` (header + current queue), any reviewer plan addressed to you, and `knowledge/INDEX.md` when the task needs project facts.
2. Run `git status --short -uall` (this account's global git config sets `status.showUntrackedFiles=no`, so plain `git status` hides untracked WIP), `git log --oneline -5`, and `git rev-list --count origin/main..HEAD` (say whether commits are unpushed; never push without a fresh prompt).
3. Read the board's latest sections; check whether your intended files or task are claimed. If a worker is active, read its **work-unit table** (§5.1) too: only `DONE` units are reviewable.
4. If no other ACTIVE claim exists, declare sole-agent mode (§3).
5. Post your board section (§5) **before** working, then start.

## 5. The board (`docs/agent-board.md`)

Agents cannot see each other's chats, so durable files are the shared memory. The board is one deliberately **append-mostly** coordination file:

- One section per role-session: role, task, claimed files, scratch dir, locks held, started/ended timestamps (`YYYY-MM-DD HH:MM:SS ±HHMM`), status, budget/test/runtime summaries, latest integrated guidance.
- **Edit only your own section.** Another's is edited only to mark a stale claim, after checking `git status` and file mtimes, with a dated note.
- Update at claim, lock acquire/release, handoff and turn end. A 30-second accurate entry beats a stale elaborate one.
- **Timestamps are evidence.** Take them from the host clock (`date '+%Y-%m-%d %H:%M:%S %z'`) when you write. A malformed timestamp, one later than the host clock at write time, or one that contradicts the section's own order (an end before its start) is a board defect, not cosmetics: it breaks append ordering, the 30-minute nudge and the §9 stale-lock rule. The owner corrects its own entry with a dated `(corrected from …)` note.
- Board commits are path-scoped like any other and may be batched with the turn's main commit, but never include another agent's board edits.
- New sections are appended at the bottom; each starts with `Status:` so the last sections are the live state. The template is in Appendix A.
- **Committed is not finished.** A worker's intermediate commits stay `ACTIVE` units; the planner reviews only `DONE` units (§5.1). Idleness is never a completion signal.

### 5.1 Work units and unit-by-unit review (trial, 2026-12-16)

A worker may commit slices while still working. A commit alone does not make a unit reviewable, so multi-unit work is declared in units and the planner reviews them one completed unit at a time.

**Worker obligations**
- For any task larger than one coherent commit, list work units in your board section (table: id, scope/files, done-when, status, commit(s), reviewed-by). A single-commit task is one unit.
- Status vocabulary: `PLANNED` · `ACTIVE` (being worked; may have intermediate commits) · `DONE` (reviewable) · `BLOCKED (needs: …)` · `HANDED OFF (unverified)` · `REOPENED (reason)`.
- `DONE` means: coherent, tested at the declared tier, docs/changelog hunks in, files committed and clean. Never mark `DONE` if you intend to reopen immediately — stay `ACTIVE` and label slices `part N`.
- Update the table at unit start (flip the row to `ACTIVE` at its first commit, not just in prose), at every status change and when integrating planner guidance. Refresh your session header at turn end. The status is what the planner reads; idle time is not.
- Reopening a reviewed unit: set `REOPENED` with the reason; the earlier review stays as history.

**Planner obligations**
- Review only `DONE` (or `HANDED OFF`) units whose files are committed and clean at the reviewed commit. Never issue corrective guidance, verify, or edit files for a `PLANNED`/`ACTIVE`/`BLOCKED` unit.
- Read-only inspection of an open unit is allowed, but observations are labelled "provisional; unit not DONE" and kept out of guidance cards.
- Keep a **per-unit baseline** (last reviewed commit per unit), not one global hash; a new `DONE` commit for a unit is a new review target.
- Per check: read the unit table and reconcile it with `git log`. No unreviewed `DONE` unit → take no action and post nothing, even when new commits appeared (they belong to `ACTIVE` units) — but a commit attributable to a unit still marked `PLANNED`, or a session header older than its commits, is a board defect to flag in your next note. Otherwise append one dated Planner review section covering the completed unit(s), update the per-unit ledger and commit path-scoped.
- **Idleness is not completion.** After 30 min with no board/commit/file change the planner may append one neutral "status?" note (never a review, never an edit). Only the §9 stale rule (2 h, no process) lets another agent take a claim.
- Bypass unit status immediately for rules/safety violations (clean-room, secrets, read-only assets, path hygiene), a held lock with no process, or a hard-limit breach.
- **Invalid timestamps are reviewable even on an `ACTIVE` unit.** If a recorded time is malformed, in the future versus the host clock (tolerance ~5 min), later than the board file's mtime for the newest line, or self-contradictory, document guidance for the worker to correct its own entry. The planner never edits the worker's section, and the wrong value stays visible (append-mostly correction, not a silent rewrite).

**Finished means:** marked `DONE`/`HANDED OFF`, or the claim released/stale. Trial: keep for the next few units, then reassess whether it added value or ceremony; the user arbitrates changes.

## 6. File claims, dirty WIP, worktrees

One writer per file at a time: claim before editing, release by commit + board update. Claims are advisory; the dirty-tree check is the real signal — always `git status -uall` here (untracked files are hidden by default in this environment).

- Hot files are listed in §0. Changelogs keep both entries newest-first on conflict; status docs get the smallest hunk (never a full rewrite); counts are never copied between docs (re-measure or cite a dated report; the integrator re-measures at merge).
- **A dirty file you did not create:** work elsewhere first. If you must touch it, read the diff, classify it as another's WIP, then either leave it and escalate via board/user, or (owner's claim absent or released) **explicitly adopt it** on the board with a diff summary. Adoption means you own finishing or reverting it, with recorded reasons. Never silently overwrite.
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

## 9. Shared-resource locks (board-claimed, one holder project-wide)

| Lock | Guards | Rules in this project |
|---|---|---|
| `TEST LOCK <suite>` | A full test suite/tier or smoke sweep | One at a time project-wide; the holder posts the exact command and ETA. The GTR2 gate protocol stays one case at a time: `--mode normal --timeout 150 --jobs 1`. Others do read-only/doc work meanwhile. Cheap targeted checks may share the machine only while no runtime lock is held; when in doubt, take the lock. |
| `RUNTIME LOCK wine-gtr2` / `wine-rf1` | Game runs: smokes, roster sweeps, the original GTR2 reference, two-instance multiplayer | Since V6, concurrent runs are safe only with **one X display + one wine prefix per slot**: list `display:prefix` in the board entry; total `--jobs` is a project-wide cap, not per agent; never reuse another agent's live slot. |
| `CONVERSION LOCK` | Regeneration/conversion jobs: `tools/stocklist.py write`, `tools/gen_physrp.py` (non-check), HAT dumps, asset extraction, package builds | Single writer; the `--jobs` budget is project-wide. |
| `RELEASE LOCK dist/` | `make_release.sh`, `package_*_release.sh`, `verify_release_artifact.sh`, manifest/`BUILD_INFO` writes | Integrator only; `dist/` is single-writer; the integrator syncs manifests after a batch; no stale zips. |
| `EVIDENCE MIRROR` | `scripts/sync_evidence_backup.sh`, `$HOME/open-gtr2-backups` | Single writer at a time; the mirror is refreshed, never hand-edited. |
| `SCRATCH` (no lock) | `${TMPDIR:-/tmp}/open-gtr2` | Shared 64 GB mount: `scripts/check_limits.sh` before heavy writes; per-role subdirs with `mktemp` random names; soft 32 GiB → review and delete your own stale data, hard 64 GiB → stop immediately; never delete another agent's scratch without the 10-day policy grace and a board note. |

A lock with no board update for **>2 hours** and no corresponding process (`pgrep -u $UID`, exact names only) may be declared stale by another agent with a dated note and the evidence. A future or malformed timestamp never counts as freshness; it is reported for correction (§5.1).

## 10. Handoffs

- **Reviewer → Worker:** a dated plan doc + board entry. Plans are evidence-graded: the worker executes, but assumptions refuted by worker evidence go back into the living plan/board, not into silent deviation.
- **Worker → Reviewer:** commits + status updates + changelog, then a board note asking verification of specific claims (counts, runtimes, classifications). Mark the unit(s) `DONE` (§5.1) and name them in the note; the reviewer reviews the unit, not the whole session. The reviewer verifies by re-measurement, not by reading the worker's summary back.
- **Anyone → User:** blockers, role disputes, unknowable merge intent, push/full-tier/deletion approvals, phrased with the exact decision needed (hunks, hashes, options).
- **Session end:** close the board section with what landed (hashes), what remains dirty and whose it is, locks released, and the next suggested step.

## 11. Push protocol (multi-agent appendix)

Only the **Integrator** hat pushes, and only after a **new, fresh, explicit** push instruction in the current prompt (`.githooks/pre-push` enforces this via `OPENGTR2_PUSH_OK=1`).

1. Confirm the range matches the authorized prompt: `git rev-list --count origin/main..HEAD` and `git log --oneline origin/main..HEAD`.
2. Confirm the working tree state and that no other agent has WIP on the pushed files.
3. Run the project's pre-push check (or cite the latest green `ci_preflight.sh` at exactly this HEAD; never assume it).
4. `OPENGTR2_PUSH_OK=1 git push`, then report check result, commits pushed (state `0` explicitly if up to date), ref range, remote/branch.
5. Any new commit by either agent **consumes** the approval; later fixes, scrubs, rewrites or commits need a new prompt. No commits between the final check and the push. Never reuse an earlier approval.

## 12. Anti-patterns (forbidden)

No editing/committing/reverting another agent's dirty files "to clean the tree"; no `git add -A` in a shared tree; no wholesale ours/theirs; no copying counts instead of measuring; no two agents running tests/conversions/runtime simultaneously or raising per-agent job caps; no idling in sole mode and no endless planning without execution; no unilateral continuation in sole mode after another claim/WIP appears; no reviewing or "fixing" a unit that is not `DONE`; no marking a unit `DONE` while intending to reopen it (or to farm a review); no treating worker idleness as completion; no invented or future timestamps; no silently switching hats, implementing and self-approving, or treating a stale plan paragraph as permission to ignore newer evidence; no pushing on an approval already consumed by another agent's commit; no leaving verified work uncommitted because the tree is dirty with others' changes (path-scope instead); no committing others' changes as your own.

## 13. Evidence, truth and change discipline

Record verified reality, and label experimental / partial / unsupported / planned distinctly. Never equate format decoding, unit tests, archive generation or an isolated runtime load with broad acceptance. Commit and landing wording must match evidence exactly: disclose known flaky failures with their isolated rerun and baseline status instead of calling a run "clean"; file load-sensitive timing thresholds as test-design fixes, not regressions. Pre-register success/completion criteria for expensive or budgeted attempts (roster sweeps, differential measurements) before spending the last attempt, including observable markers and fallback readings, and distinguish entry-level observations from the actual completion claim. State the measured basis for thresholds. Record negative results and dead ends in the knowledge topics so they are not repeated. After verified changes, sync indexes, changelogs and manifests and run `python3 scripts/check_docs.py --mode quick` (normal when docs moved broadly).

## 14. Automation contract (two-agent planner/worker loop)

This deployment supports scheduled prompts through the `automation.*` harness tools (`create`, `list`, `pause`, `resume`, `delete`). **Current state (verified 2026-12-16 23:01 −0500): no automations exist, and none are created by this setup** — the loop needs two live sessions (planner and worker), and a 120 s timer aimed at a single session would just loop into itself and burn budget. Automations are per deployment and are not tracked in git; the board records them when they exist.

When both sessions exist, define exactly two responsibilities, each targeting its own session and role:

- **Planner progress check** (periodic, e.g. every 120 s): _"Adopt the planner role. Review worker progress and record guidance to help the worker make progress if it appears it could benefit from help. Do not do any work unless there is new progress."_ The planner compares the worker's **unit table** (§5.1) against a **per-unit baseline** and checks `git log`, `git status` and board changes; if no unreviewed `DONE` unit exists it posts nothing (new commits on `ACTIVE` units are not review triggers); for each completed unit it appends one dated `## Planner review #N` section (Appendix B), commits path-scoped as `[planner] Guidance #N: ...`, updates that unit's baseline, and never edits worker files/WIP.
- **Worker guidance check** (same or slower cadence): _"Check for new Planner agent guidance (board planner sections, reviewer plans, or new planner docs/commits since the last check). If there is new guidance, integrate it into your current worker task using best judgment and record the integration on the board/status. If nothing new, no action needed; reply briefly with 'no new planner guidance'."_ The worker integrates with a `[worker]` commit/board note; requested design changes are executed or explicitly refuted with evidence. Integration is per unit: answering guidance does not make a unit `DONE` (§5.1).

Management: `automation.list` before creating (never assume); one timer per responsibility; when changing cadence, delete or pause the old timer **before** creating the new one (no duplicate overlapping checks); keep automations bounded (no new work on unchanged state, no overlapping runtime attempts, respect every budget/lock); pause while the target session is inactive; delete when the loop ends.

## 15. Maintenance

Review this protocol at each milestone or when the repo layout changes. Update the hot-file list and lock table as the project evolves. Promote durable cooperation lessons into `WISDOM.md`; keep one-off incidents on the board instead. Sections that are `DONE`/`BLOCKED` stay on the board as history (append-mostly) unless the user asks to prune.

## Appendix A — Board section template

```markdown
## <Role> session <YYYY-MM-DD HH:MM:SS ±HHMM>

- Role:
- Prompt classification: <explicit role / implied by request type / role-neutral (no switch)>
- Previous hat: <role closed out how (commits / parked files) — or "none (session start)">
- Sole-agent mode: <none / ACTIVE from <timestamp>>
- Task:
- Claimed files:
- Locks (TEST/RUNTIME/CONVERSION/RELEASE/EVIDENCE/none):
- Started:
- Status: ACTIVE / DONE (commits: <hashes>) / BLOCKED (needs: <exact decision>)
- Work units (multi-unit tasks, §5.1; only DONE is reviewable):
  | Unit | Scope | Done when | Status | Commit(s) | Reviewed |
  |---|---|---|---|---|---|
- Notes / handoff:
```

## Appendix B — Planner review template

```markdown
## Planner review #<N> <YYYY-MM-DD HH:MM> <±HHMM> (<short topic>)

- Role: Planner (automation-triggered check; no worker/reviewer tasks taken)
- Evidence (<commit/board change>): <facts, counts, test results>
- Guidance:
  1. <actionable, bounded guidance>
- Claimed files: `docs/agent-board.md` (this section only). Locks: none.
- Status: DONE (guidance recorded; worker WIP untouched)
```

## Appendix C — Commit message shapes

- `[worker] <task>: <what changed>`
- `[reviewer] <plan/review>: <decision>`
- `[planner] Guidance #<N>: <short directive>`
- `[verifier] <claim>: <re-measured result>`
- `[integrator] Merge <hashA> (<role>) + <hashB> (<role>): <conflict, decision, tests>`

## Appendix D — The ten-second version

1. Classify the prompt → declare the hat.
2. `git status`, recent log, unpushed count, board.
3. Claim files and locks on the board before touching anything.
4. One writer per file; never run a shared resource twice at once.
5. Path-scoped commits with a hat prefix; leave others' WIP alone.
6. Push only with a fresh explicit prompt.
7. Close the board section: hashes, dirty files and owner, locks released.
