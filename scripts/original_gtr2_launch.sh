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
# usage: scripts/original_gtr2_launch.sh [--timeout S] [--keep] [--root DIR] [--display :N]
#   verdict on stdout: MENU (main menu up) | CRASH (crash dialog) | CONFIG (tool needs OK) | OTHER
set -u
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

ROOT="${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam"
TIMEOUT_S=150
KEEP=0
PIN_DISPLAY=""
while [ $# -gt 0 ]; do
  case "$1" in
    --timeout) TIMEOUT_S="${2:-}"; shift 2;;
    --keep) KEEP=1; shift;;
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

# --- display (pinned via --display, else a fresh Xvfb; never touch another session's :X0) ---
# Leftover project Xvfb displays are OURS to reap/reuse (AGENTS.md). A previous version only
# looked for EMPTY slots, so 7 stale Xvfb from AM1 exhausted the list -> "no free display"
# even though every display was alive and ours. Prefer a dead slot, else reuse our own.
D="$PIN_DISPLAY"
if [ -z "$D" ]; then
  OURS=$(pgrep -u "$UID" -a Xvfb 2>/dev/null | grep -oE ':[0-9]+' | sort -u)
  for n in 90 91 92 94 95 96 97 98 99; do
    if ! timeout 5 xdpyinfo -display ":$n" >/dev/null 2>&1; then D=":$n"; break; fi
    if echo "$OURS" | grep -qx ":$n"; then D=":$n"; break; fi   # alive + ours -> reuse
  done
  [ -n "$D" ] || D=$(echo "$OURS" | head -1)                    # all slots busy: any of ours
fi
[ -n "$D" ] || { echo "no free display" >&2; exit 2; }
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
pkill -u "$UID" -x GTR2.exe 2>/dev/null; pkill -u "$UID" -x GTR2Config.exe 2>/dev/null; sleep 1
say "launching GTR2.exe -trace=100 (timeout ${TIMEOUT_S}s)"
setsid bash -c "cd '$ROOT' && env DISPLAY=$D WINEPREFIX=$PREFIX DXVK_LOG_LEVEL=info timeout $TIMEOUT_S '$WINE' GTR2.exe -trace=100 > '$EV/launch.stdout' 2>&1" >/dev/null 2>&1 &

# poll until the menu renders (a single shot at a fixed t can catch a still-black screen);
# 20 x 4 s = 80 s — a FRESH prefix adds wineboot's inline init on the first wine call
VERDICT=OTHER; WID=""; CRASH=0; GAME=0; COLORS=0; SHOT="$EV/launch_screen.png"
for _ in $(seq 1 20); do
  sleep 4
  XD="${TMPDIR:-/tmp}/open-gtr2/xdotool/usr"
  WID=$(timeout 10 env DISPLAY="$D" LD_LIBRARY_PATH="$XD/lib64" "$XD/bin/xdotool" search --name "GTR2 Configuration" 2>/dev/null | head -1 || true)
  CRASH=$(timeout 5 xwininfo -root -tree -display "$D" 2>/dev/null | grep -c "crashed" || true)
  GAME=$(timeout 5 xwininfo -root -tree -display "$D" 2>/dev/null | grep -c '("gtr2.exe"' || true)
  timeout 15 import -display "$D" -window root "$SHOT" 2>/dev/null || true
  COLORS=$(identify -format '%k' "$SHOT" 2>/dev/null || echo 0)
  if [ -n "$WID" ]; then VERDICT=CONFIG; break; fi
  if [ "$CRASH" -gt 0 ]; then VERDICT=CRASH; break; fi
  if [ "$GAME" -gt 0 ] && [ "$COLORS" -gt 2000 ]; then VERDICT=MENU; break; fi
done

VERDICT=OTHER
if [ -n "$WID" ]; then VERDICT=CONFIG; elif [ "$CRASH" -gt 0 ]; then VERDICT=CRASH
elif [ "$GAME" -gt 0 ] && [ "$COLORS" -gt 2000 ]; then VERDICT=MENU; fi
say "VERDICT=$VERDICT (gtr2_windows=$GAME crash_dialog=$CRASH config_dialog=${WID:-none} colors=$COLORS)"

if [ "$KEEP" -eq 0 ]; then
  pkill -u "$UID" -x GTR2.exe 2>/dev/null; pkill -u "$UID" -x GTR2Config.exe 2>/dev/null
fi
say "evidence: $EV/launch.stdout + $SHOT"
[ "$VERDICT" = MENU ] && exit 0 || exit 1
