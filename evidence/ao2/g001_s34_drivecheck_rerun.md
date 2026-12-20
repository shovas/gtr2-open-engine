# G001 §3.4 matched-state rerun (n=2 per condition)

Pre-reg amendment: `evidence/ao2/g001_s34_drivecheck_preregister.md` (primary 130->110 km/h, gear 3, thr=0 brk=0; n=2 per condition).

## Runs (4Monza, 03064_NGT_PORSCHE_GT3.car, coast in-gear)

- run500 ROAD (normal): peak 181.4 km/h, 165->145 1.520s
- run502 ROAD (normal): peak 182.6 km/h, 165->145 1.524s
- run501 GRASS (temp default ter0=grass coeffs; reverted after): peak 141.9 km/h, BAND_MISSING 165->145
- run503 GRASS (temp default ter0=grass coeffs; reverted after): peak 142.1 km/h, BAND_MISSING 165->145

## Matched windows (same gear=3, thr=0, brk=0)

| window | run500 road | run502 road | road mean | run501 grass | run503 grass | grass mean | grass/road |
|---|---:|---:|---:|---:|---:|---:|---:|
| 130->110 | 2.695 m/s² (2.067s) | 2.712 m/s² (2.017s) | 2.704 | 3.531 m/s² (1.566s) | 2.685 m/s² (2.000s) | 3.108 | 1.15x |
| 120->100 | 2.472 m/s² (2.233s) | 2.441 m/s² (2.233s) | 2.457 | 3.107 m/s² (1.783s) | 3.110 m/s² (1.817s) | 3.109 | 1.27x |
| 100->80  | 2.592 m/s² (2.234s) | 3.006 m/s² (1.833s) | 2.799 | 2.026 m/s² (2.700s) | 2.661 m/s² (2.033s) | 2.344 | 0.84x |

## Assessment

- 130->110 (primary): grass mean 1.15x road, but **inconsistent** (run503 2.685 ≈ road 2.704 while run501 3.531). Does NOT cleanly meet >=20% criterion as a stable effect.
- 120->100: grass mean 1.27x road and both grass runs consistent (3.107/3.110) vs road (2.472/2.441). Meets >=20% direction consistently.
- 100->80: reverses (0.84x), and road itself varies (2.592 vs 3.006). Unreliable window.
- Confound remains: grass-forced default also affected acceleration phase (peaks 141.9/142.1 vs 181.4/182.6), so entry into coast differs in energy/history even when speed window matches. Gear/RPM/thr/brk matched in window.
- Temp code reverted+rebuilt clean after runs.

## Honest status

**Mixed/inconclusive for primary pre-registered window (130->110) due to run501/run503 inconsistency; supportive and consistent at 120->100 (1.27x); reversed at 100->80.** Not a clean confirmation of the grass-coefficient mechanism in isolation. The lower peak speed under grass coefficients is consistent/reproducible (142 vs 182 km/h). A definitive test needs a method that holds entry state identical (e.g. teleport car to same speed/position/gear at coast start on classified surface) — not available in current harness.

G001 mechanism evidence remains: §3.2 name->terrain mapping verified, §3.3 coefficients applied by code path, gate PASS 3/3, drive-check directionally supportive but not cleanly conclusive.
