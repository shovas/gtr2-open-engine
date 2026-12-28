# T22 pre-registration — fixed-gear rolling accel: does the 0-100 delta live in the powertrain?

**Unit:** earlier review note's first discriminative experiment, directed by review #27.2.
**Declared:** 2026-12-18 10:06 host (implementation, on the recurring prompt; no new analysis guidance).

## The question (given the three known deltas)

The existing deltas: brake ~9 % stronger (T6), coast ~5 % lower resistance (T7),
0-100 ~4 % quicker (M2/T1 — **car-mismatched**: the port raced the 996 GT3 RS, the original
the SafetyCar, flagged at earlier run note). A standing-start 0-100 conflates the launch
(clutch/tyre slip), the shifts and the in-gear torque. **A single-gear (rolling) pull
isolates the powertrain** (the engine torque curve × the final drive) from brake, drag and
shift artifacts: if the delta persists inside one gear it is the powertrain; if it vanishes,
it was the launch/shifts.

## Design (pre-registered)

- **Data: the existing matched SafetyCar runs — no new runs primary.** Original:
  `evidence/am_diff/original/run{13,16,17,18}/telem.csv` (identity asserted
  `vehicle='2003 SafetyCar'` in each `result.txt`, 5–20 Hz). Port:
  `evidence/am_brake/port/run{1,2,3}/telem.csv` (the run logs carry
  `veh=...SafetyCar.car ... feel_ok=1`, 20 Hz). Both schemas carry `speed,gear,rpm,thr,brk`
  (verified in the headers). A run is EXCLUDED without its side's car evidence.
- **Windows:** maximal segments with constant `gear = G` (G = 1..5), `speed` strictly
  increasing, `thr >= 0.95`, `brk <= 0.02`, duration >= 1.0 s (>= 5 samples at the lower
  rate), and a speed range of >= 15 km/h. Both sides must contribute >= 3 valid windows in
  the SAME gear, over the intersection of their speed ranges (the matched sub-range).
- **Metric:** per window, the least-squares slope dv/dt (m/s²) over the window; per side and
  gear, the mean ± sd across runs; **Δ% = (original − port) / port × 100**.
- **Implementation:** a `fixedgear` parse mode in `scripts/am_diff.sh` (the parser family:
  parse_port/parse_corner) runnable on any `telem.csv`, so future runs reuse it.

## Validity gates (all must hold for a verdict)

1. The car evidence per run (above); no identity → excluded.
2. >= 3 valid windows per side in the shared gear(s).
3. The window's slope residual (R²) >= 0.90 per side — a jitter-dominated window is invalid.
4. The shared speed range is >= 15 km/h in that gear.

## Outcomes (three, decided by the gates)

- **(a) The powertrain carries it:** a shared gear passes gates 1–4, its Δ% CI (t, 95 %)
  excludes 0, and |Δ%_ingear − 4| <= 2 pp (within 2 points of the standing-start delta).
- **(b) The launch/shifts carry it:** the shared gear passes 1–4 but the CI includes 0.
- **(c) Inconclusive / spread-gated:** the CI excludes 0 but differs from the standing
  start by > 2 pp, or the validity gates fail (record which, no attribution) — follow-up:
  one new matched rolling-start run pair (pre-register separately if needed).

## Standing rules (from #15.4 / #27)

No tuning from this row; the result is attributed, not corrected. The mismatched 0-100 delta
is superseded (not "fixed") by a valid matched in-gear measurement — earlier run note's
warning is honoured. The brake/coast deltas are context, not re-measured. Record
vehicle/track/assists/setup/initial conditions via the new `meta:` block on any NEW run.

## Verdict (2026-12-18 10:10 host) — outcome (b): the launch/shifts (not the powertrain) carry the standing-start delta

All four validity gates pass on **gear 3** (the only shared gear with ≥3 valid windows per
side — gear 1 has no valid port window: the launch makes its slope non-linear (R²=0.83,
correctly rejected); gear 2 has no valid original window (0.79 s < 1.0 s)):

| side | windows (gear 3, km/h/s) | mean | sd | n |
|---|---|---|---|---|
| original (SafetyCar) | 21.992, 20.929, 21.369, 20.840 | **21.2825** | 0.5265 | 4 |
| port (SafetyCar) | 21.874, 22.025, 22.018 | **21.9723** | 0.0852 | 3 |

- Speed range shared: ~114–143 km/h (≥15 km/h ✓), every window's R² ≥ 0.9956 ✓, thr ≥ 0.95
  and brk ≤ 0.02 by construction ✓, identities: original `vehicle='2003 SafetyCar'` asserted
  per run, port `veh=...SafetyCar.car feel_ok=1` per run ✓.
- **Δ = −0.6898 km/h/s = −3.14 %, 95 % CI [−6.92 %, +0.64 %]** (Welch, df=3.21, t=3.098).
- **The CI includes 0** → outcome (b): no measurable in-gear powertrain difference.
- **The CI also excludes the standing-start +4 %** (0.8789 km/h/s sits above the CI's upper
  +0.1398) → the 0-100 delta is **not** an in-gear powertrain effect.

**Attribution (honest scope):** the matched single-gear pulls show the powertrain within
noise of parity, so the standing-start "+4 % quicker" cannot be a torque-curve/final-drive
effect. Its remaining explanations are the **launch/shifts** and/or the **car mismatch**
(earlier run note: that delta compared the port's 996 GT3 RS against the original's
SafetyCar) — this experiment does NOT separate those two; it supersedes the mismatched
standing-start delta as the accel reference (per the pre-registration's standing rules)
rather than "fixing" it. Side notes: the port's gear-3 spread is 6× tighter than the
original's (0.085 vs 0.527), and the original's gear-1 windows are valid while the port's
are not (the launch phase differs in shape — a future discriminative row if wanted).

No tuning done (rule); the `fixedgear` analyzer is committed for reuse on future runs.

## #28.3 — the same gates across all gears (free, no new runs), 2026-12-18 10:15 host

Every window of every matched run, gears 1–4 (the analyzer output, all windows):

| side | gear 1 | gear 2 | gear 3 | gear 4 |
|---|---|---|---|---|
| original | 12 windows / **4 valid** | 8 / **0 valid** | 8 / **4 valid** | 4 / 0 valid |
| port | 6 / **0 valid** | 6 / **3 valid** | 6 / **3 valid** | 3 / 0 valid |

**Only gear 3 is shared (≥3 valid windows per side) — the parity claim stays scoped to
gear 3** and is NOT broadened. The per-gear failure reasons (same gates, no relaxations):

- **port gear 1 (0 valid):** the long windows (0 → 81 km/h over 5.08–5.17 s) fail
  **R² = 0.826–0.830 < 0.90** — the shape is non-linear (a hold/slip phase at the launch);
  the fragments (0.39–0.59 s) fail the duration gate. The original's gear-1 windows are
  linear (R² 0.984–0.991) and reach 78–82 km/h in 3.1–3.2 s. **The asymmetry is
  window-quality/launch-shape evidence for outcome (b), not a powertrain statement** — and
  not yet a launch-difference claim (a pre-launch hold in the port's window would produce
  the same signature; separating them is T23's job).
- **original gear 2 (0 valid):** the accel segments are 0.79 s < 1.0 s (the original's
  quick 2nd at this sample rate) — the duration gate.
- **gear 4 (both sides):** the windows are the coast/decel (falling or flat speed) — the
  rise/mono gates.

So the broadened citation the guidance asked about is **not available from this data**: the
honest statement remains "in-gear parity at gear 3, 114–143 km/h, matched SafetyCar".

## Existing-capture revalidation (2026-12-27)

The registered inputs were rechecked under the configured scratch root, without launching either
game: original runs 13/16/17/18 and port runs 1/2/3. Re-running
`scripts/am_diff.sh --analyze` produced four valid gear-3 windows for the original (slopes
21.992, 20.929, 21.369, 20.840 km/h/s) and three for the port (21.874, 22.025, 22.018
km/h/s), with all seven R² values ≥0.9956. Identity evidence remains in each original
`result.txt` (`vehicle='2003 SafetyCar'`) and the port run logs; the results agree with the
registered table and outcome (b). This revalidation corrects a later blocker note that said
the fixed-gear row had no retained captures. It adds no new run or broader gear claim.
