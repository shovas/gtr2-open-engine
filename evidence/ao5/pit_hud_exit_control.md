# AO5 pit HUD exit control: preregistered test

Date: 2026-12-29. Status: plan recorded before source edit, build, or run.

## Question and prior result

The direct Imola/Porsche zero-opponent `race drive pittest` test showed service and leaving with the full native PITMENU visible, then stayed in leaving under the 240 s cap. It held the test brake through the logged interval. This is port-only evidence; original visual parity remains unknown. The question is whether normal pit-lane exit removes the sheet.

## Competing control routes and choice

- Bounded brake release and low throttle/steering would require an evidenced Imola stall-to-XPITOUT steering line. No such input route is retained; fixed open-loop controls risk a wall or branch-loss clearance.
- Opt-in post-service AI handover uses the existing Toggle AI Control path. `game/ai_player.c:230–330` excludes `PIT_LEAVING` (4) from the at-stall stop and initializes a lane car outbound on branch 1. `game/race_control.c:273–340` makes player-to-AI handover immediate, so a long held toggle could queue a return handover. The test must pulse only until AI ownership is seen. This is a source-backed path toward XPITOUT, not proof that it will reach it.

## Exact proposed input and sequence

Private `autotest.txt`: `track=4Imol`, `veh=03064_NGT_PORSCHE_GT3.car`, `opponents=0`, `race`, `drive`, `pittest`, `pitexit` on separate lines. Keep the previous private HUD-enabled profile, stock content, and log-triggered watcher. `pitexit` has no effect without `pittest`. Until the pit probe reports `state=LEAVING` and `in_pits=1`, retain the old brake hold and do not request AI control. At first matching probe, release the test brake, pulse Toggle AI Control for the minimum frames needed to see `ai_player_driven()==1`, and never repeat it. Log arm/ownership and pit probe state/speed. The existing route without `pitexit` remains the stationary control by source inspection; do not spend a second runtime on it.

Acceptance requires the original service fuel/tyre line, then leaving, a player `TRIGGER_PITOUT` event with prior `in_pits=1`, then none, with a none-triggered screenshot showing the full PITMENU sheet absent. The watcher must bind each screenshot to the exact log line and report latency. A branch-loss `pit_lane_test()` path can force NONE without XPITOUT (`game/race_pits.c:336–363`), so none or visual absence without the trigger does not pass. No direct `PIT_NONE` assignment is allowed in the test control. Do not claim original parity from this port-only run.

## Budget, stop, and ownership

Implementation owner: `game/main_autotest.c`, `game/main_autotest_read.c`, `game/main_internal.h`, plus only the minimal player trigger log in `game/race_results.c` if existing logs cannot distinguish the XPITOUT event. Coordinator: this evidence, mission/ledger, independent source review, and runtime integration. One focused incremental build and one ≤240 s private Wine launch, with a fresh runtime lock, renderer verification, scratch free-space guard, and review of scratch above the 32 GiB soft limit. Preserve raw input/profile/build hash/log/watcher/events/images in an external SHA-256 manifest. Stop before build if the implementation would alter normal pit rules or cannot bound the toggle; stop the run at the first unsafe ownership transition, branch-loss-only NONE, missing service, missing XPITOUT by cap, or capture ambiguity. No original run, broad suite, package, VERSION change, or push.
