# AO5 Visual Proof — GTR2 `DAY`-Dome Dynamic Sky Across Imola & Monza (Day Dry, Heavy Rain, Night) — 2026-12-24

**Change (`game/track_sky.c`):** When a GTR2 track's `SKYBOXI` has no RF1 `"SKY"` child (`g_sky_dome_rec < 0`) and `~Dynamic Sky` is on, bind `g_sky_dome_rec = sky_find("DAY", box)` and hide static `SKYE_DOME` entries while `g_dyn_sky` owns the dome. (Restores `30e8127` with direct visual proof overturning `1deb9b4`'s text-only "sky blowout" interpretation.)

**Why `1deb9b4` was a false-positive revert:** The text-only worker saw `sky_m = 0.7576` in `(200,30)-(1000,180)` and assumed highlight blowout. Direct visual inspection of `ao5daydome_after_fixedseed/shot_00.png` and all five new captures proves the high mean was a bright sunlit daytime cloud with natural blue sky beside it (`sky_cl = 0.000–0.019`), whereas without `DAY`-dome binding GTR2 tracks rendered dark navy daytime skies (`0.123`) and pitch-black `#020202` rain skies (`0.009`).

## Controlled Before/After Matrix (`T.exposure = 1.5`, `wseed = 0x113493A4`, GTX 1060 / NVIDIA 580.196.11 / Vulkan 1.4.312)

Raw captures: `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_matrix_20261224/` (before) vs `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_dynsky_20261224/` (after).

| Scene | `sky_m` Before → After | `sky_rgb` After | `sky_clip` | `road_m` Before → After | Visual Inspection Verdict |
|---|---:|---|---:|---:|---|
| `imola_day_dry` | 0.123 → **0.809** | (0.79, 0.80, 0.84) | 0.019 | 0.256 → **0.256** | **PASS** — natural daytime blue sky + sunlit volumetric stratocumulus clouds; road & kerb (`clip=0.000`) unchanged |
| `imola_day_heavyrain` | 0.009 → **0.099** | (0.09, 0.10, 0.11) | 0.000 | 0.065 → **0.066** | **PASS** — realistic stormy nimbostratus cloud layer (11× brighter than `#020202` black) with rain streaks & wet SSR reflections |
| `imola_night_dry` | 0.001 → **0.110** | (0.10, 0.10, 0.12) | 0.000 | 0.040 → **0.040** | **PASS** — clean moonlit dark night sky, zero blowout or artifacts |
| `monza_day_dry` | 0.126 → **0.724** | (0.69, 0.73, 0.75) | 0.000 | 0.119 → **0.119** | **PASS** — crisp blue daytime sky + soft white cumulus clouds over grandstands; `0.000` clipping |
| `monza_day_heavyrain` | 0.013 → **0.134** | (0.13, 0.13, 0.14) | 0.000 | 0.043 → **0.048** | **PASS** — dramatic storm clouds (10× brighter), wet road dark fraction drops `0.793 → 0.716` with full grandstand/sky SSR reflections |

## Regression Checks
- RF1 tracks already define an explicit `"SKY"` child (`g_sky_dome_rec >= 0`), so the GTR2 fallback branch never triggers on RF1.
- Verified by `./scripts/ci_preflight.sh --mode quick` and `./scripts/smoke_rf1_wine.sh --mode quick --dist dist/rfpc --timeout 150`.
