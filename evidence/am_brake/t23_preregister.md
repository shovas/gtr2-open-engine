# T23 pre-registration — the matched standing start: launch vs shift decomposition

**Unit:** review #28.1's chosen option (the free one): use the fixed-gear/window machinery
across the start to split the launch from the shifts — on the MATCHED SafetyCar data, no new
runs. **Declared:** 2026-12-18 10:16 host (implementation; review #28 integrated).

## The question

T22 put the in-gear powertrain at parity (CI includes 0, excludes +4 %). The standing-start
delta's remaining candidates are the **launch**, the **shifts**, and (for M2's specific
number) the **car mismatch**. This experiment answers, on matched cars:

1. Is there a matched 0→100 delta at all? (the same runs' time from the launch to 100 km/h,
   both sides)
2. If yes, is it the **launch** (gear 1's onset: the hold/slip phase the port's R²=0.83
   windows showed) or the **shifts** (the inter-gear gaps at 1→2, 2→3, 3→4)?

If (1) is ~0, M2's "+4 %" is explained as the **car mismatch** (the port's 996 GT3 RS vs
the original's SafetyCar) and the line-141 caveat can be scoped to M2's number alone.

## Design (pre-registered)

- **Data:** the existing matched runs (T22's set): original
  `evidence/am_diff/original/run{13,16,17,18}/telem.csv`, port
  `evidence/am_brake/port/run{1,2,3}/telem.csv` — identities as asserted in T22.
- **The launch metric:** from the first sample with `thr ≥ 0.95` and `speed ≥ 0.3 m/s` (the
  motion onset) to the speed at the gear-1→2 transition; report per side: the onset-to-
  40 km/h time, the gear-1 window's pre-rise flat duration (a hold), and gear-1's OLS slope
  over its linear core (the original-style sub-window: the maximal run with R² ≥ 0.99 after
  the onset).
- **The shift metrics:** for each transition G→G+1 (G = 1..3): the gap = the time between the
  last sample of gear G's valid accel window and the first sample of gear G+1's (the speed
  flat/rpm-drop interval), plus the rpm drop at the transition. Per side, mean ± sd.
- **The total:** the 0→100 km/h time from the same runs (the first sample ≥100 km/h minus
  the onset) per side, mean ± sd.
- **Identity/validity gates:** T22's (the car evidence, ≥3 runs/side, the shared
  sub-windows); a transition is counted only if both sides show it in ≥3 runs.

## Outcomes (three)

- **(a) The mismatch explains M2:** the matched Δ(0→100) CI includes 0 → M2's +4 % was the
  car mismatch; the caveat stays only on M2's number (line 141 honoured).
- **(b) The launch carries it:** the matched Δ(0→100) CI excludes 0 AND the launch metrics
  (onset-to-40 / the hold) account for ≥ half of Δ with their own CIs excluding 0.
- **(c) The shifts carry it:** the matched Δ excludes 0 AND the shift-gap deltas account for
  ≥ half of Δ with their CIs excluding 0. (Mixed/under-determined → record the shares, no
  single attribution — still a valid record.)

## Standing rules

No tuning; no new runs (if the data fails a gate, record which and stop — a new-run pair
would be a separate pre-registration); the M2 caveat remains attached to M2 citations
regardless (#28.2); the gear-3 parity claim stays scoped (T22 #28.3).

## Pre-measurement amendment (2026-12-18 10:18 host — before any T23 metric was computed)

Two definition flaws caught while implementing, amended WITHOUT having measured anything:

1. **Transitions are kinematic, not window-gated.** "The last sample of gear G's *valid
   accel window*" would exclude the original's 1→2 (its gear-2 windows fail the duration
   gate), i.e. the experiment would lose exactly the transition it needs. The gap is now
   defined on the gear field itself: the last sample IN gear G with the speed rising, up to
   the first sample IN gear G+1 (the upshift only, inside the accel phase); the ≥3-runs/side
   gate stays.
2. **The linear-core gate is R² ≥ 0.98, not 0.99.** The original's own gear-1 windows are
   0.984–0.991 — a 0.99 gate would reject the reference side's data by construction. 0.98
   admits both sides' clean cores while still rejecting the port's contaminated full windows
   (0.826–0.830).

Everything else stands as written above.

## Verdict (2026-12-18 10:31 host) — outcome (b): the launch carries the matched standing-start delta

All gates pass (identities as in T22; ≥3 runs/side: n=4 original, n=3 port; both sides'
transitions present). Per-metric means and Welch CIs (95 %):

| metric | original | port | Δ | 95 % CI | excludes 0 |
|---|---|---|---|---|---|
| **0→100 km/h (s)** | 3.840 ± 0.039 | 3.540 ± 0.026 | **+0.300** | [+0.233, +0.367] | **yes** |
| **onset→40 km/h (s)** — the launch | 1.755 ± 0.066 | 1.507 ± 0.023 | **+0.248** | [+0.151, +0.345] | **yes (83 % of Δ)** |
| gear-1 slip→core (s) | 0.260 ± 0.081 | 0.067 ± 0.015 | +0.193 | [+0.062, +0.325] | yes |
| shift 1→2 gap (s) | 0.385 ± 0.110 | 0.153 ± 0.026 | +0.232 | [+0.073, +0.390] | yes |
| shift 2→3 gap (s) | 0.275 ± 0.090 | 0.143 ± 0.023 | +0.132 | [−0.009, +0.272] | no (marginal) |
| gear-1 core slope (km/h/s) | 28.295 | 29.877 | −1.582 | [−2.006, −1.158] | yes (the port faster) |

**The pre-registered criteria:** the matched Δ excludes 0 ✓ AND the launch metrics account
for ≥ half (83 %) with their own CI excluding 0 ✓ → **outcome (b)**. Outcome (c) is NOT met
(the 2→3 CI includes 0, and the shift sum is non-additive against Δ — the phase overlap);
the shifts are recorded as a **secondary contributor** (1→2 significant), not the attribution.

**Cross-checks and caveats (honest scope):**
- **Direction agrees with M2's matched final** (T2's correction: port 3.55 s vs original
  3.70 s → the port 4.0 % faster): this experiment independently finds the original slower
  on matched SafetyCars. The magnitudes differ (here +0.300 s from raw-sample crossings;
  M2 −0.15 s from interpolated crossings) — **the magnitude is method-dependent
  (0.15–0.30 s), the direction is corroborated twice**. The line-141 / #28.2 caveat stays
  attached to M2 citations as instructed.
- **Sample-rate systematics:** the original's 5 Hz grid quantizes each event by up to
  ±0.2 s (the port's 20 Hz: ±0.05 s). The run-level CIs above do NOT include this
  systematic; it is consistent across all four original runs (sd 0.039), so it behaves as a
  bias, not noise — it can shrink the magnitude but not flip the direction (which M2's
  finer method independently confirms).
- **The original's prehold (13.0–13.6 s)** is the harness's throttle-press before the
  green — excluded from every launch metric by construction (the motion-onset definition),
  recorded as a harness note only.
- **The gear-1 core slope** shows the port pulling harder in 1st (−1.58 km/h/s, CI
  excludes 0) while T22's gear 3 is at parity — consistent with the launch model (the
  port's 4× shorter slip) rather than a torque-curve claim; no tuning, no attribution
  beyond this row.

The `--analyze-start` tool (with the three implementation-bug fixes recorded in this file's
history: the formation-creep onset, the core accumulator, the blip-tolerant shifts) is
committed for reuse.
