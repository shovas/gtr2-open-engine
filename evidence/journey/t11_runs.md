# T11 runs — the race attrition (wet vs dry), the verdict

Question (review #16.1): 5 of 7 cars DNF'd in `m5_wet10` (wet Monza) — wet-specific or generic?
Pre-declared on the board: same config dry vs wet, read the DNF reasons + damage/fuel/stall state
per car, classify. Runs: **wet** `m5_wet10` (weather=3, laps=7) vs **dry** `t11_dry`
(weather=0, laps=7, identical otherwise; both journey runs at Monza, `NoFocusPause=1`).

## The counts

| | wet `m5_wet10` | dry `t11_dry` |
|---|---|---|
| relocations | 42 | 64 |
| crash-flips | 19 | 51 |
| **removals (= DNFs)** | **5** | **4** |
| stall relocations | 3 | 0 |
| XML DNFReason | Engine ×2, DNF ×4, None ×1 | no XML (cap-killed) |
| player result | P1, Finished Normally, 7 laps | out early (garage) |

**Verdict: NOT wet-specific.** The dry race produces the same attrition class. The wet adds a
second, smaller class: **3 stall relocations + 2 `Engine` DNFs** (wet-only in these two runs).

## The DNF mechanism (named, with log evidence)

1. **AI cars roll over repeatedly while racing** — the `crash-flip` recoveries walk along each
   car's path: in the dry race **ai0 flipped 7×** ((-240,-462) → (-280,-132) over t=71–155) and
   **ai5 flipped 7×** ((-577,-330) → (-658,-306) over t=70–150; the (-657,-303) cluster = this
   walk). The wet race shows the same walks (ai0 ×4, ai5 ×4, ai3 ×5). The recovery rights the
   car in place (the from/to differ by ~0.5 m) and racing continues — so the storm alone does not
   end races.
2. **Some cars end up STATIONARY far off-track** and are then retired by the removal rule
   (`Vehicle Removal: retired far from the track, in its garage`). All four dry removals were
   **v = 0.0–0.9 m/s at the removal instant** at the track's far corners: ai5 (-680,-284) *on
   lap 0*, ai2 (-997,478), ai1 (-1006,880), ai0 (-1086,775). The wet's five: same pattern
   (e.g. ai4 at `lat=100.06`, 100 m off the racing line).
3. **Not fuel, not body damage**: ai4 carried fuel=28.7 at removal; `dents:` reports
   `0 cars dented` throughout.

## Ground check at the flip points (v4_hole_check.py vs the shipped `Locations/HAT_Dedicated/4Monza.hat`)

| Points | port | game | Verdict |
|---|---|---|---|
| (-95,-172), (-451,-449), (-1026,-416) | 0 | 0 | **inherited content gap** (the shipped ground lacks them too — the game drops cars there as well) |
| **(-657,-303)** (the 4-flip cluster), (113,-386) | 1 | **0** | **port-only coverage** — the port has ground the shipped HAT never contains (the AC5 "extra surface" class; the flips there have another cause) |
| (351,-344), (300,-342), (385,-342), (-987,548) | 1 | 1 | covered by both → **another cause** (ground exonerated) |

The hatdump: `dist/rfpc/run/hatdump_4Monza/hatdump.bin` (11,316,092 B).

## Classification (the done-when)

- **The DNFs = the removal rule retiring cars that got stuck off-track after repeated
  rollovers** — reproducible in both weathers, chronic across journey runs (m5_wet4: 26 flips /
  3 removals, m5_wet8: 18/1, m5_wet10: 19/5, t11_dry: 51/4) and present at low level in
  non-journey runs too (the am1 accel runs' start-phase recoveries; the Donington smoke's
  airborne ai6) — i.e. **predates the T9 fix and is not caused by it**.
- **Wet-specific addendum**: the 3 stalls + 2 `Engine` DNFs appear only in the wet run.
- **DEFECT CANDIDATE FILED (open root)**: *why GT3 cars roll over repeatedly at speed on
  ground that both engines cover* (the dry race's 51 flips with no holes under them) — the
  contact-solver/rollover class of K11 mechanism 1's family, with the remaining overlap or
  rollover-threshold question open. Reproduction: any journey run at Monza (wet or dry).
  No parity claim: whether the original's cars roll the same way is unmeasured.
