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
  design). Use the raw per-sample analysis, `tools/corner_compare.py`. (observed: run200
  `valid=NO` while its window is dry and its map ax tracks the heading rate)
- **Matched n=3 result (not a grip verdict):** at full lock and 75-80 km/h, map ax original
  1.196 g (spread 0.010) vs port 1.110 g (spread 0.003) - the port 7.2 % lower - while the
  port's body-yaw heading rate is ~13 % HIGHER (1.37 vs 1.21 g). Candidates: the port's
  window-average lag, a different steering lock (not compared), or the port car rotating
  more than its path curves (slip/oversteer). (tested: 3 runs per side)
- **Steering settings are identical** (tested: settings_load reads the same Shovas.PLR):
  Speed Sensitive Steering 0.1 both sides (port applies 0.95*0.1), Steer Ratio Speed 0, lock
  from the same car content. Do not re-open the lock hypothesis without new evidence.
- **Pinned repeat (2026-12-22):** placing the port at AIW 0 (entry within ~6 m of the
  original's ramp start) changes nothing: port map ~1.10 g vs original 1.196 g, port yaw rate
  ~1.35 g vs original ~1.21 g. The yaw gap is a candidate real difference (growing slip at the
  limit), not a path-point or map artefact. Next discriminator: low-speed linear range.
- **Entry geometry:** the original reaches ~60 km/h at AIW point 4 (lap 12.6 m). The port
  placed standing at point 4 corners ~20 m later on the same straight - acceptable for
  per-sample comparison, but pin the path point before quoting a single number.
