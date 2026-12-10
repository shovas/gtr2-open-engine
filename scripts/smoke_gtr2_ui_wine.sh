#!/usr/bin/env bash
# GTR2 menu regression smoke: the menu definition and its UIData archives must load, the listed pages must open,
# and the rendered menu must not be a blank/text-only screen.
#
# The run holds the menus with an autotest.txt "page=..." line (no track is loaded). The port writes its log to
# <work>/run/log.txt; the screen is captured once the menu has settled. Each run uses a private copy of --dist so
# that run/UserData and log.txt of the real distribution are never touched.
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
TIMEOUT_S=45
SHOT_DELAY=18
LOGDIR="${LOGDIR:-$HOME/tmp/opencode/evidence}"
DIST_OVERRIDE=""
# A rendered GTR2 menu has many colours and a bright background picture; the old text-only menu had ~255 colours
# on black (mean 0.001). The thresholds leave room for a different menu page.
MIN_COLORS=1000
MIN_MEAN=0.05
MIN_STD=0.05

usage() {
  cat <<EOF
Usage: $0 [--mode quick|normal|full] [--root PATH] [--dist DIR] [--wine PATH] [--display :N]
          [--jobs N] [--nice N] [--ionice N] [--timeout S]
  --dist DIR  copy and run the rfpc.exe in DIR (default dist/rfpc; dist/rfpc_msvc for the MSVC build)
  --jobs N    accepted for interface parity with the race smokes; this smoke is a single game
              run holding pages in one process, so there is nothing to parallelize.
  The menu run holds the menus for --timeout seconds; a timeout (rc 124) is the expected end.
  Logs go to \$LOGDIR (env-overridable).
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

# Pages every UI smoke opens: the main menu, the options pages, the controls pages and the profile pages.
PAGES_COMMON=(
  "MAIN MENU"
  "OPTIONS_BASIC_SIMMAIN"
  "PROFILE_SELECT_SIMMAIN"
)
PAGES_NORMAL=(
  "OPTIONS_ADVANCED_SIMMAIN"
  "OPTIONS_ASSISTS_SIMMAIN"
  "CONTROL_KEYS_SIMMAIN"
  "CONTROL_ONE_SIMMAIN"
  "PROFILE_INFO_SIMMAIN"
  "REPLAY_STUDIO_SIMMAIN"
  "CREDITS_MAIN"
)
case "$MODE" in
  quick) PAGES=("${PAGES_COMMON[@]}");;
  normal|full) PAGES=("${PAGES_COMMON[@]}" "${PAGES_NORMAL[@]}");;
  *) echo "invalid --mode: $MODE" >&2; exit 2;;
esac

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
DIST_DIR="${DIST_OVERRIDE:-$REPO_DIR/dist/rfpc}"
DIST_DIR=$(cd "$DIST_DIR" && pwd)
mkdir -p "$LOGDIR"
SUMMARY="$LOGDIR/gtr2_ui_smoke_${MODE}_summary.txt"
: > "$SUMMARY"
WORK=$(mktemp -d "${TMPDIR:-$HOME/tmp/opencode}/gtr2-ui-smoke.XXXXXX")
XVFB_PID=""
cleanup() {
  rm -rf "$WORK"
  # Kill only the Xvfb this script started (never a shared one).
  if [ -n "$XVFB_PID" ]; then kill "$XVFB_PID" 2>/dev/null || true; fi
}
trap cleanup EXIT

if [[ ! -x "$WINE_BIN" ]]; then echo "wine not found: $WINE_BIN" >&2; exit 2; fi
if [[ ! -d "$ROOT" ]]; then echo "root not found: $ROOT" >&2; exit 2; fi
if [[ ! -x "$DIST_DIR/rfpc.exe" ]]; then echo "rfpc.exe not found in $DIST_DIR (build first)" >&2; exit 2; fi
if ! command -v import >/dev/null 2>&1; then echo "ImageMagick import not found (needed for the menu screenshot)" >&2; exit 2; fi

# Ensure Xvfb is up (best-effort, shared with the other smokes).
if ! xdpyinfo -display "$DISPLAY_NUM" >/dev/null 2>&1; then
  Xvfb "$DISPLAY_NUM" -screen 0 1280x1024x24 >"$LOGDIR/xvfb_gtr2_ui.log" 2>&1 &
  XVFB_PID=$!
  sleep 1
fi
export DISPLAY="$DISPLAY_NUM"
PATH="$(dirname "$WINE_BIN"):$PATH"
export PATH

# A private copy of the distribution: the real dist's run/ state (profiles, logs) stays untouched.
cp -a "$DIST_DIR/." "$WORK/"
rm -rf "$WORK/run"
mkdir -p "$WORK/run"
page_arg=""
for p in "${PAGES[@]}"; do
  page_arg+="${page_arg:+,}${p// /+}"
done
cat > "$WORK/run/autotest.txt" <<TXT
page=$page_arg
TXT
SHOT="$LOGDIR/gtr2_ui_menu_${MODE}.png"
OUT="$LOGDIR/gtr2_ui_${MODE}.stdout"
LOG="$WORK/run/log.txt"

start_ts=$(date +%s)
echo "mode=$MODE jobs=$JOBS nice=$NICE_N ionice=$IONICE_C root=$ROOT dist=$DIST_DIR pages=${#PAGES[@]}" | tee -a "$SUMMARY"

cmd_prefix=()
if command -v nice >/dev/null 2>&1; then cmd_prefix+=(nice -n "$NICE_N"); fi
if command -v ionice >/dev/null 2>&1; then cmd_prefix+=(ionice -c "$IONICE_C"); fi
set +e
(cd "$WORK" && "${cmd_prefix[@]}" timeout "$TIMEOUT_S" "$WINE_BIN" rfpc.exe --root "$ROOT" --loglevel 2 > "$OUT" 2>&1) &
run_pid=$!
sleep "$SHOT_DELAY"
import -window root "$SHOT" 2>/dev/null || true
wait "$run_pid"
rc=$?
set -e

status=PASS
note=""
archives_n=0; files_n=0
if [[ -f "$LOG" ]]; then
  read -r archives_n files_n < <(awk '/^archives [0-9]+ files [0-9]+$/ {print $2, $4; exit}' "$LOG")
  archives_n=${archives_n:-0}; files_n=${files_n:-0}
fi
layers=0; fonts=0
if [[ -f "$LOG" ]]; then
  layers=$(awk '/^layers [0-9]+ attrs [0-9]+$/ {print $2; exit}' "$LOG")
  fonts=$(awk '/^fonts [0-9]+$/ {print $2; exit}' "$LOG")
fi
layers=${layers:-0}; fonts=${fonts:-0}

fail_reasons=()
if [[ ! -f "$LOG" ]]; then
  fail_reasons+=("no run/log.txt")
else
  if (( archives_n < 5 )); then fail_reasons+=("archives $archives_n < 5"); fi
  if (( files_n < 350 )); then fail_reasons+=("files $files_n < 350"); fi
  if (( layers < 10 )); then fail_reasons+=("layers $layers < 10"); fi
  if (( fonts < 10 )); then fail_reasons+=("fonts $fonts < 10"); fi
  for p in "${PAGES[@]}"; do
    if ! grep -Fq "autotest: page $p open" "$LOG"; then
      fail_reasons+=("page '$p' did not open")
    fi
  done
  if grep -q '^nav: no page ' "$LOG"; then
    navmiss=$(grep -m1 '^nav: no page ' "$LOG")
    fail_reasons+=("navigation miss: $navmiss")
  fi
fi

colors=0; mean=0; std=0
if [[ -f "$SHOT" ]]; then
  read -r colors mean std < <(identify -format '%k %[fx:mean] %[fx:standard_deviation]\n' "$SHOT" 2>/dev/null || echo "0 0 0")
  colors=${colors:-0}; mean=${mean:-0}; std=${std:-0}
  awk -v c="$colors" -v m="$mean" -v s="$std" -v mc="$MIN_COLORS" -v mm="$MIN_MEAN" -v ms="$MIN_STD" \
    'BEGIN { exit (c >= mc && m >= mm && s >= ms) ? 0 : 1 }' || fail_reasons+=("menu screenshot looks blank (colors=$colors mean=$mean std=$std)")
else
  fail_reasons+=("no screenshot")
fi

if (( ${#fail_reasons[@]} > 0 )); then
  status=FAIL
  note=$(printf '%s; ' "${fail_reasons[@]}")
fi
dt=$(( $(date +%s) - start_ts ))
echo "[$status] ui mode=$MODE rc=$rc archives=$archives_n files=$files_n layers=$layers fonts=$fonts colors=$colors mean=$mean std=$std dt=${dt}s${note:+ note=$note}" | tee -a "$SUMMARY"
{
  echo "# gtr2 ui smoke mode=$MODE rc=$rc archives=$archives_n files=$files_n layers=$layers fonts=$fonts"
  echo "# pages: ${PAGES[*]}"
  grep -n '^archives \|^layers \|^fonts \|autotest: page \|^nav: no page \|texture cache: \|^mem after the showroom' "$LOG" 2>/dev/null | head -40 || true
} > "$LOGDIR/gtr2_ui_${MODE}_keylines.txt"
echo "screenshot: $SHOT" | tee -a "$SUMMARY"
echo "key lines: $LOGDIR/gtr2_ui_${MODE}_keylines.txt" | tee -a "$SUMMARY"
[[ "$status" == PASS ]]
