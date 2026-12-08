# Wine setup for running GTR2 / rFactor (Linux)

## Status (2026-12-08)
- Wine 11.23 (Kron4ek amd64-wow64) installed locally at `$HOME/wine/bin` (no system package).
- Prefix: `$HOME/tmp/opencode/wineprefix-gtr2` (win64).
- mfc100.dll/u extracted from `../isimotor/GTR2Steam/vcredist_x86.exe` into prefix system32/syswow64.
- Graphics driver set to x11 (`HKCU\Software\Wine\Drivers` Graphics=x11).
- Xvfb available (`/bin/xvfb-run`); use persistent Xvfb for Wine sessions (see gtr2-agent-conv guide).

## Writable game copies (outside repo)
- `$HOME/tmp/opencode/game-installs/GTR2Steam` (copied from `../isimotor/GTR2Steam`)
- `$HOME/tmp/opencode/game-installs/RF1Vanilla` (copied from `../isimotor/RF1Vanilla`)

## Key reference
- `/home/agentshare/gtr2-agent-conv/docs/wine-runtime-guide.md` (canonical; solved problem).
- Runtime sandbox: `/home/agentshare/gtr2-agent-conv/runtime_sandbox.py`

## Notes
- Run GTR2.exe with `VIDEOMODE=0` in sandbox Config.ini to avoid TvOverlayMan crash.
- Keep originals read-only; never run from source installs.
