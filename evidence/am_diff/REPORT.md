# AM1 / M2 — first differential comparison: 0→100 km/h standing start

**Date:** 2026-12-16 · **Track:** Imola (`4Imol`) · **Car:** `03064_NGT_PORSCHE_GT3.car`
(Porsche 996 GT3 RS; the `24H_Hock.gdb` class filter `996GT3-RS` — team cars were diff-verified
to differ only in livery/identity, so the physics are the class default on both sides) ·
**Runner:** `scripts/am_diff.sh` (`--engine port|original --n3`, `--report`)

## Result

| engine | run1 | run2 | run3 | mean | spread (max−min) |
|---|---|---|---|---|---|
| **port** (Open-GTR2) | 3.61 s | 3.53 s | 3.38 s | **3.51 s** | 0.23 s |
| **original** (GTR2 1.1000, Wine) | 3.97 s | 3.98 s | 3.94 s | **3.96 s** | 0.04 s |

**Δ (port − original) = −0.46 s → the port accelerates 11.5 % faster than the original**
under matched content/conditions. The original's tight spread is partly reading resolution
(±0.25 s stacks); the port's spread is real run-to-run variation (launch-timing jitter on its
~1.45 s carlog grid).

## Method

**Both sides:** same track, same car, standing start (original `Start Mode="0"`, port
`race`+`drive` → `place_on_grid`), full throttle held, no steering input.

**Port:** `autotest.txt` = `track=4Imol / veh=… / race / drive / carlog / cmd=Accelerate@8+14`
run under Wine (`rfpc.exe --root … --loglevel 2`). Speed from `carlog` player lines
(`car -1 <m/s>`), t0 = first sample >0.5 km/h (= the throttle-press moment, verified against the
`cmd:` log), t100 = linear interpolation between the bracketing samples (the grid is ~1.45 s —
first-sample-≥100 would overestimate by up to a full step: run3 4.05 → 3.38).

**Original:** UI navigation (menu → Race Weekend → untick every extra session, pixel-verified →
CONTINUE → monitor session-name must read `race` → DRIVE) lands on the **standing grid start**
(`Start Mode="0"` profile edit; backup `Shovas.PLR.before_startmode.bak`). Engine-ensure probe
(short throttle tap; brake back to standstill), view search for the lit dash (orange pixels in
the speedo box), then ffmpeg x11grab 30 fps of the whole run while holding throttle 14 s.
t0 = scene-motion onset (first consecutive-frame AE > 5000 px). t100 = **native-resolution digit
stacks** (140×95 crops at explicit times, 0.5 s steps, stitched vertically) read visually, with
linear interpolation between the bracketing tiles.

## Validity checks

- **On-track at t100:** full frames at t=6.7 show both cars mid-straight on asphalt
  (`ontrack_r1_t67.png`). Both cars leave the straight shortly *after* t100 (no steering) —
  the port at t≈18.6 s (`reloc: … player why=crash-track`), the original at t≈7.0–7.5 s; the
  0–100 curves show no speed dip (no collision) before t100.
- **No traffic interference:** the original's session had no AI (`GenerateOpponents` filter
  failure — noted separately); the port had 15 AI but none touched the player before t100
  (first player reloc is post-t100).
- **Realtime:** the original's lap clock advanced ≈ video time (0:07.03 at t=3 s, 0:08.83 at
  t=4.5 s) — wall-clock video time ≈ simulation time for these runs.
- **Zero crashes** in all six runs (no new minidumps; the recipe's known fixes — DXVK,
  VIDEOMODE=0, native d3dx9, ALSA-null audio — held).

## Iteration log (what failed and what fixed it)

1. **Pit-exit standing start (3 attempts):** accelerated 0→~58 km/h then dead-stop (wall/grass,
   no steering in a curved lane) — never reached 100. → Fixed with the **grid standing start**
   (`Start Mode=0` + untick all extra sessions).
2. **`tesseract` cannot read the stylized MoTeC dash font** — every engine (OEM 0/1), PSM
   (6/7/8/10/13), whitelist, orange-mask, inversion and upscaling returned empty. → Speed
   values read from **native-resolution crops** instead.
3. **Downscaled montage vision-reads silently misread digits** (a 1420×582 sheet read
   "0,0,0,58,0…" where native crops showed "57,86,142…"). → Never read speed from large
   montages; stitch ≤6 native tiles (140×570) per image.
4. **ImageMagick colon crop geometry** (`140:95:1135:895`) *tiles* the image instead of
   cropping → box files came out `-0/-1` split. → Use the x-form `140x95+1135+895`.
5. **carlog quantization:** first-sample ≥100 on a ~1.45 s grid overestimated run3 by 0.67 s
   → linear interpolation (applied to all port runs).
6. **Navigation flake** (run 3 of batch 1 never reached the summary) → retry loop with
   Escape-backout; `--start` index for partial batches.
7. **Formation-prompt detection:** full-frame default PSM misses the orange text → top-strip
   crop with `--psm 6`.

## Caveats

- Precision is asymmetric: original t100 ±0.25 s (stack step), port ±~0.1–0.2 s (interp on a
  1.45 s grid). The original's 0.04 s spread is at/below the reading resolution — treat it as
  "consistent", not as sub-100 ms repeatability.
- Original timebase = wall-clock video; port timebase = simulation steps. Host load could
  stretch the original's wall time (the lap-clock check above bounds this to ≈ realtime for
  these runs).
- The original ran with no AI, the port with 15 AI — the player's straight-line launch was
  verified unaffected (no pre-t100 incidents on either side), but it is a residual difference.

## Artifacts (`/tmp/open-gtr2/evidence/am_diff/`)

- `port/run{1,2,3}/{log.txt,result.txt}` — carlog + parsed values
- `original/run{1,2,3}/result.txt`, `original/stack_run{1,2,3}_{A,B}.png` — digit stacks
- `original/run{1,2}.mp4`, `run3.mp4` — full-frame recordings (30 fps)
- `original/ontrack_r{1,2}_t67.png` — on-track-at-t100 proof
- `original/sheet_run*.png`, `bx_*.png` — the failed-montage evidence
- `Shovas.PLR.before_keys.bak`, `Shovas.PLR.before_startmode.bak` — profile backups
