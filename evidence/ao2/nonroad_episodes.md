# AO2 #42 step 1: original telemetry non-road episodes

Source: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run*/telem.csv`.
Track name not present in telem stdout; track inferred from position clusters (explicit assumption):
- run1-3,13,16,17,18: Imola-like coords (x -390..-785, z +340..+420). #42 confirms 13/16/17/18 are Imola T23. run1-3 same coord cluster (assumed Imola).
- run19-22,26-32: Monza-like coords (x -9..-350, z -340..-295; 4Monza known grid 322,-26,-363 and track passes near -500,-300).

Contiguous rule: all 4 wheels same code in {2,4,5}; split on code change or jump (dist>20m or speed>80m/s over gap or dt>2s). Jumps flagged.

## Episodes

### run1 (Imola-cluster, n=572, codes 0/2/5)
- code=2 n=123 et=94.68-100.83 dur=6.15s spd=0.0-59.8km/h x=(-391.84->-396.97) z=(404.26->401.36) dist=5.9m gear=1-0

### run2 (Imola-cluster, n=571, codes 0/2/5)
- code=2 n=124 et=94.81-100.96 dur=6.15s spd=0.0-59.8 x=(-391.69->-396.77) z=(404.60->401.35) dist=6.0m gear=1-0

### run3 (Imola-cluster, n=573, codes 0/2/5)
- code=2 n=124 et=94.69-100.84 dur=6.15s spd=0.0-59.4 x=(-391.42->-396.62) z=(404.48->401.46) dist=6.0m gear=1-0

### run13 (Imola T23, n=233, codes 0/2/4)
- code=2 n=38 et=36.41-43.89 dur=7.48s spd=116.1-157.4 x=(-417.86->-718.51) z=(418.51->368.57) dist=304.8m gear=4-3  **(candidate A: long, consistent across runs 13/16/17/18)**
- code=4 n=4 et=44.33-44.94 dur=0.60s spd=72.2-104.0 x=(-731.56->-745.64) z=(364.79->360.59) dist=14.7m gear=2-1
- code=2 n=62 et=45.91-58.17 dur=12.25s spd=0.0-47.2 x=(-760.42->-784.74) z=(355.47->343.18) dist=27.2m gear=1-0

### run16 (Imola T23, n=222, codes 0/2/4)
- code=2 n=38 et=35.55-43.02 dur=7.47s spd=114.3-157.1 x=(-421.16->-722.68) z=(418.21->369.46) dist=305.4m gear=4-3
- code=2 n=17 et=44.02-47.23 dur=3.21s spd=36.0-81.6 x=(-748.63->-791.61) z=(361.90->335.95) dist=50.2m gear=2-1 (run16 lacks code 4 mid-episode; different from 13/17/18)

### run17 (Imola T23, n=249, codes 0/2/4)
- code=2 n=39 et=35.74-43.41 dur=7.67s spd=113.3-157.1 x=(-416.75->-723.72) z=(418.61->365.45) dist=311.5m gear=4-3
- code=4 n=7 et=43.60-44.80 dur=1.19s spd=49.6-108.0 x=(-729.13->-753.69) z=(363.84->356.45) dist=25.6m gear=0-1
- code=2 n=74 et=46.64-61.30 dur=14.66s spd=0.0-12.2 x=(-766.68->-769.98) z=(351.97->350.62) dist=3.6m gear=0-0

### run18 (Imola T23, n=222, codes 0/2/4)
- code=2 n=38 et=35.55-43.00 dur=7.45s spd=114.7-157.1 x=(-422.69->-721.80) z=(418.06->367.23) dist=303.4m gear=4-3
- code=4 n=4 et=43.41-44.01 dur=0.60s spd=69.4-98.5 x=(-733.83->-746.93) z=(363.70->359.81) dist=13.7m gear=2-1
- code=2 n=55 et=45.03-55.88 dur=10.85s spd=0.0-42.0 x=(-761.33->-781.45) z=(355.04->345.56) dist=22.2m gear=1-0

### run19 (Monza-cluster, n=674, codes 0/2)
- code=2 n=185 et=96.72-105.94 dur=9.23s spd=0.0-101.8 x=(-9.23->-44.07) z=(-336.39->-334.11) dist=34.9m gear=1-0  **(note: ends at same fixed point -44.07,-334.11 as run7 anomaly; possible recovery/stuck point)**

### run20-22,26-32 (Monza-cluster)
- Mostly short code=2 episodes (0.3-6s) at high speed (80-175 km/h) around x -20..-240 z -330..-296. Some JUMP flags (run26,29,30). Run31 has no non-road codes.

## Candidate selection (step 1)
- **Best reproducible candidate (Imola, code 2 = grass):** run13/16/17/18 first episode. Same track segment, same code, 4 runs. A representative mid-episode point: run13 et~40.0, x~-568, z~393 (midpoint of -418..-719 / 418..368). Need to extract exact row and a nearby road-control point.
- **Caution:** this is a fast-moving 300m episode (114-157 km/h) - all four wheels read grass continuously, which is physically suspicious for a normal lap (car would be off track for 300m). Must be validated against position continuity and track geometry before use.
- **Monza run19** ends at (-44.07,-334.11) = same fixed point as run7 anomaly; treat as tainted/recovery artifact, not a valid grass episode.
- **run1-3 Imola**: slow-speed code 2 near (-392,404), short 6m, consistent across 3 runs. Lower speed but also suspicious (ended at speed 0). 

## Exclusions / audit
- run26 ep2/ep3, run29 ep1/2/3/4, run30 ep2/ep3: JUMP flagged (excluded as primary candidates).
- run19: ends at known run7 fixed anomaly point (-44.07,-334.11) — excluded.
- Track identity not from telemetry field (assumed by coord cluster) — limitation.
