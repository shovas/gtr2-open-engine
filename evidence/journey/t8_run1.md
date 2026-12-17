# T8 run 1 judgment (M5 wet journey) — PARTIAL per the pre-registration

Run: `dist/rfpc/run/m5_wet` (weather=3, wseed fixed, timescale=10, laps=3, sesmins=0.5, no
forcepit), judged against `t8_preregister.md` (committed before the results existed).

| # | Detection | Result |
|---|-----------|--------|
| 1 | `wxtyre:` decision with causality | **MET** — `t=207.88 player lap 1 stays out on Medium Compound (line w 0.800 wants Wet Compound): 2.0 laps left, 20.80 s a lap at most against the stop's 39.0 s` (and `t=366.98` lap 2) — the decision machinery with a real cost model, twice; it **vetoed** the stop (correct at 3 laps: 2×~10 s < 39 s) |
| 2 | stop caused by a tyre decision | **MISSING (the partial's exact leg)** — `Pitstops=1` exists (the player) but the stop ran in **lap 1** (188.5 s vs the field's 150–163 = the ~39 s stop hidden there) and was **fuel-driven** (`ai_pits.c:120` fuel threshold), not linked to any `wxtyre:` line; no lap carries `pit="1"` |
| 3 | wet-vs-dry lap delta | **MET** — race XMLs both sides: AI field **132.1 s wet vs 117.0 s dry → +15.1 s (+12.9 %)**; player 188.5/159.1/162.7 vs dry 169.6 |
| 4 | fitted compound | **MET (partial cross-check)** — `wxtyre:` names the compound in use ("stays out on Medium Compound", the start line "first qualifying car's rain compound: Wet Compound"); the results XML has no compound field to cross-check against |

**Verdict: PARTIAL** — three of four legs; the missing one is a *tyre-decision-caused* stop.
Why: at 3 laps the tyre decision correctly declines (the stop costs 39 s, the wrong compound
costs ~10 s/lap × 2 left). **Run 2 planned**: `laps=5` (4 left × ~10 s > 39 s → the decision
should execute the stop) with `sesmins=0.3` to fit the 900 s budget (~835 s estimate).
Also observed: the journey ran the full weekend (transitions 1→5→6→7, DONE at menu, four
XMLs) — the T4 machinery held under weather=3.
