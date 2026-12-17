# T15 runs — the player-side pit (M4 follow-up, guidance #15.3/#9.1), five iterations, the verdict

Question: is T5's clobber a harness limit / state-ownership issue / sync defect / real
player-pit defect, and can a real player stop be exercised without the AI takeover?
Pre-registration (with every iteration's dated amendment): `t15_preregister.md`.
Runs: `t15_playerpit` (i1), `t15b` (i2), `t15c` (i3), `t15d` (i4), `t15e` (i5) — all the
T5 config (`m4_pits/autotest.txt`: Imola, journey, forcepit, laps=1) on successive builds.

## The four-way classification — ANSWERED

**The clobber is the AI state-sync's ownership, not a player-pit defect.** Every run
reproduces it: while `aid=1` (the `ai_player_driven()` field added in i5), the pittest's
`phys_set_fuel(5.0)` and the placement's own `phys_set_fuel`/`set_tyre_wear` writes are
overwritten within a frame (fuel reads 49.5–49.8 instead of 5.0; wear 1.000 instead of
0.9/0.75/0.6/0.45) — the AI's per-frame state sync legitimately rewrites the phys state it
owns. With the AI driving, no service write can persist. (T5's original observation
`fuel 49.79 not 5.0` = this mechanism.)

## The exercise — blocked by two placed-path gaps + one design fact (each named)

1. **The placed car never establishes a lane waypoint.** The real path gets one where a
   lane point is nearest (mid-lane) and the hint chain (`aid_line_nearest(x, g_pit_wp)`,
   `race_pits.c:344`) carries it to the stall; the placed car's full search at the stall
   resolves a ROAD waypoint (`waypoint 64 (branch 0)`) and the pit object's check
   (`race_pits.c:344-351`) resets the stop: `not a lane point: the lane left (stop 2 -> 0)`
   (i4, 0.03 s after the placement). **Test-path gap**: `race_test_pitstop` should seed the
   stall's lane waypoint. The real path is unaffected (T5's AI0 serviced: 5.7→10.0 L).
2. **The placed car's arrival never completes.** In i5 the stop held `state=approach` for
   **117 samples (t=41.6→~159)** — the car stationary-but-creeping (0.1–0.6 m/s) at the
   stall area, the arrival condition (the car's point R vs the mark, heading, speed) never
   satisfied — then reset. The placement does not emulate a real entry's arrival state.
3. **By design, an unattended stop belongs to the AutoPit.** The toggle works
   (`toggle_ai` in `race_control.c:266`: arm → `Driver Hotswap Delay` 3 s → `ai_switch()`;
   i5's one-shot 12-frame press executed) — but the game's own pit request then hands the
   car to the **AutoPit** (spec_stands §8.5/8.6 holds), which re-takes it (`aid=1` at the
   placement) to execute the stop. **"A real player stop without AI takeover" is therefore
   not achievable for an unattended car — the game's design gives the stop to the AutoPit;
   a real PLAYER stop means the player's own entry (steering into the lane), which needs
   the scripted-entry path (`cmd=` steering + throttle/brake) — the remaining exercise.**

## Iteration learnings (kept for the harness)

- i1: the toggle and the placement shared a frame → the handover's `g_driving=0` made
  `race_test_pitstop` early-return; `pittest: on the pit box` logs **after** the call
  unconditionally (it over-reports — the line is not proof of placement).
- i2: an undebounced toggle warred the 3 s handover (6+ presses).
- i3: a single-frame press is ignored (the journey holds ~12 frames); the
  `Pitstop Requested` message is **ambiguous** — the game's own request prints the same
  text (i4 added `placement SKIPPED (…)` — it never fired again, so the placement ran from
  i4 on).
- The state lines (`pittest t=…`) start at the placement, so a t≈20 handover is invisible
  in them; i5's `aid=` field is the control-state authority.

## Verdict

- **Classification (the primary ask): MET** — the clobber = the AI state sync's ownership.
- **The exercise: PARTIAL/BLOCKED with the mechanism named** — two placed-path gaps (the
  lane-wp seeding, the arrival) + the AutoPit design; the next path is the scripted player
  entry (the game's own steering commands), a follow-up unit.
- **Not attempted:** the original-side duration comparison (#15.3's last clause — a future
  AM row, as M4's record already notes).
- New observation for the pile: the placed+AutoPit approach stuck 117 s in `approach`
  (i5) — filed with the placed-path gaps above.
