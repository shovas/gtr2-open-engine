# Current Mission (Open-GTR2)

_Last updated: 2026-12-14 16:20:00 -0500_

## Mission (active)
Work the **next most critical tasks** toward "runs GTR2 completely": the GTR2 fidelity and content gaps (visual fidelity, the mod flow, binary-TRK), verification parity and depth, an honest verification of the inherited multiplayer stack, and every finding the 2026-12-14 three-part investigation surfaced (docs, knowledge, code/CI). Workstream **W closed the roster goal** — 34/34 tracks raced, 145/145 cars raced, zero defects, second-track sample 10/10 — and delivered the prioritized task list this plan executes.

This file is the **source of truth** for the current mission status and the detailed next-steps plan. `AGENTS.md` points here. Work the tasks in the plan below in priority/dependency order, keep each task's status and evidence current, and do not mark the mission complete until every acceptance gate is met or explicitly recorded as an external/manual blocker.

## How to use this document
- **Status legend:** `[ ]` pending, `[~]` in progress, `[x]` done/evidenced, `[!]` blocked (external/manual).
- **Priority:** `P0` release-blocking, `P1` high-value release quality, `P2` hardening/coverage/improvement.
- **The plan:** workstreams **X–AA** below are the live plan (X investigation findings remediation, Y GTR2 fidelity & content gaps, Z verification parity & depth, AA multiplayer verification). Workstreams **A–W are complete**; their full task-by-task history is in [`docs/MISSION_ARCHIVE.md`](MISSION_ARCHIVE.md).
- **Evidence convention:** keep commands and raw logs under `$HOME/tmp/opencode/evidence/`; use stable task-prefixed names (`y2_mod_flow.log`, `z1_preflight_at_head.txt`, ...). Do not commit evidence logs or game assets.
- **Task closure:** a task is complete only when its acceptance line is met and its evidence path is recorded here.
- **Git:** commit meaningful file-changing increments locally in logical slices — **committing after every prompt that changes files is expected**. **Never push**: it needs a new, fresh, explicit instruction *in the current prompt*; a prompt that does not mention pushing does not authorise one, and approval never carries over. `.githooks/pre-push` refuses a push unless `OPENGTR2_PUSH_OK=1` is set. Never commit game assets, proprietary binaries, runtime state, or secrets.
- **No decision blocking:** when evidence supports a choice, make the smallest correct decision, record it here, and proceed.

## Constraints (non-negotiable)
- Clean-room only: no original game code/assets or decompiled original-binary output committed or copied into the repo.
- Read-only game installs; use writable copies under `$HOME/tmp/opencode/game-installs/` for tests.
- Prefer relative paths in tooling/scripts; accept explicit path args/env overrides; document unavoidable local absolute paths.
- Keep port additions explicit (`game/port.h`-style named toggles).
- **No push without a new, fresh, explicit instruction in the current prompt** (committing is fine and expected; approval never carries over between prompts — `.githooks/pre-push` enforces it). Commit meaningful increments locally; split into auditable slices.
- Tooling defaults: `--jobs=N` (physical cores), `--nice` (10), `--ionice` (3/idle); continuous logging <=1 line/sec/channel; benchmark material jobs (elapsed, peak RSS, IO). Recurring checks support `--mode quick|normal|full` (quick <=60 s, normal <=5 min, full only on explicit request).
- **GitHub is not available to this project** (user note, 2026-12-13): nothing that needs an account, a token or `gh` may be attempted. **No Windows environment is provided for testing** (user note, 2026-12-13): U1–U3 stay deferred. Anonymous reads of *public* data (e.g. `git fetch upstream`, the unauthenticated repository-visibility API check) need no account and are allowed. **Tagging is shelved** (user decision, 2026-12-14): no tag, no `VERSION` bump, nothing pending — revisiting needs a fresh explicit request.

## Acceptance gates (mission complete)
1. **RF1 smoke:** `session: Race begins` + `perf drive`, and `crash-track=0`, `nan-pose=0` for the selected validation path.
2. **GTR2 smoke:** `session: Race begins` + `perf drive`, and `crash-track=0`, `nan-pose=0` for representative content (quick minimum; normal broader; full only on explicit request).
3. **Windows release package:** `dist/*.zip` + checksums/manifest; runnable exe plus all required runtime files (DLLs, content packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini); no stale binaries, probe exes, or runtime state; no game assets; provenance matches the source actually built — including an **exe-embedded build commit for both toolchains**.
4. **Native Windows 10/11 GUI click-through:** main menu -> race session validated on a Windows host. If no host is available, record as an external/manual blocker with exact artifact, steps, and capture template.
5. **Documentation:** `docs/MISSION.md`, `CHANGES.md`, `README.md`, `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`, `docs/WINDOWS_RELEASE.md`, `docs/PLAN.md`, and `knowledge/` match evidence/limits; `python3 scripts/check_docs.py --mode quick` and `--mode normal` pass.
6. **Reproducible pure-MSVC build:** a single clean scripted run produces the validated exe (not only a manual relink), with truthful toolchain/provenance metadata (embedded version/commit honored by the verifier).

_Gates are unchanged from the pre-rebase mission (discipline: gates change only on the user's instruction). What changes is the evidence behind them — see below._

### Acceptance-gate status (2026-12-14, at `9df9dae`; "HEAD" means the commit the packages' `BUILD_INFO` names — `verify_release_artifact.sh` checks it against `git rev-parse HEAD`)
| Gate | Status | Remaining work |
|---|---|---|
| 1. RF1 smoke | **Met — W12 re-run on the final harness** | `evidence/w12_w14.log`: RF1 `--mode normal --timeout 150 --jobs 1` → **2/2 PASS** (`G12a_RC=0`, 301 s), after W4/W5/W13's harness changes. Z1 re-evidences at the plan's final HEAD. |
| 2. GTR2 smoke | **Met — W12 re-run on the final harness** | Same log: GTR2 → **3/3 PASS** (`G12b_RC=0`, 451 s; relocations 2/29, 7/28, 0/27, all under gate). S8's written-vs-executed criterion question stands (only the user may amend a gate). |
| 3. Windows package | **Met — rebuilt at `9df9dae` (the current HEAD)** | `evidence/final_release_rebuild.log`: `make_release --mode full` → `MAKE_RC=0`, both zips `verify: PASS`, `BUILD_INFO commit 9df9dae == HEAD`, `dirty=false`, clean-extract UI smoke ok on both. **Rule: any new commit → rebuild again before closeout** (the V8 ordering). |
| 4. Native Windows GUI | **External/manual blocker (unchanged — deferred by user decision 2026-12-13)** | Tracked as **U1**; template and steps in `docs/WINDOWS_RELEASE.md`. Not attemptable (no Windows host). |
| 5. Documentation | **Met at `9df9dae` and repeatedly since** | `check_docs --mode full` → `status=OK errors=0` after every commit this session; size rules (W6) enforced. X1/X2 re-verify after the findings fixes. |
| 6. Reproducible MSVC build | **Met with current evidence** | W14's `build_pc_msvc_full.sh` run (`kept 2, pruned 1`, `W14_RC=0`, `evidence/w12_w14.log`) plus `make_release`'s MSVC build at `9df9dae` (`MAKE_RC=0`). Z1 re-evidences at the final HEAD. |

## Current evidenced state (2026-12-14)

- **Repository:** clean at **`9df9dae`**, **1 unpushed** commit (the tagging-shelved record; push only on a fresh explicit request), **2 tags** (upstream's `v0.8.0`/`v0.8.1`), no stashes; `build/` and `dist/` untracked (0 of 1142 tracked files); an extra local branch `backup/pre-rebase` exists (recovery, untouched). Still **private** (unauthenticated API → 404, last checked in the release mission).
- **Workstream W is complete (all 15 tasks; Q–W history now in `MISSION_ARCHIVE.md`):** roster 145/145 cars PASS on 4Dubai + 34/34 tracks (V4) + 10/10 second-track sample on 4Zhuhai; zero-defect closure (W7); robustness landed (persistent verdicts + `--skip-done` in both smokes, `--jobs` clamp, size enforcement, INTERRUPTED-aware summarizer, discipline-§13 lessons); docs caught up; gates re-based (W12); `--keep` work-dir pruning (W14). The goal's **next most critical tasks** list (W3d) is the seed of the plan below.
- **Release:** rebuilt at `9df9dae` after the last commit — `MAKE_RC=0`, both zips `verify: PASS`, `BUILD_INFO == HEAD` (`evidence/final_release_rebuild.log`). Gate 3's provenance rule: rebuild after every new commit.
- **CI, measured locally and green:** `ci_preflight.sh --mode normal` runs every step `build-check.yml` runs plus `check_docs`/`check_tracked_assets`; the two **libFuzzer** steps skip with the recorded reason (no `clang` here; Q7 cancelled so no hosted run) — Z2 investigates closing that half; ASan runs locally since V5. `build-pc.yml` (Windows) has **no local equivalent** and is gated nowhere on this host (U-set) — Z3 documents the drift.
- **The 2026-12-14 investigation (three read-only sweeps):** the **code/CI inventory is complete** and feeds X3 (one actionable TODO-class item set: `check_all.py` has no `--mode`, its `doc_refs` interpreter lookup skips though `python3.11` exists, `code_quality --base origin/main` is 1 behind, plus accepted-gap records); the **docs** and **knowledge/instruction-contract** sweeps feed X1/X2 when their inventories land. First-hand findings folded in: `docs/MULTIPLAYER.md` steps 1–5 inherited-done but never exercised here (AA), `docs/MODS.md:200` hidden feature + Car Tool's creation limitation (Y5), `check_all.py` not in AGENTS' command list (Z4/X3).
- **Host:** shared machine; session limits `soft=1024 hard=2048` (smokes self-raise); load is bursty (0.4–19) and turns sweep cases into `begin=0`/floor rows (`0.1–0.2 fps, frame 5–7.5 s` signatures — W2's record); run roster-scale batches at `--jobs 3` when load > 2, and **never name-kill processes you do not own** (§13 item 6).

## Detailed task plan

### Workstream X — Investigation findings remediation (P1)

- **X1 [ ] P1 — Docs-sweep findings (inventory complete 2026-12-14): fix or reject each one.** Disposition = fixed in a commit, or rejected with a recorded reason. The findings:
  1. **Coverage contradictions:** `FEATURES.md:22` "6 of 34 track variants without recorded evidence" (M6 removed this; it reappeared) vs V4/CAPABILITIES's 34/34; `CAPABILITIES.md:47` lists "Full 34-track sweep" under *Planned* (done in V4); `docs/PLAN.md:37` ("28 of 34 … NOT established") vs `PLAN.md:42` ("all 34 raced") **in the same file**; `CHANGES.md:311` ("No failing case found") vs `CHANGES.md:257` ("3Monza/3Spa/4Zhuhai show local ground holes").
  2. **Stale "current work" pointers:** `README.md:5` ("Current work is …"); `docs/PLAN.md:29` Phase-5 "in progress" heading; `PLAN.md:39` (H3/H4 now live in `MISSION_ARCHIVE.md`); `PLAN.md:46` (runtime tests now run routinely under Wine from the writable copies).
  3. **Superseded claims:** `CHANGES.md:172` ("the account name still appears in the git history" — resolved by R10; correct explicitly per CHANGES policy); `FEATURES.md:14` (CI claim without the libFuzzer-skip caveat); `SECURITY.md`'s GitHub-only flows (record under R8's blocker — no GitHub action).
  4. **Archive orphans re-listed here:** the **J8 benchmark matrix** (partial, archive `:208`/`:386`) → new task **Z8**; O6's leftovers are resolved by design-decision/record (FFmpeg = H6, all-MSVC shader stack = `CAPABILITIES:40`) except perf timing → covered by Z8; `PLAN.md:37`'s "some missing cross-ref/shared textures, GTR2 material/shader fidelity" → feeds **Y1**.
  5. **By design, no change:** `PLAN.md`'s unchecked boxes 19/40/42 (live in X4/U1/Y); the gate-text `crash-track=0` vs scaled question (only the user may amend a gate).
  - **Acceptance:** every finding has a disposition line; `check_docs --mode full` OK after the fixes. **Depends on:** the sweep's inventory (arrives with this mission's execution).
- **X2 [ ] P1 — Knowledge / instruction-contract findings (inventory complete 2026-12-14): fix or reject each one.** The findings:
  1. **Stale rows:** `INDEX.md:17` states the superseded byte-8 fallback in present tense (the f64 is back — topic `:543`, `game/track.c:1354`); `INDEX.md:19` promises roster detail (`--cars`/`--skip-done`/145) that its only linked topic does not contain **and** implies RF1 has `--tracks`/`--cars` (it does not — Z5) → re-point to `docs/MISSION.md` W + `smoke_gtr2_wine.sh`, scope the claim to GTR2; `INDEX.md:16`'s `NPROC=500` (probe value; limits now 1024/2048); `topics/autotest-log-forensics.md:49` cites `smoke_gtr2_wine.sh:159` (now `fi`; recipe at `:329`); `SUMMARY.md:20`'s first-deltas question is largely answered by later topics; `topics/upstream-licensing.md:33` "Decision pending" vs its own `:97` "Decided: Option B"; `topics/gtr2-ground-hat.md:541` stale heading over the `:543` RESOLVED note; `topics/gtr2-grid-placement.md:185` pre-V4, mark historical.
  2. **Missing knowledge:** no `CHANGELOG.md` entry after 2026-12-14 11:30 — add W's completion (145/145, W3/W10/W12/W14, X–AA mission); the **evidence-path prefix** (`$HOME/tmp/opencode/evidence/`) is stated nowhere in `knowledge/` though ~15 refs use it → one line in `SOURCES.md`/`SUMMARY.md`.
  3. **INDEX map gaps:** `docs/MISSION.md` is never linked (AGENTS calls INDEX the docs map); `docs/translation/{doc_refs_ignore,headings,headings_pc}.tsv` unmapped; `AGENTS.md` prose-only; no row for `scripts/`, `tools/`, `.github/workflows/`.
  4. **Contract:** every AGENTS-documented command/flag exists (verified) — the two fixes are `INDEX.md:19`'s over-promise (item 1) and AGENTS's default-mode exception (done in the same commit as this plan). Evidence refs resolve only with the prefix (item 2).
  - **Acceptance:** every finding dispositioned; INDEX ≤16 KiB; `check_docs --mode full` OK. **Depends on:** the sweep's inventory.
- **X3 [ ] P1 — Code/tooling findings (inventory complete 2026-12-14).**
  (a) **`tools/check_all.py` gains `--mode quick|normal|full`** (AGENTS' recurring-check rule; today it passes `--mode` only down to the RF1 smoke at `tools/check_all.py:433`): quick ≤60 s = checks with no build/smoke, normal = + builds + smokes, full = everything; (b) **its `doc_refs` lookup finds `python3.11`** the way `ci_preflight.sh:61-66` does instead of skipping (`tools/check_all.py:252-256`); (c) **`code_quality --check --base`** runs against the pushed tip (origin/main is 1 commit behind — after a push this self-heals; record the run either way); (d) **accepted gaps recorded, no new machinery:** `check_tracked_assets` does not check file size, secrets, or history (R9 covered history once; no evidence of need for more), and `game/simmath_trig.c:505`'s TODO stays (V1 adjudicated); (e) the `backup/pre-rebase` branch stays (recovery value, local-only).
  - **Acceptance:** `check_all.py --mode quick` ≤60 s and `--mode normal` run green (every step PASS or skipped-with-reason); the three code-quality/doc_refs items evidenced. **Depends on:** nothing.
- **X4 [ ] P2 — ISI-docs deep index increment (PLAN:19, "ongoing").** One bounded pass: index the next batch of `/home/agentshare` ISI docs/simwiki material into `knowledge/topics/` with exact source locations, reindex `knowledge/INDEX.md`, ≤16 KiB.
  - **Acceptance:** ≥1 new/extended topic with retrieval context; discovery check (a sample of fresh-session questions) still resolves. **Depends on:** X2 (so the contract fixes land first).

### Workstream Y — GTR2 fidelity and content gaps (P0 — the goal's core)

- **Y1 [ ] P0 — GMT UV/material/texture fidelity: audit → fix → record.** The biggest remaining engineering area for "runs GTR2 completely" (`docs/PLAN.md:42`). (a) **Audit:** build `evidence/y1_fidelity_gaps.md` — per gap: the spec citation (`docs/specs/spec_materiaux_textures.md`, `spec_finitions_pc.md`, `spec_effets.md`, `spec_ciel.md`, …), the code site (`game/` GMT/material/texture loaders), whether it is provable from spec evidence alone, and the test method; (b) **Fix** the spec-provable gaps, each its own commit with a smoke re-verification; (c) **Record** what needs the real game's rendering as external/manual (capture template, like the U-set) — never assert unverified visual parity.
  - **Acceptance:** the gap list exists and every gap is fixed-and-reverified or recorded-external; smokes green; `CAPABILITIES.md` states the verified scope honestly. **Depends on:** nothing (start with (a)).
- **Y2 [ ] P0 — GTR2 mod flow, end to end.** `docs/PLAN.md:42`'s "GTR2 UI/mod flow": a real mod archive has never been loaded and raced in this checkout (the launcher that packs/sorts mods is absent — R7). Build a mod archive **locally** from test-install content with the layout `docs/MODS.md` documents (manual packing; nothing committed), drop it in `<test-root>/Mods/`, start, verify `log.txt` shows the archive read and the content appears in the menus, then **race a car/track from it** (smoke with the mod's content), and record the exact steps + result in a knowledge topic (or `CAPABILITIES.md` if the implemented-vs-documented line moves).
  - **Acceptance:** a mod loaded and raced with log evidence, or a documented blocker naming the exact failing step; flow documented. **Depends on:** nothing.
- **Y3 [x] P1 — binary-TRK decision, evidence first — done 2026-12-14: NOT NEEDED locally.** Scanned every `.trk` reachable on this host: **34** in the GTR2 test copy (all ASCII — two banners: `//---` scene-text and `CUBEASF\r\n` header, both raced in V4), **0** in RF1Vanilla, **346** across the full `../isimotor` library (read-only), **0** in `/home/agentshare` — **380 files, 0 binary** (first-byte >127 test). The stub at `game/track.c:1464` stays as the contingency for hypothetical mod content; `docs/PLAN.md:42` records the decision.
  - **Acceptance:** scan complete, decision recorded at `docs/PLAN.md:42`. **Met** — `evidence/y3_trk_scan.txt` + the PLAN:42 line. **Depends on:** nothing — closed.
- **Y4 [ ] P2 (conditional) — the candidate hole at (−166, 149) on 4Dubai.** Fires only if the crash-loop signature ever reproduces (it went 36 → 0 on re-run): run `evidence/roster/…/v4_hole_check.py` (V4's method); inherited content gap → document; port difference → fix + re-verify. Never runs otherwise.
  - **Acceptance:** if fired, the hole check's verdict recorded; otherwise stays conditional. **Depends on:** a recurrence.
- **Y5 [ ] P2 — two shipped-disabled/limited features triaged.** (a) `docs/MODS.md:200` — "Tidy a mod installed loose" has been **hidden since 2026-12-04** ("until it works for every mod"): reproduce with a loose mod, decide enable-or-document with evidence; (b) `game/porttext.c:1049` — Car Tool says "Creating a car comes in a later version" (`docs/CAR_TOOL.md`): decide implement-a-minimal-scope vs documented-limitation by evidence and effort, smallest correct decision recorded.
  - **Acceptance:** both carry a recorded decision with the reproducing evidence (or a documented blocker). **Depends on:** Y2 (the loose-mod work shares its fixtures).

### Workstream Z — Verification parity and depth (P1)

- **Z1 [ ] P1 — CI preflight re-evidence at the final HEAD.** `./scripts/ci_preflight.sh --mode normal` → `PREFLIGHT_RC=0` with every step's line (libFuzzer ×2 still skipped-with-reason until Z2), limits block present (W9). Run it **at the plan's final HEAD** (re-run if a later commit lands).
  - **Acceptance:** one log with `PREFLIGHT_RC=0` and no unexplained skip. **Depends on:** X3 (so the check_all/doc_refs fixes are in the run).
- **Z2 [ ] P1 — libFuzzer local parity.** Investigate getting clang without root: `dnf download` (worked for V5's sanitizers), existing LLVM pieces (`clangd`/`clang-check` ship here — does a full clang driver exist somewhere?), a pip/conda wheel, or `zig cc -fsanitize=fuzzer` alternatives. If obtainable: both libFuzzer steps run in `ci_preflight --mode normal` locally (record versions); if not: record exactly what was tried and what blocks it — hosted runs remain Q7-blocked.
  - **Acceptance:** either the two steps PASS locally, or a precise negative result with every attempt logged. **Depends on:** nothing.
- **Z3 [ ] P1 — required-checks ↔ CI contract audit.** Verify `docs/CONTRIBUTING.md`'s Required-checks table against the scripts (flags, budgets, modes) and against `.github/workflows/build-check.yml`; fix whichever side is wrong. Explicitly document the two known drifts: `build-pc.yml` has **no local equivalent** (gated only by the external U-set) and CI pins Python/zig/zlib/Lua versions while local runs use host inputs.
  - **Acceptance:** table matches reality; drift recorded where a contributor would see it. **Depends on:** the code sweep's CI findings (available).
- **Z4 [ ] P1 — `check_all.py` full run at HEAD.** The "everything in one command" tool (CONTRIBUTING) gets its first full exercise since S1: `python3 -I tools/check_all.py` at the final HEAD — every step PASS or skipped-with-reason (site_stats/gen_ui_data/vpk are expected skips: absent upstream tools) — plus the run also listed in AGENTS' command set if it earns that (X3a adds `--mode` first).
  - **Acceptance:** `evidence/z4_check_all.log` with a green summary; AGENTS command list updated or a recorded reason not to. **Depends on:** X3a, X3b.
- **Z5 [ ] P1 — RF1 smoke roster parity.** If `scripts/smoke_rf1_wine.sh` lacks `scripts/smoke_gtr2_wine.sh`'s `--cars`/`--tracks` roster options, add them with identical semantics (enumeration file, `--skip-done` indices, per-case verdicts) so the RF1 canary can be swept too.
  - **Acceptance:** `--cars all` enumerates the RF1 install's cars; shellcheck clean; serial gate path unchanged. **Depends on:** W13 (already `[x]`).
- **Z6 [ ] P2 — RF1 roster sweep.** All RF1 `.car` files on Toban_Long at `--jobs 3` (calm load) with `--skip-done`; summarize with the W11 classifier (INTERRUPTED-aware); triage every non-PASS exactly like W2 (re-run once, record verdicts).
  - **Acceptance:** RF1 roster table with verdicts and zero unexplained FAILs (or the explicit notes-only closure). **Depends on:** Z5.
- **Z7 [ ] P2 — full second-track sweep: all 145 cars on 4Zhuhai.** W10's 10-car sample at full scale (shipped-HAT fallback ground path) — `--cars all --tracks 4Zhuhai --jobs 3 --timeout 180 --skip-done`, fresh LOGDIR, calm load; summarize + triage like W2.
  - **Acceptance:** 145-row table on 4Zhuhai; every non-PASS dispositioned. **Depends on:** W10's sample (already `[x]`); run when no other sweep owns the displays.

- **Z8 [ ] P2 — benchmark matrix completion (the archive's orphaned J8).** J8 stayed `[~]` through the archive split: finish it — peak RSS/IO for a build, smoke timings serial vs vs `--jobs 3`, zig build timing — with `--nice`/`--ionice` defaults, and put the user-relevant numbers in `CAPABILITIES.md` (AGENTS' benchmark rule: measure before/after, keep only proven wins).
  - **Acceptance:** a recorded matrix under `evidence/z8_bench/` + the CAPABILITIES numbers; no behavior change. **Depends on:** Z1 (run after the preflight so both share a calm-host window).

### Workstream AA — Multiplayer verification (P2)

- **AA1 [ ] P2 — knowledge topic: multiplayer in this checkout.** `docs/MULTIPLAYER.md` (inherited) records steps 1–5 done in the shared engine (DHT internet list, hole punching, dedicated server, host migration) and step 6 + BitTorrent open — **none of it exercised by any gate here**. Write `knowledge/topics/multiplayer-state.md`: what the steps mean in Open-GTR2, what is testable on this host, what needs two PCs/Internet lines/Vita/Android (external), the net tools (`netsim.py`, `netgap.py`, `natsim.py`, `netdht/`) and how CI's `netfuzz` covers the protocol; index it in `knowledge/INDEX.md`.
  - **Acceptance:** topic + INDEX row; a fresh-session question about multiplayer resolves. **Depends on:** nothing.
- **AA2 [ ] P2 — two-instance race smoke PoC (one PC).** MULTIPLAYER.md's step 2 first trial was "two `rfpc` on one PC": script or rigorously documented manual steps for two instances racing together on this host — each with **its own X display and its own wine prefix** (V6's rules; §13's no-broad-kill rule), direct-IP/loopback connection, `session: Race begins` in **both** logs as the pass line; keep it a PoC (menu automation depth is explicitly out of scope unless it falls out cheaply).
  - **Acceptance:** a repeatable PoC with both logs green, or a documented blocker naming the exact failing step. **Depends on:** AA1.
- **AA3 [ ] P2 — netsim trial (if AA2 works).** Run the port's loss/latency simulator (`tools/natsim.py` relay) between the two instances at recorded profiles; capture behaviour + `netgap`/`netsim` output as evidence; no pass/fail gate — it is characterization.
  - **Acceptance:** a recorded trial with the tool's output, or a note that AA2 blocked it. **Depends on:** AA2.
- **AA4 [ ] P2 — record the untestable set.** Two-PC/Internet-line trials (the author's tester's), Vita/Android (step 6, upstream), BitTorrent (open upstream) → recorded in AA1's topic and the `CAPABILITIES.md` multiplayer limits line, so no doc implies verified multiplayer support.
  - **Acceptance:** CAPABILITIES states the verified-vs-untested line; `check_docs --mode full` OK. **Depends on:** AA1.

## External / deferred / shelved (recorded — never attempted)
- **Q7** (GitHub Actions — cancelled by decision), **R8** (GitHub settings — user note 2026-12-13), **U1–U3** (no Windows host — user note 2026-12-13, covers `docs/PLAN.md:40` and `build-pc.yml` local parity), **SECURITY.md**'s GitHub-only reporting flows (same R8 blocker — no action while GitHub is unavailable).
- **Tagging / `VERSION` bump** — shelved by user decision 2026-12-14 (no to-do; revisit only on a fresh explicit request).
- **Y4** fires only on a crash-loop recurrence; **AA two-PC/Internet trials** are the external tester's; **Y1(c)'s** visual-parity captures need the real game on a host we do not have.

## Session handoff
- **Resume here:** work **X3 → Z1/Z4** (code fixes, then preflight + check_all green) in parallel with **Y3** (cheap scan) and **Y2** (mod flow) — then **Y1(a)** the fidelity audit (the big one), **X1/X2** as their inventories arrive, **Z2/Z3**, **AA1→AA4**, **Z5→Z7** (sweeps last, when no other run owns displays/CPU), **X4**, **Y5**. At the plan's end: gates re-evidenced at the final HEAD, release rebuilt at that commit (V8 ordering), then the mission is complete — push only on a fresh explicit request.
- **Running rules of engagement:** never edit a script while it is executing; start long runs `background: true` and end the turn (the notification resumes work); sweeps at `--jobs 3` when load > 2; kill only your own job's processes/displays/prefixes.

## Evidence index (key current paths)
- Roster (W): `evidence/roster/` (`sweep/` 145 verdicts + logs, `cars_summary.md`, `second_track.md`, persist/clamp/summarizer tests), `evidence/w11_summarize_test.txt`, `evidence/rf1_persist_test.txt`, `evidence/w12_w14.log`.
- Release/provenance: `evidence/final_release_rebuild.log` (rebuilds at `a35b801`, `f435fdd`, `9df9dae` — all `verify: PASS`, `BUILD_INFO == HEAD`).
- Gates: `evidence/w12_w14.log` (W12: RF1 2/2, GTR2 3/3, check_docs full), `evidence/v3_gates_at_final_head.txt`, `evidence/gates16_ci_at_4353407.txt`.
- New this plan (create as tasks run): `evidence/inv_docs_*`, `evidence/inv_knowledge_*` (the sweeps), `evidence/x3_*`, `evidence/y1_fidelity_gaps.md`, `evidence/y2_mod_flow.*`, `evidence/y3_trk_scan.txt`, `evidence/z1_preflight_at_head.txt`, `evidence/z4_check_all.log`, `evidence/z6_rf1_roster/*`, `evidence/z7_second_track/*`, `evidence/aa1..aa3/*`.
- Older paths cited by archived tasks live under `evidence/` as named there; all of it is **machine-local and deliberately uncommitted** (discipline §9 — 129 citations in the archived mission resolve outside the repo, a recorded decision).

## Active blockers and risks
- **External set (never attempt):** Q7, R8, U1–U3, SECURITY.md's GitHub flows; no Windows host; no GitHub account.
- **Host:** bursty load (sweep `begin=0`/floor victims — re-run when calm), NPROC ceiling (clamp/self-raise in place), no `clang` (Z2), no sudo assumed.
- **Provenance rule:** every new commit moves HEAD past the packages' `BUILD_INFO` — rebuild at the final commit before closeout.
- **Scope risk:** Y1 (fidelity) can sprawl — keep it gap-list-driven; record anything needing the real game as external instead of guessing.

## Definition of done (closeout checklist for this mission)
- [ ] Every task above is `[x]` with its acceptance evidence, or explicitly `[!]` recorded as external/conditional.
- [ ] Gates 1/2/5/6 re-evidenced at the plan's final HEAD; gate 3's packages rebuilt at that commit (`BUILD_INFO == HEAD`); gate 4 recorded external (U1).
- [ ] `check_docs --mode full` `status=OK errors=0`; `check_tracked_assets` green; tree clean.
- [ ] `CHANGES.md` + `knowledge/CHANGELOG.md` + `knowledge/INDEX.md` carry the user-visible outcomes of this plan.
- [ ] Handoff/status rewritten to the closeout state; **push only on a fresh explicit instruction** (currently 1 unpushed at `9df9dae`).
