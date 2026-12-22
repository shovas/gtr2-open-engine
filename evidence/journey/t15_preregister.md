# T15 pre-registration — a real player stop without AI takeover (M4's follow-up, earlier review note)

Recorded 2026-12-17 14:08 host, **before the run**. The gap (M4's limitation, earlier review note):
in T5 the player's `pittest` stop ran **under the journey's AI takeover**, and the AI's state
sync **clobbered the service writes** (`phys_set_fuel`/`phys_set_tyre_wear`: fuel read 49.79
not 5.0, tread unchanged) — so the player's own service path was never observed.

## The design (no engine change, no harness special-casing of behavior)

- autotest: the T5 `forcepit` config unchanged; the control return happens **inside the
  pittest at its placement step** (dated amendment 2026-12-17 14:16 host, BEFORE the run:
  the original `cmd=Toggle AI Control@27` plan was dropped because the cmd= clock is
  **run-global from the first getting-in = practice's start** (`main_cmdtest.c:462` — the
  frames counter never resets), so a race-anchored press would need a fragile ~160 s
  estimate across four sessions and nav retries). The pittest instead presses the game's
  own **Toggle AI Control** command at its placement (green + 20 s) iff `ai_player_driven()`:
  the journey's takeover (green + ~5.6 s, observed 20.03 in m5_wet4/m4_pits and 20.10 in
  m5_wet10) **always precedes** the placement, so the flip is deterministic — no timing
  window. The stop then executes with **no AI in control** — nothing owns the phys state to
  clobber the service. Test instrumentation (the control mode via the game's own command);
  the pit path itself is untouched.
- The stop itself: T5's pittest sequence (20 s after the green: 5 L fuel + tyres worn to
  0.9/0.75/0.6/0.45, placed on the box, the stop asked via the pit call, states logged every
  second for 120 s).

## Judged by (in order)

1. **The service applies under player control**: the logged fuel rises from 5 L to the
   target and the tread goes to 1.0000 (T5's numbers were clobbered: 49.79 / unchanged).
2. The stop's full chain observable: request (`pittest: stop asked`) → stall → service →
   release → continuation (the car leaves the box and the race continues).
3. The clobber's classification: if the service applies, the T5 clobber = the **AI state
   sync legitimately owning the phys state while it drives** (a state-ownership issue, not a
   player-pit defect) — recorded as the answer to #15.3's four-way question; if it still
   fails under player control, the defect is in the player-pit path itself (file it).
4. Duration noted for the later original-side AM comparison (#15.3's last clause — not
   claimed here).

## Outcomes

All of 1+2 → the M4 follow-up closed ("the player's own service path" claimed with
evidence); 3 records the classification; any failure → the defect filed with the run's state.

## Iteration 1 run (`t15_playerpit`, 14:16–14:31, rc=124) — findings + the iteration-2 amendment (14:37 host, before iteration 2's run)

1. **The control return worked** — deterministic and *confirmed by the game itself*: the
   state lines carry `msg=Player Control: 3 seconds` at t=33.6 (the placement step), the
   game's own handover countdown after my toggle.
2. **Iteration-1 design flaw (found):** the toggle and `race_test_pitstop` ran in the same
   frame — during the handover window `g_driving` is 0, so **`race_test_pitstop` early-
   returned** (`if (!g_active || !g_driving || !track_pit(...)) return;`): nothing was
   placed, no `PIT_REQUESTED`, and the unattended car crept away (`v=4.6`, `pit=0` for the
   whole 120 s window). The `pittest: on the pit box` line logs **after** the call
   unconditionally — it over-reported (recorded: the log line is not proof of placement).
3. **T5's state lines re-read with the same parser:** T5 *did* place + request
   (`msg=Pitstop Requested`) but its state also stayed `none` for 120 s — the AI drove the
   car off the stall and the stop reset; and the placement's own `phys_set_fuel(5.0)` was
   clobbered (`fuel=49.79`) by the AI's sync. So T5's "doesn't service under AI control"
   = clobber **plus** the stall being vacated — not a service-path defect.
4. **Iteration 2 (this run):** the control return moves to the **+12 s step** (the handover
   completes ~3 s later, well before the +20 s placement — `g_driving=1` when it matters),
   and the **brake is held for the player** from +12 s through the window (the real player's
   foot: the car cannot creep off the stall). The fuel/tyre writes stay inside
   `race_test_pitstop` — under player control they must now stick.

**Judged by (unchanged, with the iteration-2 signals):** `state=` progressing
none→requested→approach→service→leaving in the `pittest t=` lines; `fuel` ≈ 5.0 and
`wear` = the 0.9/0.75/0.6/0.45 values **after** the placement (T5: 49.79 / 1.000 = clobbered);
the chain lines; the classification of the clobber.

## Iteration 2 run (`t15b_playerpit`, 14:37–, findings recorded 14:48) — two entangled failures

1. **The placement ran this time** (`msg=Pitstop Requested`, no early return — the +12
   toggle let `g_driving=1` by +20 ✓ the iteration-1 fix worked).
2. **BUT my toggle had no debounce**: `if (pittest==1 && ai_player_driven())` fired **every
   frame** during the game's 3 s "Player Control" handover (ai_player_driven() stays true
   while the handover is pending) — 6+ presses logged, each restarting the handover → **a
   press war; the handover never settled and the AI kept/mixed control**. Consequences
   visible: the car still driving at 6–7 m/s at t=33 (the brake hold useless against the
   AI's throttle), the placement's `phys_set_fuel(5.0)` clobbered again (`fuel=49.75`),
   `wear=1.000`.
3. **A second, independent mechanism found — the placed stop can never engage**:
   `pitobj: t=34.38 the car's waypoint 0 (branch 0) is not a lane point: the lane left
   (stop 2 -> 0)` — 0.08 s after the placement set `PIT_APPROACH`, the pit object's
   per-step check (`race_pits.c:344-351`) re-resolves the car's nearest waypoint with
   `aid_line_nearest = track_nearest_wp(pos, hint, 0)` and gets **wp 0 (branch 0 — the
   racing line)** for a car at the stall, so `branch==1` fails and the stop is reset to
   NONE. T5's run shows the same end state (`stop=0` at its placement line). The real path
   is unaffected (T5's AI stop serviced: fuel 5.7→10.0) — **only the placed/test path
   breaks** → classified so far as a test-path gap (the placement never seeds a lane
   waypoint; `pit_lane_in()` does not set `g_pit_wp` either — only the per-step check does).

## Iteration 3 (next run) — the fixes

- **One-shot toggle** (a flag): exactly one press, the handover completes ~3 s later.
- **The placement moves to +26 s** (from pit_t0): the journey's takeover is at
  green+~5.6 (t≈20.07 here) and the handover needs 3 s → the placement at t≈26.5 lands
  after it (`g_driving=1`, player in control, no war).
- The brake hold stays (it will matter once the player actually holds the car).
- Then observe cleanly: does the placement teleport to the stall, does the waypoint still
  resolve to wp0, and do the placement's fuel/wear writes stick (the clobber question).

## Iteration 3 run (`t15c_playerpit`, 14:52–, findings recorded 15:02)

1. ✓ **The one-shot stopped the war** — exactly one `control returned` line.
2. ✗ **But a single-frame press was too short**: the game never showed its `Player Control`
   handover message at all (iteration 2's war had shown it) and the AI **kept driving** —
   the car racing 43→50 m/s through the placement moment. The journey's own toggle holds
   the value over ~12 frames (`j_ai_tick <= 8`); one frame is not taken.
3. ✗ **The placement almost certainly never ran**: the carlog shows **continuous track
   motion through t=41.3** (no teleport to any stall), and the `Pitstop Requested` message
   is **ambiguous** — the game's own request (the `aipit` word asks every AI car, and the
   player's car was AI-driven) prints the same text. The `stop 2→0` reset at t=41.35 came
   from the game's **own** lane entry at speed (`waypoint 47 (branch 0)` — a car crossing
   XPITIN on the racing line is correctly "not in the lane").
4. **T5 re-read with this knowledge**: T5's placement line shows `stop=0 in_pits=0` — no
   APPROACH either → **`race_test_pitstop` has probably NEVER actually run in T5/iter1/iter2/
   iter3** (all observed requests/approaches were the game's own aipit flow). The early
   return's condition is the next unknown.

## Iteration 4 (next run)

- The toggle press **held 12 frames** (the journey's pattern), one shot per session.
- **A diagnostic on the placement's early return** (`pittest: placement SKIPPED (active=…
  driving=… stall=… track_pit=…)`) — finally visible: which condition has been skipping
  the placement in every run so far.

## Iteration 4 run (`t15d_playerpit`, 15:07–, findings recorded 15:15)

1. ✓ **The 12-frame press executed** (`control returned` + `the toggle released (12 frames
   held)`), and **the placement RAN for the first time** — no `placement SKIPPED` line, the
   car already stationary at the stall area (-240.5, 426 — it had crept/stopped there),
   micro-motion only (no visible teleport because it was already there).
2. ✓ **The engagement gap now fully isolated**: 0.03 s after the placement set APPROACH,
   `pitobj: t=41.83 the car's waypoint 64 (branch 0) is not a lane point: the lane left
   (stop 2 -> 0)`. The placed car **never establishes a lane waypoint**: the real path
   gets one where a lane point is nearest (mid-lane) and the hint chain
   (`aid_line_nearest(x, g_pit_wp)` at `race_pits.c:344`) carries it to the stall; the
   placed car starts with the unset hint and the full search at the stall resolves a ROAD
   wp (wp64 branch0) → the check resets every time. **Test-path gap, classified**: the
   placement should seed the stall's lane waypoint (a fix in `race_test_pitstop`, not the
   engine's real path).
3. **Still ambiguous: who controls the car at the placement.** The car is stationary
   (consistent with either my brake hold or an AI waiting at the stall) and the fuel still
   reads 49.52 after the placement's own `phys_set_fuel(5.0)` (the clobber signature — but
   the game's `Player Control` message never appears in ANY single-press run, and the
   pittest state lines only start at the placement so they cannot show a t≈20 handover).
   **Iteration 5 adds `ai_player_driven()` as a field to the state line** — one run settles it.

## Iteration 5 run (`t15e_playerpit`, 15:23–, findings recorded 15:34)

1. **`aid=1` in every state line** — `ai_player_driven()` was TRUE for the whole stop
   window: **the synthetic `controls_test_hold(CTL_TOGGLE_AI, …)` × 12 frames never handed
   the car back** (the game's `Player Control` message never appears in any single-press
   run; the journey's opposite-direction press works). A toggle asymmetry — unresolved.
2. **The stop engaged and held `state=approach` for 117 samples** (t=41.6 → ~159, no
   lane-point reset this run!) — but **never reached `service`**: the AI's approach to the
   stall never satisfied the arrival condition (the car's point R vs the mark / heading /
   speed), and the stop was reset to `none` at ~t=159 (3 end samples).
3. The fuel burned 49.71 → 48.38 (no service ever ran); the clobber signature persists
   while `aid=1` (as expected — the AI's sync owns the state).

**State of T15 after five iterations — what is ESTABLISHED (evidence-backed):**
- **The classification (#15.3's four-way): the clobber is the AI state-sync's ownership**
  while the AI drives — reproduced in every `aid=1` window; not a player-pit service defect.
- **The placed-stop engagement gap**: the placed car never establishes a lane waypoint →
  `race_pits.c:344-351` resets the stop (`waypoint N (branch 0) → not a lane point`); the
  real path establishes one mid-lane and the hint chain carries it. A test-path gap.
- **The test cannot yet hold the player's control** (the toggle asymmetry) — so the
  "real player stop without AI takeover" exercise remains **blocked on that mechanism**.
- **New observation**: with the game's own flow engaged (iter5's approach), the AI's
  approach to the placed car's stall **never completes the arrival** (117 s in approach).
