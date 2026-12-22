# Planner finding 2026-12-22: the port's in-race HUD is rFactor 1's and does not load on GTR2 content

Read-only analysis of `game/hud.c`, `docs/specs/spec_hud.md`, and the GTR2 installs; triggered by the
worker's `hudtest` note (`evidence/an2_hudtest_20261222.md`, "resolved - rFHUD.mas missing") and the
`hudtest1.stdout` log.

## Facts

- `docs/specs/spec_hud.md` is **rFactor 1's driving HUD** (`rFactor.exe` v1.255): it loads
  `RFHUD.MAS` / `HUDTEXTURE.TGA` / `RFACTORFTHUD.TGA` (search: game root, track folder, `VehiclesDir`
  = default `GameData\Vehicles\`).
- `game/hud.c` implements that HUD (`hud_load`, `game/hud.c:278-360`): `g_atlas = hud_texture("HUDTEXTURE.TGA")`,
  font `RFACTORFTHUD.TGA`; the UI library only contributes `FTINGAME01.BMP` / `FTFU30WH.BMP` icons/font0.
  `g_loaded = g_atlas.tex != 0 && g_font.tex != 0` (`hud.c:359`); `hud_frame` returns immediately when
  `!g_loaded` (`hud.c:1790`), so `hud_commands` (page stepping, MFD, pit-menu keys, broadcast/labels)
  never runs.
- **GTR2 content has none of that HUD asset**: `find ../isimotor/GTR2Steam -iname '*hud*'` -> nothing;
  the test install has no `GameData/Vehicles` directory and `UIData` has only `credits.txt`, `Game.dic`,
  `GTR2Options*.GTR`, `gtr2ui.mnu`, `ListAssets.GTR`, `UIAssets.GTR`, `UISounds`, `Movies`, `legal.bmp`.
  The run log prints `hud: rFHUD.mas or its font not found`, and every driving run profiles
  `hud 0.00 ms` - **the port draws no in-race HUD at all with GTR2 assets**.
- The original GTR2 does have an in-race HUD: the AL1 evidence captures it (mission AL1 entry: "Autopilot
  On engaged -> race ran: LAP 02, 0:11:47, best lap 4:38.736, gear 3 @123 km/h, fuel HUD"). GTR2's HUD
  is GTR2's own (drawn by GTR2.exe from its own resources/fonts); it is not the RF1 `rFHUD.mas` design.

## Why this matters

The worker's `hudtest` entry closed the MFD page-step anomaly as a "content limitation (the HUD assets
are not in this GTR2 install)". That is correct for the rFactor 1 HUD, but the mission-level fact is
different and larger: **the port's only in-race HUD belongs to Open-rFactor/RF1, so on original GTR2
content the player sees no speed/gear/RPM/lap overlay, no MFD pages (standings, pit page, driving-aids/
status), no HUD pit-menu keys, no labels/damage overlay, and all HUD interactions are unreachable**
(a `hudtest`/MFD/pit-page unit cannot pass on GTR2 content by adding tests). For a drop-in replacement
this is a missing player-facing capability (the original's HUD is visible in AL1's captures), not a
content limit. It is not in the capability inventory at `docs/MISSION.md` (the inventory rows cover
menus, content, physics, journeys...; no in-race HUD row).

## Suggested bounded next unit (AN2, after the current queue)

1. **Record the gap** in the capability inventory (a row "in-race HUD / MFD" = MISS on GTR2 content, with
   this evidence) and distinguish it from the rFactor HUD feature (which stays for RF1 installs if any).
2. **Source the original HUD**: use the AL1 original-side captures (`evidence/al_refenv/nav/`) for what
   the GTR2 HUD shows, and locate GTR2's HUD assets/data in the install (exe resources or UI archives -
   `UIAssets.GTR` / `Game.dic` / GTR2-specific MFD textures/fonts; the GTR2 disassembly notes under
   `/home/agentshare/gtr2.1` may name the HUD classes; no GTR2 HUD spec exists in `docs/specs/` yet,
   `spec_hud.md` is RF1's).
3. **Implement GTR2's HUD** clean-room from that evidence (layout, fonts, pages, key paths), reusing the
   port's font/text primitives; validate against the original's frames with the same key sequence
   (`Display Mode` page stepping, MFD page, pit page, aids page).
4. Keep `hudtest` able to tell "RF1 HUD not loaded (no rFHUD.mas)" from "GTR2 HUD not yet implemented".
