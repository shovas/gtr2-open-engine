# AO5 tonemap exposure test (T.exposure) — 2026-12-24

Controlled Imola paused capture (same protocol, fixed seed 0x113493A4, RREFLECT+*R-dome
fixes present). Temp patch forced `vk_tone.c` `T.exposure = 1.0f`; reverted and rebuilt clean.

- Baseline (T.exposure 2.5 default): pure road 0.2646 dark 0.006 rgb (0.267,0.264,0.267), sky 0.141 dark 0.0 rgb (0.123,0.143,0.176).
- T.exposure 1.0: pure road 0.3337 dark 0.007 rgb (0.340,0.332,0.331), sky 0.1642 dark 0.0 rgb (0.143,0.167,0.203).

Conclusion: `vk_tone.c` `T.exposure` is the actual brightness lever (unlike `g_sky.exposure`).
Lowering 2.5->1.0 brightens road/sky measurably, but default change is global/risky without
broader visual validation; not committed.
