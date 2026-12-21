# AO4 drylog probe (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3, 2 AI)

Port probe (dry conditions): `track=4Monza veh=03064_NGT_PORSCHE_GT3.car opponents=2 race drive drylog quitafter=20` (quitafter didn't fire while driving due to hook bug fixed in 60cf85d; run timed out).

Evidence (`${TMPDIR:-/tmp}/open-gtr2/evidence/ao4/drylog_probe.stdout`):
- `dry:` lines emitted once per second per AI car (t=52.94..61.94 observed), format includes lap, speed, wline/w_on/w_off and per-wheel (d, cell, table) wetness.
- Dry run values all 0.000 for wetness fields (`wline 0.000 w_on 0.000 w_off 0.000`, wheel cell/table 0.000), as expected.
- Confirms drylog instrumentation path is active in port build.

Retry with fixed quitafter hook was launched (`drylog_probe2`) for clean-exit confirmation.
