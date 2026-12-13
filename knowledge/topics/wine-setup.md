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

## Concurrent runs: one X display AND one wine prefix per case (V6, measured 2026-12-13)

Running several `rfpc.exe` (wine) instances at once collides in three separate ways; each was
measured on this host (evidence: `$HOME/tmp/opencode/evidence/v6_per_case_display.txt`,
`v6_prefix_test.sh`, `v6_watchdog.txt`):

1. **Focus pause (S8):** `NoFocusPause` is off by default, so a window that loses X focus pauses its
   session — on ONE shared display only one case can hold focus, and the loser freezes for the whole
   timeout (`green=0 ai_path=0`, `carlog` stuck at `t 0.00`, while `perf drive` keeps logging).
   Fix: **one Xvfb per case** (`--jobs N` claims N displays), so no case can take another's focus.
2. **A dead display poisons the whole run:** a wine that cannot reach its display dies during
   bootstrap, and the *other* concurrent wines then fail window creation too
   (`rfpc: window: Couldn't create window: File not found`, all cases, ~1 s). This host had a stale
   `/tmp/.X79-lock` owned by another user, so `:79` could never start. Fix: **verify every display
   with `xdpyinfo` after starting its Xvfb, skip unstartable numbers, and launch no wine until every
   slot's display answers** (the script prints `displays: :77 :78 :80` when it skips).
3. **`X BadWindow` on `X_UnmapWindow` when a prefix is shared across displays:** wine's wineserver
   (one per `WINEPREFIX`) stores the desktop's window records, and those hold X window ids — two
   processes of ONE prefix on TWO different X servers then unmap ids from the wrong server's id
   space and abort before the session starts (serial ~343, right after `display: cursor shapes`).
   Measured: shared prefix + 3 displays = **1/3 cases crashed on every one of 3 iterations**;
   separate prefixes = **0/9**. Fix: **one wine prefix per case when concurrent** (warmed once with
   `wineboot -u` *outside* the case's `--timeout`, stored under
   `$HOME/tmp/opencode/wineprefix-gtr2-cases/<case>`; override with `WINEPREFIXES`). Serial runs
   keep the single shared prefix — nothing concurrent collides there.
   Slot starts are additionally staggered 1.5 s (keeps the bootstrap calm; the prefix fix is what
   removed the crash). Reproduced the BadWindow with a plain 3-way shell loop too, so it is
   wine-level, not smoke-script level.

Validated at the gate protocol: GTR2 `--mode normal --timeout 150 --jobs 3` → **3/3 PASS twice in a
row**; RF1 `--jobs 2` → 2/2 PASS; serial `--jobs 1` unchanged (PASS). Never run two smoke *scripts*
concurrently on the same display base — both default to `:77`; give one a different `--display`.
