# GTR2 texture pipeline: search order, mip-filter flags, the `w68` mip cap (Y1 A1/A2/A3/B1)

The texture-path rows of the fidelity gap list (`gtr2-fidelity-gap-list.md`), with what was found
and what landed. All verified by the gate smokes; evidence paths under
`${TMPDIR:-/tmp}/open-gtr2/evidence/` (mirrored — AG1).

## B1 — the track base-map search order (fixed 2026-12-15)
- **Was:** the track path searched in an order that contradicted both the spec **and** the car
  path (port-first extension guesses).
- **Now:** `.DDS` first, then the name's own extension (the spec's and the car path's order), with
  the port's `.tga/.bmp` fallbacks kept **after** — so an installed `FOO.DDS` wins over a stale
  `FOO.TGA` beside it, exactly as the car path already behaved.
- **Evidence:** `evidence/y1b_b1_smokes.log` — build RC=0, RF1 2/2, GTR2 3/3, **0 textures not
  loaded** (the regression line to watch in any smoke's keylines).

## A1 — stage mip-filter flags (verified live)
- The GMT stage's flags carry real mip control (`0x18` = `MIPS|MIPFILTER1`, `0x20018`-style words
  seen throughout the AE1 census) and the readers consume them.
- **Verified** on a build containing the flags: RF1 2/2 + GTR2 3/3 (`evidence/y1_a1_verify.log`),
  and the content census proved the flags occur in installed content (not dead code).

## A2 — the `w68` mip-level cap (implemented + verified 2026-12-15)
- **Was:** stages declare `w68` = wanted mip levels (1–5), nothing enforced a bound.
- **Census first (Y1PROBE, temporary instrumentation auto-reverted):** 19,572 stages across
  RF1+GTR2 normal runs; **5,304 with `w68>0`** (4,197×`1` already handled); **1,107 needed the
  unenforced cap** (w68 = 2..5).
- **Now:** `max_levels` threaded end-to-end (`b99a0d6`) — `gfx.h`/`glview.h`/the X-macro rows to
  both backends' choke points (`dds_make` clamp, `rgba_make` bound, `gfx_pc_estimate`), the car
  side from `TexUse`/`GmtStage.mip_levels`, the track side via `g_tex_mip_levels` +
  `TexReq.max_levels`; `<= 0` (incl. `-1` = all) passes through byte-identically.
- **Evidence:** both gate smokes PASS on the probe build with **106 live truncations across 38
  files** (`10->2` … `6->3`, car + track paths firing; `evidence/a2_probe/`), then the
  probe-reverted final build + final-state quick smokes PASS (`evidence/a2_final/`).

## A3 — the `0x100` texture-key suffix (measured-zero, recorded)
- The spec's flag-`0x100` texture-key-suffix mechanism has **no test material**: no installed
  stage carries it (the census). Mechanism documented in the gap list's A3 row; implementation
  deferred until content needs it.

## Related limits (stated in `CAPABILITIES.md`)
- Pictures beyond **4096/side** and DDS beyond **8192/side** are refused (port limits, no spec
  backing); PPM/PFM/HDR pictures are not decoded (no installed content reads them).

## Cross-references
- Gap list rows A1/A2/A3/B1 (`gtr2-fidelity-gap-list.md`); AE1's stage-record decode now exposes
  these flags from data (`gtr2-gmt-format.md`); mission Y1; INDEX's GMT row carries the keywords
  (mip, w68, mip cap, DDS, texture search order).
