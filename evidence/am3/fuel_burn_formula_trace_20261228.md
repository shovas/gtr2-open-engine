# AM3 fuel formula trace — bounded static result (2026-12-28)

## Result

The clean-room port's direct player fuel decrement is visible in source. It uses
the loaded engine `FuelConsumption`, throttle-chain output, absolute engine angular
speed, a composed fuel multiplier, timestep, and boost/ram factors. The decrement
expression has **no direct ambient- or track-temperature input**. Temperature is
used by separate engine thermal calculations, so this finding does not rule out
indirect effects through other runtime state.

The read-only original-binary trace identifies where the `FuelConsumption` engine
file parameter is loaded and locates nearby derived uses, but it does **not** reach
the original per-step player fuel decrement. Whether original GTR2's live fuel burn
formula directly consumes ambient or track temperature therefore remains unresolved.
No original code or decompiled output was copied into this report or the repository;
no game was launched and no physics was changed.

## Port source facts

- `game/physics_files.c:837` reads `FuelConsumption` from the resolved engine-file
  key/value list into `c->fuel_use` (the default is `4.4e-5` if absent).
- `game/physics_load.c:1638` composes the player multiplier from the nonnegative
  `Fuel Consumption Multiplier` setting and `g_track_fuel_mult`. The track value is
  initialized to 1 and is loaded from track data (`game/physics_files.c:1051–1057`,
  `game/race_session.c:499`).
- The per-step player decrement in `game/physics_engine_life.c:426–428` forms
  `q = pl_fuel_use * gamma * abs(pl_eng_omega) * (1 + boost_step * boost_effect)
  * (1 + ram_speed * ram_effect)`, then subtracts `fuel_mult * h * q` from the
  player tank, clamps at zero, and updates tank mass. `gamma` is the result of the
  throttle chain (`game/physics.c:1196`).
- `game/physics_engine_life.c:417–428` calls the fuel decrement before separate
  engine thermal/life updates. `engine_heat_after` uses ambient air for thermal
  calculations; it is not an operand of the direct fuel decrement above. This is
  a source-level fact about the port only.
- The separate AI one-second path (`game/physics_tyres.c:328–335`) has a distinct
  expression using `fuel_use`, `fuel_mult`, and `ai_thr_fuel`; it is not substituted
  for the player formula used by this task.

## Original binary method and observed boundary

The locally owned original `../isimotor/GTR2Steam/GTR2.exe` is a PE32 image with
SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`.
The investigation was read-only: `objdump -h` established the image/section map,
`strings -a -t x` located the `FuelConsumption` key at file offset `0x2a1bd0`,
and radare2 `aaa` plus `axt` found one direct code reference from
`fcn.005957c0` at `0x005958c6`. Addresses below are PE image VAs from that binary.

At `0x005958bf`, the function prepares the destination at `ESI+0x740`; at
`0x005958c6` it pushes the `FuelConsumption` key (VA `0x006a27d0`); and at
`0x005958d2` it calls the shared parser/helper at `0x00622ea0`. The adjacent code
loads the `FuelEstimate` key into a separate field at `ESI+0x748`. A nearby
derived-data path at `0x00598557–0x0059856b` multiplies the `+0x748` and `+0x740`
values with additional constants. Another candidate copy/use appears at
`0x00456d07` (load `ESI+0x740`, store `EBX+0x1d8`) and at `0x0058cfd9`; those
references were not enough to identify a live fuel-decrement operation. The
string-table source marker `..\Source\vehload.cpp` occurs in the loader's nearby
diagnostic path; it is consistent with, but does not independently name, the
function's semantic role.

The trace stops at the boundary between this parsed engine-data object and the
runtime player simulation object. The loader references establish parameter
ingestion, not the final burn expression. Although the binary contains separate
ambient/track-temperature UI and data strings, a string census cannot prove whether
those values reach the runtime fuel update.

## Smallest next discriminator

Continue from the observed `ESI+0x740` load/copy chain to the original player
per-step fuel store, identifying the destination tank field and every operand that
feeds its decrement. A read-only debugger against one existing Wine session or a
bounded static cross-reference of the copied field may distinguish that path; do
not infer it from the `FuelEstimate` branch. If the chain remains unresolved, a
pre-registered original-side comparison that changes only ambient/track temperature
while holding car, track, fuel setting, throttle/RPM exposure and duration fixed is
the runtime discriminator. The six-run pilot does not supply that controlled pair.

## Budget and stop record

This pass used the two planned static pivots: (1) key-string reference to the
engine-data loader; (2) search of the loaded field's candidate copy/use sites.
No game launch occurred. The two-pivot boundary was honored. The result is useful
for narrowing the next trace but does not answer the original formula's direct
temperature dependency. Relevant binary methodology and cumulative address notes
are also recorded in `knowledge/topics/gtr2-binary-reverse.md`.
