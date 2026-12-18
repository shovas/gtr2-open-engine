#!/usr/bin/env bash
# gtr2_env_setup.sh — the "Setup" of the guidance's Doctor/Setup/Run triple: idempotent
# initialize-or-repair of the known-working original-GTR2-under-Wine test environment.
# Every step is a no-op when already satisfied; re-running never damages a working config.
# Verify afterwards with scripts/wine_doctor.sh.
#
#   scripts/gtr2_env_setup.sh            # apply everything (game must be closed for the profile step)
#   scripts/gtr2_env_setup.sh --record   # also write evidence/gtr2_env/ENVIRONMENT.txt (versions+hashes)
#
# Pieces established during AL1/AM1 (all were manual or /tmp-only before this script):
#   1. scratch root ${TMPDIR:-/tmp}/open-gtr2 + rootless xdotool (GUI automation)
#   2. native MS d3dx9_41 + d3dx9_31 game-local (summary-crash +0x207C8A fix; Proton #3343) +
#      DllOverrides=native in the 32-bit view
#   3. ~/.asoundrc ALSA null default (sound crash +0x148FB1 fix — no audio device on this host)
#   4. Shovas.PLR keyboard bindings (Basic Controls=1, A/Z/comma/period, T ignition, S starter)
#      + Start Mode=0 standing grid start (AM1) — byte-preserving, game closed
# DXVK d3d9.dll deploy + Config.ini VIDEOMODE=0 are handled by original_gtr2_launch.sh.
set -u
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true
SCRATCH="${TMPDIR:-/tmp}/open-gtr2"
ROOT="$SCRATCH/game-installs/GTR2Steam"
PREFIX="${OPENGTR2_PREFIX:-$SCRATCH/wineprefix-gtr2}"
WINE="$HOME/wine/bin/wine"
DX9PKG="$SCRATCH/dx9runtime/directx_Jun2010_redist.exe"
DX9SHA=053f76dcbb28802e23341b6a787e3b0791c0fa5c8d4d011b1044172dbf89c73b
RECORD=0
[ "${1:-}" = "--record" ] && RECORD=1
say() { printf '%s %s\n' "$(date +%T)" "$*"; }
ok()  { printf '  [ok] %s\n' "$*"; }
fix() { printf '  [fix] %s\n' "$*"; }
FAILS=0
fail() { printf '  [FAIL] %s\n' "$*" >&2; FAILS=$((FAILS+1)); }

echo "== gtr2 environment setup (idempotent) =="

# --- 1. scratch + rootless xdotool -------------------------------------------------
mkdir -p "$SCRATCH/evidence"
if [ -x "$SCRATCH/xdotool/usr/bin/xdotool" ]; then
  ok "xdotool (rootless): $SCRATCH/xdotool/usr/bin/xdotool"
elif command -v xdotool >/dev/null 2>&1; then
  ok "xdotool: $(command -v xdotool)"
else
  fix "installing xdotool rootless (dnf download + rpm2cpio, no root)"
  T=$(mktemp -d "${TMPDIR:-/tmp}/xdotool-fetch.XXXXXX")
  if (cd "$T" && dnf download --disablerepo='cuda*' --destdir=. xdotool libxdo >/dev/null 2>&1 \
    && for r in *.rpm; do rpm2cpio "$r" | cpio -idmu --quiet; done \
    && mkdir -p "$SCRATCH/xdotool" && cp -r usr/* "$SCRATCH/xdotool/"); then
    ok "xdotool installed rootless"
  else
    fail "xdotool fetch failed (needs network + dnf)"
  fi
  rm -rf "$T"
fi

# --- 2. native d3dx9 (game-local) + native override --------------------------------
if [ -f "$ROOT/d3dx9_41.dll" ] && [ -f "$ROOT/d3dx9_31.dll" ]; then
  ok "native d3dx9_41/31 game-local ($(stat -c%s "$ROOT/d3dx9_41.dll") / $(stat -c%s "$ROOT/d3dx9_31.dll") bytes)"
else
  fix "fetching Microsoft directx_Jun2010_redist.exe (sha256-verified) and extracting d3dx9_41/31"
  mkdir -p "$(dirname "$DX9PKG")"
  if [ ! -f "$DX9PKG" ] || ! echo "$DX9SHA  $DX9PKG" | sha256sum -c - >/dev/null 2>&1; then
    curl -fsSL -o "$DX9PKG" \
      "https://download.microsoft.com/download/8/4/A/84A35BF1-DAFE-4AE8-82AF-AD2AE20B6B14/directx_Jun2010_redist.exe" \
      || { echo "  [FAIL] directx download failed" >&2; exit 1; }
  fi
  echo "$DX9SHA  $DX9PKG" | sha256sum -c - >/dev/null || { echo "  [FAIL] sha256 mismatch" >&2; exit 1; }
  W=$(mktemp -d "${TMPDIR:-/tmp}/dx9x.XXXXXX")
  7z x -y -o"$W" "$DX9PKG" >/dev/null
  7z x -y -o"$W/o31" "$(find "$W" -iname '*d3dx9_31*x86*' | head -1)" d3dx9_31.dll >/dev/null
  7z x -y -o"$W/o41" "$(find "$W" -iname '*d3dx9_41*x86*' | head -1)" d3dx9_41.dll >/dev/null
  cp -f "$W/o31/d3dx9_31.dll" "$W/o41/d3dx9_41.dll" "$ROOT/" || { echo "  [FAIL] extract" >&2; rm -rf "$W"; exit 1; }
  rm -rf "$W"
  ok "d3dx9_41/31 deployed game-local"
fi
# DLL override (32-bit view), idempotent. Note: wineserver flushes user.reg ASYNCHRONOUSLY —
# on a fresh prefix the reg add + immediate verify raced (setup/doctor FAILed on a prefix that
# was actually fine seconds later). Verify with a bounded wait for the flushed value.
if [ -f "$PREFIX/user.reg" ] && grep -A20 'Software\\\\Wine\\\\DllOverrides' "$PREFIX/user.reg" | grep -q 'd3dx9_41.*native'; then
  ok "DllOverrides d3dx9_41=native (32-bit view)"
else
  fix "setting DllOverrides d3dx9_41/31=native (/reg:32)"
  export WINEPREFIX="$PREFIX"
  timeout 90 "$WINE" reg add 'HKCU\Software\Wine\DllOverrides' /v d3dx9_41 /d native /f /reg:32 >/dev/null 2>&1
  timeout 90 "$WINE" reg add 'HKCU\Software\Wine\DllOverrides' /v d3dx9_31 /d native /f /reg:32 >/dev/null 2>&1
  _w=0
  while [ "$_w" -lt 10 ]; do
    if grep -q 'd3dx9_41.*native' <(grep -A20 'Software\\\\Wine\\\\DllOverrides' "$PREFIX/user.reg" 2>/dev/null); then
      ok "overrides set (visible after ${_w}s flush wait)"; break
    fi
    sleep 1; _w=$((_w+1))
  done
  [ "$_w" -lt 10 ] || { echo "  [FAIL] overrides not visible in user.reg after 10s" >&2; FAILS=$((FAILS+1)); }
fi

# --- 2b. VC++2010 SP1 x86 runtime (Net.dll -> mfc100.dll) --------------------------
# GTR2.exe loads Net.dll which imports mfc100.dll (MFC — not a Wine builtin, unlike msvcr100).
# Without it the exe fails to start at all: "import_dll Library mfc100.dll ... not found,
# status c0000135" — the fresh-prefix validation caught exactly this. The game install ships
# the official redist (vcredist_x86.exe, VC++2010 SP1 x86 — the user's compatibility note);
# run it silently against OUR prefix from a temp cwd (the install stays read-only).
if [ -f "$PREFIX/drive_c/windows/syswow64/mfc100.dll" ]; then
  ok "VC++2010 x86 runtime present (mfc100.dll)"
else
  fix "installing VC++2010 SP1 x86 (vcredist_x86.exe /q — Net.dll needs mfc100.dll)"
  export WINEPREFIX="$PREFIX"
  # the redist is a GUI app even with /q (it creates a window): without a display it aborts
  # with "no driver could be loaded" / "explorer process failed to start" and installs nothing.
  # shellcheck source=scripts/lib_xdisplay.sh
  . "$(dirname "$0")/lib_xdisplay.sh"
  # shellcheck disable=SC2119  # deliberately no args: this script's own display selection, not its "$@"
  DV=$(open_gtr2_display) || DV=""
  if [ -n "$DV" ]; then
    timeout 3 xdpyinfo -display "$DV" >/dev/null 2>&1 || { Xvfb "$DV" -screen 0 1280x1024x24 >/dev/null 2>&1 & sleep 2; }
    timeout 3 xdpyinfo -display "$DV" >/dev/null 2>&1 && export DISPLAY="$DV"
  fi
  T=$(mktemp -d "${TMPDIR:-/tmp}/vc10x.XXXXXX")
  (cd "$T" && timeout 300 "$WINE" "$ROOT/vcredist_x86.exe" /q >/dev/null 2>&1)
  _w=0
  while [ "$_w" -lt 30 ]; do
    [ -f "$PREFIX/drive_c/windows/syswow64/mfc100.dll" ] && break
    sleep 2; _w=$((_w+1))
  done
  rm -rf "$T"
  if [ -f "$PREFIX/drive_c/windows/syswow64/mfc100.dll" ]; then
    ok "VC++2010 x86 installed (mfc100.dll present after $((_w*2))s)"
  else
    fail "mfc100.dll still missing after the vcredist run"
  fi
fi

# --- 3. ALSA null default (no audio device on this host) ---------------------------
if grep -q "type null" "$HOME/.asoundrc" 2>/dev/null; then
  # shellcheck disable=SC2088  # display text: "~/.asoundrc" is the message label, not a path in use
  ok "~/.asoundrc ALSA null default present"
else
  fix "writing ~/.asoundrc (ALSA null default — Miles AIL needs a device; +0x148FB1 without it)"
  cat > "$HOME/.asoundrc" <<'EOF'
# Open-GTR2 test account: no accessible sound hardware (/dev/snd is root:audio, this user is
# not in the audio group; PipeWire has no session manager here). ALSA's built-in null PCM
# makes "default" open successfully and discard data — required for GTR2's Miles sound stack
# (mss32/AIL_open_digital_driver) to initialize; without it the game crashes at GTR2.exe+0x148FB1.
# Written by scripts/gtr2_env_setup.sh; harmless for headless use.
pcm.!default {
    type null
}
ctl.!default {
    type null
}
EOF
  # shellcheck disable=SC2088  # display text: "~/.asoundrc" is the message label, not a path in use
  ok "~/.asoundrc written"
fi

# --- 4. profile: keyboard bindings + standing grid start (game must be closed) -------
PLR="$ROOT/UserData/Shovas/Shovas.PLR"
if [ -f "$PLR" ]; then
  if pgrep -u "$UID" -x GTR2.exe >/dev/null 2>&1; then
    fail "GTR2.exe is running — close it before the profile step (it rewrites the PLR on exit)"
    exit 1
  fi
  python3 - "$PLR" <<'PYEOF' || { fail "profile edit failed (pattern mismatch — see above)"; exit 1; }
import shutil, sys, pathlib
p = pathlib.Path(sys.argv[1])
data = p.read_bytes()
# (expected-old, new, label) — the AL1 keyboard profile + AM1 standing grid start
edits = [
    (b'Basic Controls="2"',             b'Basic Controls="1"',            "keyboard basic controls"),
    (b'Control - Accelerate="(1, 4)"',  b'Control - Accelerate="(0, 30)"',"throttle=A"),
    (b'Control - Brake="(1, 3)"',       b'Control - Brake="(0, 44)"',     "brake=Z"),
    (b'Control - Steer Left="(1, 2)"',  b'Control - Steer Left="(0, 51)"',"steer left=comma"),
    (b'Control - Steer Right="(1, 1)"', b'Control - Steer Right="(0, 52)"',"steer right=period"),
    (b'Control - Shift Up="(1, 13)"',   b'Control - Shift Up="(0, 56)"',  "shift up=LAlt"),
    (b'Control - Shift Down="(1, 14)"', b'Control - Shift Down="(0, 184)"',"shift down=RAlt"),
    (b'Control - Ignition="(0, 89)"',   b'Control - Ignition="(0, 20)"',  "ignition=T"),
    (b'Control - Starter="(0, 89)"',    b'Control - Starter="(0, 31)"',   "starter=S"),
    (b'Start Mode="1"',                 b'Start Mode="0"',                "standing grid start"),
]
changed = False
for old, new, label in edits:
    if data.count(old) == 1:
        data = data.replace(old, new); print(f"  [fix] profile: {label}")
        changed = True
    elif data.count(new) == 1:
        print(f"  [ok] profile: {label}")
    else:
        sys.exit(f"  [FAIL] profile pattern for {label} occurs {data.count(old)} times — file changed?")
if changed:
    bak = p.with_suffix(".PLR.pre_setup_bak")
    if not bak.exists(): shutil.copy2(p, bak)
    p.write_bytes(data)
    print("  [fix] profile written (backup:", bak.name + ")")
PYEOF
else
  echo "  [FAIL] $PLR missing" >&2; exit 1
fi

# --- 5. record the environment (optional) ------------------------------------------
if [ "$RECORD" = 1 ]; then
  OUT="$SCRATCH/evidence/gtr2_env/ENVIRONMENT.txt"
  mkdir -p "$(dirname "$OUT")"
  {
    echo "# Open-GTR2 original-GTR2 test environment record ($(date -Is))"
    echo "wine:          $("$WINE" --version 2>/dev/null)"
    WINE_REL="${WINE/#$HOME/\$HOME}"   # discipline 14: no machine-absolute home paths in tracked files
    echo "wine binary:   $WINE_REL"
    echo "prefix:        $PREFIX ($(grep -m1 '^#arch=' "$PREFIX/system.reg" 2>/dev/null | tr -d '#'))"
    echo "game root:     $ROOT"
    echo "GTR2.exe:      $(stat -c%s "$ROOT/GTR2.exe" 2>/dev/null) bytes  sha256=$(sha256sum "$ROOT/GTR2.exe" 2>/dev/null | cut -c1-16)…"
    echo "DXVK d3d9:     $(stat -c%s "$ROOT/d3d9.dll" 2>/dev/null) bytes  (game-local)"
    echo "d3dx9_41:      $(stat -c%s "$ROOT/d3dx9_41.dll" 2>/dev/null) bytes  (native MS, game-local)"
    echo "d3dx9_31:      $(stat -c%s "$ROOT/d3dx9_31.dll" 2>/dev/null) bytes  (native MS, game-local)"
    echo "GPU:           $(nvidia-smi --query-gpu=name,driver_version --format=csv,noheader 2>/dev/null)"
    echo "Vulkan:        $(timeout 20 vulkaninfo --summary 2>/dev/null | grep -m1 deviceName | sed 's/.*= *//')"
    echo "ALSA default:  $(timeout 6 aplay -D default -f U8 -r 8000 -c 1 -d 1 /dev/zero >/dev/null 2>&1 && echo opens || echo FAILS)"
    echo "xdotool:       $(LD_LIBRARY_PATH="$SCRATCH/xdotool/usr/lib64" "$SCRATCH/xdotool/usr/bin/xdotool" version 2>&1 | head -1)"
    echo "tesseract:     $(tesseract --version 2>&1 | head -1)"
    echo "ffmpeg:        $(ffmpeg -version 2>/dev/null | head -1 | cut -c1-60)"
    echo "profile:       keyboard bindings + Start Mode=0 (see scripts/gtr2_env_setup.sh)"
    echo "Config.ini:    VIDEOMODE=$(grep -a '^VIDEOMODE=' "$ROOT/Config.ini" 2>/dev/null | tr -d '\r' | cut -d= -f2) WINDOWEDMODE=$(grep -a '^WINDOWEDMODE=' "$ROOT/Config.ini" 2>/dev/null | tr -d '\r' | cut -d= -f2) (launcher-managed)"
    echo "DllOverrides:  $(grep -oE '\"d3dx9_(41|31)\"=\"[^\"]*\"' "$PREFIX/user.reg" 2>/dev/null | tr '\n' ' ')"
  } > "$OUT"
  ok "environment recorded: $OUT"
fi

if [ "$FAILS" -gt 0 ]; then
  echo "== done with $FAILS FAILURES — verify with: scripts/wine_doctor.sh ==" >&2
  exit 1
fi
echo "== done — verify with: scripts/wine_doctor.sh =="
