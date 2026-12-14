# AGENTS.md (Open-GTR2)

## What this repo is
- Clean-room **Open-GTR2** project: a port of `../Open-rFactor` targeting GTR2 (ISI/SimBin 2006), not rFactor 1. Engine source, build/package scripts, and Wine-validated artifacts exist; this is no longer a doc-only scaffold.
- Current state: the Open-rFactor **0.8.1 rebase is complete** (workstream P, P1–P6); RF1 and GTR2 race/drive smokes pass on both the zig and the pure-MSVC builds; GTR2 menus/profile flow load and the click-through reaches a race; both release packages build and verify from HEAD **at each batch's close** (the zips currently in `dist/` predate the Q/R commits — gate 3 re-runs before the mission closes). **CI is green locally** (`./scripts/ci_preflight.sh --mode normal`, every step `build-check.yml` runs; the two libFuzzer steps are skipped here because this host has no `clang`) — workstream Q1–Q6 (**Q7, the hosted run, was cancelled by user decision 2026-12-13: GitHub is a git remote only**). Workstream R (publication) is R1–R7 + R9 done: the account name is out of the tree, `SECURITY.md`/issue templates/`FUNDING.yml`/`docs/CONTRIBUTING.md` are this project's, no tracked `.pyc`, no doc points at an absent tool, and the history-wide scan found no secrets and no game assets. **R10 is done** — the account name is gone from the git *history* too (rewritten 2026-12-13 on the user's explicit instruction; every commit SHA changed, so a push after it needs `--force`). What is open: **S6** (the 34-track sweep — AGENTS.md reserves `--mode full` for an explicit request) and two things that are closed or deferred by decision rather than unfinished: **Q7 CANCELLED** and **R8 blocked** — **NOTE (user, 2026-12-13): GitHub will not be made available in the foreseeable future; do not attempt anything that needs a GitHub account** (no push, no Actions, no repository settings, no `gh`; GitHub is a git remote only) — and **U1–U3 DEFERRED**: **NOTE (user, 2026-12-13): no Windows environment will be provided for testing for now.**
- Read first: `README.md`, `docs/OPEN_RFACTOR.md`, `docs/AGENTSHARE.md`, `docs/ISIMOTOR.md`, then `knowledge/INDEX.md` for topic lookup.
- Before beginning work, read and follow `docs/AGENT_EXECUTION_DISCIPLINE.md`. Its requirements apply continuously throughout planning, investigation, implementation, testing, and strategic reassessment.
- **Current mission/plan (source of truth): [`docs/MISSION.md`](docs/MISSION.md)** — the active objective, the acceptance gates, the evidenced state, and the detailed task plan in **workstreams Q–V** (Q CI green, R publication readiness, S verification depth, T tooling/knowledge, U external/manual, **V final verification and closeout — the active workstream**). Workstreams A–P are complete; their history is in `docs/MISSION_ARCHIVE.md`. Read `docs/MISSION.md` at session start, work the current workstream's tasks in priority/dependency order, and keep its status and evidence current; do not mark the mission complete until every acceptance gate is met or explicitly recorded as an external/manual blocker. When a session is given a standing objective, `docs/MISSION.md` is the plan to continue from — update it first when the plan changes, then execute it task by task.

## Non-negotiable constraints
- **Clean-room only.** Do not copy original game code/assets or decompiled original-binary output into this repo (including from `/home/agentshare/gtr2.1`). Behavior must be justified by observable evidence/formats from legally owned copies.
- **Read-only game installs.** Never modify or redistribute rFactor/GTR2 installation assets.
- **Relative paths by default.** Tooling/content must be movable/shareable; avoid hard-wired absolute paths. If an absolute path is unavoidable, document it in end-user docs.
  - Known local exceptions (documented): reference repos/resources at `../Open-rFactor`, `/home/agentshare`, and `../isimotor` (symlink to external mount; machine-local, not portable).

## Local references (read-only)
- `../Open-rFactor` — parent engine (GPL-3.0-or-later, see its `LICENSE`/`NOTICE`). Use as implementation reference.
- `/home/agentshare` — local GTR2/ISI material (docs, tools, decomp/research). See `docs/AGENTSHARE.md`.
- `../isimotor` — local ISI-motor asset library (game installs/tools/docs; external mount symlink). See `docs/ISIMOTOR.md`.
- **Most pertinent game folders:** `../isimotor/GTR2Steam` (primary GTR2 target) and `../isimotor/RF1Vanilla` (rFactor 1 reference). Future work will need local runnable copies for testing; keep originals read-only and never commit game assets.

## Commands / verification (current)
- Bootstrap local hooks: `./scripts/bootstrap.sh`
- Doc checks: `python3 scripts/check_docs.py --mode quick|normal|full` (default `normal`; applies `nice`/`ionice` defaults, reports elapsed/max RSS).
- For Open-rFactor build/check commands (Windows/PC): see `docs/OPEN_RFACTOR.md` (source of truth: `../Open-rFactor/README.md`, `platforms/pc/build_pc.ps1`, `tools/ci_pc.py`).
- CI preflight (the steps GitHub runs): `./scripts/ci_preflight.sh --mode quick|normal|full` (default `quick` ≤60 s; run `normal` before a release-impacting change). Needs `python3` **with `ziglang`** for the build/fuzz steps and **Python ≥3.11** for `doc_refs.py` (CI uses 3.12) — on a host where those are different interpreters the script picks each one itself.
- MSVC build: `./scripts/build_pc_msvc_full.sh --mode normal --jobs 4 --out dist/rfpc_msvc` (stages a runnable dist; per-object logs under `$HOME/tmp/opencode/msvc-full-*`).
- Wine smokes: `./scripts/smoke_rf1_wine.sh --mode quick --dist dist/rfpc --timeout 150` and the GTR2 equivalent; **the GTR2 gate is `--mode normal --timeout 150 --jobs 1`** (`CRASH_LOOP=25` is calibrated for it). One case at a time stays the documented protocol; concurrent runs used to freeze one case (the shared X display + default focus pause, task S8) and are now safe since **V6** — each case gets its own X display and its own wine prefix (both smoke scripts, validated 3/3 twice at the gate protocol).
- Package/verify: `./scripts/package_msvc_release.sh` or `./scripts/package_win64_release.sh`; then `sha256sum -c dist/*.SHA256SUMS.txt`.
- Quick sanity after edits: `git status`, `python3 scripts/check_docs.py --mode quick`, and `scripts/check_tracked_assets.sh` (the proprietary/binary guard — it also runs on every commit via `.githooks/pre-commit` and in `ci_preflight.sh`).

## When adding tooling/code (apply from day 1)
- Prefer small, deterministic, evidence-backed changes; keep port additions explicit (Open-rFactor uses `game/port.h`-style named toggles).
- Use relative paths in scripts/tools; accept explicit path args/env overrides for external locations.
- Add `--jobs=N` for parallel work (default = physical CPU cores; do not cap max). Apply `nice`/`ionice` controls (`--nice`, default 10; `--ionice`, default 3/idle) where supported.
- Add continuous logging for long-running tools (realtime progress; no more than 1 log line/sec per channel) and benchmarking (wall time, CPU, max RSS, IO/throughput as applicable).
- Keep outputs reproducible/stable; avoid timestamps/random ordering in generated artifacts except explicit logs/reports.

## Project documentation (maintain; accuracy is part of completion)
- `CHANGES.md`: newest-first timestamped (`YYYY-MM-DD HH:MM:SS ±HHMM`) release-note-ready additions/improvements/fixes/removals/breaking changes; user-visible outcomes, not dev activity. Preserve history; correct inaccuracies explicitly. Omit doc housekeeping unless meaningful to users.
- `FEATURES.md`: brief implemented user-facing features/value, ordered by user relevance; no implementation detail/exhaustive capability lists.
- `CAPABILITIES.md`: detailed actual technical operations/behaviors, including scope, limitations, prerequisites.
- `DEPENDENCIES.md`: required/optional external software/libs/tools/projects/services/files/dirs; acquisition/install/config and relevant versions/compatibility; omit standard components unless relevant.
- After meaningful functionality/requirement/behavior change, review/update only impacted docs. Distinguish implemented/experimental/partial/unsupported/planned; never imply unverified support. Keep terms/claims/versions/limits consistent.

## Reference knowledge (`knowledge/`)
- Maintain persistent memory for fresh sessions: `knowledge/INDEX.md` (discovery by topic/keyword/alias/use-case; **includes the `docs/` + root-file map**), `SUMMARY.md`, `SOURCES.md`, `topics/` (details + exact source locations), `CHANGELOG.md`.
- At substantive task start, consult `knowledge/INDEX.md`; read relevant topic docs then original sources for authoritative detail. Use targeted search/partial reads; never rely only on memory/summaries when originals exist.
- Record findings, exact retrieval context (paths/sections/symbols/offsets), contradictions/unknowns; distinguish source facts vs interpretation/hypotheses/experiments. Reindex only affected material. Keep AGENTS <=12 KiB, master indexes <=16 KiB.

## Problem solving / tooling defaults
- Own problems end-to-end (investigate -> implement -> verify). Prefer correct, measurable, simple/robust solutions; verify with tests/measurements/evidence.
- Throttle routine progress logs to <=1/sec (errors/state changes immediate). Parallelize independent work.
- **Waiting for long-running work:** start it with `background: true`, confirm **once** from its first log lines that it launched correctly, then **end the turn — the `<background-result>` completion notification is what resumes you with the output**; never `sleep` or poll to wait, and never split a dependent chain across turns. The wait traps actually hit here (bare `wait` hanging on Xvfb, SIGPIPE from filtering pipes, `pgrep -f` self-match, tools that print only at the end) are documented in `docs/AGENT_EXECUTION_DISCIPLINE.md` §13.
- Expose `--jobs=N` where useful (default physical CPU cores; no arbitrary max). Default `nice` 10 and `ionice` class 3 (idle); expose `--nice=N`/`--ionice=N` overrides where applicable. Report unsupported platform cases.
- Benchmark material tools (elapsed time; for material jobs peak memory + storage I/O) without disproportionate overhead.
- Recurring automation/tests must support `--mode quick|normal|full` (default normal): quick <=60s (prefer <=10s) targeted smoke/changed-path checks; normal <=5min broader regression/integration; full comprehensive only on explicit user request (never hooks/commits/pre-push/fallback). Report coverage/duration/results; never auto-escalate.
- Optimize by evidence: architecture -> algorithms -> data structures/layout -> implementation -> micro-optimizations; measure before/after, keep only proven net wins.
- Prefer project-relative paths/configurable args/env vars; no hardcoded machine-specific absolute paths in reusable tooling. Document required external/fixed paths and overrides.

## Git policy
- Commit after each user prompt that changes files (when Git exists). Do not create an empty commit when a prompt changes no files.
- History is for auditing/recovery: do not defer a commit over possible mistakes; fix with a follow-up commit or `git revert`.
- **Committing is always allowed** — commit after every user prompt that changes files, in logical slices.
- **Never push automatically.** A push needs a **new, fresh, explicit instruction in the current prompt**. Nothing else counts: not a previous prompt, not "the work is finished", not a release or packaging step, not a green check, not an implied intent, not a standing permission. **A prompt that does not mention pushing does not authorise a push**, and approval never carries over from one prompt to the next.
- `.githooks/pre-push` enforces this mechanically: it prints the commit count and **refuses the push unless `OPENGTR2_PUSH_OK=1` is in the environment** — set only in response to that explicit request, immediately before `OPENGTR2_PUSH_OK=1 git push`. No interactive approval is needed once the request exists. Hooks path: `git config core.hooksPath .githooks`.
- After a push, report the number of commits pushed.
- Rewrite history only when the user explicitly asks.
- Never commit game assets, binaries from proprietary installs, or secrets.
