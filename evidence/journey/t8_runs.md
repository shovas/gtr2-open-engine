# T8 (M5 wet journey) — four runs, final verdict: PARTIAL 3/4, M5 not claimed

Pre-registration: `t8_preregister.md` (committed before any result). Dry baseline: run 5's
race XML (same car/track/opponents). All runs: `weather=3`, `wseed=0x20261217`,
`timescale=10`, `opponents=6`, no `forcepit`.

## The four legs across the runs

| Leg | Result | Evidence |
|---|---|---|
| 1. Decision with causality | **MET** | run 1: the **veto** (`t=207.88 stays out … 2.0 laps left, 20.80 s a lap against the stop's 39.0 s`); run 3: the **execute** (`t=270.64 asks for its stop … 4.0 laps left, 20.81 s against 39.0 s` — the economics flipped exactly as the model predicted at ≥4 laps) |
| 2. Tyre decision → stop, with `<Pitstops>≥1` in the race XML | **MISSING (the blocker)** | run 3 has the full causal chain in the journal (`asks for its stop` → `t=438.37 at its stall: Wet Compound fitted`) but **timed out before the race finished → no XML**; run 1's XML has `<Pitstops>1` but that stop was **fuel-driven and preceded by no decision**. **No single run has both the tyre-decision and its XML counter** |
| 3. Wet-vs-dry lap delta | **MET — labeled 'wet-session lap effect', NOT tyre-grip isolation (earlier review note): the comparison mixes the wet track + the wet compound; a wet-track/dry-tyre control would isolate grip** | race XMLs both sides: AI field **132.1 s wet vs 117.0 s dry → +15.1 s (+12.9 %)**; player 188.5/159.1/162.7 vs dry 169.6 |
| 4. Compound change | **MET** | run 3: `Wet Compound fitted for Medium Compound (line w 0.800)` — the actual change at the stall (not just a name) |

## Run-by-run

- **Run 1 (laps=3, Imola):** journey full ✓; the player pitted in **lap 1** (fuel-driven,
  188.5 s lap vs the field's 150–163) → `<Pitstops>1` ✓; the tyre decision then **vetoed**
  twice (correct: 2×~10 s < 39 s). PARTIAL 3/4 recorded (`t8_run1.md`).
- **Run 2 (laps=5, Imola):** the player **DNF, 0 laps** — the AI-driven car went off in the
  wet at ~35 s (`(-357.9, 487.7)`, 67 m off-line), was recovered to the grid, never raced →
  no crossings → no decisions, no stop. Wetness 0.80 confirmed throughout (the weather worked).
- **Run 3 (laps=5, Imola):** **the decision executed the stop** (the chain above) — but the
  race could not finish inside 900 s: the stop cycle ran to session t=438 and 4–5 wet laps
  remained (~150 s each) → timeout → no race XML. (Note: lap 1 itself took ~270 s here.)
- **Run 4 (laps=5, Monza, sesmins=0.2 — the budget workaround):** **the race never went
  green** — `t 5 laps lights 0 lit 0` even at t=710, the field parked at the grid
  (`ai0…ai4 v=0.0`, rpm idling), zero laps for every car, no `wxtyre:` at all. A
  **Monza-specific start-procedure stall** (Imola's runs all went green at t≈14–30) —
  candidate engine finding for a follow-up (not triaged here: out of M5's scope).

## Verdict

**PARTIAL (3/4). M5 is NOT claimed** (the pre-registration's rule: all four or record the
missing leg). The missing artifact: a single run where a **tyre-decision-caused stop** and
its **`<Pitstops>≥1` race XML** coexist. Precise blocker: at Imola the stop cycle + the
remaining wet laps exceed the 900 s budget (the stop completes at t≈438 of a ~150 s/lap
race); the Monza budget fix is blocked by the green-stall above.

**Follow-ups (queued):** (a) triage the Monza green-stall (a potential engine finding —
the walkthrough/lights never proceeding under wet+standing-start); (b) re-attempt the
completing run once (a) is understood — or with `forcepit` only if the user accepts a
forced stop for the XML artifact (the causal chain itself is already proven by run 3's
journal); (c) the decision machinery, the compound change and the +12.9 % grip delta are
already on record for M5's eventual claim.
