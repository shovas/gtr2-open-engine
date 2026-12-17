# T5 (AN2/M4) run 1 — pit-stop correctness evidence

Host clock 2026-12-17, `-0500`. Pre-registration: `evidence/journey/t5_preregister.md`
(trigger committed `faf5046` before the run; detection method recorded `02198a7` before the
pit result). Run dir: `dist/rfpc/run/m4_pits` (raw log + XMLs mirrored to
`${TMPDIR}/open-gtr2/evidence/journey/run_m4_1/`). Trigger: the journey arms
`pittest` + `aipit` + `aihit` at the race's Drive (kind 7); `aiat` not needed — aipit's
1200-frame clock and pittest's wall clock both start at the race's green.

## Result: M4's acceptance MET — a full race with an observed refuel + tyre change + repair

The T4 checker still passes on this run (`m3_journey_check.py` → **PASS rc=0**: transitions
`1→5→6→7`, four XMLs × 7 drivers, player P7 with grid, DONE at menu) — the pit tests did not
disturb the journey.

### The service effects (detection method items 1–4, numeric state — not log prose)

From the `ai0` state lines (`ai_debug_line`, one per second around the stop):

| Moment | state | fuel (L) | tyre tread `tw` | aero drag `dx` | crew `cr` |
|--------|-------|----------|-----------------|----------------|-----------|
| racing, after `aihit` | st=4 pit=1 | 7.8 | 0.9990 | **0.18** (the pre-registered hit) | 0 |
| on the box, service running | st=2 pit=1 | 5.7 | 0.9974 | 0.34 | 235 |
| **service done** | st=3 pit=0 | **10.0** | **1.0000** | **0.17** | 235 |

1. **Refuel**: 5.7 → **10.0 L** (+4.3 L; the service's fuel target, `spec_stands` §4
   "final fuel").
2. **Tyre change**: tread 0.9974 → **1.0000** (four new tyres — `ai_pits.c:1188`: *"wheel's
   tyre made new (tread 1, cold) … only the fuel flows during the service"*).
3. **Repair**: `aihit`'s aero damage (0.18, rose to 0.34 during the stop) repaired to
   **0.17** — the repair mask's work (`spec_stands` §4 "repair"; §5's damage row still flags
   the *decision* side as missing — our trigger forced the stop).
4. **Persisted**: the race XML `…-33SR.xml` carries **`<Pitstops>1</Pitstops>` for six cars**
   (the six AI), `<Pitstops>0</Pitstops>` for the player.

`pitcrew:` notes the animated crew is not made — **STARTBOX.GMT is absent from the shipped
content on BOTH sides** (the original install's `GameData/Scripts/` holds the same three files:
`crew.gtr`, `pitstop.grd`, `pitviews.cam`) — inherited content limit, not a port defect; the
service itself runs without the animation.

### Known limitation (recorded, not hidden)

The **player's `pittest` stop did not service**: under the journey's AI takeover the direct
`phys_set_fuel`/`phys_set_tyre_wear` writes were clobbered (fuel read 49.79, not 5.0; tread
1.000, not 0.90) and the placement aborted (`stop 2 -> 0`, *"the lane left"*). `pittest` is
built for a human-driven car (it sits on the box without input); the AI's per-tick state sync
overwrites the writes. The field's stops (`aipit`) carry M4's acceptance; a player-car variant
needs the AI released until after the service (scheduled re-arm) — follow-up if a player-side
stop is wanted.

### Anchors

`spec_stands` §4 (Outputs: *"Target of the fuel menu; duration of the service; final fuel;
new tyres; repair"* — exactly the three observed) and §5 (the comparison table; its stale
**"Tyres at the pit: Missing"** verdict corrected with this run's evidence in
`docs/specs/spec_stands.md`); `spec_ia_pneus` §3.3/3.4 (the fitted set's grip, the
`AIPitThreshold` decision `0.79 < 0.85` behind `aiwear`).
