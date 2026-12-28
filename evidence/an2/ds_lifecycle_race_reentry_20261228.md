# Driving School exit and Race Weekend re-entry (2026-12-28)

## Scope

This is a port-side lifecycle check for `AN2-DS-LIFECYCLE`. It does not compare lesson
scoring with the original game and does not change production navigation or follower tuning.

## Build and runtime

- Build: `scripts/build_pc_linux.sh --mode release --jobs 4` (successful). The staged
  executable reports Open-GTR2 0.8.1 based on source revision `3199e38`; the tested source
  tree also contained the lifecycle changes recorded in this task.
- Writable content copy: `${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam`.
- Profile/run state: fresh `dist/rfpc/run/dslifecycle.ZLdf3x/`.
- Renderer read from the game log: NVIDIA GeForce GTX 1060, Vulkan 1.4.312, NVIDIA
  driver 580.196.11. Wine's separate wined3d startup diagnostic is not the selected game
  renderer.
- Exact invocation:

  ```sh
  scripts/runtime_with_lock.sh codex AN2-DS-LIFECYCLE -- timeout 360 xvfb-run -a env \
    WINEPREFIX="${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2" \
    "$HOME/wine/bin/wine" "$PWD/dist/rfpc/rfpc.exe" \
    --root "${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam" \
    --run run/dslifecycle.ZLdf3x --loglevel 2
  ```

- `autotest.txt` words, in order: `log nopad`, `drivingschool=A1_Level_1`,
  `dsmode=attempt`, `dsfollow=3`, `dslifecycle`, `drive`, `opponents=0`, `sesmins=0.1`,
  `laps=1`, `quitafter=35`.
- Repository checks: `python3 scripts/check_docs.py --mode quick` passed (0 errors; soft size
  notices only); `scripts/check_tracked_assets.sh` passed (1,396 tracked files).

The runtime log is in the ignored staged run directory above; the following selected
lines are copied here so acceptance evidence does not depend on scratch retention:

```text
ds: verdict FAIL (23.42s vs 13.93s, tol 2.00s) 'Basics - Acceleration - A1_Level 1'
dslifecycle: lesson terminal (FAIL (23.42s vs 13.93s, tol 2.00s)), leaving the lesson session
dslifecycle: lesson state cleared; follower/input and HUD lesson source stopped
dslifecycle: transition 1/3 lesson terminal -> monitor
dslifecycle: transition 2/3 monitor -> main menu via Check, then goto Main
dslifecycle: transition 3/3 main menu -> normal Race Weekend navigation
session: Practice 1 begins (type 1, 0 AI)
session: Qualifying begins (type 5, 0 AI)
session: Warmup begins (type 6, 0 AI)
session: Race begins (type 7, 0 AI)
journey: driving session kind 7
perf drive: ...
quitafter: clean exit requested
```

The lesson's terminal verdict was FAIL; this test requires a terminal lesson state, not a
particular score. A log assertion over the full run found no `ds:` or `dsfollow:` records
after the cleanup marker at line 458. The lifecycle code also asserts the Driving School
state is inactive at the transition and before starting Race Weekend. Race Weekend drive
telemetry continued after `session: Race begins`. The wrapper reported process exit code 0
and released `docs/locks/runtime.lock`.

## Acceptance and investigation history

All requested lifecycle transitions occurred in the same process, race driving was
observed, lesson diagnostics did not resume after cleanup, and shutdown was clean.

The first source-built probe exposed a parser-order issue: `dslifecycle` was validated
before the later `drivingschool=` content field had been parsed. Validation was moved to
the end of autotest parsing; the corrected run then exercised the lifecycle. Its first
race-reaching attempt was stopped by the outer 240-second timeout (exit 124) before
shutdown. `quitafter=35` is now ignored until lifecycle mode has entered an actual Race
session; the final 360-second bounded run reached the Race, requested shutdown there and
exited 0. The exact discriminator was session phase plus `race_session_is_race()`, not a
longer timeout. No full-mode suite was run.

## Next dependency-free step attempted: championship journey entry

After closing the lifecycle task, I attempted the existing port-side `champtest`
workflow in a fresh run copy with `log nopad` and
`champtest noime rfm=SRGrandPrix05.rfm season=Hammer_Mixed`. The first transition
failed before selecting a season: `main_menu.c`'s `Check, then goto championship`
calls `nav_open("CAREER_SEASON_SELECT")`, and the loaded GTR2 menu reports
`nav: no page "CAREER_SEASON_SELECT"`. The test then stayed on `MAIN MENU`; its
season buttons were hidden and no championship state was created. The independent
test process was terminated after the script exhausted its steps; it exited 143,
so this run is a route-failure observation, not a passing journey or clean-exit
result. Its runtime lock was released.

Read-only comparison of the same installed `gtr2ui.mnu` showed the real main-menu
championship button releases to the defined page `RESUMEORNEW_CHAMP`; there is no
`Page="CAREER_SEASON_SELECT"` or `Page="CAREER_OPTIONS_SELECT"` definition. This
isolates a stale **test navigation route** (the real UI button directly opens the
defined page) rather than demonstrating that the production UI cannot enter the
workflow. The same fresh-run copy also logged `champtest: season not found or not
pickable`; a read-only inventory found no `.rfm` season file in the GTR2 Steam install.
The nearby owned `RF1Vanilla` tree has rFm files, but substituting one would not establish
GTR2 season behavior and was not done. Next discriminator: first correct the bounded
test to press the existing `APP_BUTTON_GAMEMODESELECT_CHAMPIONSHIP` on `MAIN MENU` and
assert the resulting `RESUMEORNEW_CHAMP` page using a route-only run. Season creation
and round progression then require a GTR2-compatible rFm source; do not infer that
compatibility from RF1 files. The route-only correction remains locally actionable.
