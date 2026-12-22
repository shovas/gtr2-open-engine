# Cornering comparison (AM2 row 5, original vs port)

2026-12-22. Details and numbers: `evidence/an2/corner_match_pilot_20261222.md`,
`evidence/am_brake/cornering_pulse_loop_and_localaccel_review_20261222.md`.

- **Steer axis:** the shared map's `steer` (unfilteredSteering) is right - left; the
  original's Left key reads **-1.000**. `cornerdrive`'s STEER is on the same axis
  (negative = left). The old "`(signed, + left)`" comment was wrong; it is corrected.
  (tested: original run200 CSV + the port's CSV)
- **The 0.1 s on / 0.1 s off steer pulse was the harness, not the game.** It existed from
  `6c76d23` to 2026-12-22 and produced the "oscillating keyboard steering" and the lateral-g
  spread. The default is now one continuous hold; `ORIG_CORNER_PULSE=1` keeps the pulse
  experiment. A held key ramps at `10*Keyboard Steering`/s and then holds +-1
  (`spec_reglages` 4.1); the port matches with `cornerdrive`'s `RAMP_K`. (tested:
  original run200 ramps -0.04..-1.00 in ~0.7 s at K=0.15; the port ramps likewise)
- **Do not use the old circle-fit parser gate for the ramp design.** It was written for the
  release-then-steer maneuver and counts the pre-ramp acceleration (vspan/vbar fail by
  design). Use the raw per-sample analysis, BUT `tools/corner_compare.py`'s `hr` column is
  not usable as a yaw metric (see next bullet). (observed: run200 `valid=NO` while its
  window is dry and its map ax tracks the heading rate)
- **`tools/corner_compare.py` `hr` is noisy and must be fixed before reuse.** Port CSVs
  carry 46-121 exact duplicate `et` rows and mixed 0.033/0.05/0.083 s spacing (map ~24 fps
  read at 20 Hz); the original is ~0.055 s (1 dup). The tool takes heading from 4
  consecutive raw rows and `mean |hr|`, giving rectified noise (adjacent full-lock samples
  0.8-1.8 g) and the bogus 1.37 vs 1.21 g. Dedupe `et`, use time-aware fits (circle fit or
  velocity regression), never `mean |noisy|`. (tested: row/interval histograms + robust
  fit, `evidence/an2/cornering_review_20261222.md`) **Fixed 2026-12-22:** the tool now
  dedupes `et`, fits x(t),z(t) locally (quadratic, dry samples only) for path curvature,
  reports signed map means and a lag fit; the `hr` column is gone.
- **Matched full-lock result (n=3 original / n=5 port; no grip verdict):** at
  |steer|>=0.95, 75-80 km/h, all-dry, map |ax| original 1.196 g vs port 1.110 g (port
  7-8 % lower). But robust circle fit of the positions gives **original R 41.6-41.7 m,
  path g 1.14-1.19 g (map/path ~1.02-1.04) vs port R 37.1-38.2 m, path g 1.27-1.29 g
  (map/path 0.85-0.88)**: the port's path is ~10 % tighter and carries ~8-10 % more path
  g. The original's full-lock dry window is tiny (4-5 samples, 0.17-0.20 s, road edge at
  ~79.4 km/h ~0.3 s after full lock) - an edge transient. (tested: circle fit rms 0-3 mm)
- **Port map `localAccel` lags path acceleration by ~0.1-0.2 s** in the rising-g corner
  (window 0.15-0.4 s + frame lead): cm2 map ax 0.09/0.59/1.02 g where circle-fit path g is
  0.45/1.07/1.26 g at 65/72.6/77 km/h; best-fit shift 0.125-0.225 s (rmse 0.10-0.19 g vs
  0.32 g at zero lag), original no-lag rmse 0.055 g. Compare lag-aligned or at steady
  state. (tested: cm2/cm3 vs run200)
- **The port car is sliding at full lock; the original is aligned.** Body-frame map accel
  (`a_lat=ax`, `a_fwd=-az`) vs path-frame accel (`a_n`, `a_t`) have equal magnitude (port
  1.27 vs 1.29 g; orig 1.23-1.25 vs 1.19-1.25 g) but the vectors differ by **+18 deg**
  (sd 1-2) on the port vs **+3-5 deg** on the original; port body-forward 0.52-0.64 g vs
  path tangent 0.19-0.32 g. Cornerdrive's own body-yaw log `lat` is 1.66-1.71 g vs path
  heading 1.25-1.30 g (integrated slip growth ~9.5 deg over 13.33->14.12 in cm2). With the
  lag share (~5 deg) removed the body slip is roughly **10-15 deg, growing** (oversteer),
  vs original ~3-5 deg. (tested; exact slip needs orientation export) **Measured directly
  2026-12-22 (yaw/slip CSV columns): port slip -6.4/-6.6 deg (growing to -7.8), original
  -4.9 deg (n=5/2). The 10-15 deg inference is withdrawn - the vector rotation was mostly
  the forward acceleration under full throttle. The port slides ~1.5 deg more, not 10.
- **Candidates, none established:** limit tyre response for GTR2 content; driving aids
  (PLR has Stability Control 1, Throttle Control 2, Antilock Brakes 2, Opposite Lock 1,
  Brake Help 1; same PLR read by both, but active aid levels / SC `k` / TC cut are not
  logged); steering rack/lock mapping. Grip fractions and wheel speeds are similar both
  sides, so not an obvious wheelspin difference. (inferred/untested)
- **Steering settings are identical by construction** (same Shovas.PLR: Speed Sensitive
  Steering 0.10, Steer Ratio Speed 0, Keyboard Steering 0.15 for the pilot, lock from the
  same car content). Both engines apply S = 0.95 x key (`spec_reglages` 5.3); the pilot
  note's "port 0.95*0.1 vs original 0.1" is wrong. Equal settings do not by themselves
  prove equal road-wheel angle at speed - log the rack/wheel angle if needed. (tested:
  PLR + spec)
- **Right-turn full-lock pair (tested, 2026-12-22; the steady window):** turning right has
  ~6 m of margin. n=3 per side (orig 211-213, port 15-17), circle fit: path g original
  1.306 g (spread 0.018) vs port 1.279 (0.036) - 2.1 % lower; map ax original 1.242 vs port
  1.100 (window lag); measured slip original 4.77 deg (0.06) vs port 6.30 (0.71). This
  supersedes the "port ~10 % tighter path" reading on reliability - that came from the
  original's 4-5 sample left-turn windows. The slip difference (1.5 deg) is recorded as a
  limit-tyre-response candidate: aid settings are identical, the wheel angle is not exported
  by the original, and the port makes slightly less lateral g per slip.
- **Pinned repeat (cm5/cm6 at AIW 0):** no material change (map 1.101/1.072 g, path g
  1.29/1.27 g, R 37.1/37.2 m). Path point is not the cause. (tested)
- **Linear-range pair (tested, 2026-12-22):** original runs 203-204 (K=0.05, Left at ~53 km/h)
  vs port 7-8 (`cornerdrive=0,53,1.0,-0.6,1.2,2,1,0.05`), fixed tool. Path g matches at moderate
  steer (bins 0.1-0.4: 0.35 vs 0.35/0.30; 0.68/0.59 vs 0.62/0.61; 1.09/0.94 vs 1.01/0.97) and the
  port only pulls ahead above 0.4 (1.24-1.29 vs 1.09-1.14 g at 78-80 km/h). No rack/lock-mapping
  difference in the linear range; the full-lock gap stays a limit-behaviour candidate. Port map
  lag in the ramp +0.25 s, original ~0.
- **Next discriminator:** the low-speed linear-range pair (moderate steer, staying on dry
  road) running 2026-12-22. First fix the tool; export orientation/yaw/slip (`oriX/Y/Z`
  are already in both engines' shared maps) and log aid levels + wheel angle. (planned)
- **Entry geometry:** the original reaches ~60 km/h at AIW point 4 (lap 12.6 m). The port
  placed standing at point 4 corners ~20 m later on the same straight - acceptable for
  per-sample comparison, but pin the path point before quoting a single number.
