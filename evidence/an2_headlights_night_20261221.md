# AN2: headlights at night - runtime check (2026-12-21, port)

The inventory correction (`an2_headlights_status_20261220.md`) showed the headlight code exists. This checks what actually happens at runtime.

Runs: `starttime=1320` (22:00), 4Monza, GT3, `cmd=Headlights@12+0.2`, then a `rec=night,13.5,13.8` frame capture (`recquit`).

## Observed

- **`starttime` does make it night**: the captured 640x480 frame is dark (a day frame is fully lit); the "sun Intensity 1.00" load line is not a darkness measure.
- **The Headlights control toggles**: `cmd state ... headlights 1` from t=12 on.
- **No beams are drawn**: `prof lights: 0.00 beams/frame ... receivers: track 0.0 draws 0 tris, cars 0.0 draws 0 tris` in both the parked and the "driving" run, and the captured frame shows no lit cone on the road ahead.
- **The driving attempt did not move the car** (0.0 km/h with Accelerate held 14-19 s), so the beams-while-driving case is NOT verified; the reason the car stayed put is not established (possibly the green came later than the command).

## Status

Runtime headlight beams at night are **not observed working**. The code exists (`game/lights.c`, `CTL_HEADLIGHTS`), the control toggles, but no beam geometry appears in these runs. This is an open question for a real driving run (not a tuning decision): either the parked car does not make beams (expected?) or the beam path has a gap. The driving half must be re-run with the car actually moving (e.g. after the race is green) before any conclusion.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/headlights_night{1,2,3}.stdout` and `headlights_night3/rec/night_0001.rgba` (frames converted for inspection).

## Update: the decisive run (night + moving + headlights on)

The earlier runs were parked (the car was in neutral: with shift taps as in the am_brake recipe it launches - `day_ctl3`: 20.9 -> 57.5 km/h). The final run (`headlights_night5`) held all three conditions:

- 22:00 session (`starttime=1320`), car moving at 56.9 km/h, `headlights 1` (t 15.01),
- frames captured 15.5-15.9 s.

Result: **`prof lights: 0.00 beams/frame`** at the capture time and **no beam in the captured frame** (the road ahead is lit only by the ambient night lamps; the large red region is the car's hood - it appears identically in the daylight capture).

So: the headlight control and the code path exist, but no beam geometry is drawn in this run at night while moving. This is a recorded open question (a possible AO gap in the beam path - e.g. a condition the car/camera does not meet), NOT a tuning decision, and not yet a defect claim.

## Beam-path investigation (code + tooling reach)

- The beam needs a valid car projector with a texture: `race_capture.c` calls `lights_car(...)` only if `spin_body_projector` returns one (valid + tex), and `lights_car` (lights.c) also drops a car whose `proj->fixed` says off. The projector comes from the loaded model's `SpinProjector`.
- The model's lamps/projector report (`spin_survey_lamps`, "projector (not made) / at the nose / on the head lamps' faces") is only reachable through `matsurvey`, which in this GTR2 install answers "matsurvey: no catalog or no series" (GTR2 has no series catalog) - so the report cannot be produced this way.
- The car's GEN/CAS are packed inside the vehicle `.GTR` archives (`03064_tex.gtr`, ...), so the headlight instances cannot be read directly without extracting them.
- Net: whether the GT3's model provides a valid headlight projector is undetermined from outside; the 0-beams observation stays an open question (model/content condition vs port gap).

## Resolved (2026-12-21): the GT3 model never enables its headlight projector

Reading the car's own graphics file `PORSCHE_996GT3RS.cas` (text, in the team folder):
`Projector=HL_1_PLR` and `Projector=HL_2_PLR` both have **`Active=False`** (Moveable=True, Dyn=True,
Texmap=HL_*_PLR.DDS), and the file has **no HLIGHTDS / HLIGHTPS instances** (grep finds none).

The port's rule (`game/spin.c:484`: `g_proj.paired = have[0][0] && have[0][1]` - both head lamp
instances; `game/spin_car.c:468`: `out->fixed = p->paired ? -1 : p->active`) then gives fixed = active
= False, so `lights_car` (`game/lights.c`) keeps the beam off: the game's own documented behaviour
("The headlights switch the beam of a car with both head lamp instances; another keeps its Active=",
spec_phares 6.1).

So the 0-beams observation is a MODEL/CONTENT condition of this car, not a port beam-path gap: the
headlight control works, the code follows the game's rule, and this car's projector is never enabled.
Cars whose .cas has HLIGHTDS/HLIGHTPS (paired) would show beams; that is a separate content check.

## Content-wide check (2026-12-21): no car in the install has the switch instances

`grep -rli "HLIGHTDS\|HLIGHTPS" GameData/Teams --include="*.cas"` finds NOTHING: no installed
car's graphics file declares the head lamp switch instances. With the port's rule
(`paired = both instances`), no car in this content can turn its headlight projector on, so
the 0-beams observation is the expected result for every car here, and the beam path cannot
be exercised with the available content. A car authored with HLIGHTDS/HLIGHTPS would be
needed to verify the beams (recorded as a content limitation, not a port gap).
