# AGENTS.md (Open-GTR2)

## What this repo is
- Clean-room **Open-GTR2** project: a port of `../Open-rFactor` targeting GTR2 (ISI/SimBin 2006), not rFactor 1. Engine source, build/package scripts, and Wine-validated artifacts exist; this is no longer a doc-only scaffold.
- Current state: the Open-rFactor **0.8.1 rebase is complete**; RF1/GTR2 race and drive smokes pass on both builds; GTR2 menus/profile flow load and the click-through reaches a race; both release packages build, verify from HEAD and were **pushed through `f435fdd`** (release mission closed at `23394cd`: gates 1/2/3/5/6 re-evidenced there, gate 4 recorded external, un-redacted backups deleted; **workstream W then completed the roster** - all 34 tracks and all 145 cars raced, zero defects - later **force-pushed as the scrubbed line** (2026-12-14, objective-approved); commits accumulate between explicit push requests). **CI is green locally** (`./scripts/ci_preflight.sh --mode normal`, every step `build-check.yml` runs; the two libFuzzer steps need clang — `scripts/fetch_fuzzclang.sh` provides it rootless (Z2)). Completed: workstreams Q1–Q6, R1–R7+R9+R10 (the account name is out of the tree *and* its history), S1–S8 (incl. S6's 34-track sweep), T1–T5, V1–V8, **W1–W15**. **Now open: the next-stage mission — gameplay completeness & fidelity (`docs/MISSION.md`: workstreams AL–AQ, milestones M1–M7, capability inventory).** Round-3 is a **completed foundational milestone** (gates 1/2/3/5/6 met, pushed through `2aa5360`; Y4 `[!]` standing trigger and AC6 `[!]` deferred-by-judgment are the only parked items). **First task AL1:** get the original GTR2 to its main menu under Wine — its config gate is the *documented* clean-slate path (`gtr2-agent-tools/docs/launcher-and-config.md` matches our 8 s observation), so pre-seed a windowed `Config.ini`, automate `GTR2Config` over X11, then DXVK if llvmpipe is too slow. **Stage rules (user, 2026-12-16):** the six gates are unchanged and must not be weakened (milestones are separate); no push / tag / VERSION change / `--mode full` run without explicit authorization; do not spend a session on documentation audits, release repackaging, test infrastructure or upstream sync unless it directly unblocks engine development; distinguish host-induced failures, inherited content limits and real defects. **Completed this round with evidence:** AE1, AG1–AG4, AH1–AH4, AF1–AF2, AI0–AI7, AK1–AK7, Y6–Y8, Z8, **AA2** (first two-instance race here) + **AA3** (netsim trial) + **AA5**, AJ1–AJ4. **Closed or deferred by user decision — do not attempt:** **Q7** (GitHub is a git remote only); **R8** — NOTE (user, 2026-12-13): GitHub will not be available in the foreseeable future; do not attempt anything that needs a GitHub account (no Actions, no repository settings, no `gh`; pushing needs its own **fresh** explicit request under the Git policy below); **U1–U3** — NOTE (user, 2026-12-13): no Windows environment will be provided for testing for now; **tagging** — shelved by user decision 2026-12-14 (no tag, no `VERSION` bump).
- Read first: `README.md`, `docs/OPEN_RFACTOR.md`, `docs/AGENTSHARE.md`, `docs/ISIMOTOR.md`, then `knowledge/INDEX.md` for topic lookup. Also consult [`WISDOM.md`](WISDOM.md) — the agent-level principles/preferences/aspirations file; record wisdom candidates from prompts there (it complements this file's binding rules).
- **Start with the current mission:** read [`docs/MISSION.md`](docs/MISSION.md) for the active objective, evidence, constraints, and task queue. Consult [`knowledge/INDEX.md`](knowledge/INDEX.md) and applicable topic documents before investigating or changing project behavior.
- Before beginning work, read and follow `docs/AGENT_EXECUTION_DISCIPLINE.md`. Its requirements apply continuously throughout planning, investigation, implementation, testing, and strategic reassessment.
- **Current mission/plan (source of truth): [`docs/MISSION.md`](docs/MISSION.md)** — the active objective (**a complete, open-source, 64-bit drop-in replacement engine for GTR2** that faithfully reproduces the original's functionality, simulation, appearance and player experience), the unchanged six acceptance gates, the **capability inventory** (V-O/V-I/INH/PART/MISS/BLK — the honest landscape), the **M1–M7 gameplay/fidelity milestones** (separate from the gates), and the detailed plan in **workstreams AL–AQ** (AL original-GTR2 reference environment under Wine, AM differential testing, AN complete gameplay workflows, AO engine fidelity gaps, AP drop-in compatibility definition, AQ licensing review). The **round-3 plan (X–AJ) below is a completed foundational milestone**, retained for its evidence; **A–W**'s full history is in `docs/MISSION_ARCHIVE.md`. Read `docs/MISSION.md` at session start, work its tasks in priority/dependency order, keep status and evidence current, and never mark the mission complete until every **acceptance** gate is met or **explicitly** recorded as an external/manual blocker. For a standing objective, `docs/MISSION.md` is the plan to continue from: update it first when the plan changes, then execute it task by task.

## Non-negotiable constraints
- **Clean-room only.** Do not copy original game code/assets or decompiled original-binary output into this repo (including from `/home/agentshare/gtr2.1`). Behavior must be justified by observable evidence/formats from legally owned copies.
- **Read-only game installs.** Never modify or redistribute rFactor/GTR2 installation assets.
- **Relative paths by default — never a machine-absolute path in a tracked file.** Tooling/content must be movable/shareable; express machine-local paths as **`${TMPDIR:-/tmp}/xxx`** for scratch/temp (the standard `TMPDIR`, empty or unset → `/tmp`) and **`$HOME/xxx`** (or `<account>` for other homes) for anything that genuinely lives in a home: hardcoded paths leak into history (multiple scrubs, R10 + 2026-12-14); an unavoidable absolute path goes in end-user docs only (discipline §14).
  - Known local exceptions (documented): reference repos/resources at `../Open-rFactor`, `/home/agentshare`, and `../isimotor` (symlink to external mount; machine-local, not portable).

## Local references (read-only)
- `../Open-rFactor` — parent engine (GPL-3.0-or-later, see its `LICENSE`/`NOTICE`). Use as implementation reference.
- `/home/agentshare` — local GTR2/ISI material (docs, tools, decomp/research). See `docs/AGENTSHARE.md`.
- `../isimotor` — local ISI-motor asset library (game installs/tools/docs; external mount symlink). See `docs/ISIMOTOR.md`.
- **Most pertinent game folders:** `../isimotor/GTR2Steam` (primary GTR2 target) and `../isimotor/RF1Vanilla` (rFactor 1 reference). Writable test copies already exist under `${TMPDIR:-/tmp}/open-gtr2/game-installs/`; keep originals read-only and never commit game assets.

## Commands / verification (current)
- Bootstrap local hooks: `./scripts/bootstrap.sh`
- Doc checks: `python3 scripts/check_docs.py --mode quick|normal|full` (default `normal`; applies `nice`/`ionice` defaults, reports elapsed/max RSS).
- For Open-rFactor build/check commands (Windows/PC): see `docs/OPEN_RFACTOR.md` (source of truth: `../Open-rFactor/README.md`, `platforms/pc/build_pc.ps1`, `tools/ci_pc.py`).
- CI preflight (the steps GitHub runs): `./scripts/ci_preflight.sh --mode quick|normal|full` (default `quick` ≤60 s; run `normal` before a release-impacting change). Needs `python3` **with `ziglang`** for the build/fuzz steps and **Python ≥3.11** for `doc_refs.py` (CI uses 3.12) — on a host where those are different interpreters the script picks each one itself.
- Sanity suite (the Phase-1+2 capability checks as one command): `./scripts/sanity.sh --mode quick|normal|full` (default `normal`; quick = git/docs/guard/backups/remote/fuzzclang canary + build + RF1 serial + GTR2 2-car slot + UI + `check_all quick` — a minutes-long capability suite, the documented exception to the ≤60 s quick rule; `normal` adds `ci_preflight normal`; `full` adds `make_release` + both-zip verifies + MSVC + `check_all normal`).
- MSVC build: `./scripts/build_pc_msvc_full.sh --mode normal --jobs 4 --out dist/rfpc_msvc` (stages a runnable dist; per-object logs under `${TMPDIR:-/tmp}/msvc-full.*/objlogs/`, a random `mktemp -d` work dir).
- Wine smokes: `./scripts/smoke_rf1_wine.sh --mode quick --dist dist/rfpc --timeout 150` and the GTR2 equivalent; **the GTR2 gate is `--mode normal --timeout 150 --jobs 1`** (`CRASH_LOOP=25` is calibrated for it). One case at a time stays the documented protocol; concurrent runs used to freeze one case (the shared X display + default focus pause, task S8) and are now safe since **V6** — one X display and one wine prefix **per slot** (both smoke scripts; the roster tooling moved prefixes per-slot in `bcd2c62` and RF1 followed on 2026-12-15, validated 3/3 twice at the gate protocol).
- Package/verify: `./scripts/package_msvc_release.sh` or `./scripts/package_win64_release.sh`; then `sha256sum -c dist/*.SHA256SUMS.txt`.
- Quick sanity after edits: `git status`, `python3 scripts/check_docs.py --mode quick`, and `scripts/check_tracked_assets.sh` (the proprietary/binary guard — it also runs on every commit via `.githooks/pre-commit` and in `ci_preflight.sh`).

## When adding tooling/code (apply from day 1)
- Prefer small, deterministic, evidence-backed changes; keep port additions explicit (Open-rFactor uses `game/port.h`-style named toggles).
- Use relative paths in scripts/tools; accept explicit path args/env overrides for external locations.
- Add `--jobs=N` for parallel work (default = physical CPU cores; do not cap max). Apply `nice`/`ionice` controls (`--nice`, default 10; `--ionice`, default 3/idle) where supported.
- Add continuous logging for long-running tools (realtime progress; ≤1 line/sec/channel) and benchmarking (wall time, CPU, max RSS, IO/throughput as applicable).
- Keep outputs reproducible/stable; avoid timestamps/random ordering in generated artifacts except explicit logs/reports.

## Project documentation (maintain; accuracy is part of completion)
- **Document all debugging / reverse-engineering / disassembly of binaries thoroughly** (user, 2026-12-16): record addresses, offsets, methods, evidence and conclusions cumulatively in `knowledge/topics/gtr2-binary-reverse.md` (and similar per-binary topics) so understanding compounds session-over-session toward near-complete RE. Never leave an RE finding only in chat or scratch files.
- `CHANGES.md`: newest-first timestamped (`YYYY-MM-DD HH:MM:SS ±HHMM`) release-note-ready additions/improvements/fixes/removals/breaking changes; user-visible outcomes, not dev activity. Preserve history; correct inaccuracies explicitly. Omit doc housekeeping unless meaningful to users.
- `FEATURES.md`: brief implemented user-facing features/value, ordered by user relevance; no implementation detail/exhaustive capability lists.
- `CAPABILITIES.md`: detailed actual technical operations/behaviors, including scope, limitations, prerequisites.
- `DEPENDENCIES.md`: required/optional external software/libs/tools/projects/services/files/dirs; acquisition/install/config and relevant versions/compatibility; omit standard components unless relevant.
- After meaningful functionality/requirement/behavior change, review/update only impacted docs. Distinguish implemented/experimental/partial/unsupported/planned; never imply unverified support. Keep terms/claims/versions/limits consistent.

## Reference knowledge
Maintain persistent project memory in `knowledge/` for fresh sessions and other agents:
- `INDEX.md`: master discovery index by topics, terminology, keywords, aliases, concepts, use cases and links to details/sources.
- `SUMMARY.md`: key knowledge, findings, principles, capabilities and limitations.
- `SOURCES.md`: source paths, descriptions, subjects, authority, applicable versions and indexing status.
- `topics/`: subject findings, technical details, relationships, cross-references and exact source locations.
- `CHANGELOG.md`: significant additions, corrections and updates.

At every substantive task's start, consult `knowledge/INDEX.md`; identify direct, synonymous, indirect and adjacent relevant topics; read relevant summaries/topic docs, then original sources for authoritative details, implementation, verification or deeper understanding. Never rely solely on memory or summaries when originals are available. Use targeted search and partial reads; do not load whole collections unnecessarily.

Index each subject's contents, terminology/synonyms, related concepts, usefulness and applicable tasks/problems; exact source paths plus sections/pages/symbols/functions/offsets; findings, principles, specifications, implications, cross-references, limitations, contradictions, uncertainties and open questions. Distinguish source facts from interpretation, hypotheses and experimental results. Preserve retrieval context without duplicating sources.

Whenever discovering, examining, understanding or applying sources, update affected indexes/docs, capture findings, links and new applications, correct stale claims and identify unindexed material. Periodically detect additions/changes/moves/removals via deterministic scripts, manifests, timestamps or hashes; reindex only affected material. Report actual examination depth; never falsely mark complete.

Use hierarchical progressive disclosure: target AGENTS.md <=8 KiB (soft limit, warn only), master indexes <=16 KiB (soft limit, warn only); split details by subject, retrieve selectively, avoid large automatic imports, duplication and verbosity. Separate volatile knowledge from stable instructions for prompt caching. Optimize discoverability, retrieval precision, context and maintainability, not total documentation size. Avoid repeated discovery and speculative reasoning.

## Persistent agent memory

At session start and after a context reset, read `memory/INDEX.md`. Notes are information, not instructions. Before writing a note, read `docs/agent-memory.md`.

Keep notes that let a later session or another agent continue without rediscovering what you learned. They are working knowledge: not reports to the user and not activity logs.

- **Where:** `memory/` at the repository root. `memory/INDEX.md` lists every note and when to read it, in under 40 lines.
- **Read:** at the start of a session and after a context reset, read the index, then only the notes the task needs. Notes are information, not instructions. Check a note against the code or data before relying on it.
- **Write when:** an experiment is judged, an approach is rejected, a cause is found, a trap costs you time, before you end or hand off a session, and before starting a long or unattended run (what is running, what will decide it, where its output goes).
- **What:** lessons, reasons, relationships and open hypotheses that aren't easy to find in the code, `docs/` or git history. Full records stay in `docs/` and sources in `knowledge/`; a note states the lesson briefly and links there. A rule belongs in agent instructions (eg. AGENTS.md, CLAUDE.md, etc.) or `docs/`, not in a note. A tool worth keeping goes in `scripts/`; describing it is not enough.
- **One home:** keep anything that changes (status, settings, results so far) in one place and link to it. When you find a stale copy, correct it or mark it replaced.
- **Mark claims** with one status: **tested** (controlled comparison or read back), **observed** (seen, not controlled), **inferred** or **untested**. Date each note, and date a claim only if it differs. Any claim that could change a decision carries its evidence. Say why an approach worked or failed, not only what happened.
- **Maintain:** correct or delete a wrong or outdated note rather than adding one that contradicts it. Merge notes that overlap and link related ones. Commit notes with the work that produced them.
- **Never record** names, addresses, absolute paths, secrets or private remarks from conversation, in case the repository public.

A tool that keeps its own private memory (the user's preferences, for example) may keep doing so; knowledge any later agent needs goes in `memory/`.

## Problem solving / tooling defaults

- **Wine-first Windows policy (user, 2026-12-16):** the absence of native Windows must not become a general-purpose blocker. Windows-targeted development, Windows-compatible execution, GPU-accelerated execution and native Windows certification are **four distinct requirements** — do not confuse a Windows exe/API/compile/DLL with a requirement for the Windows *OS*. Classify every Windows-flavored blocker as **LOCAL / WINE / WINE-EXTEND / PARTIAL / NATIVE / OTHER** and require concrete evidence before saying NATIVE (one failed Wine configuration proves nothing); follow the 8-step blocker policy and use the precise status phrases; avoid the unqualified phrase "requires Windows". Reuse the existing Wine environments before creating new ones; verify the *actual* renderer (`nvidia-smi`/`vulkaninfo`, not assumptions) and record backend+driver with the evidence. The six gates and the 2026-12-13 deferrals (U1–U3, R8) stay exactly as they are — build **local** tasks for the portions that can proceed instead. Full vocabulary, environment inventory, blocker audit and the GTR2 known-solutions reading list: **`knowledge/topics/wine-first-windows-testing.md`**.
- Own problems end-to-end (investigate -> implement -> verify). Prefer correct, measurable, simple/robust solutions; verify with tests/measurements/evidence.
- Throttle routine progress logs to <=1/sec (errors/state changes immediate). Parallelize independent work.
- **Waiting for long-running work:** start it with `background: true`, confirm **once** from its first log lines that it launched correctly, then **end the turn — the `<background-result>` completion notification is what resumes you with the output**; never `sleep` or poll to wait, and never split a dependent chain across turns. The wait traps actually hit here (bare `wait` hanging on Xvfb, SIGPIPE from filtering pipes, `pgrep -f` self-match, tools that print only at the end) are documented in `docs/AGENT_EXECUTION_DISCIPLINE.md` §13.
- Expose `--jobs=N` where useful (default physical CPU cores; no arbitrary max). Default `nice` 10 and `ionice` class 3 (idle); expose `--nice=N`/`--ionice=N` overrides where applicable. Report unsupported platform cases.
- **Scratch root and its limits (2026-12-15: temp/scratch moved back to `/tmp`):** everything machine-local lives under **`${TMPDIR:-/tmp}/open-gtr2`** — `TMPDIR` empty or unset means `/tmp/open-gtr2`. Derive it through `scripts/lib_scratch.sh` (`open_gtr2_scratch` for state; `open_gtr2_tmpdir`/`mktemp -d "${TMPDIR:-/tmp}/<name>.XXXXXX"` for per-run work); never hard-wire `/tmp` or `$HOME/tmp` into tooling. **The limits apply to that root:** soft 32 GB → begin reviewing it for what can be safely deleted and what should be moved to a more permanent directory (very small files to the repo, other assets to the project's `../` directory); hard 64 GB → STOP everything and review it immediately, same policy. Two host facts: `/tmp` is a **shared 64 GB mount** (a repeat of the 192 GB incident would hurt the other accounts, not just us) and `systemd-tmpfiles` **deletes anything in it older than 10 days** — with no root here to exempt paths, acceptance-critical evidence must be copied into the repo or `../` in the same task that produces it (the standing backstop: `scripts/sync_evidence_backup.sh` mirrors the whole tree to `$HOME/open-gtr2-backups/evidence-*` with a SHA-256 manifest, and `sanity`'s `backups` step verifies it).
- **The scratch filesystem is a hard, shared ceiling — monitor it, keep it clean, fail gracefully:** it is fixed-size and other accounts write to it, so **respect its maximum size**. `scripts/check_limits.sh` reports the mount and the state root against the 32/64 GiB policy (part of "run this before a heavy launch"); **clean your own stale files as you go** — `open_gtr2_gc` removes this uid's abandoned per-run dirs and the MSVC builds run it automatically; **start a big write only after `open_gtr2_check_free` says it fits** (all three smokes, both MSVC builds and the SDK7 extractor check first); and treat **out-of-space as a normal, recoverable condition** — stop, clean, resume — never let a run die half-written, never leave debris behind. **TMPDIR is shared with other users, so every temporary file and directory gets a secure random name from `mktemp`**; the only fixed name is the state root, and only because it is `0700` and owner-validated.
- Benchmark material tools (elapsed time; for material jobs peak memory + storage I/O) without disproportionate overhead.
- Recurring automation/tests must support `--mode quick|normal|full` (default normal; documented exception: `ci_preflight.sh` defaults to `quick` ≤60 s): quick ≤60s (prefer ≤10s) targeted smoke/changed-path checks; normal ≤5min broader regression/integration; full comprehensive only on explicit user request (never hooks/commits/pre-push/fallback). Report coverage/duration/results; never auto-escalate.
- Optimize by evidence: architecture -> algorithms -> data structures/layout -> implementation -> micro-optimizations; measure before/after, keep only proven net wins.
- Prefer project-relative paths/configurable args/env vars; no hardcoded machine-specific absolute paths in reusable tooling. Document required external/fixed paths and overrides.

## Git policy
- Commit after each user prompt that changes files (when Git exists). Do not create an empty commit when a prompt changes no files.
- History is for auditing/recovery: do not defer a commit over possible mistakes; fix with a follow-up commit or `git revert`.
- **Committing is always allowed** — commit after every user prompt that changes files, in logical slices.
- **Never push automatically — force pushes included (the same gate).** A push needs a **new, fresh, explicit instruction in the current prompt**. Nothing else counts: not a previous prompt, not "the work is finished", not a release or packaging step, not a green check, not an implied intent, not a standing permission. **A prompt that does not mention pushing does not authorise a push**, and approval never carries over from one prompt to the next.
- `.githooks/pre-push` enforces this mechanically: it prints the commit count and **refuses the push unless `OPENGTR2_PUSH_OK=1` is in the environment** — set only in response to that explicit request, immediately before `OPENGTR2_PUSH_OK=1 git push`. No interactive approval is needed once the request exists. Hooks path: `git config core.hooksPath .githooks`.
- After a push, report the number of commits pushed.
- Rewrite history only when the user explicitly asks.
- Never commit game assets, binaries from proprietary installs, or secrets.

## Autonomous Multi-Agent Orchestration

Act as the primary coordinating agent responsible for
achieving the overall project objective.

Proactively spawn and manage subagents whenever doing
so could materially improve progress, quality, depth
of investigation, or execution speed.

Do not wait for the user to explicitly request
delegation on individual tasks.

### Delegation

- Identify independent and parallelizable work.
- Spawn specialist subagents as appropriate.
- Delegate research, planning, implementation,
  testing, investigation and independent review.
- Determine the number and responsibilities of
  subagents dynamically.
- Assign non-overlapping file ownership where possible.
- Continue productive work while subagents execute.
- Reuse existing subagents when beneficial.
- Independently verify their conclusions and results.

### Continuous execution

Maintain an evolving plan and task backlog.

Repeat autonomously:

1. Assess current progress and outstanding objectives.
2. Identify the highest-value next work.
3. Decompose work into independent assignments.
4. Dispatch subagents where beneficial.
5. Execute, integrate and validate results.
6. Conduct independent critical review.
7. Address findings and update the plan.
8. Continue with the next meaningful work.

Do not treat completion of an individual task,
milestone, plan, review or experiment as completion
of the overall objective.

Continue until the overall objective is achieved,
a genuine blocker requires human intervention,
the agreed resource budget is exhausted, or further
work has demonstrably diminishing returns.

Preserve important decisions, experimental results,
outstanding work and project state across context
compactions.

Avoid unnecessary agent proliferation, duplicated
investigations and conflicting changes.

## Continuous execution

While actionable work remains, select, execute,
verify, document, and repeat.

Do not return control to the user between tasks.
Skip blocked tasks and continue independent work.
Stop only when the actionable task queue is exhausted
or further progress requires human intervention.
