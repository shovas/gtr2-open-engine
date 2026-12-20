# WISDOM.md — agent-level principles, preferences, and aspirations

This is the durable "how we want to work and what we're aiming at" file for agents working in this
repository. It complements (never replaces) `AGENTS.md` (binding rules), `docs/MISSION.md` (the
current plan), and `docs/AGENT_EXECUTION_DISCIPLINE.md` (execution mechanics): those say **what must
be done**; this file records **judgment** — principles, preferences, best practice, and aspirations
distilled from prompts and experience.

**Maintenance rule:** at each substantive task, scan the prompt (and your own conduct) for wisdom
candidates — a user decision, a preference expressed, a lesson that would have saved a failed
attempt, an aspiration worth steering by. If it is durable (not one-off, not already covered by a
binding rule), record it here with its date and origin. If it hardens into a rule, promote it to
`AGENTS.md` instead and leave a pointer here. Never record anything speculative as if settled.

## Aspirations (the north star)

- **The objective:** a complete, open-source, 64-bit **drop-in replacement engine for GTR2** that
  faithfully reproduces the original's functionality, simulation, appearance, and player experience
  — not a spiritual successor, not a "compatible-ish" port. Fidelity to the original *is* the
  feature. (Mission: `docs/MISSION.md`.)
- **Faithfulness over convenience:** when our engine and the original disagree, the original is the
  truth — even when the original's behavior is quirky. Quirks are reproduction targets, not bugs to
  "clean up", unless a mission gate says otherwise.
- **Evidence-backed confidence:** every claim of support, fix, or parity should be reachable from a
  reproducible command and a saved artifact. We would rather say "untested" honestly than imply
  support we have not shown.
- **The reference is runnable:** the original GTR2 itself must stay runnable under Wine as the
  yardstick for differential testing (M1, achieved 2026-12-16) — without a live original, "faithful"
  degenerates into opinion.

## Principles (how decisions get made)

- **Clean-room is non-negotiable.** No original game code, assets, or decompiled output enters this
  repo. Behavior is justified by observable evidence from legally owned copies. When torn between
  speed and provenance, choose provenance.
- **Six gates never weaken; milestones are separate.** Acceptance gates are the contract. Gameplay/
  fidelity milestones (M1–M7) track progress but must never be substituted for, or used to lower, a
  gate. Parking an item is allowed only with a visible `[!]` and a written reason.
- **Distinguish failure classes before acting** (user, 2026-12-16): a *host-induced failure*, an
  *inherited content limit*, and a *real defect* demand different responses — misclassifying any of
  them wastes the session and pollutes the record. Same for Windows-flavored blockers: classify
  LOCAL / WINE / WINE-EXTEND / PARTIAL / NATIVE / OTHER with evidence; never say "requires Windows"
  from one failed configuration.
- **Research known solutions first, then experiment** (AL1 amendment): a time-boxed pass over
  documented community knowledge (Proton issues, WineHQ, PCGamingWiki, the reference toolkit) before
  hands-on debugging. The AL1 journey proved its worth — the crash we hit was already documented,
  byte-identical, with the fix known.
- **One variable at a time, bounded search.** When a stack has several plausible failure points
  (config gate → engine crash → renderer), isolate and solve them in order, with bounded loops
  (fixed candidate lists, timeouts everywhere) instead of open-ended poking.
- **Preserve historical records.** Prior acceptance results (e.g., AI7) stay as recorded; new work
  continues them, never rewrites them. History — git and mission — is for auditing and recovery:
  fix forward, don't erase.
- **Success bar = the real outcome, not the proxy.** Reaching a config screen is not a reference
  environment; a main menu is not yet a race session. Define the bar as the user-visible outcome
  (a functioning race session) and keep going until it is met or an irreducible external dependency
  is named with evidence.

## Best practice (how work actually goes here)

- **Cooperation is memory, not chatter** (2026-12-16; structured-board update 2026-12-19): with several agent sessions in one checkout, the durable shared memory is the protocol, the helper-validated JSON board, and committed guidance. Read [`docs/multi-agent-protocol.md`](docs/multi-agent-protocol.md), inspect [`docs/agent-board.json`](docs/agent-board.json) with `python3 macp_board.py status`, and claim files/resources through the helper before editing. Keep claims, locks, work-unit state, guidance responses, and handoffs current.
- **End-to-end ownership:** investigate → implement → verify, with evidence saved in the same task
  that produces it (the shared `/tmp` is purged on a schedule; acceptance-critical artifacts must be
  copied into the repo or `../` immediately).
- **Evidence discipline:** every experiment gets a named directory, a config backup before mutation,
  screenshots + OCR (or logs) per step, and a recorded outcome — including *negative* results
  ("pre-seeding Config.ini does not skip GTR2Config" is knowledge too).
- **Bound everything:** `timeout` on every external call (X servers, OCR, game launches), fixed
  candidate lists for searches, `pkill -x` by exact name (never `-f` with a self-matching pattern),
  and one X display + one wine prefix per concurrent slot.
- **Encode a working recipe the first time it works.** The moment a manual sequence succeeds, turn
  it into a repo script with a machine-checkable verdict (`scripts/original_gtr2_launch.sh`:
  `VERDICT=MENU`, RC=0) — that is what makes an achievement reproducible for the next session.
- **Small, deterministic, measurable changes**; measure before/after; keep only proven net wins.
  Parallelize independent work; throttle logs; default `nice`/`ionice`.
- **Wait by ending the turn** — background jobs resume you via completion notification. Never
  sleep/poll (documented traps: Xvfb wedges, SIGPIPE, `pgrep -f` self-match).
- **Rootless by default:** missing system tools get installed user-scoped (e.g., `dnf download` +
  `rpm2cpio`, release tarballs into `${TMPDIR:-/tmp}/open-gtr2`) — no root required, nothing
  machine-absolute in tracked files.

## Preferences (style and taste)

- **Wine-first Windows policy** (user, 2026-12-16): the absence of native Windows must not become a
  general-purpose blocker. Reuse existing Wine environments, verify the *actual* renderer with
  tools (`nvidia-smi`/`vulkaninfo`), record backend+driver with evidence, and build local tasks for
  the portions that can proceed. Full vocabulary: `knowledge/topics/wine-first-windows-testing.md`.
- **Relative paths always**; machine-local paths only as `${TMPDIR:-/tmp}/…` or `$HOME/…`, and
  absolute paths only in end-user docs where unavoidable.
- **Documentation is part of completion:** after a meaningful change, update only the impacted docs,
  distinguish implemented/experimental/partial/unsupported/planned, and never imply unverified
  support. Changelog entries are user-visible outcomes, not dev activity.
- **Prefer the project's own tools** (`scripts/lib_scratch.sh`, `check_docs`, `check_limits`,
  `check_tracked_assets`) over ad-hoc shell one-offs when they exist.
- **Ask only when a decision is genuinely the user's;** otherwise decide with best judgment, record
  the rationale, and keep moving — the stage rules already delegate everything not explicitly
  reserved (push, tag, VERSION, `--mode full`).

## Hard-won lessons (from failed attempts — cheaper than repeating them)

- **Wine registry views matter:** a 32-bit game reads the 32-bit view; writes to the 64-bit view
  look successful and change nothing (`/reg:32`).
- **Reported VRAM gates are renderer gates:** "Hardware Error: video memory" under WineD3D/llvmpipe
  means 0 VRAM reported — game-local DXVK (real GPU VRAM via Vulkan) is the fix, and it doubles as
  the hardware-rendering path.
- **A saved config is not a valid config:** `VIDEOMODE` indexes are only valid against the mode list
  of the setting that saved them; mixing them reproduces the known `GTR2.exe+0x19d46c` crash.
- **Read-only inherited permissions silently disable diagnostics:** the test copy's `UserData` could
  not write trace/minidump files until `u+w` — "no evidence exists" often means "evidence could not
  be written", not "nothing happened".
- **Window enumeration needs intent:** the first window in an X tree is plumbing (1×1, helper
  sockets), and `import` needs decimal window ids — capture the *titled main window* explicitly.
- **Orchestrating scripts must pin shared resources:** two scripts each picking "a free display"
  independently will disagree; pass the display (or prefix) explicitly between them.
- **Keyboard input "doing nothing" in a game is usually the PROFILE, not focus** (2026-12-16, user
  tip): GTR2's `Shovas.PLR` had `Basic Controls="2"` (JOY1 wheel from the original machine — no
  device here) with `Accelerate="(1, 4)"` on a joystick button, and Ignition/Starter unbound
  `(0, 89)`. No amount of XSetInputFocus/xdotool fixes that. Read the `Control - *` lines in the
  active profile FIRST; the reference toolkit's byte-preserving keyboard edit (game closed) is the
  proven fix. Also: a car needs **ignition (T) + starter (S)** before throttle moves it.
- **Compatibility notes are hypotheses, not instructions** (from user-supplied GTR2 notes,
  2026-12-16): a "missing DLL / install redistributable" note targets *native Windows* — verify the
  executable's actual imports and what Wine already provides as builtins before installing anything;
  record the verification next to the note so the next session doesn't re-derive it.
- **Never read measured values from large images the vision pipeline downscales** (AM1, 2026-12-16):
  a 1420×582 contact sheet of speed digits read as "0,0,0,58,0…" while the same frames' native
  140×95 crops showed "57,86,142…" — plausible-looking garbage. Stitch ≤6 native-resolution tiles
  per image (140×570) and read those. Related: **verify an OCR returns non-empty before building a
  pipeline on it** — tesseract failed on GTR2's stylized dash font with every engine/PSM/mask/
  inversion tried; a silent empty string is indistinguishable from "speed is zero" unless checked.
- **Don't take the first sample past a threshold when the sample grid is coarse** (AM1): the
  port's carlog grid was ~1.45 s, so "first ≥100 km/h" overstated t100 by up to a full grid step
  (run3: 4.05 s vs interpolated 3.38 s). Interpolate between the bracketing samples — and mind that
  interpolation assumes a smooth ramp across the interval.
- **Match the measurement to the physics of the test** (AM1): a 0–100 run needs a long straight —
  the pit-exit start dead-ended into a wall at ~58 km/h in all three first attempts (no steering
  input). The start location is part of the experiment design, not just the instrumentation.
- **A verify-immediately-after-write check races with asynchronous flushes** (fresh-prefix setup,
  2026-12-16): `wine reg add` returns success but wineserver flushes `user.reg` *later* — the
  check right after it failed on a prefix that was correct seconds later (setup AND doctor both
  FAILed on a healthy environment). Wait-and-retry (bounded) after registry writes; never treat
  an immediate post-write read as proof of failure without re-reading after a pause.
- **Reuse your own leftovers before allocating new resources** (launcher display fix, 2026-12-16):
  the launcher only searched for *empty* display slots while 7 stale Xvfb — all ours, all alive —
  exhausted the list, so "no free display" on a machine full of usable displays. Inventory your
  own leftovers first (`pgrep -u $UID`), reuse them, and only then allocate fresh ones —
  otherwise resource leaks compound until they block the very task that created them.
- **A quiet flag is not a headless mode** (VC++2010 redist under Wine, 2026-12-16): `/q`
  suppresses *UI text*, not window creation — the installer still opens a window and aborts
  with "no driver could be loaded" when `DISPLAY` is unset, installing nothing while exiting
  0-ish-looking. When a Wine-side installer "runs but changes nothing", suspect a missing
  display first and capture its output instead of discarding it.
- **If fixing the measurement collapses the variance, the variance was the method** (AM1/M2,
  2026-12-16): the port's 0–100 spread went 0.23 s → 0.03 s the moment t0 became an interpolated
  crossing on a 0.25 s clock grid instead of "first sample past a threshold" on a ~1.1 s
  frame-modulo grid — and the headline delta halved (−0.46 s → −0.21 s) with it. Before
  interpreting any between-engine delta, ask whether each side's estimator error is smaller
  than the effect; a coarse grid's quantization masquerades as run-to-run physics variation.
- **Anchor timing measurements to the physical effect, not the command** (AM1): with t0 =
  motion onset (video frame-diff) the original's 0–100 came out **invariant to when the key
  was pressed** (keydown at +1.5 s → t0 2.7; at +0.3 s → t0 1.5; both t0_100 = 3.97 s) even
  though the key itself has a ~1.2 s input-to-motion latency under Wine. Command timestamps
  inherit every filter in the input path; effect timestamps cancel it.
- **When a Windows game crashes, decode its minidump before speculating** (2026-12-16): GTR2 writes
  `UserData/Log/Minidump/*.dmp`; the reference toolkit's stdlib-only `gtr2_ui/minidump.py` gives
  exception code, faulting offset, registers and stack in seconds — two "mysterious hangs" became one
  precise offset, which then matched a known Proton issue's fix exactly. Symptom-only debugging
  (click forensics, screenshot diffs) burned far more time than the dump did.
- **Search the game's compatibility lore with the crash offset AND the symptom** (2026-12-16): the
  reference docs knew one crash offset but not ours; the Proton issue had our exact failure class but
  never mentioned offsets — pairing "GTR2 crash menu summary Wine" found it. Community reports
  (Proton #3343, WineHQ, PCGamingWiki) are evidence, not trivia: one comment prescribed the whole
  fix (native `d3dx9_41`+`d3dx9_31`, `HLSL_IR_LOOP`).
- **Reverse-engineering knowledge must be written down durably and cumulatively** (user policy,
  2026-12-16): every disassembly/debugging session gets recorded — addresses, method, evidence —
  in a per-binary knowledge topic (`knowledge/topics/gtr2-binary-reverse.md`). RE work that lives
  only in chat or scratch files is wasted work; the goal is compounding understanding that may
  eventually approach full decompilation of the target.
- **`trace.txt` shows the last SUCCESS, not the crash** (2026-12-16): with `-trace=100`, the final
  lines are the last calls that completed — the fault is elsewhere. Decode the minidump for the real
  faulting instruction, then use the trace only to establish what had already succeeded.
- **In the two-agent loop, status is the channel — commits are not** (2026-12-17; structured
  board update 2026-12-19): the Planner reads committed JSON session/unit state and evidence
  through the helper; commits on an `in_progress` unit are not completion-review triggers.
  Nine completed harness batches once stayed invisible for two hours because the unit was
  never marked active and the session summary was stale. Set unit state at the start of work,
  refresh session notes at turn boundaries, and record the commit/evidence trail. The Planner
  cannot infer meaningful progress from Git alone, and silence is not consent.
- **Planner guidance should be a runnable experiment design** (user, 2026-12-19): identify the
  decision and competing explanations; exhaust relevant existing evidence first; specify setup,
  controls, measurements, validity gates, confounds, sample counts and analysis; define outcomes and
  the next branch for each result; give a bounded fallback when the preferred path fails. Research
  unfamiliar methods and cite sources. A direction such as "investigate X" is incomplete when the
  planner can define a concrete discriminating test. Make the guidance detailed enough that a worker
  can execute it without rediscovering the reasoning.
- **Forward guidance, completion review, and bump exchanges have separate jobs** (user, 2026-12-19): publish complete, versioned Planner guidance before advertising it; Workers record acknowledgement, application, or evidence-based deviation. Review only completed work units. When a Worker is blocked, commit the blocker report; when a Planner has no meaningful new progress and the Worker could benefit, commit a responsive bump plan. The other role reviews and responds. A bump does not complete or review the work unit.
