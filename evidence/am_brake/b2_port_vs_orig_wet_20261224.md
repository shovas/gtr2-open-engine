# B2 port vs original wet-brake spot check (2026-12-24)

Same harness shape (Imola, Porsche GT3 RS, brake 100->0), wet conditions applied.

- Original run 265 (ORIG_WEATHER=2, ORIG_RAIN_AMOUNT=0.7): ambient 20.0C track 20.6C, peak 104.7 km/h, 100->0 **3.208 s**.
- Port run 266 (wcond 0.80): peak 104.6 km/h, 100->0 **2.833 s**.

Notes:
- Not a matched wetness calibration (wcond 0.85 failed to reach 100 km/h on port: peak 96.6 km/h). 
- Original dry baseline (runs 260-262): 2.635-2.686 s. Port shows smaller wet slowdown in this spot check; conditions are not proven equivalent.
