# T5 (AN2/M4) pre-registration — pit trigger and detection method

Recorded 2026-12-17 04:39 host, **while run 1 is at the race's start and before any pit
result exists** (the trigger itself was committed first, `faf5046` at 04:37, before the run
launched). reviewer earlier review note items 1–2.

## Why a forced trigger (the natural one cannot fire here)

Abbreviated race: `sesmins=0.5` (practice/quali/warmup 30 s each) and `laps=1` (~150 s race).
Natural wear/fuel conditions for a stop (fuel below one lap's burn — `ai_pits.c:120` — or tread
under `AIPitThreshold`) cannot arise in one lap at 50 L and fresh tyres: **the trigger is
scripted by design**, exactly as earlier review note allows ("if wear and fuel burn are too slow at this
session length … script the trigger").

## The trigger (pre-registered, committed `faf5046` before the run)

The `journey` arms three built-for-purpose test words **only when it drives session kind 7**
(the race), so their clocks start with the race's own green — parse-armed they would fire in
practice's first green (documented in `faf5046`):

| Word | Effect (code) | Service type it forces |
|------|---------------|------------------------|
| `pittest` | `autotest_pit`: green+12 s `phys_set_fuel(5.0)` + tyre wear 0.9/0.75/0.6/0.45; green+20 s `race_test_pitstop(5.0, wear)` — the player's car on its box with the stop | **refuel + tyre change** (player, the stop's line logged each second for 120 s) |
| `aipit` | `ai_test_pit`: every AI car on track `want_pit = 1` | field stops through the **driven pit lane** |
| `aihit` | `ai_test_hit(0, 0.8)`: AI 0 aero damage (drag excess 0.18 > 0.15 → it pits) | **repair** (AI 0's stop) |

Stage gate: the journey sets `g_auto.stage = 2` and clears `g_navtest` at the first Drive
(the stage machine is nav-held for a click-through load — run 5 proved `autotest_loaded`
never ran: 0 `garages:`/`pits:` markers).

## Detection method (pre-registered — effects, not log prose)

1. **Refuel**: fuel state before the stop = 5.0 L (`pittest`'s set, visible in the `pitobj:`
   state lines) and **> 5.0 L after the stop completes** (the service's refuel), measured from
   the fuel field of the state/telemetry — not from a "refuelled" message.
2. **Tyre change**: wear set to 0.9/0.75/0.6/0.45 by `pittest`, and **lower tread / reset wear
   after the stop** (wheel state in the telemetry map or the stop's per-wheel lines).
3. **Repair**: AI 0 takes the pre-registered 0.8 aero hit; its stop carries the repair per
   `service_plan_of` (damage → repair mask) — detected by the stop's service fields/state
   change, not by a "repaired" message.
4. **Persisted record**: the race results XML's **`<Pitstops>` ≥ 1** for the player and for
   the pitting AI cars (`results.c:670`).
5. **The journey still completes**: race finished → DONE at menu (T4's checker assertions
   stay green — `scripts/m3_journey_check.py` must still PASS on this run's log).

Anchors: `spec_stands` (pit stops, service), `spec_ia_pneus` (tyres). If a stop cannot be
triggered, the precise blocker is recorded instead of claiming M4 (earlier review note).

Runtime: one slot (`display :99` / `wineprefix-gtr2`), lock released after the run, raw
evidence mirrored (`${TMPDIR}/open-gtr2/evidence/journey/run_m4_1/`), summaries committed —
the T4 pattern.
