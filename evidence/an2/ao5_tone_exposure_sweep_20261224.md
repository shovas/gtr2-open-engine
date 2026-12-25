# AO5 tonemap exposure sweep (fixed seed) — 2026-12-24

Controlled Imola paused captures (same protocol, fixed seed 0x113493A4, RREFLECT+*R-dome
fixes). Temp patch forced `vk_tone.c` `T.exposure`; reverted and rebuilt clean after each.

| T.exposure | pure road mean | road dark | road rgb | sky mean | sky dark | sky rgb |
|---:|---:|---:|---:|---:|---:|---:|
| 2.5 (baseline) | 0.2646 | 0.006 | (0.267,0.264,0.267) | 0.1410 | 0.0 | (0.123,0.143,0.176) |
| 1.5 | 0.3337 | 0.007 | (0.340,0.332,0.331) | 0.1642 | 0.0 | (0.143,0.167,0.203) |
| 1.0 | 0.3337 | 0.007 | (0.340,0.332,0.331) | 0.1642 | 0.0 | (0.143,0.167,0.203) |

Notes:
- 2.5 -> 1.5 brightens road/sky measurably.
- 1.5 and 1.0 measured identical in these rects (possible tonemap saturation/clamp in this scene).
- No default changed (global visual risk; needs broader validation). Evidence only.
