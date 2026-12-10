#!/usr/bin/env bash
set -euo pipefail

MODE=normal
NICE_N=10
IONICE_C=3
JOBS=$(python3 - <<'PY'
import os
print(os.cpu_count() or 1)
PY
)
ROOT_DEFAULT="$HOME/tmp/opencode/game-installs/RF1Vanilla"
ROOT="$ROOT_DEFAULT"
WINE_BIN_DEFAULT="$HOME/wine/bin/wine"
WINE_BIN="$WINE_BIN_DEFAULT"
WINEPREFIX_DEFAULT="$HOME/tmp/opencode/wineprefix-gtr2"
export WINEPREFIX="${WINEPREFIX:-$WINEPREFIX_DEFAULT}"
DISPLAY_NUM=":77"
TIMEOUT_S=90
LOGDIR="$HOME/tmp/opencode/evidence"
DIST_OVERRIDE=""
# A crash-track relocation count at/above this is treated as a degenerate loop (the no-ground bug), not racing.
CRASH_LOOP=25

usage() {
  cat <<EOF
Usage: $0 [--mode quick|normal|full] [--root PATH] [--dist DIR] [--wine PATH] [--display :N] [--jobs N] [--nice N] [--ionice N] [--timeout S]
  --dist DIR  run the rfpc.exe in DIR (default dist/rfpc; use dist/rfpc_msvc for the MSVC probe build)
EOF
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --root) ROOT="$2"; shift 2;;
    --dist) DIST_OVERRIDE="$2"; shift 2;;
    --wine) WINE_BIN="$2"; shift 2;;
    --display) DISPLAY_NUM="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE_N="$2"; shift 2;;
    --ionice) IONICE_C="$2"; shift 2;;
    --timeout) TIMEOUT_S="$2"; shift 2;;
    -h|--help) usage; exit 0;;
    *) echo "unknown arg: $1" >&2; usage; exit 2;;
  esac
done

case "$MODE" in
  quick) CASES=("Toban_Long|form06_01.veh|toban_form06") ;;
  normal) CASES=("Toban_Long|form06_01.veh|toban_long_form06" "TOBAN_Short|form06_02.veh|toban_short_form06") ;;
  full) CASES=("Toban_Long|form06_01.veh|toban_long_form06" "TOBAN_Short|form06_02.veh|toban_short_form06" "Toban_Long|NSC06_14.veh|toban_long_nsc") ;;
  *) echo "invalid --mode: $MODE" >&2; exit 2;;
esac

mkdir -p "$LOGDIR"
SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
DIST_DIR="${DIST_OVERRIDE:-$REPO_DIR/dist/rfpc}"
RUN_DIR="$DIST_DIR/run"
mkdir -p "$RUN_DIR"
LOG_FILE="$RUN_DIR/log.txt"
SUMMARY="$LOGDIR/rf1_smoke_${MODE}_summary.txt"
: > "$SUMMARY"

if [[ ! -x "$WINE_BIN" ]]; then echo "wine not found: $WINE_BIN" >&2; exit 2; fi
if [[ ! -d "$ROOT" ]]; then echo "root not found: $ROOT" >&2; exit 2; fi
if [[ ! -d "$DIST_DIR" ]]; then echo "dist not found: $DIST_DIR (build first)" >&2; exit 2; fi

if ! xdpyinfo -display "$DISPLAY_NUM" >/dev/null 2>&1; then
  Xvfb "$DISPLAY_NUM" -screen 0 1280x1024x24 >/tmp/agent-xvfb.log 2>&1 &
  sleep 1
fi

export DISPLAY="$DISPLAY_NUM"
export PATH="$(dirname "$WINE_BIN"):$PATH"

start_ts=$(date +%s)
pass=0; fail=0; total=0
echo "mode=$MODE jobs=$JOBS nice=$NICE_N ionice=$IONICE_C cases=${#CASES[@]} root=$ROOT" | tee -a "$SUMMARY"

for case in "${CASES[@]}"; do
  IFS='|' read -r track veh name <<< "$case"
  total=$((total+1))
  cat > "$RUN_DIR/autotest.txt" <<TXT
track=$track
veh=$veh
race
drive
TXT
  t0=$(date +%s)
  : > "$LOG_FILE"
  cmd_prefix=()
  if command -v nice >/dev/null 2>&1; then cmd_prefix+=(nice -n "$NICE_N"); fi
  if command -v ionice >/dev/null 2>&1; then cmd_prefix+=(ionice -c "$IONICE_C"); fi
  set +e
  (cd "$DIST_DIR" && "${cmd_prefix[@]}" timeout "$TIMEOUT_S" "$WINE_BIN" rfpc.exe --root "$ROOT" --loglevel 2 > "$LOGDIR/rfpc_rf1_${name}.stdout" 2>&1)
  rc=$?
  set -e
  begin=$(grep -c "session: Race begins" "$LOG_FILE" 2>/dev/null || true)
  perf=$(grep -c "perf drive" "$LOG_FILE" 2>/dev/null || true)
  crash=$(grep -c "why=crash-track" "$LOG_FILE" 2>/dev/null || true)
  # The degenerate-HAT bug was a continuous PLAYER crash-track relocation loop (car stuck at the start).
  # Occasional AI crash-track recoveries (airborne cars) are a legitimate game mechanic; fail on any player
  # crash-track, or a relocation loop (>= CRASH_LOOP threshold), or any NaN pose.
  pcrash=$(grep "why=crash-track" "$LOG_FILE" 2>/dev/null | grep -c " player " || true)
  nan=$(grep -c "why=nan-pose" "$LOG_FILE" 2>/dev/null || true)
  notfound=$(grep "Track not loaded\|autotest:.*not found" "$LOG_FILE" 2>/dev/null | head -1 || true)
  dt=$(( $(date +%s) - t0 ))
  status=PASS
  if [[ "$begin" -lt 1 || "$perf" -lt 1 || "$pcrash" -gt 0 || "$crash" -ge "$CRASH_LOOP" || "$nan" -gt 0 || -n "$notfound" ]]; then status=FAIL; fail=$((fail+1)); else pass=$((pass+1)); fi
  echo "[$status] $name track=$track rc=$rc begin=$begin perf=$perf crash-track=$crash player-crash=$pcrash nan-pose=$nan dt=${dt}s" | tee -a "$SUMMARY"
  if [[ -n "$notfound" ]]; then echo "  $notfound" | tee -a "$SUMMARY"; fi
  (echo "# $name $track $veh rc=$rc begin=$begin perf=$perf crash-track=$crash nan-pose=$nan"; grep -n "Track not loaded\|autotest:.*not found\|session: Race begins\|perf drive\|why=crash-track\|why=nan-pose" "$LOG_FILE" | head -8) > "$LOGDIR/rf1_${name}_keylines.txt" || true
  sleep 0.2
 done

elapsed=$(( $(date +%s) - start_ts ))
echo "result pass=$pass fail=$fail total=$total elapsed_s=$elapsed" | tee -a "$SUMMARY"
if [[ $fail -gt 0 ]]; then exit 1; fi
