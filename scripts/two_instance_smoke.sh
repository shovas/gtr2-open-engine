#!/usr/bin/env bash
# AA5 (2026-12-16): the one-command two-instance check — the AA2 PoC promoted from
# scratch into the repository, so the loopback race (and the download-protocol fix it found,
# game/netdl_host.c's double-slash collapse) has a repeatable regression run.
#
# Two rfpc instances race on this host: a host (mphost) and a client (mpjoin through the host's
# discovered port), each with its OWN X display and OWN wine prefix (V6's rules). Pass line:
# `session: Race begins` >= 1 in BOTH logs. Evidence lands in
# ${TMPDIR:-/tmp}/open-gtr2/evidence/two_instance/.
#
# usage: scripts/two_instance_smoke.sh [--mode quick|normal] [--timeout S] [-h]
#   quick 150 s per instance (fast check), normal 240 s (the proven AA2/AA3 window, default).
set -u
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

PROJ=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
MODE=normal
TIMEOUT_S=240
while [ $# -gt 0 ]; do
  case "$1" in
    --mode) MODE="${2:-}"; shift 2;;
    --timeout) TIMEOUT_S="${2:-}"; shift 2;;
    -h|--help) sed -n '2,15p' "$0"; exit 0;;
    *) echo "unknown arg: $1" >&2; exit 2;;
  esac
done
case "$MODE" in quick) TIMEOUT_S="${TIMEOUT_S:-150}"; [ "$TIMEOUT_S" = 240 ] && TIMEOUT_S=150;; normal) ;; *) echo "invalid --mode: $MODE" >&2; exit 2;; esac

EV="${TMPDIR:-/tmp}/open-gtr2/evidence/two_instance"
RF1ROOT="${TMPDIR:-/tmp}/open-gtr2/game-installs/RF1Vanilla"
WINE="$HOME/wine/bin/wine"
DIST="$PROJ/dist/rfpc"
PORT="${AA2_PORT:-34417}"          # fallback; the host's real port comes from its log line
TRACK="${AA2_TRACK:-Toban_Long}"
VEH="${AA2_VEH:-form06_01.veh}"
mkdir -p "$EV"
say() { printf '%s %s\n' "$(date +%T)" "$*"; }

say "two_instance start HEAD=$(git -C "$PROJ" rev-parse HEAD) mode=$MODE timeout=${TIMEOUT_S}s track=$TRACK veh=$VEH"

[ -x "$WINE" ] || { echo "wine not found: $WINE" >&2; exit 2; }
[ -d "$RF1ROOT" ] || { echo "RF1 root not found: $RF1ROOT" >&2; exit 2; }
[ -f "$DIST/rfpc.exe" ] || { echo "no $DIST/rfpc.exe (build first)" >&2; exit 2; }

pick_display() { for n in "$@"; do xdpyinfo -display ":$n" >/dev/null 2>&1 || { echo ":$n"; return; }; done; echo ""; }
DH=$(pick_display 81 82 83 84)
DC=$(pick_display 85 86 87 88)
if [ -z "$DH" ] || [ -z "$DC" ]; then echo "no free displays" >&2; exit 2; fi
say "displays: host=$DH client=$DC"

# One prefix per instance (V6): warm once if new.
PH="${TMPDIR:-/tmp}/open-gtr2/wineprefix-aa2-host"
PC="${TMPDIR:-/tmp}/open-gtr2/wineprefix-aa2-client"
[ -d "$PH" ] || { say "warming host prefix"; WINEPREFIX="$PH" "$WINE" wineboot -u > "$EV/wineboot_host.log" 2>&1; }
[ -d "$PC" ] || { say "warming client prefix"; WINEPREFIX="$PC" "$WINE" wineboot -u > "$EV/wineboot_client.log" 2>&1; }

RH="$DIST/run/aa2_host"
RC="$DIST/run/aa2_client"
mkdir -p "$RH" "$RC"
printf 'log nopad\nmphost\ntrack=%s\nveh=%s\nrace\ndrive\n' "$TRACK" "$VEH" > "$RH/autotest.txt"
for d in "$RH" "$RC"; do
  if [ -d "$DIST/run/cache" ] && [ ! -d "$d/cache" ]; then
    mkdir -p "$d/cache"
    for p in spirv rainexp rainglass catalog.bin; do
      [ -e "$DIST/run/cache/$p" ] && cp -r "$DIST/run/cache/$p" "$d/cache/$p"
    done
  fi
done
rm -f "$RH/log.txt" "$RC/log.txt"   # the engine rotates, it does not truncate

Xvfb "$DH" -screen 0 1280x1024x24 > "$EV/xvfb_host.log" 2>&1 & XPH=$!
Xvfb "$DC" -screen 0 1280x1024x24 > "$EV/xvfb_client.log" 2>&1 & XPC=$!
sleep 2

say "host start"
( cd "$DIST" && env DISPLAY="$DH" WINEPREFIX="$PH" nice -n 10 ionice -c 3 \
    timeout "$TIMEOUT_S" "$WINE" rfpc.exe --root "$RF1ROOT" --run "run/aa2_host" --loglevel 2 \
    > "$EV/host.stdout" 2>&1 ) &
HPID=$!

# Wait (bounded) for the server to open: the host log announces
# `net: server "..." open on 127.0.0.1:PORT` (its Multiplayer.ini ports — MULTIPLAYER.md's
# 34417 was that author's example, not a default). Join the port the line actually names.
SRV=""
for _ in $(seq 1 60); do
  SRV=$(grep -oE 'open on 127\.0\.0\.1:[0-9]+' "$RH/log.txt" 2>/dev/null | head -1 | grep -oE '[0-9]+$' || true)
  [ -n "$SRV" ] && break
  kill -0 "$HPID" 2>/dev/null || break
  sleep 2
done
[ "$SRV" = "$PORT" ] || say "note: server on ${SRV:-NONE} (fallback $PORT)"
SRV="${SRV:-$PORT}"
printf 'log nopad\nmpjoin=127.0.0.1:%s mpdl=accept\n' "$SRV" > "$RC/autotest.txt"

say "client start (join 127.0.0.1:$SRV)"
( cd "$DIST" && env DISPLAY="$DC" WINEPREFIX="$PC" nice -n 10 ionice -c 3 \
    timeout "$TIMEOUT_S" "$WINE" rfpc.exe --root "$RF1ROOT" --run "run/aa2_client" --loglevel 2 \
    > "$EV/client.stdout" 2>&1 ) &
CPID=$!

wait "$HPID"; HRC=$?
wait "$CPID"; CRC=$?
kill "$XPH" "$XPC" 2>/dev/null || true

HB=$(grep -c "session: Race begins" "$RH/log.txt" 2>/dev/null || true); HB=${HB:-0}
CB=$(grep -c "session: Race begins" "$RC/log.txt" 2>/dev/null || true); CB=${CB:-0}
JREQ=$(grep -c "Sending Join Request" "$RC/log.txt" 2>/dev/null || true); JREQ=${JREQ:-0}
JOK=$(grep -c "joined .* after JOIN" "$RC/log.txt" 2>/dev/null || true); JOK=${JOK:-0}
{
  echo "=== two-instance result, $(date -Is) ==="
  echo "HEAD=$(git -C "$PROJ" rev-parse HEAD) mode=$MODE timeout=${TIMEOUT_S}s"
  echo "host_rc=$HRC client_rc=$CRC server_port=$SRV join_requests=$JREQ joined=$JOK"
  echo "host_begins=$HB client_begins=$CB  (pass: both >= 1)"
  echo "--- host: server/rate lines ---"
  grep -E "net: server .*open on|net: server, " "$RH/log.txt" 2>/dev/null | tail -3
  echo "--- client: join/sync lines ---"
  grep -E "Sending Join|joined .* after JOIN|Join timed out|cannot join|Synchronizing game \(" "$RC/log.txt" 2>/dev/null | head -8
} > "$EV/result.txt" 2>&1

if [ "$HB" -ge 1 ] && [ "$CB" -ge 1 ]; then
  say "PASS host_begins=$HB client_begins=$CB (evidence: $EV/result.txt)"
  exit 0
fi
say "FAIL host_begins=$HB client_begins=$CB join_requests=$JREQ joined=$JOK (evidence: $EV/result.txt)"
cat "$EV/result.txt"
exit 1
