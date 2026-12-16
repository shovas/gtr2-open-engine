#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0

# GTR2 menu regression smoke: the menu definition and its UIData archives must load, the listed pages must open,
# and the rendered menu must not be a blank/text-only screen.
#
# The run holds the menus with an autotest.txt "page=..." line (no track is loaded). The port writes its log to
# <work>/run/log.txt; the screen is captured once the menu has settled. Each run uses a private copy of --dist so
# that run/UserData and log.txt of the real distribution are never touched.
set -euo pipefail
# AK7: fork-heavy tool — raise the thread ceiling to the hard limit before anything spawns
# (discipline §13 item 7; no root needed — soft may be raised up to hard).
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

MODE=normal
NICE_N=10
IONICE_C=3
JOBS=$(python3 - <<'PY'
import os
print(os.cpu_count() or 1)
PY
)
# Scratch locations: TMPDIR-aware, empty/unset -> /tmp (scripts/lib_scratch.sh).
# shellcheck source=scripts/lib_scratch.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib_scratch.sh"
SCRATCH="$(open_gtr2_scratch)" || exit 1
ROOT_DEFAULT="$SCRATCH/game-installs/GTR2Steam"
ROOT="${ROOT:-$ROOT_DEFAULT}"   # J7: env override as well as --root (default: the local test install)
WINE_BIN_DEFAULT="$HOME/wine/bin/wine"
WINE_BIN="$WINE_BIN_DEFAULT"
WINEPREFIX_DEFAULT="$SCRATCH/wineprefix-gtr2"
export WINEPREFIX="${WINEPREFIX:-$WINEPREFIX_DEFAULT}"
DISPLAY_NUM=":77"
TIMEOUT_S=45
SHOT_DELAY=18
LOGDIR="${LOGDIR:-$SCRATCH/evidence}"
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
  The menu run holds the pages for --timeout seconds; a timeout (rc 124) is the expected end.
  --mode full runs the pages check AND the player-style click-through (H4): a second run scripted
  by the "gtr2nav" autotest word (MAIN MENU -> Race Weekend -> LOAD CIRCUIT -> Next Session -> race)
  with a screenshot every step, a fixed 120 s budget.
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
  # AI1's extension (2026-12-16): more of GTR2's own pages (1,771 in gtr2ui.mnu). CIRCUIT_INFO
  # and ARCADEGARAGE open; "CHAMPIONSHIP MAIN" was dropped — it appears ONLY as two Do_Page jump
  # targets and is never defined as a page (nav: no page ... is the correct report).
  "CIRCUIT_INFO"
  "ARCADEGARAGE"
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
# TMPDIR is shared and hard-capped (AGENTS.md "scratch root and its limits").
open_gtr2_check_free 536870912 "the game copy, wine prefix and screenshots" || exit 2
mkdir -p "$LOGDIR"
SUMMARY="$LOGDIR/gtr2_ui_smoke_${MODE}_summary.txt"
: > "$SUMMARY"
# Scratch locations: TMPDIR-aware, empty/unset -> /tmp (scripts/lib_scratch.sh).
# shellcheck source=scripts/lib_scratch.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib_scratch.sh"
WORK=$(open_gtr2_tmpdir gtr2-ui-smoke)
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
# run/ itself is NOT copied: on this host dist/rfpc/run holds ~36 GB of per-case caches from past
# sweeps (464 entries / 168k files), and this block used to copy every byte of it only to delete it
# three lines later - on the shared 64 GB /tmp that is more than half the mount spent on nothing
# (AGENTS.md "scratch root and its limits"). rsync first, plain cp where rsync is missing.
if command -v rsync >/dev/null 2>&1; then
  rsync -a --exclude='/run/' "$DIST_DIR/" "$WORK/"
else
  cp -a "$DIST_DIR/." "$WORK/"
fi
# Reset run/ and seed only the shipped SPIR-V cache: the package ships it (the verifier checks it)
# and Wine cannot rely on runtime shader compilation — the MSVC-built exe loads glslang but yields
# no code, so an empty run/ renders a blank menu (470 colours, needs >=1000). The race smokes seed
# it the same way (J4).
rm -rf "$WORK/run"
mkdir -p "$WORK/run"
if [ -d "$DIST_DIR/run/cache/spirv" ]; then
  mkdir -p "$WORK/run/cache"
  cp -a "$DIST_DIR/run/cache/spirv" "$WORK/run/cache/spirv"
fi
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
# The shot can land before a fresh copy's first-start copy + boot paint the menu: retake while it
# is blank (up to three attempts, 7 s apart); the analysis below still fails a blank final shot.
for attempt in 1 2 3; do
  import -window root "$SHOT" 2>/dev/null || true
  colors_now=$(identify -format '%k' "$SHOT" 2>/dev/null || echo 0)
  if [[ "$colors_now" -ge $MIN_COLORS ]]; then break; fi
  if [[ "$attempt" -lt 3 ]]; then sleep 7; fi
done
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

if [[ "$MODE" == "full" ]]; then
  # H4's player-style click-through: a second run on the same copy whose autotest is only
  # "gtr2nav" (game/main.c k_gtr2nav): MAIN MENU -> Race Weekend -> LOAD CIRCUIT -> the monitor ->
  # Next Session -> the race, every transition a real button press, a screenshot every step.
  CLICK_STEPS="$LOGDIR/gtr2_ui_full_steps"
  rm -rf "$CLICK_STEPS"
  mkdir -p "$CLICK_STEPS"
  mv "$LOG" "$LOGDIR/gtr2_ui_full_pages.log" 2>/dev/null || true
  cat > "$WORK/run/autotest.txt" <<TXT
track=3Donington
veh=03004_GT_VIPER.car
gtr2nav
TXT
  c_start=$(date +%s)
  set +e
  (cd "$WORK" && "${cmd_prefix[@]}" timeout 240 "$WINE_BIN" rfpc.exe --root "$ROOT" --loglevel 2 > "$LOGDIR/gtr2_ui_full_click.stdout" 2>&1) &
  CLICK_PID=$!
  # A screenshot per navtest step: shot as each step's state line lands in the stdout (the steps are
  # frame-cadenced, so an external timer cannot know when they happen).
  (
    seen=0
    while kill -0 "$CLICK_PID" 2>/dev/null; do
      n=$(grep -c '^navtest [0-9]* (' "$LOGDIR/gtr2_ui_full_click.stdout" 2>/dev/null || true)
      n=${n:-0}
      if [[ "$n" -gt "$seen" && "$n" -le 40 ]]; then
        seen=$n
        import -window root "$CLICK_STEPS/step_$(printf '%02d' "$n").png" 2>/dev/null || true
      fi
      sleep 0.3
    done
  ) &
  CAP_PID=$!
  wait "$CLICK_PID"
  crc=$?
  set -e
  kill "$CAP_PID" 2>/dev/null || true
  wait "$CAP_PID" 2>/dev/null || true
  shots=$(find "$CLICK_STEPS" -name '*.png' 2>/dev/null | wc -l)
  race=$(grep -c "session: Race begins" "$LOG" 2>/dev/null || true)
  nopage=$(grep -c '^nav: no page ' "$LOG" 2>/dev/null || true)
  navsteps=$(grep -cE '^navtest [0-9]+ \(' "$LOG" 2>/dev/null || true)
  absent=$(grep -c 'hidden or absent' "$LOG" 2>/dev/null || true)
  cdt=$(( $(date +%s) - c_start ))
  cstatus=PASS
  cnote=""
  # "hidden or absent" after the race began is expected (the monitor hides Next Session at the last
  # session); only a missing race, a page the menu could not open, a script that did not run, or too
  # few screenshots fail the click-through.
  if [[ "$race" -lt 1 ]]; then cstatus=FAIL; cnote="no session: Race begins"; fi
  if [[ "$nopage" -gt 0 ]]; then cstatus=FAIL; cnote="$cnote; nav: no page x$nopage"; fi
  if [[ "$navsteps" -lt 10 ]]; then cstatus=FAIL; cnote="$cnote; navtest steps $navsteps < 10"; fi
  if [[ "$shots" -lt 10 ]]; then cstatus=FAIL; cnote="$cnote; screenshots $shots < 10"; fi
  if [[ "$cstatus" == FAIL && "$status" == PASS ]]; then status=FAIL; fi
  echo "[$cstatus] ui-clickthrough rc=$crc race_begins=$race nav_nopage=$nopage navsteps=$navsteps absent=$absent shots=$shots dt=${cdt}s${cnote:+ note=$cnote}" | tee -a "$SUMMARY"
  echo "clickthrough log: $LOGDIR/gtr2_ui_full_click.stdout + run/log.txt; screenshots: $CLICK_STEPS" | tee -a "$SUMMARY"
fi
[[ "$status" == PASS ]]
