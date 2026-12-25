# Driving School original UI observations (Wine, 2026-12-25)

Read-only observation of the writable GTR2 test copy's UI; captures under `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_original_ui/`.

1. Main Menu `DRIVING SCHOOL` opens four tabs: `THEORY`, `TRACK WORK`, `FIA GT`, `ASSISTS`.
2. Track Work category `Circuit Coaching - Brno` displays location `Brno 2004`, player car `Saleen S7-R`, and challenge count `0/7`.
3. `START` opens the challenge list: `Sector 1..5`, `Lap Challenge, Level 1..2`; default lesson Sector 1 displays:
   - `Brno Sector 1 - Start through T1`
   - Difficulty Moderate; setting Early Afternoon, Dry
   - Pass: reach the goal no more than 1 second behind instructor
   - Gold Gear: beat instructor to goal line
   - bottom controls `ATTEMPT`, `TRAIN`, `OBSERVE`.
4. Clicking `TRAIN` (client around 1170,952) entered a Saleen cockpit launch/countdown state (`TIME LEFT 00:15.381`, `GO!`, green line on road). No attempt was driven to result; later this session the timer reached 0.000 and stayed in the cockpit. Thus Train is distinct from merely selecting a lesson, but its no-result/completion semantics are not yet established. ATTEMPT and OBSERVE were not clicked in this observation.
5. The UI flow itself was driven with the original GTR2 window; screenshots include main menu, school page, Brno category, challenge list, and Train cockpit. No game assets/configs from the read-only original install were changed; test copy profile was restored after the run.

## Port comparison and status
Port's B8 attempt path now parses the same Brno Sector 1 metadata and first pose, logs initial speed, and shows lesson feedback. The scripted test diverged quickly without steering and never reached pass/fail. Original UI evidence supports keeping ATTEMPT/TRAIN/OBSERVE distinct; do not map all three to identical evaluator behavior without further observation. Slice remains experimental/incomplete.

## Process lifecycle robustness note
The original UI session was launched with `runtime_with_lock.sh` and `original_gtr2_launch.sh --keep --wait-exit`; after ATTEMPT/Train probing, the exact owned writable-copy GTR2 PID was sent SIGTERM (the game did not respond to Alt+F4). The attached launcher then reported exit and the runtime wrapper removed its lock. This validates the new wait/cleanup path; future probes should still prefer the in-game Exit menu, with exact-PID termination as a bounded fallback.

## ATTEMPT entry and shutdown probe (2026-12-25)
A second supervised original-GTR2 run selected Brno and clicked ATTEMPT. The game entered
the Brno cockpit and displayed the challenge cue `Hold down Accelerator`; after the short
probe, Escape opened the pause overlay with `Try again / Replay / Return to Garage / Continue`
(`Return to Garage` highlighted). Keyboard Return and a mouse click did not leave that overlay;
launcher timeout (180 s) ended the process. This confirms ATTEMPT enters the challenge cockpit,
but not result/pass/fail or clean return behavior. OBSERVE remains untested.

Process-lifecycle evidence: launched through `runtime_with_lock.sh` and
`original_gtr2_launch.sh --keep --wait-exit`; log recorded menu, wait, timeout exit rc=124,
then wrapper rc=0 and `docs/locks/runtime.lock` was removed. The test-copy profile backup was
restored. A stuck ImageMagick capture from a prior attempt was force-stopped by its exact PID;
future screenshot calls verify nonempty window id and use `timeout`.

## OBSERVE navigation retry (2026-12-25; inconclusive)
The retry did **not** capture the expected lesson challenge list before entering the cockpit:
the file named `challenge_list.png` shows the Brno circuit map (`BRNO MASARYK CIRCUIT (2004)`),
and the later cockpit captures show a blue road line but no lesson label or OBSERVE-specific
indicator. Since the selected button was never verified, neither the line nor the cockpit can be
attributed to OBSERVE. Keep OBSERVE semantics **untested**. Captures are under
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_original_observe_20261225/`.

Lifecycle caveat: the interaction helper returned before the separately backgrounded
`original_gtr2_launch.sh --wait-exit` process exited, so `runtime_with_lock.sh` released its lock
while GTR2 was still alive (confirmed once from the process list). Do not repeat this launch
pattern. A future probe must keep the launcher attached inside the lock-owning command through
game exit, and verify both the expected challenge-list screen and focus before clicking OBSERVE.

## Focused OBSERVE retry (2026-12-25; still inconclusive)
The corrected, attached run reached the school page and Brno category (OCR read `Location: Brno
2004`). Six seconds after pressing START, the capture still showed the Brno circuit map rather
than the challenge list. The OCR guard therefore did not click OBSERVE. The launcher then reached
its 150 s timeout (`rc=124`); the lock was released after launcher exit, and the profile files
matched the pre-run backup. This confirms the focus/lock lifecycle but adds no OBSERVE behavior
evidence. The next UI probe must wait for the challenge-list marker (not a fixed short delay);
avoid further blind retries until that transition is reliably detected. GPU record: GTX 1060,
driver 580.196.11.
