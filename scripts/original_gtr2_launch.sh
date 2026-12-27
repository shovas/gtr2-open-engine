#!/usr/bin/env bash
# original_gtr2_launch.sh — AL1/M1 (2026-12-16): launch the ORIGINAL GTR2 under Wine from the
# writable test copy, with the recipe that reaches its main menu. Reproducible environment:
#   1. a fresh X display (Xvfb; never another session's display),
#   2. the shared GTR2 wine prefix (wine-11.23, $HOME/wine),
#   3. DXVK 3.2.1's 32-bit d3d9.dll deployed NEXT TO GTR2.exe (game-local) — it reports the real
#      GPU VRAM, which clears GTR2Config's "Hardware Error: video memory" gate that WineD3D/
#      llvmpipe cannot (0 reported), and gives hardware Vulkan rendering on the GTX 1060,
#   4. a writable UserData (the test copy inherits read-only perms — trace/minidumps need u+w),
#   5. native Microsoft **d3dx9_41.dll + d3dx9_31.dll** NEXT TO GTR2.exe (extracted rootless from
#      download.microsoft.com's directx_Jun2010_redist.exe, sha256-verified; requires the
#      DllOverrides=d33dx9_41/31=native in the 32-bit view) — Wine's builtin d3dx9 lacks
#      HLSL_IR_LOOP, which crashes GTR2 at GTR2.exe+0x207C8A on the Race Weekend summary and
#      black-boxes textures (Proton #3343), and
#   6. Config.ini with VIDEOMODE=0 (the index the GAME's raw mode list accepts under DXVK — any
#      other index reproduces the known start-up crash GTR2.exe+0x19d46c = GetAt(VIDEOMODE)
#      out-of-range, per gtr2-agent-tools/docs/crash-and-compat-layer.md) and WINDOWEDMODE=1.
# First-ever setup also needs GTR2Config's OK once (its dialog OCRs as "Video Setup"; OK saves the
# adapter GUID) — after that the game runs without re-opening it.
#
# usage: scripts/original_gtr2_launch.sh [--timeout S] [--keep] [--wait-exit] [--root DIR] [--display :N]
#   verdict on stdout: MENU (main menu up) | CRASH (crash dialog) | CONFIG (tool needs OK) | OTHER
set -u
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

ROOT="${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam"
TIMEOUT_S=150
KEEP=0
WAIT_EXIT=0
LAUNCH_PID=""
LAUNCH_PRESERVE=0
PIN_DISPLAY=""
while [ $# -gt 0 ]; do
  case "$1" in
    --timeout) TIMEOUT_S="${2:-}"; shift 2;;
    --keep) KEEP=1; shift;;
    --wait-exit) WAIT_EXIT=1; KEEP=1; shift;;
    --root) ROOT="${2:-}"; shift 2;;
    --display) PIN_DISPLAY="${2:-}"; shift 2;;
    -h|--help) sed -n '2,21p' "$0"; exit 0;;
    *) echo "unknown arg: $1" >&2; exit 2;;
  esac
done

EV="${TMPDIR:-/tmp}/open-gtr2/evidence/al_refenv"
WINE="$HOME/wine/bin/wine"
PREFIX="${OPENGTR2_PREFIX:-${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2}"
DXVK_DIR="${TMPDIR:-/tmp}/open-gtr2/dxvk/dxvk-3.2.1"
mkdir -p "$EV"
say() { printf '%s %s\n' "$(date +%T)" "$*"; }

[ -x "$WINE" ] || { echo "wine not found: $WINE" >&2; exit 2; }
[ -f "$ROOT/GTR2.exe" ] || { echo "GTR2.exe not found under $ROOT (use --root)" >&2; exit 2; }
command -v tesseract >/dev/null 2>&1 || { echo "tesseract is required to distinguish the main menu from the intro movie" >&2; exit 2; }

# --- display (pinned via --display, else our Xvfb; never touch another session's :X0) ---
# Selection is shared with gtr2_env_setup.sh (scripts/lib_xdisplay.sh): leftover project Xvfb
# displays are ours to reuse, dead slots are started fresh — a previous version only looked for
# empty slots, so 7 stale Xvfb exhausted the list -> "no free display" on a machine full of ours.
# shellcheck source=scripts/lib_xdisplay.sh
. "$(dirname "$0")/lib_xdisplay.sh"
D=$(open_gtr2_display "$PIN_DISPLAY") || { echo "no free display" >&2; exit 2; }
timeout 5 xdpyinfo -display "$D" >/dev/null 2>&1 || { Xvfb "$D" -screen 0 1280x1024x24 >/dev/null 2>&1 & sleep 2; }
timeout 5 xdpyinfo -display "$D" >/dev/null 2>&1 || { echo "display $D failed to start" >&2; exit 2; }
say "display $D"

# --- DXVK (game-local; the VRAM gate + hardware Vulkan) ---
if [ ! -f "$ROOT/d3d9.dll" ]; then
  if [ ! -f "$DXVK_DIR/x32/d3d9.dll" ]; then
    say "fetching DXVK 3.2.1 (public release, no account)"
    mkdir -p "$(dirname "$DXVK_DIR")"
    curl -fsSL -o "${TMPDIR:-/tmp}/open-gtr2/dxvk/dxvk.tar.gz" \
      "https://github.com/doitsujin/dxvk/releases/download/v3.2.1/dxvk-3.2.1.tar.gz" || exit 2
    tar -xzf "${TMPDIR:-/tmp}/open-gtr2/dxvk/dxvk.tar.gz" -C "$(dirname "$DXVK_DIR")" || exit 2
  fi
  cp "$DXVK_DIR/x32/d3d9.dll" "$ROOT/d3d9.dll" || exit 2
  say "d3d9.dll (DXVK x32) deployed next to GTR2.exe"
fi

# --- writable UserData (trace + minidumps) ---
chmod -R u+w "$ROOT/UserData" 2>/dev/null || true
mkdir -p "$ROOT/UserData/Log/Minidump" 2>/dev/null || true

# --- config: the index the game's list accepts + windowed ---
if [ -f "$ROOT/Config.ini" ]; then
  sed -i 's/^VIDEOMODE=.*/VIDEOMODE=0\r/' "$ROOT/Config.ini"
  sed -i 's/^WINDOWEDMODE=.*/WINDOWEDMODE=1\r/' "$ROOT/Config.ini"
fi

# --- launch ---
# Never kill a process by executable name: it could belong to another session or Wine prefix.
if pgrep -u "$UID" -x GTR2.exe >/dev/null 2>&1 || pgrep -u "$UID" -x GTR2Config.exe >/dev/null 2>&1; then
  say "refusing to launch: an existing GTR2.exe or GTR2Config.exe process is running for this user"
  exit 2
fi
say "launching GTR2.exe -trace=100 (timeout ${TIMEOUT_S}s)"
setsid bash -c "cd '$ROOT' && env DISPLAY=$D WINEPREFIX=$PREFIX DXVK_LOG_LEVEL=info timeout $TIMEOUT_S '$WINE' GTR2.exe -trace=100 > '$EV/launch.stdout' 2>&1" >/dev/null 2>&1 &
LAUNCH_PID=$!
say "launcher pid=$LAUNCH_PID pgid=$LAUNCH_PID"
cleanup_launch() {
  if [ "$LAUNCH_PRESERVE" != 1 ] && kill -0 "$LAUNCH_PID" 2>/dev/null; then
    kill -TERM -- "-$LAUNCH_PID" 2>/dev/null || true
    wait "$LAUNCH_PID" 2>/dev/null || true
  fi
}
trap cleanup_launch EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

# poll until the menu renders (a single shot at a fixed t can catch a still-black screen);
# 20 x 4 s = 80 s — a FRESH prefix adds wineboot's inline init on the first wine call
VERDICT=OTHER; WID=""; CRASH=0; GAME=0; COLORS=0; MENU_MARKER=0; SHOT="$EV/launch_screen.png"; MENU_TEXT="$EV/launch_screen.txt"
for _ in $(seq 1 20); do
  sleep 4
  LAUNCH_STAT=$(ps -o stat= -p "$LAUNCH_PID" 2>/dev/null | tr -d '[:space:]' || true)
  if [ -z "$LAUNCH_STAT" ] || [[ "$LAUNCH_STAT" == Z* ]]; then
    say "launcher pid=$LAUNCH_PID exited before menu detection"
    break
  fi
  XD="${TMPDIR:-/tmp}/open-gtr2/xdotool/usr"
  WID=$(timeout 10 env DISPLAY="$D" LD_LIBRARY_PATH="$XD/lib64" "$XD/bin/xdotool" search --name "GTR2 Configuration" 2>/dev/null | head -1 || true)
  CRASH=$(timeout 5 xwininfo -root -tree -display "$D" 2>/dev/null | grep -c "crashed" || true)
  GAME=$(timeout 5 xwininfo -root -tree -display "$D" 2>/dev/null | grep -c '("gtr2.exe"' || true)
  timeout 15 import -display "$D" -window root "$SHOT" 2>/dev/null || true
  COLORS=$(identify -format '%k' "$SHOT" 2>/dev/null || echo 0)
  if [ -n "$WID" ]; then VERDICT=CONFIG; break; fi
  if [ "$CRASH" -gt 0 ]; then VERDICT=CRASH; break; fi
  if [ "$GAME" -gt 0 ] && [ "$COLORS" -gt 2000 ]; then
    tesseract "$SHOT" stdout 2>/dev/null > "$MENU_TEXT" || true
    if grep -Eiq 'SINGLE[[:space:]]+PLAYER' "$MENU_TEXT" && grep -Eiq 'RACE[[:space:]]+WEEKEND' "$MENU_TEXT"; then
      MENU_MARKER=1
      VERDICT=MENU
      break
    fi
  fi
done

VERDICT=OTHER
if [ -n "$WID" ]; then VERDICT=CONFIG; elif [ "$CRASH" -gt 0 ]; then VERDICT=CRASH
elif [ "$MENU_MARKER" -eq 1 ]; then VERDICT=MENU; fi
say "VERDICT=$VERDICT (gtr2_windows=$GAME crash_dialog=$CRASH config_dialog=${WID:-none} main_menu_markers=$MENU_MARKER colors=$COLORS)"

if [ "$KEEP" = 1 ] && [ "$VERDICT" = MENU ] && [ "$WAIT_EXIT" = 0 ]; then
  LAUNCH_PRESERVE=1
  say "keeping game attached to display $D (launcher pid=$LAUNCH_PID); caller owns lifecycle"
elif [ "$WAIT_EXIT" = 1 ] && [ "$VERDICT" = MENU ]; then
  say "waiting for GTR2 exit (launcher pid=$LAUNCH_PID)"
  if wait "$LAUNCH_PID"; then LAUNCH_RC=0; else LAUNCH_RC=$?; fi
  say "GTR2 launcher exited rc=$LAUNCH_RC"
fi
say "evidence: $EV/launch.stdout + $SHOT"
[ "$VERDICT" = MENU ] && exit 0 || exit 1
