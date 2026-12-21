# G003 - original harness engine-start flake: instrument and prevent, do not retry

- **Guidance ID:** G003
- **Status:** CONSUMED
- **Published:** 2026-12-20 20:55:00 −0500
- **Updated:** 2026-12-21 16:00:00 −0500 (§7 review: F0 applied `3361deb`, accepted 5/5 `1201fb9`; status CONSUMED — original runs unblocked)
- **Author:** Planner
- **Scope:** `scripts/am_diff.sh` original-arm engine ensure (lines ~904-948); unblocks T25, all AM2 original rows, G002's original arm, AO5 and AO4 original captures
- **Source commit:** `84aff56` (board revision 51 opened at `c53e908`)
- **Evidence base:** verified by the Planner read-only this session against `scripts/am_diff.sh:880-948`, `game/hat.h`, `game/track_gdb.c`, and the worker's `evidence/` set this evening; inference is labelled.
- **Supersedes:** the "bounded offline stall pass" instruction in G001 §4 (the worker's offline pass reported it blocked - it is not blocked)
- **Superseded by:** none

## 1. Why this is now the top item

Every original-side measurement since T24 is queued behind one script path: T25's 20 Hz launch arm, all AM2 original rows (the worker's entire breadth campaign is port-only because of it), G002's original arm, AO5's both-side visual captures, AO4's original weather runs. Port-side breadth is *preparation*; original arms are *answers*.

Two beliefs the worker holds are wrong, and both are checkable:

- **"Blocked offline."** The failing path is in `scripts/am_diff.sh`, our own editable script, and the original game itself runs under Wine here - T24 obtained n=3 original runs through this very harness. The flake is intermittent, not structural.
- **"Only the restart path fails."** Correct, and that is the clue: T24's runs all took the *healthy* path ("engine already ran - braking back"). The flake appears only when the engine stalls on the brake-back step. The protocol *provokes* the failure it then fails to recover from (see H4).
- **The probe is self-inflicted (new, F0).** On the healthy path the engine is already running at the grid after the formation-lap skip (that is why T24's runs took "engine already ran"); the script then presses `a` 0.4 s only to *check* that the engine is alive, has to brake to a standstill (`z` 2 s) because the car moved, and that standstill is the documented stall trigger. The view loop just below (`am_diff.sh:953-980`) already detects a lit speedo by orange pixels in the speed box - a **read-only** engine-alive test that moves nothing. So on the healthy path, do not poke the car at all (see F0).

**Environment (Planner-verified 2026-12-21 00:40, not a blocker):** the original harness assets are present - `$HOME/wine/bin/wine`; `game-installs/GTR2Steam` and `wineprefix-gtr2` under `${TMPDIR:-/tmp}/open-gtr2`; `/tmp/open-gtr2/xdotool/usr/bin/xdotool` (the script's `X` path); `build/telemread.exe`; Xvfb, xwininfo, ImageMagick, tesseract present; `/tmp` has ~30 GB free (scratch ~21 GB of the 32 GB soft limit). Start with one smoke original run to confirm the game still launches, then Phase 1.

## 2. What the code actually does, and the three untested assumptions

Per run, after formation-lap skip and one `windowfocus --sync` (`am_diff.sh:905`):

1. Probe: throttle tap `a 0.4`; "moved" = screenshot AE diff > 5000 px.
2. No motion -> `t` (ignition, a **toggle**), 1 s, `s` 0.15 s tap. Motion -> `z` 2 s **brake to standstill** (this is the step that stalls, per the script's own comment at `:924`).
3. Re-probe `a 0.3`: moved -> alive -> `z` 0.8 s back. Not moved -> log *"engine STALLED by the brake - starter S (ignition still on)"*, hold `s` 2 s, wait out the documented ~1.2 s auto-crank, probe3 -> still no motion -> **`fail "engine still dead after starter S - protocol cannot continue"`** (run90's abort).

The failure message asserts things the script never observed:

- **A1 - focus.** probe2 and probe3 have **no re-focus**. The code's own comment (`:903`) documents focus loss as a cause of false "engine dead" - because the probe is a *screenshot diff*, a static-but-unfocused window reads as a dead engine. A false negative at probe3 aborts the whole protocol. OCR/convert work between focus and probe takes seconds.
- **A2 - ignition state.** *"ignition still on"* is inferred from the fact that the script pressed `t` earlier - but the script itself says `t` is a toggle (`:936`), and stall behaviour or any stray key can flip it. If ignition is actually off, `s` alone **can never** start the engine, and the current code deliberately refuses to press `t` here. This assumption is unverifiable as written.
- **A3 - crank timing.** The stalled engine auto-cranks ~1.2 s after the next throttle press (documented at `:925`); the fixed `sleep 1.5` before probe3 raced it at least twice before. Still a timing race, patched by widening a sleep rather than by observing the crank.

**H4 - prevention (the highest-value single change).** The stall is caused by our own brake-to-standstill. Holding throttle *during* the brake (`z` + `a` together) keeps rpm above the stall threshold, which removes the restart path from the protocol entirely instead of making recovery reliable.

## 3. The bounded unit (two phases, one session)

**Phase 1 - instrument (script-only, no game code, one afternoon):**

- Log every `orig_key` with epoch timestamps to `run$i/keys.log`.
- Record the **numeric AE value** for pre/probe/probe2/probe3 (not just pass/fail) and save the dash-region crop at each probe (the view-box crop machinery already exists at `:957`).
- `windowfocus --sync` immediately before **probe2 and probe3** as well; log the focus state if obtainable.
- Re-run the previously-failing configuration **N=5**. Classify each attempt into exactly one of: `focus-lost`, `dark-dash`, `lit + crank-no-catch`, `healthy`. The classification is the deliverable - an intermittent unexplained abort becomes a counted failure mode.

**Phase 2 - one factor at a time, in this order, N=3 each:**

- **F0 (do this first — the simplest and likely sufficient fix): observe the dash, don't poke the car.** In `am_diff.sh`'s engine-ensure block (904-948), replace the throttle-tap probes and the `z` brake-back on the healthy path with the existing read-only speed-box orange-pixel check: after `windowfocus --sync` and the formation-lap skip, run the view loop (953-980) first. If any of the 10 views shows a lit speedo box, the engine is running and the car has not moved - go straight to the timed sequence. Only if all 10 views are dark: press `t` (ignition), wait ~1 s, `s` 2 s (starter), wait, then re-run the view loop. (Verify in the smoke run that Shift_L still changes camera views with the engine off; if it does not, keep the old probe as the fallback only when the first view is dark.) This removes the stall source (brake to standstill) and the motion-screenshot false negatives (focus loss) instead of recovering from them; expect the 5/5 acceptance on the first try. Keep Phase 1 logging if the first fix does not take.
- **F1** re-focus before probe2/probe3 (if Phase 1 shows `focus-lost`).
- **F2** conditional ignition: press `t` before `s` **only when the dash crop reads dark** (pixel test on the saved crop), never blindly. This repairs A2 without toggle risk.
- **F3** starter + throttle together (hold `a`, then `s` 2 s).
- **F4** throttle during the brake-back (`z` + `a`) - prevent the stall at its source (H4).
- **F5** longer post-starter observation wait (A3), only if the crank race is what Phase 1 shows.

**Regression gate after any change:** one run must still take the healthy "engine already ran" path with no new steps - the fix must not slow down or disturb the runs that already pass.

## 4. Acceptance and fallback

- **Fixed:** 5/5 consecutive original runs pass the engine ensure with no protocol abort; `keys.log` shows a single classified path. Record the exact working sequence in `evidence/am_brake/original_engine_ensure.md` and update the script's comment block so the knowledge lives with the code.
- **Not fixed within the budget:** record the deterministic condition (which classification, exact AE values, dash state, focus state, the last 10 lines of `keys.log`) and adopt the standing fallback - **autopilot launch** - with the flake then a labelled known limitation, not an open mystery.
- **Budget:** at most ~15 original run attempts in this unit; reuse the existing prefix and X display; no port engine changes; no changes to the working healthy path.

## 5. What not to do

- Do not retry the same sequence hoping it passes - by construction the current logs cannot tell you *why* it failed.
- Do not press `t` unconditionally in the restart path (A2's toggle risk) - F2 is conditional on observation precisely for this reason.
- Do not widen into general harness rework. One factor at a time, N=3, classify every attempt.
- Do not start G002's original arm or any new original capture batch before this unit lands - they will all hit the same abort.

## 6. Done-when and handoff

- Done when: Phase 1 classification exists for N=5; either the fix sequence passes 5/5 or the deterministic condition + fallback is recorded; the healthy path regression holds; `evidence/am_brake/` holds the record.
- Response needed: `ACK`, then `APPLIED` (commit hashes + `keys.log` excerpts + the pass counts) or `DEVIATION` with evidence, in your session notes or unit evidence.
- Resource budget: the ~15-attempt ceiling above; everything else is script edits and offline log reading.

## 7. Review — F0 applied and accepted 5/5; G003 CONSUMED (Planner, 2026-12-21 16:00)

Reviewed `3361deb` (F0 in `scripts/am_diff.sh`: `scan_speedview` + the observe-first flow, old probe kept
verbatim as the dark-dash fallback) and `1201fb9` (`evidence/am_brake/original_engine_ensure.md`):

- **Acceptance met:** runs 101-105 (5/5 consecutive) found the lit dash in view 2 by the read-only
  orange-pixel test and ran the timed sequence with **no throttle probe, no brake-back, no protocol
  abort**, EXIT 0; t0 1.7 s vs 2.8 s on the pre-F0 smoke run 100. The staleness claim in the old
  protocol is gone: the engine is simply observed.
- The fallback (ignition `t`, starter `s`, then the old probe path only if still dark) is kept; no port
  engine change was needed.
- **Knock-on:** the original harness is usable again — the worker has since run the clean-protocol
  brake on the original (runs 130-133), the G002 original-arm attempts, and further cornering runs.
- **Status: CONSUMED.** Done-when is met; no further G003 work is requested. Operational note for later
  original-run campaigns (not a G003 task): keep the identity assert, and any original-side maneuver
  must gate on `surf` (the `surf_*` columns are in the original CSV) before a window is called valid.
