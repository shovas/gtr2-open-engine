# AN2: headlights status check (2026-12-20)

Mission inventory row 10 states "night lights (no headlight symbol anywhere in `game/*.c`)". This is stale.

Evidence:
- `game/controls.c:107` defines control `"Headlights"`.
- `game/controls.h:59` defines `CTL_HEADLIGHTS`; mapped in `game/controls.c:636`.
- `game/lights.c` implements headlight beams (`beam_make`, "Headlights On Cars" PLR setting, per-car beam draw). Comments reference spec_phares and "Headlight beams as light (port choice)".
- `game/race.c`/others reference lights (not fully audited here).

Conclusion: headlight/beam code exists in engine (controls + lights.c). "No headlight symbol anywhere in game/*.c" is incorrect. Runtime/night behavior not verified in this note.
