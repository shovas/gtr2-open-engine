# AO5 exposure test: dynamic sky off (fixed seed) — 2026-12-24

Controlled Imola paused capture (same protocol, fixed seed 0x113493A4, RREFLECT+*R-dome
fixes present). Temp patch forced `sky_dome_on()=0`; reverted and rebuilt clean after.

- Baseline (dyn sky on, 0 dome batches bound): pure road 0.2646 dark 0.006 rgb (0.267,0.264,0.267), sky 0.141 dark 0.0 rgb (0.123,0.143,0.176), exposure 2.5.
- Dyn sky off (`~Dynamic Sky 0`): pure road 0.2646 dark 0.006, sky 0.141 dark 0.0, exposure 2.5 (identical rects).

Conclusion: exposure 2.5 is not explained by dynamic-sky rendering in this configuration
(and was not fixed by the road/sky blackness fixes). Different hypothesis needed.
