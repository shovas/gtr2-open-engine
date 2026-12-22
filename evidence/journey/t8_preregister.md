# T8 (M5) pre-registration — what proves the rain-tyre decision changed stops/grip

Recorded 2026-12-17 07:39 host, **while the wet run is in flight and before its results are
read** (analysis earlier review note). Run: `dist/rfpc/run/m5_wet` — `journey`, `sesmins=0.5`,
`laps=3`, `opponents=6`, `weather=3` (Monsoon), `wseed=0x20261217` (fixed), `timescale=10`
(the weather evolves 10×), `tyrelist`, `carlog`; **no `forcepit`** (the forcepit gate makes
the forced tests word-gated — this run's stops must be NATURAL).

## The claim under test (M5's card)

"a wet race where the **rain-tyre decision measurably changes stops/grip** (not just a
compound name)". Anchors: spec_meteo (wetness/compound rules), spec_ia_pneus §3.3/3.4
(`AIPitThreshold` = 0.85, wet-grip per compound), spec_stands §5 (the tyre rows).

## Detection (all four required — a compound name alone FAILS)

1. **The decision**: `wxtyre:` journal lines (`ai_pits.c:579`) showing a compound decision
   for a named car with a lap/time — not merely "Wet Compound" printed once at the start.
2. **The stop**: a `<Pitstops>≥1</Pitstops>` in the race XML for a car whose `wxtyre:`
   decision precedes it (decision → stop causality, not two unrelated facts), with the stop
   landing mid-race (not a session-boundary artifact).
3. **The grip/lap effect**: wet lap times from `carlog` differ measurably from the DRY
   baseline (run 5's race, same car/track/opponents: its lap samples) — direction: wet
   slower; magnitude recorded either way.
4. **The compound actually fitted**: `tyrelist` shows the player's/wet compounds after the
   stop (or the starting compound under `weather=3`), cross-checked against the XML.

## Outcomes

- All four → **M5 met** (acceptance: the decision measurably changes stops/grip).
- Decision + stop but no lap delta (or vice versa) → PARTIAL: record exactly which leg is
  missing and why (e.g., the wetness never crossed, the field pitted on schedule anyway).
- No decision/stop → **the precise blocker** is recorded instead of claiming M5 (the card's
  rule), with the wetness trajectory from the log (`weather`/`wxtyre` lines) as evidence.

Raw evidence → `${TMPDIR}/open-gtr2/evidence/journey/run_m5_1/` (log + XMLs + checker-style
summary), mirrored before the T8 commit (the T4/T5 pattern); one runtime slot.
