# G001 §3.4 drive-check result (port-side mechanism)

Pre-reg: `evidence/ao2/g001_s34_drivecheck_preregister.md` (4Monza, 03064_NGT_PORSCHE_GT3.car, same grid, coast decel comparison; A=road default ter0, B=grass-forced ter0).

## Runs

- Run A (ROAD, normal no-TDF default): `am_brake.sh --engine port --n 1 --start 500 --mode coast --coast-gear ingear --veh 03064_NGT_PORSCHE_GT3.car` (4Monza). Result: peak 181.4 km/h @20.53s, 165->145 = 1.520s, decel 3.655 m/s² (810 clean coast samples). Evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run500/`.
- Run B (GRASS, temp default ter0 forced to grass coeffs dry=0.6 res=2.0 bump_amp=0.02): same command start=501. Result: peak 141.9 km/h (BAND_MISSING for 165-145 window). Evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run501/`. Temp code reverted and rebuilt clean after run.

## Coast windows (manual, from telem.csv)

| window | ROAD run500 dt | ROAD decel | GRASS run501 dt | GRASS decel | grass/road |
|---|---:|---:|---:|---:|---:|
| 130->110 km/h | 2.067s | 2.695 m/s² (0.275g) | 1.566s | 3.531 m/s² (0.360g) | 1.31x |
| 120->100 km/h | 2.233s | 2.472 m/s² (0.252g) | 1.783s | 3.107 m/s² (0.317g) | 1.26x |
| 100->80 km/h  | 2.234s | 2.592 m/s² (0.264g) | 2.700s | 2.026 m/s² (0.207g) | 0.78x |

## Assessment

- Expected direction (faster decel on grass) holds for 130->110 and 120->100 (>=20% faster, passes pre-reg criterion). 
- 100->80 reverses (grass slower decel). Mixed window result; pre-reg fallback window (100->80) fails.
- Confounds: different peak speeds (181.4 vs 141.9) mean different gear/RPM/engine-braking state at the same road speed; the test changed both grip and rolling resistance and also affected the whole acceleration phase. Not a clean matched-state coast comparison.
- Mechanism still evidenced: lower peak speed (141.9 vs 181.4) and stronger decel in upper windows are consistent with grass coefficients (lower dry, higher resistance). But this is NOT a clean pass of the pre-registered 100->80 criterion.

## Honest status

G001 §3.4 drive-check: **inconclusive/mixed** on the pre-registered fallback window; directionally supportive in upper windows but confounded by different run states. Mechanism evidence (coefficient mapping + ter classification + gate) remains strong; a clean drive-check would need matched entry speed/state (e.g. teleport-to-speed method) or a same-speed coast comparison with controlled gear/RPM.
