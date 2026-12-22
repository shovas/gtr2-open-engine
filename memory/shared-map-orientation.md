# Shared-map orientation (oriX/Y/Z) parity with the original GTR2 plugin

2026-12-22. Read when touching `rfmap.c` `oriX/Y/Z` or the `yaw_deg` CSV column, or
comparing orientation/slip across engines.

- **The original plugin's `oriX/Y/Z` is the transpose of the port's current write.**
  `999dbcd` (2026-12-22) changed `rfmap.c` to `oriX=(r0,r1,r2)`, `oriZ=(r6,r7,r8)` (the
  local axes in world, i.e. `mb_to_local`'s rows) - this does NOT match the original
  plugin. The old mapping `oriX=(r0,r3,r6)`, `oriY=(r1,r4,r7)`, `oriZ=(r2,r5,r8)` did.
  (tested: same grid pose x≈-268,z≈401 gives original `yaw_deg=+80.48` vs port `-80.48`
  with `yaw=atan2(-oriZ.x,-oriZ.z)`; flat car old rows give -h like the original, new
  columns give +h; right-turn original yaw = -(body heading) while port yaw = +body
  heading, `evidence/an2/planner_review_20261222b.md` §2)
- **Consequence:** external telemetry readers get the wrong orientation matrix from the
  port (`AP`/shared-map contract, "one reader, both engines"), and a derived `yaw_deg`
  has opposite sign between engines. `localVel`/`slip_deg` are unaffected (computed
  from physics `r` directly; both maps have local +x = left, checked by
  `localAccel.x` sign in a right turn).
- **Fix:** restore the old row mapping in `game/rfmap.c` (`oriX`=(r0,r3,r6) etc.) and
  add a regression check: the same static pose on both engines gives the same `yaw_deg`
  (e.g. both ±80.48 at the Imola grid). Do not rename the fields; the semantic name
  differs from the plugin's actual convention. (planned, worker unit)
- Also verify other orientation-dependent exports after the fix (a corner run's yaw
  should then make `yaw - path_heading` equal ±slip just as the original's does).
