#!/usr/bin/env bash
# shellcheck disable=SC2015
# Accepted per guidance #25.1 (2026-12-18): the reporting idiom throughout this file,
# `test && ok "..." || warn "..."`, is deliberate — ok()/warn() only printf (never fail), so the
# || branch runs exactly when the test fails; the one (A || B) && C || D line (xdotool) is the
# intended either-form-present check.
# wine_doctor.sh — validate the Open-GTR2 Wine test environment (guidance §4: doctor/setup/run).
# Read-only checks; prints PASS/FAIL per item and exits non-zero if anything critical fails.
# usage: scripts/wine_doctor.sh [--mode quick|normal]   (default quick; quick = fast checks only)
set -u
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true
MODE=quick
[ "${1:-}" = "--mode" ] && MODE="${2:-quick}"
FAIL=0
ok()   { printf '  [PASS] %s\n' "$*"; }
bad()  { printf '  [FAIL] %s\n' "$*"; FAIL=1; }
warn() { printf '  [WARN] %s\n' "$*"; }
info() { printf '  [info] %s\n' "$*"; }

echo "== Open-GTR2 Wine environment doctor (mode=$MODE) =="

echo "-- scratch & limits --"
SCRATCH="${TMPDIR:-/tmp}/open-gtr2"
if [ -d "$SCRATCH" ]; then ok "scratch root exists: $SCRATCH ($(du -sh "$SCRATCH" 2>/dev/null | cut -f1))"; else bad "scratch root missing: $SCRATCH"; fi
if [ -x scripts/check_limits.sh ]; then
  if out=$(scripts/check_limits.sh 2>&1); then ok "check_limits: $(echo "$out" | tail -1)"; else warn "check_limits: $(echo "$out" | tail -2 | tr '\n' ' ')"; fi
fi

echo "-- wine executable & prefix --"
WINE="$HOME/wine/bin/wine"
if [ -x "$WINE" ]; then ok "wine binary: $WINE ($("$WINE" --version 2>/dev/null))"; else bad "wine binary missing at $WINE"; fi
PREFIX="${OPENGTR2_PREFIX:-$SCRATCH/wineprefix-gtr2}"
if [ -f "$PREFIX/system.reg" ]; then
  ok "prefix exists: $PREFIX ($(grep -m1 '^#arch=' "$PREFIX/system.reg" | tr -d '#' ))"
  grep -q "win64" "$PREFIX/system.reg" && info "prefix arch: win64 (32-bit games run via syswow64 / new-wow64)"
else
  bad "prefix missing: $PREFIX (run scripts/wine_setup.sh)"
fi

echo "-- game test copy --"
ROOT="$SCRATCH/game-installs/GTR2Steam"
if [ -f "$ROOT/GTR2.exe" ]; then
  ok "GTR2.exe present ($(stat -c%s "$ROOT/GTR2.exe") bytes)"
  arch=$(file -b "$ROOT/GTR2.exe" 2>/dev/null | grep -o "PE32" | head -1)
  [ "$arch" = "PE32" ] && ok "GTR2.exe is 32-bit PE" || warn "GTR2.exe arch: ${arch:-unknown}"
else
  bad "GTR2.exe missing under $ROOT"
fi
# recipe artifacts
[ -f "$ROOT/d3d9.dll" ] && ok "DXVK d3d9.dll game-local present ($(stat -c%s "$ROOT/d3d9.dll") bytes)" || bad "DXVK d3d9.dll missing (needed for VRAM gate + HW rendering)"
[ -f "$ROOT/d3dx9_41.dll" ] && ok "native d3dx9_41.dll game-local present" || bad "native d3dx9_41.dll missing (summary crash +0x207C8A returns without it)"
[ -f "$ROOT/d3dx9_31.dll" ] && ok "native d3dx9_31.dll game-local present" || warn "native d3dx9_31.dll missing (Proton #3343 recommends both)"
[ -f "$PREFIX/drive_c/windows/syswow64/mfc100.dll" ] && ok "VC++2010 x86 runtime present (mfc100.dll)" || bad "mfc100.dll missing in prefix (Net.dll fails to load -> GTR2.exe never starts, c0000135; run scripts/gtr2_env_setup.sh)"
if [ -f "$ROOT/Config.ini" ]; then
  vm=$(grep -a '^VIDEOMODE=' "$ROOT/Config.ini" | tr -d '\r' | cut -d= -f2)
  wm=$(grep -a '^WINDOWEDMODE=' "$ROOT/Config.ini" | tr -d '\r' | cut -d= -f2)
  [ "$vm" = "0" ] && ok "Config.ini VIDEOMODE=0" || bad "Config.ini VIDEOMODE=$vm (must be 0 — other indexes crash at +0x19D46C)"
  [ "$wm" = "1" ] && ok "Config.ini WINDOWEDMODE=1" || warn "Config.ini WINDOWEDMODE=$wm (windowed recommended for Xvfb)"
else
  bad "Config.ini missing (first-run creates it)"
fi
[ -w "$ROOT/UserData" ] && ok "UserData writable (trace/minidumps)" || bad "UserData not writable — crashes become silent"
[ -f "$HOME/.asoundrc" ] && grep -q "type null" "$HOME/.asoundrc" && ok "ALSA null default present (~/.asoundrc — Miles sound init)" || warn "ALSA default may be unusable → sound crash +0x148FB1 risk"
# DLL overrides in 32-bit view
if [ -x "$WINE" ] && [ -f "$PREFIX/user.reg" ]; then
  if grep -A20 'Software\\\\Wine\\\\DllOverrides' "$PREFIX/user.reg" | grep -q 'd3dx9_41.*native'; then
    ok "DllOverrides: d3dx9_41=native (32-bit view)"
  else
    warn "DllOverrides d3dx9_41=native not found in user.reg (game-local copy still works if present)"
  fi
fi

echo "-- graphics --"
if command -v nvidia-smi >/dev/null 2>&1; then
  ok "nvidia-smi: $(nvidia-smi --query-gpu=name,driver_version --format=csv,noheader 2>/dev/null | head -1)"
else
  warn "nvidia-smi not found"
fi
if command -v vulkaninfo >/dev/null 2>&1; then
  dev=$(timeout 20 vulkaninfo --summary 2>/dev/null | grep -m1 "deviceName" | sed 's/.*= *//')
  [ -n "$dev" ] && ok "vulkaninfo device: $dev" || warn "vulkaninfo: no device (DXVK needs Vulkan)"
else
  warn "vulkaninfo not found"
fi

echo "-- display --"
DISPLAY_FOUND=""
for n in 90 91 92 94 95 98 99; do
  if timeout 3 xdpyinfo -display ":$n" >/dev/null 2>&1; then DISPLAY_FOUND=":$n"; break; fi
done
if [ -n "$DISPLAY_FOUND" ]; then ok "Xvfb display available: $DISPLAY_FOUND"; else
  if command -v Xvfb >/dev/null 2>&1; then info "no Xvfb running — will be started on demand"; else bad "Xvfb not installed"; fi
fi
command -v xdotool >/dev/null 2>&1 || [ -x "$SCRATCH/xdotool/usr/bin/xdotool" ] && ok "xdotool available" || warn "xdotool missing (GUI automation)"
command -v tesseract >/dev/null 2>&1 && ok "tesseract $(tesseract --version 2>&1 | head -1 | cut -d' ' -f2)" || warn "tesseract missing (OCR)"

echo "-- audio (crash +0x148FB1 guard) --"
# aplay plays for 1s then exits cleanly (rc 0) if the device opens; failure = immediate error rc
if timeout 6 aplay -D default -f U8 -r 8000 -c 1 -d 1 /dev/zero >/dev/null 2>&1; then ok "ALSA default device opens"; else bad "ALSA default fails — GTR2 sound init will fail (+0x148FB1)"; fi

echo "-- stale processes --"
NG=$(pgrep -c -u "$UID" -x GTR2.exe 2>/dev/null); NG=${NG:-0}
NW=$(pgrep -c -u "$UID" -x GTR2Config.exe 2>/dev/null); NW=${NW:-0}
[ "$NG" -gt 0 ] && warn "$NG GTR2.exe running (kill before a clean run)" || ok "no stale GTR2 processes"
[ "$NW" -gt 0 ] && warn "$NW GTR2Config.exe running" || true

if [ "$MODE" = "normal" ]; then
  echo "-- reference toolkit --"
  [ -f /home/agentshare/gtr2-agent-tools/docs/ui-navigation.md ] && ok "gtr2-agent-tools docs present" || warn "gtr2-agent-tools not found"
fi

echo "== $( [ $FAIL -eq 0 ] && echo 'DOCTOR: ALL CRITICAL CHECKS PASSED' || echo 'DOCTOR: FAILURES ABOVE' ) =="
exit $FAIL
