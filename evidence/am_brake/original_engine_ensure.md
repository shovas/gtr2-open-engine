# F0: original harness engine ensure - F0 applied, 5/5 (2026-12-21)

## The working sequence (am_diff.sh run_original, after windowfocus --sync)

1. `scan_speedview` - the read-only dash test: screenshot each camera view (Shift_L between),
   crop the speed-digit box (140x95+1135+895) and test its orange pixels (`o > 0.02`).
2. If a view is lit: the engine runs and the car never moved - go straight to the timed run.
3. Only if every view is dark: ignition `t`, ~1 s, starter `s` 2.5 s, then `scan_speedview` again.
4. Only if still dark: the old throttle-tap probe path (brake-back included), unchanged, then
   scan again.

The old probes poked the car on the healthy path (`a` 0.4 s to check, then `z` 2 s brake to
standstill because it moved) and the brake-to-standstill is the documented stall trigger; the
protocol then had to recover from a failure it had itself caused. F0 removes the poke instead.

## Acceptance runs (5/5 consecutive)

| run | path | t0 | result |
|---|---|---:|---|
| 101 | dash lit in view 2 (orange 0.0586), no poke | 1.7 s | EXIT 0 |
| 102 | dash lit in view 2 | - | EXIT 0 |
| 103 | dash lit in view 2 | - | EXIT 0 |
| 104 | dash lit in view 2 | - | EXIT 0 |
| 105 | dash lit in view 2 | - | EXIT 0 |

Every run: no throttle probe, no brake-back, no "engine already ran" step, no protocol abort.
For comparison, the pre-F0 smoke run 100 took the poke path: "engine already ran (probe moved)
- braking back to standstill", "engine alive after brake (re-probe moved)", t0=2.8 s. The
read-only path also launches earlier (t0 1.7 vs 2.8 s).

## Code

- `scan_speedview` helper + the F0 flow in `scripts/am_diff.sh` (commit `3361deb`).
- The fallback probe path is kept verbatim for a dark dash.
- Logs: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/g003_f0_test.stdout` (run 101),
  `g003_f0_test_4more.stdout` (runs 102-105), `g003_original_smoke.stdout` (run 100, pre-F0).

## Recurrence after acceptance (2026-12-22)

Run 223 (brake, continuous corner harness, during a 600 s display capture) failed with
`engine still dead after starter S - protocol cannot continue`: the dash was never found in the
cockpit views, the same failure family F0 fixed. Runs 224+ retry. So F0 reduced the flake but
did not eliminate it (1 failure in the runs since acceptance) - the harness still needs a retry
or a watchdog rather than treating one attempt as final.
