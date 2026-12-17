# T15 pre-registration — a real player stop without AI takeover (M4's follow-up, guidance #15.3)

Recorded 2026-12-17 14:08 host, **before the run**. The gap (M4's limitation, guidance #9.1):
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
