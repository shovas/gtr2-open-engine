# AO5 Porsche windscreen material census — 2026-12-27

## Question

The AO5 captures show a broad, grey-brown windscreen band in the port. This read-only check asks
whether the selected team window texture is missing its alpha channel or whether the owned cockpit
GMT describes separate glass and paint materials. It does not make an original/port visual parity
claim; those captures have different camera framing.

## Sources and method

- Read-only GTR2 assets under `../isimotor/GTR2Steam/GameData/Teams/NGT/Porsche 996 GT3 RS Teams/`.
- Read the `GMOTORMAS10` type-0 member tables in `PORSCHE_996GT3RS_TEX.GTR`,
  `PORSCHE_996GT3RS_CPIT.GTR`, and `AB Motorsport/03064_tex.gtr`; inspected the cockpit GMT
  material tail using the established `game/mas.c` archive layout and
  `knowledge/topics/gtr2-gmt-format.md` material-boundary rule.
- Decoded only the two DDS members in a randomly named temporary directory under
  `${TMPDIR:-/tmp}/open-gtr2`, inspected channel/alpha statistics with ImageMagick, and removed
  the temporary extraction when the command exited.
- Cross-checked texture resolution against the port run log in
  `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_matrix_20261224/imola_day_dry/log.txt`.

## Findings

- Main texture archive member `PORSCHE_996GT3RS_WINDOWS.DDS` is 128×128, DXT5, with alpha range
  0–1 and mean alpha 0.899.
- Team archive member `AB Motorsport/03064_tex.gtr` contains
  `03064_PORSCHE_996GT3RS_WINDOWS.DDS`, 512×512 DXT5, with alpha range 0–1 and mean alpha 0.794.
  The Imola port log explicitly reports binding the `PORSCHE_996GT3RS_WINDOWS.TGA` material name
  to the `03064_...WINDOWS.DDS` team-prefixed texture. This is evidence the intended team override
  is selected and has alpha; it does not establish that original GTR2 selects the same member in
  this session.
- In `PORSCHE_996GT3RS_COCKPIT_CHASSIS_STYLE1.GMT`, material `WC_TEAM_WINDOWS_GL_A8` begins at
  file offset `0x20718`. It has material flags `0x68910063`, blend pair `(5, 6)`, white ambient
  and diffuse RGBA, and shader names `L0CMAPT0`, `L1CMAPADDALPHAREFLECTT0`, and
  `L2CMAPSPECMAPADDGRAYSCALEREFLECTT0`. Its ten-record stage list includes the base windows TGA,
  `EMAP_GLASS.DDS`, and `MATH` entries. A separate `WC_TEAM_WINDOWS_PA` starts at `0x1ED98`,
  uses blend pair `(2, 1)`, and names `EMAP_PAINT.DDS` in its corresponding stages.
- The chassis style 2/3 members use their own window materials and masks (`WINDOWS_MASK160.TGA`
  and `WINDOWS_MASK2004.TGA`). The current capture log does not identify which chassis-style GMT
  was active, so style 1 cannot yet be attributed to the shown pixels.

## Interpretation and next discriminator

The source texture has alpha and the glass material is explicitly a blended, multi-level material.
The evidence does not support fixing a missing-alpha or wrong team-prefix bug. It also does not
settle whether the apparent band difference comes from style selection, stage/level binding, glass
lighting, or camera pose. The port's `levels[0].count = 1` policy and the GTR2 mapping from stage
records to levels remain open in the GMT topic; inspect the active style and compare a matched
cockpit view before changing those semantics.
