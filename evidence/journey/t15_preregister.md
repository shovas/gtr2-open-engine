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
