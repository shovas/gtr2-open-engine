# GTR2 mod flow: an archive loaded and raced (Y2, 2026-12-14)

The plan's "GTR2 UI/mod flow" (`docs/PLAN.md:42`) said a real mod had never been loaded and raced in
this checkout. **Y2 did it end to end, with log evidence.** This topic records the exact steps, the
result, and the nuances — a fresh session can repeat the whole test from it.

## The test (reproducible)

1. **Loosen the test copy's root only** (the copy under `${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam`
   is `dr-xr-xr-x` by design; the **original at `../isimotor/GTR2Steam` is never touched**):
   `chmod u+w <root>` and `mkdir <root>/Mods`.
2. **Pack a mod archive** — the decisive kind: a car file that exists **nowhere in GameData**:
   ```
   staging/GameData/Teams/GT/Chrysler Viper Teams/Force One Festina/03004_GT_VIPER_Y2.car   # renamed copy
   cd staging && zip -qr <root>/Mods/Y2TestMod.zip GameData
   ```
   `docs/MODS.md` allows the archive to start at `GameData\…`; the zip's top maps onto the game's
   folder namespace.
3. **Race it** — the file name is the vehicle identity:
   ```
   LOGDIR=<evidence>/y2_mod_flow scripts/smoke_gtr2_wine.sh \
       --cars 03004_GT_VIPER_Y2.car --tracks 4Dubai --timeout 180
   ```
   → `[PASS] car_03004_GT_VIPER_Y2 track=4Dubai … begin=1 … green=1`, `result pass=1 fail=0`,
   `Y2_RC=0`.

## The log evidence (`dist/rfpc/run/log.txt` of that run)

```
mods: Y2TestMod.zip: zip, 0.0 MiB, 1 file mounted (…), "its top" as the game's folder; brings 0 VEH, 0 GDB, 0 rFm
mods: Z:<root>/Mods: 1 archive mounted (0 turned off, …)
front_z: veh=Z:<root>/GameData/Teams/GT/Chrysler Viper Teams/Force One Festina/03004_GT_VIPER_Y2.car gen=…
session: Race begins (type 7, 9 AI); …
perf drive: 11.5 fps, a frame 86.69 ms … (the run's driving lines)
```

The `veh=` path looks like a GameData path, but that file **does not exist on disk** (`find` → 0) —
it resolved through the archive's folder mapping, which is the proof.

## Nuances worth knowing (recorded, not defects)

- **`brings 0 VEH` for a GTR2 archive — FIXED 2026-12-16 (Y8):** the counter used to count only
  rFactor's `.veh` files, so a full GTR2 archive read 0 while the mount and the resolution were
  real; it now counts `.car` too and appends them only when present — the same fixture logs
  `brings 0 VEH, 1 CAR, 0 GDB, 0 rFm`, and RF1's lines stay byte-identical (the segment is
  conditional). The historical line above is what the 2026-12-14 run printed.
- **Packing only the `.car`** leaves its optional siblings (`1.DDS`, `1.TGA` — the log says
  `texture: 1.DDS not found: car …`) unbacked; the race still ran because the `.car`'s
  `Graphics=`/`HDVehicle=`/`Sounds=` resolve through the shared window to the original folder's
  files. A "real" mod packs its whole folder (MODS.md's rule of thumb).
- **`window: … 1 line of its GEN found nothing: SearchPath=GAMEDATA\VEHICLES\`** — GTR2 has no
  `GameData/Vehicles` (its cars live in `Teams/`), so the rFactor-style search path finds nothing and
  the engine falls back; recorded here as GTR2-layout behaviour, not a failure.
- **No launcher in this checkout** (R7): the launcher's *Pack a mod* / *Mods page* UI is upstream's;
  this test is the archive flow itself. The **UI** half of "GTR2 UI/mod flow" stays open (Y2's scope
  was the flow, not the absent launcher).
- The test root keeps `<root>/Mods/Y2TestMod.zip` for re-runs; the root dir stays writable
  (`drwxr-xr-x`) on this copy — a documented deviation from the copy's 555 belt, original untouched.

## What this does NOT prove

- The launcher's Mods page listing (no launcher here — external/absent tool).
- Server-side mod exchange (multiplayer downloads — `docs/MULTIPLAYER.md` step 3, upstream's record).
- Pixel-level fidelity of the raced car (Y1(c), needs a capture host).

## Retrieval context

- Flow rules: `docs/MODS.md` (archive start paths, categories, conflict order).
- Engine mount code: `game/apps_field.c` (remount), `game/modfs*` (folders of Mods).
- Mission: `docs/MISSION.md` workstream Y, task Y2. Evidence: `evidence/y2_mod_flow/`
  (summary + keylines) and the run's `dist/rfpc/run/log.txt`.
