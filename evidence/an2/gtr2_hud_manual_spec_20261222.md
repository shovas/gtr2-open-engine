# GTR2 HUD: what the manual and captures specify vs the port fallback (planner research, 2026-12-22d)

Sources (read-only): the GTR2 manual text in the local reference
`/home/agentshare/simwiki-files/gtr2-manual.txt` ("Understanding the HUD", lines 728-756;
default controls "LCD Mode Spacebar", lines 188-200) and the captured original overlay in
`evidence/an2/gtr2_hud_gap_20261222.md` (frames from run 224: default overlay; Toggle HUD
key 2 hides it). No manual page image or game asset is copied.

## 1. The manual's HUD inventory is one overlay, not a page system

The HUD figure enumerates:

| id | element | id | element |
|---|---|---|---|
| A | Position | H | Low Fuel indicator |
| B | Next Car | I | High Engine Temperature indicator |
| C | Previous Car | J | Pit Indicator (lit when a pit request is made or a penalty requires pitting) |
| D | Lap | K | Speedometer |
| E | Best Lap | L | Tachometer |
| F | Current Lap | M | Gear indicator |
| G | Split Lap | N | Shift Light |

and **Assists 1-8**: Steering, Braking, Stability, Spin Recovery, Damage, Shifting,
Traction Control, Anti-lock Brakes. The manual adds: "The available driving assists for
your chosen difficulty level are shown in the HUD, with the disabled assists greyed out."
The captured original matches this single composite: top-left POS / NEXT / PREV, top-right
LAP / BEST / CURRENT / SPLIT, bottom-left FUEL (captured `FUEL 49.9/22`) / PIT / assist
icons, bottom-right the MoTeC-style dial (green arc, gear digit, SPEED, status ball),
plus a yellow flag icon.

The default-controls list has **`LCD Mode` = Spacebar**, not an MFD page key. In the
rFactor lineage (`docs/specs/spec_lcd_tableau.md`) Display Mode/lCD paging belongs to
the dashboard LCD; the GTR2 manual lists it under driving controls, not a HUD page
cycler. Four original key captures (space / arrows with HUD on and off / pit keys)
showed no overlay page change, and the PLR control list has no MFD page binding.

**Consequence for the port:** the worker's recent `aef0c05`, `c166808`, `b174d71`
commits that render RF1's seven MFD pages (`PAGE n: …`, standings rows, aid tint
squares, `hud_page_text`) in the GTR2 fallback are **not GTR2 behaviour**. They should be
removed or gated out for GTR2 content (keep the RF1 loaded-HUD pages for RF1 content
unchanged). `Display Mode`→`step_page` on the fallback belongs to that same RF1-only
page model; do not count page-frame checks as GTR2 HUD progress. Toggle HUD (key 2) does
work on the original and should stay in the fallback.

## 2. What the fallback must draw (mapped to existing data)

| element | source in the port | current fallback (2026-12-22) |
|---|---|---|
| A Position | `race_place()` / field `ai_count()+1` | `POS nn/mm` drawn ✓ (use race field size) |
| B/C Next/Prev Car | `standings()` + `race_gap()`/`race_hud_gap` + `fmt_gap` (existing `text_standard`, `hud.c:762-780`: same-lap seconds or `±n LAPS`, only once `h->green` and on the same lap status; dashes otherwise) | hardcoded `--:--.---` placeholders ✗ |
| D Lap | `h->laps+1` and session time; capture shows `LAP 01/ 0:09:47` | `LAP %02d/%02d` with `laps_total` → `LAP 01/255` ✗ (wrong field/format) |
| E Best Lap | player/session best (`h->best_split[0]` / `race_best_lap()` / best of `race_standings` as in `text_standard`) | uses `h->prev_best` (previous best only) ✗ |
| F Current Lap | `h->last_lap` for 15 s after line, else `h->lap_time` (`text_standard` rule) | running `lap_time` only; no line-hold rule |
| G Split Gap | `h->split_now[cur]` vs best split (or session reference) with `fmt_gap`; dashed before crossing (`text_standard` logic) | hardcoded `SPLIT GAP --:--.---` ✗ |
| H Low Fuel | `h->fuel_low` (under 0.05× multiplier of tank) | not drawn ✗ |
| I High Engine Temp | `h->overheat` | not drawn ✗ |
| J Pit Indicator | `h->pit_state != 0 || h->penalty != 0` (request or penalty) — lit icon/button | not drawn ✗ |
| K Speedometer | `h->speed*3.6` (units setting) | numeric only, duplicated bottom-right ✗ |
| L Tachometer | `h->rpm` against `h->full_rpm`; arc/bar; `h->up_rpm` | text `RPM 0` only; no dial ✗ |
| M Gear | `h->gear` (`R/N/1..`) | `GEAR 0` text (format differs from dial digit) |
| N Shift Light | `h->rpm >= h->up_rpm` | absent ✗ |
| Fuel text | `fuel_text()` in `hud.c:873-881` gives `litres/laps` (`%.1f` or int, metric/imperial), matching capture `FUEL 49.9/22` | `FUEL %.0f%%` from `fuel_frac` ✗ |
| Assists 1-8 | `phys_aid_level`: Steering, Braking, Stability, Spin Recovery, Damage (= invulnerability? verify against the original's icons), Shifting, TC, ABS; bright vs greyed | absent in default overlay (only bogus page-4 squares) ✗ |
| yellow flag | `h->yellow_lit` (capture top-left) | absent ✗ |

Geometry/colour reference: original capture layout (1280x1024 → 1024x768 design space),
orange `0xFF..` labels / light values, dark translucent boxes; the bottom-right dial is
the MoTeC-style speed/gear/tach cluster (green arc, red/green status ball). The exact
sizes/positions and icon shapes need more captures; capture at several RPM/speed/gear
states and with assist sets on/off rather than guessing.

## 3. Next slices (no more RF1 pages on GTR2 content)

1. **Remove/gate the RF1 page block** from `gtr2_hud_draw` (and the display_mode page
   step for the fallback); keep `Toggle HUD` and RF1 loaded-HUD pages untouched. Keep
   `hud_commands` only for actions GTR2 actually has (verify Toggle HUD via `visible`/
   settings). Update the evidence to mark `PAGE 2/3/5/6` checks as port-only RF1-page
   tests, not GTR2 HUD verification.
2. **Fill the real GTR2 overlay fields** with the existing helpers: NEXT/PREV gaps from
   `standings` + `race_gap`; BEST from best split/`race_best_lap`; CURRENT from
   `text_standard`'s 15 s rule; SPLIT GAP; fuel via `fuel_text`; LAP number + session
   time; speed/gear/RPM/shift-light; PIT/low-fuel/overheat/yellow flags; the 8 assist
   indicators (active vs greyed) in the manual order.
3. **Dial and indicator appearance:** capture the original dial at idle/partial/full rpm
   and shift light, and at speed/gear changes; replicate the arc/ball/gear/speed layout;
   look for legally-owned GTR2 HUD textures to load at runtime (do not copy into the
   repo) or draw with primitives. The manual figure is the element checklist.
4. **Capture states to verify:** original with AI field (real gaps), fuel levels/low
   warning, overheat, pit request/penalty, aids on/off, lap crossing (best/current/split),
   shift light, Toggle HUD, minimal-HUD option. Record frames read-only in scratch and
   summarise in `evidence/an2/gtr2_hud_gap_20261222.md`; no assets committed.
5. Add a small automated capture assertion (e.g. compare key states against reference
   crops/geometry) once the layout is settled; do not rely on a single manual frame view.

The manual also confirms the GTR2 HUD is a single view, so "in-race HUD/MFD" in the
capability inventory should be treated as: overlay = partial (first fallback exists,
default PC on); MFD pages = not GTR2; the pit-stop interaction (if GTR2 shows a pit menu)
is still unobserved and needs a separate pit-lane capture.
