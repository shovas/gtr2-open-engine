# AO5 exposure test: forced g_sky.exposure=1.0 (fixed seed) — 2026-12-24

Controlled Imola paused capture (same protocol, fixed seed 0x113493A4, RREFLECT+*R-dome
fixes present). Temp patch forced `g_sky.exposure = 1.0f`; reverted and rebuilt clean after.

- Baseline (sky log exposure 2.5): pure road 0.2646 dark 0.006, sky 0.141 dark 0.0 (B>R).
- Forced sky log exposure 1.0: pure road 0.2646 dark 0.006, sky 0.141 dark 0.0 (identical).

Conclusion: `g_sky.exposure` (the sky-system logged value) does not drive final rendered
brightness in this configuration; the effective tonemap exposure is elsewhere (`vk_tone.c`
`T.exposure` / tonemap path). Hypothesis not the cause.
