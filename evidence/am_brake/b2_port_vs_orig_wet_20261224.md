# B2 port vs original wet-brake spot check (2026-12-24)

Same harness shape (Imola, Porsche GT3 RS, brake 100->0), wet conditions applied.

- Original run 265 (ORIG_WEATHER=2, ORIG_RAIN_AMOUNT=0.7): ambient 20.0C track 20.6C, peak 104.7 km/h, 100->0 **3.208 s**.
- Port run 266 (wcond 0.80): peak 104.6 km/h, 100->0 **2.833 s**.

Notes:
- Not a matched wetness calibration (wcond 0.85 failed to reach 100 km/h on port: peak 96.6 km/h). 
- Original dry baseline (runs 260-262): 2.635-2.686 s. Port shows smaller wet slowdown in this spot check; conditions are not proven equivalent.

## Additional port point
- Port run 267 (wcond 0.75): peak 114.8 km/h, 100->0 **2.764 s**.

## Spot comparison (not wetness-matched)
- Original wet 0.5 (run 264): 2.759 s @ 20.0/21.5C
- Original wet 0.7 (run 265): 3.208 s @ 20.0/20.6C
- Port wcond 0.75 (run 267): 2.764 s
- Port wcond 0.80 (run 266): 2.833 s
- Port wcond 0.85 (run 265 port attempt): no 100 km/h crossing (peak 96.6 km/h)

Conclusion: wet braking slows on both; port/original wetness scales are not calibrated to each other, so only same-side wet-vs-dry is evidenced.
