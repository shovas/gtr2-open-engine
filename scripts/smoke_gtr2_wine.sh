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
ROOT_DEFAULT="$HOME/tmp/opencode/game-installs/GTR2Steam"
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
  quick) CASES=("3Donington|03004_GT_VIPER.car|donington_viper") ;;
  normal) CASES=("3Donington|03004_GT_VIPER.car|donington_viper" "3Barcelona|04142_G2_BMW_M3GTR.car|barcelona_bmw" "4Dubai|04121_NG3_PORSCHE_996CUP.car|dubai_porsche") ;;
  full) CASES=(
    "3Anderstorp|03004_GT_VIPER.car|3anderstorp" "SAnderstorp|03004_GT_VIPER.car|sanderstorp"
    "3Barcelona|03004_GT_VIPER.car|3barcelona" "NBarcelona|03004_GT_VIPER.car|nbarcelona"
    "3Brno|03004_GT_VIPER.car|3brno" "4Brno|03004_GT_VIPER.car|4brno"
    "3Donington|03004_GT_VIPER.car|3donington" "4Donington|03004_GT_VIPER.car|4donington" "nDonington|03004_GT_VIPER.car|ndonington"
    "4Dubai|03004_GT_VIPER.car|4dubai" "CDubai|03004_GT_VIPER.car|cdubai" "IDubai|03004_GT_VIPER.car|idubai" "NDubai|03004_GT_VIPER.car|ndubai"
    "3Enna|03004_GT_VIPER.car|3enna" "3Estoril|03004_GT_VIPER.car|3estoril"
    "GPHockenheim|03004_GT_VIPER.car|gphockenheim" "NTHockenheim|03004_GT_VIPER.car|nthockenheim" "SHHockenheim|03004_GT_VIPER.car|shhockenheim"
    "4Imol|03004_GT_VIPER.car|4imol"
    "3Magny|03004_GT_VIPER.car|3magny" "4Magny|03004_GT_VIPER.car|4magny" "NTMagny|03004_GT_VIPER.car|ntmagny"
    "3Monza|03004_GT_VIPER.car|3monza" "4Monza|03004_GT_VIPER.car|4monza" "JNMonza|03004_GT_VIPER.car|jnmonza"
    "3Oschersleben|03004_GT_VIPER.car|3oschersleben" "4Oschersleben|03004_GT_VIPER.car|4oschersleben" "4BOschersleben|03004_GT_VIPER.car|4boschersleben"
    "3Spa|03004_GT_VIPER.car|3spa" "4Spa|03004_GT_VIPER.car|4spa"
    "4GPValencia|03004_GT_VIPER.car|4gpvalencia" "4NAValencia|03004_GT_VIPER.car|4navalencia" "4NGValencia|03004_GT_VIPER.car|4ngvalencia"
    "4Zhuhai|03004_GT_VIPER.car|4zhuhai"
  ) ;;
  *) echo "invalid --mode: $MODE" >&2; exit 2;;
esac

mkdir -p "$LOGDIR"
SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
DIST_DIR="${DIST_OVERRIDE:-$REPO_DIR/dist/rfpc}"
RUN_DIR="$DIST_DIR/run"
mkdir -p "$RUN_DIR"
LOG_FILE="$RUN_DIR/log.txt"
SUMMARY="$LOGDIR/gtr2_smoke_${MODE}_summary.txt"
: > "$SUMMARY"

if [[ ! -x "$WINE_BIN" ]]; then echo "wine not found: $WINE_BIN" >&2; exit 2; fi
if [[ ! -d "$ROOT" ]]; then echo "root not found: $ROOT" >&2; exit 2; fi
if [[ ! -d "$DIST_DIR" ]]; then echo "dist not found: $DIST_DIR (build first)" >&2; exit 2; fi

# Ensure Xvfb is up (best-effort).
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
  (cd "$DIST_DIR" && "${cmd_prefix[@]}" timeout "$TIMEOUT_S" "$WINE_BIN" rfpc.exe --root "$ROOT" --loglevel 2 > "$LOGDIR/rfpc_gtr2_${name}.stdout" 2>&1)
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
  grep "track: .*meshes" "$LOG_FILE" | tail -1 >> "$SUMMARY" || true
  (echo "# $name $track $veh rc=$rc begin=$begin perf=$perf crash-track=$crash nan-pose=$nan"; grep -n "Track not loaded\|autotest:.*not found\|session: Race begins\|perf drive\|track: .*meshes\|why=crash-track\|why=nan-pose" "$LOG_FILE" | head -8) > "$LOGDIR/gtr2_${name}_keylines.txt" || true
  sleep 0.2
 done

elapsed=$(( $(date +%s) - start_ts ))
echo "result pass=$pass fail=$fail total=$total elapsed_s=$elapsed" | tee -a "$SUMMARY"
[[ $fail -eq 0 ]]
