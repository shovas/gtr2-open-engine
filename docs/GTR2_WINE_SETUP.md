# Running the original GTR2 (and GTR2Config) under Wine

_Status: verified 2026-12-16/18 on this host (GTR2 reaches its main menu and races; GTR2Config needs one OK on a first-ever setup). This is the reproducible recipe behind `scripts/original_gtr2_launch.sh`, `scripts/gtr2_env_setup.sh` and `scripts/wine_doctor.sh`. Machine-local paths are written as `${TMPDIR:-/tmp}/…` (scratch) and `$HOME/…` (home), never as absolute host paths._

**Audience:** another project or session that has a legally owned GTR2 install and wants the game, not our port, running under Wine. It assumes no access to our checkout: everything needed is spelled out here, and the scripts are just the automated form of it.

## 0. TL;DR - the working recipe

1. **Wine 11.23** (64-bit with WoW64), binary at `$HOME/wine/bin/wine`; a **win64 prefix**.
2. **Writable copy** of the GTR2 install (the original stays read-only).
3. **DXVK 3.2.1 x32 `d3d9.dll`** next to `GTR2.exe` - clears GTR2Config's VRAM gate and gives hardware Vulkan rendering.
4. **Native Microsoft `d3dx9_41.dll` + `d3dx9_31.dll`** next to `GTR2.exe`, with `DllOverrides` set to `native` **in the 32-bit registry view** - fixes the Race Weekend summary crash and black textures.
5. **VC++2010 SP1 x86 runtime** in the prefix (`mfc100.dll`) - without it `GTR2.exe` never starts.
6. **`Config.ini`: `VIDEOMODE=0`, `WINDOWEDMODE=1`** with a real `VIDEOGUID`; **ALSA null** default; an **Xvfb display**; a writable `UserData`.
7. Run `wine GTR2.exe -trace=100` from the game directory with `WINEPREFIX` and `DISPLAY` set.

## 1. What "works" means

- `GTR2.exe` reaches the main menu and can enter and race a session.
- `GTR2Config.exe` (the video setup tool the game starts itself on a first-ever setup) opens, accepts OK, and saves the adapter GUID.
- This is the **original game** on Wine: a clean-room observation environment for a legally owned copy. Never modify or redistribute the original install, and never copy its assets or code into a project.
- Measured versions: Wine 11.23, DXVK 3.2.1 (x32), GTR2 1.1000 (the version in the game's crash dialog), VC++2010 SP1 x86.

## 2. Prerequisites

| Need | Notes |
|---|---|
| Linux x86_64 host | This host: shared machine, no root assumed. |
| Wine | **11.23**, 64-bit with WoW64 (32-bit games run through `syswow64`), at `$HOME/wine`. Any recent Wine 11 should do, but 11.23 is the measured one. |
| Vulkan GPU + driver | DXVK needs it. Verify with `nvidia-smi` (or your vendor tool) and `vulkaninfo --summary` - do not assume. |
| X server | `Xvfb` is enough (the game runs windowed). `xdpyinfo` to verify. |
| GUI automation | `xdotool` for clicking GTR2Config's OK (a rootless install is possible without root: `dnf download` + `rpm2cpio`); ImageMagick `import`/`identify` for screenshots; `tesseract` is required by `original_gtr2_launch.sh` to distinguish the real main menu from the intro movie. |
| Fetch/extract (optional) | `curl`, `7z`, `sha256sum` for DXVK and the DirectX redist. |
| GTR2 install | A legally owned copy, e.g. `../isimotor/GTR2Steam` in this project's layout. Keep it **read-only**. |
| Disk | The install copy plus prefix; ~10-15 GB is plenty. |

## 3. Lay out a writable test copy

Never run from the source install. Copy it and make the copy writable:

```sh
SCRATCH="${TMPDIR:-/tmp}/open-gtr2"
mkdir -p "$SCRATCH/game-installs"
cp -a /path/to/GTR2Steam "$SCRATCH/game-installs/GTR2Steam"
chmod -R u+w "$SCRATCH/game-installs/GTR2Steam"
```

Keep `${TMPDIR:-/tmp}/open-gtr2` as the single machine-local scratch root (our tooling derives it from `TMPDIR` via `scripts/lib_scratch.sh`), and keep it inside its space budget (`scripts/check_limits.sh`).

## 4. The Wine prefix

Create a **win64** prefix (32-bit games then run through WoW64/syswow64):

```sh
export WINEPREFIX="${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2"
$HOME/wine/bin/wineboot -u
```

The first `wine` call on a new prefix runs part of wineboot's initialization inline - give it time (a first launch can take ~80 s before the game's menu renders; do not judge a black screen early).

Then set the pieces the game needs:

**4a. X11 graphics driver** (headless Xvfb):

```sh
$HOME/wine/bin/wine reg add 'HKCU\Software\Wine\Drivers' /v Graphics /d x11 /f
```

**4b. VC++2010 SP1 x86 runtime.** `GTR2.exe` loads `Net.dll`, which imports `mfc100.dll` - an MFC DLL Wine does not provide as a builtin. Without it the exe fails at load with `status c0000135` ("import_dll Library mfc100.dll ... not found"). The game install ships the official redist (`vcredist_x86.exe`). Run it silently against **your** prefix from a temp cwd (the install stays read-only), with a display available - even `/q` opens a window and installs nothing without one:

```sh
T=$(mktemp -d "${TMPDIR:-/tmp}/vc10x.XXXXXX")
( cd "$T" && timeout 300 $HOME/wine/bin/wine "$SCRATCH/game-installs/GTR2Steam/vcredist_x86.exe" /q )
# check: $WINEPREFIX/drive_c/windows/syswow64/mfc100.dll exists
```

**4c. Native d3dx9 overrides, 32-bit view.** GTR2 is a 32-bit process, so target the 32-bit view. Use `/reg:32`:

```sh
$HOME/wine/bin/wine reg add 'HKCU\Software\Wine\DllOverrides' /v d3dx9_41 /d native /f /reg:32
$HOME/wine/bin/wine reg add 'HKCU\Software\Wine\DllOverrides' /v d3dx9_31 /d native /f /reg:32
```

**Measured caveat (2026-12-18):** on this Wine build `HKCU\Software\Wine` happens to be shared between the 32- and 64-bit views (a query with `/reg:32` and `/reg:64` returns the same values), but that is not a guarantee - other keys and other Wine versions redirect through `Wow6432Node`, and a 64-bit-view write can look successful while the 32-bit game never sees it. Always write and verify with `/reg:32`.

A per-run alternative that needs no registry change:

```sh
export WINEDLLOVERRIDES="d3dx9_41,d3dx9_31=native"
```

**Gotcha:** `wineserver` flushes `user.reg` asynchronously. A verify immediately after `reg add` can fail on a prefix that is correct seconds later - wait and re-read (bounded), or force it with `wineserver -k`, before concluding it failed.

## 5. Graphics stack

**5a. DXVK 3.2.1 x32, game-local.** Put `d3d9.dll` from DXVK's `x32/` next to `GTR2.exe`:

```sh
curl -fsSL -o "$SCRATCH/dxvk.tar.gz" \
  https://github.com/doitsujin/dxvk/releases/download/v3.2.1/dxvk-3.2.1.tar.gz
tar -xzf "$SCRATCH/dxvk.tar.gz" -C "$SCRATCH"
cp "$SCRATCH/dxvk-3.2.1/x32/d3d9.dll" "$SCRATCH/game-installs/GTR2Steam/"
```

Why: GTR2Config reads the adapter's VRAM. WineD3D/llvmpipe reports 0 and the tool shows **"Hardware Error: video memory"** and refuses; DXVK reports the real GPU VRAM through Vulkan and the gate clears. It also gives hardware rendering on the GPU. DXVK writes `GTR2_d3d9.log` in the game directory (`DXVK_LOG_LEVEL=info` for detail) - read it when the game shows a black screen. The game and GTR2Config are 32-bit (`file GTR2.exe` → `PE32 ... Intel 80386`): copy DXVK's **x32** `d3d9.dll` - an x64 DLL next to a 32-bit exe is simply ignored. To verify the renderer actually in use, run with `DXVK_HUD=1` or read the log's device line; do not assume the GPU is active.

**5b. Native d3dx9 (game-local).** Extract `d3dx9_41.dll` and `d3dx9_31.dll` (x86) from Microsoft's `directx_Jun2010_redist.exe` (sha256 `053f76dc…` verified by our setup script) and copy them next to `GTR2.exe`. Wine's builtin d3dx9 lacks `HLSL_IR_LOOP`, which crashes GTR2 at **`GTR2.exe+0x207C8A`** on the Race Weekend summary and black-boxes textures (Proton #3343 recommends both DLLs).

**5c. `Config.ini`** in the game root:

```ini
VIDEOMODE=0
WINDOWEDMODE=1
VIDEOGUID=<your adapter GUID>
```

- **`VIDEOMODE` is an index into the mode list the current graphics stack enumerates.** A saved index is valid only against the list of the environment that saved it; a mismatch crashes at **`GTR2.exe+0x19D46C`** (`GetAt(index)` returns NULL and is dereferenced). Under this DXVK setup, index **0** is the entry that works. The full index-history (including the Windows `DWM8And16BitMitigation` compatibility-layer puzzle, where the same 1280x720 mode is index 72 with the layer and 18 without) is in the reference toolkit's `crash-and-compat-layer.md`; the lesson is the same everywhere: **never move a `VIDEOMODE` between environments - re-pick it there.**
- `WINDOWEDMODE=1` avoids fullscreen mode switches on Xvfb.
- Under Wine this setup the game reads the **install-root** `Config.ini` (the prefix's `Documents` has no `GTR2` folder; and the game's own default is fullscreen, while our runs are windowed from this file); on native Windows it reads `Documents\GTR2\Config.ini`. Do not mix the two. The file is CRLF - keep the line endings when editing (the setup script writes `\r`).

## 6. Sound: ALSA null default

With no usable audio device (headless/container, or `/dev/snd` not accessible), GTR2's Miles sound stack (`mss32`, `AIL_open_digital_driver`) crashes at **`GTR2.exe+0x148FB1`** when it cannot open a device. ALSA's null PCM makes `default` open and discard data. Write `$HOME/.asoundrc`:

```
pcm.!default {
    type null
}
ctl.!default {
    type null
}
```

(If you do have audio, this is unnecessary; it is harmless either way.)

## 7. Display

Use an Xvfb display, one **per concurrent run** - never another session's `:X0`:

```sh
Xvfb :99 -screen 0 1280x1024x24 &
export DISPLAY=:99
timeout 3 xdpyinfo -display :99 >/dev/null || echo "display failed"
```

Two independent runs must not share a display: the game pauses when its window loses X focus (`NoFocusPause` is off by default; our port has an option for it, the original does not), and a shared Wine prefix across two X servers crashes with `X BadWindow` on `X_UnmapWindow`. One display **and** one prefix per slot (see `knowledge/topics/wine-setup.md` for the measured details). Before starting Xvfb, check the display number is free or already yours - a stale `/tmp/.X<N>-lock` owned by another user makes that number unstartable.

## 8. Profile and controls

On a first-ever setup the game creates a placeholder profile (`PlayerNameNeverUsed`, Driver Name "Safety Marshal", Imola, safety car) and exiting may force an "ENTER DRIVER NAME" box - type a name and confirm it (Esc does not dismiss it). A real profile is created from PROFILES → NEW in the menu. Typing into the game needs real key events: `xdotool key` works under Wine; on Windows `SendKeys`/`WM_CHAR` do nothing and hardware scancodes are required.

The game writes `UserData/<name>/<name>.PLR`. For keyboard driving set, in that profile (game closed - it rewrites the file on exit):

- `Basic Controls="1"` (keyboard)
- `Control - Accelerate="(0, 30)"` (A), `Control - Brake="(0, 44)"` (Z), `Control - Steer Left="(0, 51)"` (comma), `Control - Steer Right="(0, 52)"` (period)
- `Control - Ignition="(0, 20)"` (T), `Control - Starter="(0, 31)"` (S)
- `Start Mode="0"` for a standing grid start

A car needs ignition (T) **and** starter (S) before throttle moves it. If keyboard input seems ignored, read these lines first - it is usually the profile, not focus.

## 9. First run and GTR2Config

On a first-ever setup (or when the adapter GUID is missing), `GTR2.exe` starts **`GTR2Config.exe` itself**. It is the video setup tool: pick the video driver, resolution, refresh rate, shader level, tick Windowed Mode, press OK. OK saves the adapter `VIDEOGUID` (and a `VIDEOMODE`) into `Config.ini`, and later runs skip the tool. If `Config.ini` is missing entirely, the game writes a default (fullscreen) one and starts the tool - that is the normal first-run path.

- It needs a working display and a graphics stack that reports VRAM (DXVK, §5a) - otherwise "Hardware Error: video memory".
- Automate the click if you like (`xdotool search --name "GTR2 Configuration"`), but the dialog's OK is a one-time step; our launch script deliberately only reports `VERDICT=CONFIG` and leaves the click to the operator/automation.
- **After** OK, pin `VIDEOMODE=0` and `WINDOWEDMODE=1` again (§5c): what the dialog saved is an index for *its* mode list, and the game must not be launched with a stale index from another environment.
- If you have a `Config.ini` from elsewhere, do not copy its `VIDEOMODE` blindly - re-run GTR2Config in the target environment or pin index 0.

## 10. Run it

```sh
export WINEPREFIX="${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2"
export DISPLAY=:99
cd "${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam"
DXVK_LOG_LEVEL=info timeout 150 $HOME/wine/bin/wine GTR2.exe -trace=100
```

`-trace=100` writes `UserData/Log/trace.txt` (useful: the last successful calls, not the crash - decode a minidump for the fault; see `knowledge/topics/gtr2-binary-reverse.md`). The main menu appears in a window; the first launch on a fresh prefix also pays wineboot's initialization, so allow ~80 s before judging a black screen.

If the shell's process/thread limit is low, raise it for the run (`ulimit -u 2048` or the hard limit): a fork failure during start-up can look like a crash (this project's crash post-mortem).

Kill stale instances between runs: `pkill -x GTR2.exe; pkill -x GTR2Config.exe` (exact names only - never `pkill -f` with a self-matching pattern).

## 11. Verify with the doctor

`scripts/wine_doctor.sh` checks, read-only, every critical piece: wine binary and version, prefix arch, `GTR2.exe`, DXVK d3d9, native d3dx9_41/31, `mfc100.dll`, `Config.ini` values, writable `UserData`, ALSA null, DLL overrides, GPU/Vulkan, display, and stale processes. Run it after any change:

```sh
scripts/wine_doctor.sh --mode normal
```

`scripts/gtr2_env_setup.sh` is the idempotent repair ("Setup"): it applies §4-§8 to the known-working state, and `scripts/original_gtr2_launch.sh` is the "Run" with a `VERDICT=MENU|CRASH|CONFIG|OTHER` verdict.

## 12. Troubleshooting matrix

| Symptom | Cause | Fix |
|---|---|---|
| GTR2Config: "Hardware Error: video memory" | WineD3D/llvmpipe reports 0 VRAM | DXVK x32 `d3d9.dll` game-local (§5a) |
| Crash at `GTR2.exe+0x19D46C` right after start | `VIDEOMODE` index out of range for this environment's mode list | Set `VIDEOMODE=0` (or re-run GTR2Config here) (§5c) |
| Crash at `GTR2.exe+0x207C8A` on the Race Weekend summary; black textures | Wine builtin d3dx9 lacks `HLSL_IR_LOOP` | Native `d3dx9_41/31` game-local + `DllOverrides` `/reg:32` (§4c, §5b) |
| Crash at `GTR2.exe+0x148FB1` at sound init | Miles/AIL cannot open an audio device | ALSA null default (§6) |
| `GTR2.exe` never starts: `mfc100.dll not found`, `c0000135` | Missing VC++2010 x86 runtime | Install `vcredist_x86.exe` into the prefix with a display (§4b) |
| Game runs but a window never appears / pauses | Lost X focus (`NoFocusPause` default) | One display per run; keep it focused (§7) |
| Concurrent runs crash with `X BadWindow` | One prefix shared across two X servers | One prefix per slot (§7) |
| "No free display" on a machine with idle Xvfb | Selection only looked for empty slots | Reuse alive project displays / kill your own stale Xvfb (§7) |
| Crashes are silent, no minidump | `UserData` inherited read-only | `chmod -R u+w UserData` (§3) |
| `reg add` "works" but overrides do not apply | Wrong registry view or key for this Wine build | `/reg:32`, then verify with `/reg:32` (§4c) |
| `reg add` verify fails on a fresh prefix | wineserver flushes `user.reg` late | Bounded wait and re-read (§4c) |
| No sound device and game aborts at start | ALSA default unusable | null PCM (§6) |
| Black screen on first run | wineboot init still running | Wait ~80 s on a fresh prefix |

## 13. Where this lives in this project

- Scripts: `scripts/gtr2_env_setup.sh` (Setup), `scripts/wine_doctor.sh` (Doctor), `scripts/original_gtr2_launch.sh` (Run), `scripts/lib_xdisplay.sh` (display selection), `scripts/lib_scratch.sh` (scratch root).
- Knowledge: `knowledge/topics/wine-setup.md` (prefix, concurrency, displays), `knowledge/topics/wine-first-windows-testing.md` (Windows-flavoured blocker policy and the environment inventory), `knowledge/topics/gtr2-binary-reverse.md` (crash offsets and dump decoding), `knowledge/topics/gtr2-menu-profile-flow.md` (the menu/profile flow).
- Reference toolkit (local, `AGENTSHARE`): `gtr2-agent-tools/docs/launcher-and-config.md` and `crash-and-compat-layer.md` - the `VIDEOMODE`/compatibility-layer history and crash analysis.

## 14. One-shot checklist

- [ ] Writable game copy; source install untouched
- [ ] win64 prefix; `Graphics=x11`
- [ ] `mfc100.dll` in `syswow64`
- [ ] `d3dx9_41/31` native overrides in the **32-bit** view
- [ ] DXVK x32 `d3d9.dll` + native `d3dx9_41/31` next to `GTR2.exe`
- [ ] `VIDEOMODE=0`, `WINDOWEDMODE=1`, real `VIDEOGUID`
- [ ] `UserData` writable
- [ ] ALSA null default
- [ ] Xvfb display owned by this run
- [ ] Profile: keyboard controls, Start Mode=0
- [ ] `scripts/wine_doctor.sh` all critical checks pass
- [ ] First launch: GTR2Config OK once, then pin `VIDEOMODE=0`

## 15. What is still uncertain

- Why exactly the prefix's `Documents\GTR2` is absent here while the game reads the install-root config - observed, mechanism not investigated.
- `VIDEOMODE=0` is the measured-good index for this DXVK mode list; other indices were not swept after the DXVK switch.
- The original's own lap counting in the automated corner runs is unmeasured (`lap`/`lapDist` fields were frozen in all seven original captures) - do not read the port's lap counts as parity.
