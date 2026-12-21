# AM2 row 2, clean brake protocol (brake at 100 km/h): original vs port (2026-12-21)

The planner's protocol (`planner_brake_entry_confound_20261221.md`): press the brake AT the
measurement speed (100 km/h) so every arm starts with cold discs (the entry-speed effect was
brake thermal history - `brake_temp_check_20261221.md`).

- **Port**: `scripts/am_brake.sh --engine port --n 3 --start 770 --mode brake --track 4Monza --veh 03064_NGT_PORSCHE_GT3.car --hold 6.8 --brake-at 14.9` (the GT3 crosses 100 km/h upward at et 14.900 in run760's telemetry). Runs 770-772 surf-clean in the brake window.
- **Original**: `scripts/am_diff.sh --engine original --mode brake --n 1 --start 130` with the live anchor (`orig_wait_speed`, `6c13a5f`): A held until the CSV reads 100 km/h (actual 100.3), then Z 6 s.

| arm | runs | 100->0 | spread | surf |
|---|---|---:|---:|---|
| port GT3 | 770-772 | **2.752 s** | 0.012 | 0/0/0/0 throughout |
| original GT3-RS | 130 | **2.717 s** | - (n=1) | - |

## Reading (preliminary)

- Port/original ratio **1.013**: the two are within 0.035 s under the clean protocol.
- The earlier "port brakes ~9 % harder" (T6) came from entry-speed-confounded runs; it is NOT
  reproduced with cold discs and a matched 100 km/h press. Preliminary: n=1 on the original
  (its run-to-run spread unknown), n=3 on the port.
- Port disc temps at the press are now readable via `bt_*` (near ambient by construction);
  the original's plugin does not expose disc temperature.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/am2_port_brake_gt3_clean_100_stdout`,
`g002_orig_brake_clean1.stdout`.

## Update: original n=4 (`am_diff --engine original --mode brake --n 3 --start 131`)

| run | steer... brake at | peak | 100->0 |
|---|---:|---:|---:|
| 130 | 100.3 km/h | 104.0 | 2.717 s |
| 131 | 100.0 km/h | 101.7 | 2.707 s |
| 132 | 103.0 km/h | 104.7 | 2.663 s |
| 133 | 100.9 km/h | 103.3 | 2.688 s |

**Original n=4 mean 2.694 s, spread 0.054 s** (port n=3 2.752 s, spread 0.012 s).

- **Port/original ratio = 2.752 / 2.694 = 1.022** (the port takes ~2.2 % longer; the gap 0.058 s is about the original's own spread 0.054 s).
- No significant brake difference under the clean protocol; the T6 "port ~9 % stronger" is not reproduced (it was entry-speed/brake-thermal confounded).
- Caveat: the original's n=4 spread is 4.5x the port's - the original arm needs more repeats before a tight statement.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/g002_orig_brake_clean{1,n3}.stdout`.
