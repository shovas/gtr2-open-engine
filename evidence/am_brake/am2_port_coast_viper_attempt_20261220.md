# AM2 GT Viper in-gear coast: not measurable on 4Monza (deviation, 2026-12-20)

`scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --track 4Monza --veh 03004_GT_VIPER.car`

| attempt | hold | release | peak | result |
|---|---:|---:|---:|---|
| runs 700-702 | 12 | 20 s | 190.0 km/h | BAND_MISSING coast=3-4 |
| run 703 | 10 | 18 s | 188.6 km/h | BAND_MISSING coast=38 |
| run 704 | 7 | 15 s | 138.7 km/h | BAND_MISSING coast=783 |

Cause (from telemetry, run703): the car is already ~4 m from the track-exit region when it crosses 165 km/h downward (165 at z=-326.7, first surf2 at z=-323.1, et 20.98 at 155.5 km/h). The Viper's acceleration saturates near 190 km/h, so any release that reaches 165 leaves no runway to complete 165->145; a release low enough to leave runway (hold 7) cannot reach 165. The only clean sliver in run703 was 165->155 (0.700 s).

Conclusion: GT Viper coast breadth is blocked by 4Monza's straight length, not by the car or harness. Not retried further (parameter space exhausted for this track). NGT/SafetyCar cars remain the AM2 breadth set. Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run700-702,703,704/`.
