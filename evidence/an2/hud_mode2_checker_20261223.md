# GTR2 HUD Mode 2 (Minimal) + deterministic mode checker (2026-12-23)

Implemented Blueprint 2 (Slice 1B Mode-2 compact box + vision-free mode checker). Verified
with a multi-car green race capture (`opponents=6`, `Allow HUD in cockpit="1"`, cockpit view,
all three Minimal HUD positions).

## Code

- `game/hud.c` `gtr2_hud_draw_minimal(h, sw, sh)`: compact dark box (160x56, margin 12) at
  `Minimal HUD Position` 0=left / 1=center / 2=right, drawn as dark RGBA(0,0,0,175) panel,
  orange gear + speed (KPH/MPH per `Speed Units`), white `RPM`, and an RPM bar with the shift
  red at `up_rpm`.
- `hud_frame` `!g_loaded` branch dispatches `hud == 2` to `gtr2_hud_draw_minimal`, otherwise
  `gtr2_hud_draw` (Full). Mode 0 still draws nothing. Toggle HUD cycle unchanged
  (`1 Full -> 2 Minimal -> 0 Off -> 1 Full` with `Minimal HUD="1"`).
- `tools/hud_mode_diff_check.py`: pure Python/ffmpeg deterministic verifier (no image library):
  decodes three same-size PNG/TGA screenshots (`--full`, `--minimal`, `--off`) to rgb24, computes
  mean absolute channel differences in the four corners, centre, and the Mode-2 box geometry
  for `--pos`. Pass: Full corners >1.0 and centre <0.2; Minimal box >1.0, other corners and
  centre <0.2. Supports `--json` (defaults documented in `--help`).

## Capture protocol (deterministic, paused scene)

Run dir from `cm46` UserData with PLR edits `Allow HUD in cockpit="1"`, `HUD="1"`,
`Minimal HUD="1"`, `Minimal HUD Position="0|1|2"`. `autotest.txt`:
```
track=4Imol
veh=03064_NGT_PORSCHE_GT3.car
opponents=6
race
drive
steps=1
shots=21.0,21.6,22.2
cmd=Accelerate@8+12,Pause@20+0.2,Toggle_HUD@21.2+0.2,Toggle_HUD@21.8+0.2
quitafter=26
```
Log confirmed `session: Race begins (type 7, 6 AI)` and `green: Race at 11.50 s`; Paused=1
before all shots. Note: command names with spaces use `_` (`Toggle_HUD`; bare `Toggle HUD`
parses the word `Toggle` as an unknown command). Shots: `shot_00` = Full, `shot_01` = Minimal
(after first toggle), `shot_02` = Off (after second toggle). Captures are 1280x1024 TGA; PNGs
converted with ImageMagick `convert`.

## Results (`tools/hud_mode_diff_check.py`, pos = 2 default)

| check | TL | TR | BL | BR | box | centre | result |
|---|---:|---:|---:|---:|---:|---:|---|
| Full vs Off (pos2) | 12.961 | 6.860 | 9.334 | 13.411 | - | 0.017 | corners >1, centre <0.2 |
| Minimal vs Off (pos2) | 0.002 | 0.001 | 0.002 | - (box corner) | 17.531 | 0.003 | only box >1, result PASS |
| Full vs Off (pos0) | 15.282 | 9.546 | 8.409 | 11.305 | - | 0.054 | PASS |
| Minimal vs Off (pos0) | 0.021 | 0.018 | - (box corner) | 0.016 | 21.127 | 0.021 | box at x 12..172, PASS |
| Full vs Off (pos1) | 15.073 | 9.061 | 8.096 | 10.881 | - | 0.064 | PASS |
| Minimal vs Off (pos1) | 0.025 | 0.021 | 0.014 | 0.020 | 15.536 | 0.026 | box at x 560..720, PASS |

Box geometry matches `gtr2_hud_draw_minimal`: pos2 box x 1108..1268, y 956..1012; pos0 x
12..172; pos1 x 560..720. In every capture the minimal box has orange/white HUD text pixels
(36 orange, 37 white at pos2/pos0/pos1), and Off has 0; Full corners have HUD pixels.

Artifacts (scratch):
- `/tmp/open-gtr2/evidence/an2/hud_modecap3/{shot_00,shot_01,shot_02}.{tga,png}`, `result.json`
- `/tmp/open-gtr2/evidence/an2/hud_modecap_pos0/`, `hud_modecap_pos1/` (same files)
- Logs: `hud_modecap3/log.txt` (and `hud_modecap_pos{0,1}/log.txt`).

## Notes / next

- Full HUD still draws the procedural composite overlay (not native `STEX.GTR`/`UIAssets.GTR`
  art); Mode-2 content is gear+speed+RPM bar per blueprint, while the original `run245`
  minimal capture shows primarily the large orange gear digit; visual refinement of Mode-2
  exact content vs the original remains if desired.
- Next: Slice 2 clean-room runtime loader for `GameData/Teams/STEX.GTR` + `UIData/UIAssets.GTR`
  HUD assets (fallback remains procedural when assets are absent).
