#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0

set -euo pipefail

# Raise the per-user process ceiling to this session's HARD limit before anything heavy spawns:
# a racing case costs ~100 THREADS and Linux charges them to RLIMIT_NPROC (measured 485/500
# mid-sweep on 2026-12-13 - the harness itself then failed to spawn). Raising soft -> hard needs
# no root. Hard comes from /etc/security/limits.conf (agent group: 1024/2048 since 2026-12-13;
# sessions started earlier still carry 500/1000 until restarted, which is why this line exists).
# See docs/AGENT_EXECUTION_DISCIPLINE.md section 13 and scripts/check_limits.sh.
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
TIMEOUT_S=90
LOGDIR="${LOGDIR:-$SCRATCH/evidence}"
DIST_OVERRIDE=""
TRACKS=""
CARS=""
SKIP_DONE=0
# Documented gate (AGENTS.md, docs/MISSION.md gate 2): `--mode normal --timeout 150 --jobs 1`,
# CRASH_LOOP=25. The gate stays serial because that is the documented protocol; the reason several
# cases at once used to freeze one of them (carlog stuck at t 0.00, green=0, ai_path=0 - task S8) was
# the shared X display and the default focus pause, and V6 fixed it: with --jobs > 1 every slot now
# gets its own Xvfb and one case at a time on it. To run this script and smoke_rf1_wine.sh AT THE SAME
# TIME, give them different --display bases AND different wine prefixes (both default to :77 and to the
# same shared prefix): V6 measured shared prefix + 3 displays = 1/3 cases crashed every iteration
# (X BadWindow) while separate prefixes = 0/9 - so pass --wineprefix (or WINEPREFIX) for the second
# script, or run either with --jobs > 1, which gives every slot its own prefix automatically.
# `300` doubles the distance run, so the raw count doubles with it (measured: Donington 18 -> 36 with
# ai_path 5653 -> 11500 m). S4 therefore reports the count PER SIMULATED KILOMETRE (crash_per_km) and lets
# the raw threshold grow with the distance actually driven - never below CRASH_LOOP, so the raw number stays
# the gate and a longer --timeout cannot fail a track that passes at the documented one.
# AI4 (2026-12-15): the DISTANCE floor (ai_path >= 2000 m in 150 s) is load-sensitive - a floor failure at
# low perf (~<= 15) on a busy host is a LOAD VICTIM, not a verdict: re-run the step when calm (or at
# --jobs 1) and let that run decide; triage decides, not the sweep. Two recorded incidents: a co-tenant's
# /tmp fill-up (ai_path 1892/1897, perf 11) and sanity's 17:17 summary - both passed on a calm re-run.
CRASH_LOOP=25
# The reference distance of the documented 150 s gate: the good tracks cover 3.4-5.6 km in it, and the
# threshold is CRASH_LOOP exactly at this distance (below it the raw floor applies unchanged).
KM_REF=5.0

usage() {
  cat <<EOF
Usage: $0 [--mode quick|normal|full] [--tracks T1,T2,...] [--cars csv|all] [--root PATH] [--dist DIR] [--wine PATH] [--wineprefix DIR] [--display :N] [--jobs N] [--nice N] [--ionice N] [--timeout S] [--skip-done]
  --wineprefix DIR wine prefix for this run (default: the shared serial prefix, also overridable by the
               WINEPREFIX env var). Give the OTHER smoke script its own prefix when running two at
               once - V6 measured a shared prefix + split displays still crashing 1/3 of cases.
  --skip-done  resume: keep the verdicts already in \$LOGDIR/results/<idx> and run only the cases
               that have none (a fresh run without this flag clears that directory first).
               Verdicts always persist there - a killed run keeps them (W4).
  --dist DIR   run the rfpc.exe in DIR (default dist/rfpc; use dist/rfpc_msvc for the MSVC probe build)
  --tracks     comma-separated track names to run from the mode's case list (e.g.
               --tracks 3Anderstorp,3Spa with --mode full runs only those; a name not in the
               list is an error). This is how targeted coverage runs avoid a full 34-track sweep.
  --cars       THE CAR ROSTER SWEEP: rebuild the case list as --tracks x cars, ignoring --mode's
               cases. The value 'all' = every .car file under the game root's GameData (found with
               find, so exact-name case is preserved: 14 files are uppercase .CAR), or a comma list
               of file names (e.g. 03004_GT_VIPER.car). Requires --tracks (the reference track(s)).
               Cases are named car_<file stem>; verdicts/floors are the normal ones.
  --jobs N     run up to N cases concurrently; each case then gets its own run dir (run/<name>,
               via --run) seeded with the SPIR-V cache, so autotest.txt/log.txt never clobber, and
               its own X display (one Xvfb per slot, displays --display, --display+1, ...), so
               concurrent cases cannot pause each other by stealing X focus (S8/V6).
               N=1 keeps the shared warm run dir. Logs go to \$LOGDIR (env-overridable).
EOF
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --tracks) TRACKS="$2"; shift 2;;
    --cars) CARS="$2"; shift 2;;
    --root) ROOT="$2"; shift 2;;
    --dist) DIST_OVERRIDE="$2"; shift 2;;
    --wine) WINE_BIN="$2"; shift 2;;
    --wineprefix) WINEPREFIX="$2"; shift 2;;
    --display) DISPLAY_NUM="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE_N="$2"; shift 2;;
    --ionice) IONICE_C="$2"; shift 2;;
    --timeout) TIMEOUT_S="$2"; shift 2;;
    --skip-done) SKIP_DONE=1; shift;;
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

# --cars: rebuild the case list as tracks x cars (the roster sweep), skipping the mode's cases
# and the --tracks filter below. Every .car under the root's GameData is a case when CARS=all;
# the exact file name is kept (14 files are uppercase .CAR and the game's lookup is case-sensitive).
if [ -n "$CARS" ]; then
  if [ -z "$TRACKS" ]; then echo "--cars needs --tracks (the reference track(s), e.g. --tracks 4Dubai)" >&2; exit 2; fi
  IFS=',' read -ra car_tracks <<< "$TRACKS"
  for t in "${car_tracks[@]}"; do
    if ! find "$ROOT/GameData/Locations" -name "$t.gdb" -print -quit 2>/dev/null | grep -q .; then
      echo "unknown track for --cars: $t (no $t.gdb under GameData/Locations)" >&2; exit 2
    fi
  done
  if [ "$CARS" = all ]; then
    mapfile -t car_files < <(find "$ROOT/GameData" -iname '*.car' -printf '%f\n' | sort)
  else
    IFS=',' read -ra car_files <<< "$CARS"
  fi
  [ "${#car_files[@]}" -gt 0 ] || { echo "--cars: no .car files found under $ROOT/GameData" >&2; exit 2; }
  CASES=()
  for t in "${car_tracks[@]}"; do
    for f in "${car_files[@]}"; do
      stem="${f%.*}"
      CASES+=("$t|$f|car_$stem")
    done
  done
fi

# --tracks: keep only the named tracks of this mode's case pool; an unknown name is an error
# (it usually means the track is only in the full pool: use --mode full --tracks ...).
if [ -n "$TRACKS" ] && [ -z "$CARS" ]; then
  IFS=',' read -ra wants <<< "$TRACKS"
  FILTERED=(); MISSING=()
  for want in "${wants[@]}"; do
    found=0
    for case in "${CASES[@]}"; do
      IFS='|' read -r t _ _ <<< "$case"
      if [ "$t" = "$want" ]; then FILTERED+=("$case"); found=1; fi
    done
    if [ "$found" -eq 0 ]; then MISSING+=("$want"); fi
  done
  if [ ${#MISSING[@]} -gt 0 ]; then
    echo "unknown --tracks value(s) not in the $MODE case list: ${MISSING[*]}" >&2
    echo "(the 34-track pool is --mode full; run e.g. --mode full --tracks <names> for targeted coverage)" >&2
    exit 2
  fi
  CASES=("${FILTERED[@]}")
fi

case "$JOBS" in ''|*[!0-9]*) echo "invalid --jobs: $JOBS" >&2; exit 2;; esac
[ "$JOBS" -ge 1 ] || { echo "invalid --jobs: $JOBS (need >= 1)" >&2; exit 2; }
# Concurrent per-case run dirs only pay off (and are only safe against clobbering) with >1 case:
# a single case keeps the shared warm run dir whatever --jobs says.
# W5: clamp --jobs to the task budget BEFORE anything parallel is planned: --jobs is PARALLELISM
# (N cases x ~100 THREADS at once) against RLIMIT_NPROC, so safe = (NPROC - 150) / 100 - the same
# formula scripts/check_limits.sh prints. --jobs 1 (the gate) is always <= safe (safe >= 1).
SAFE_JOBS=$(( ($(ulimit -u) - 150) / 100 ))
[ "$SAFE_JOBS" -lt 1 ] && SAFE_JOBS=1
if [ "$JOBS" -gt "$SAFE_JOBS" ]; then
  echo "note: --jobs $JOBS clamped to $SAFE_JOBS (RLIMIT_NPROC $(ulimit -u) tasks; a racing case is ~100 threads - see scripts/check_limits.sh)"
  JOBS=$SAFE_JOBS
fi
PARALLEL=0; [ "$JOBS" -gt 1 ] && [ ${#CASES[@]} -gt 1 ] && PARALLEL=1

# TMPDIR is shared and hard-capped (AGENTS.md "scratch root and its limits"): refuse to
# START a run that cannot fit a prefix + logs, instead of failing mid-sweep with ENOSPC.
open_gtr2_check_free 536870912 "the wine prefix and run logs" || exit 2
mkdir -p "$LOGDIR"
SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
DIST_DIR="${DIST_OVERRIDE:-$REPO_DIR/dist/rfpc}"
RUN_DIR="$DIST_DIR/run"
mkdir -p "$RUN_DIR"
SUMMARY="$LOGDIR/gtr2_smoke_${MODE}_summary.txt"
: > "$SUMMARY"
# W4: verdicts PERSIST per case in $LOGDIR/results (never a mktemp): a killed run keeps them and
# --skip-done resumes from them. Three roster attempts died before this existed (server restart,
# the NPROC wall, server restart again) - each lost every verdict, because results lived in a
# temp dir the EXIT trap deleted and the summary only printed after ALL workers finished.
RESULTS_DIR="${LOGDIR}/results"
mkdir -p "$RESULTS_DIR"
if [ "$SKIP_DONE" -eq 0 ]; then rm -rf "${RESULTS_DIR:?}"/* 2>/dev/null || true; fi
if [ "$SKIP_DONE" -eq 1 ]; then
  done_n=0
  for ((i = 1; i <= ${#CASES[@]}; i++)); do [ -f "$RESULTS_DIR/$i" ] && done_n=$((done_n + 1)); done
  echo "skip-done: $done_n of ${#CASES[@]} cases already have verdicts" | tee -a "$SUMMARY"
fi
XVFB_PIDS=()
cleanup() {
  # Kill only the Xvfb this script started (never a shared one). The verdicts in $RESULTS_DIR are
  # KEPT (W4) - they are both the resume points and the evidence of an interrupted run.
  local p
  for p in ${XVFB_PIDS[@]+"${XVFB_PIDS[@]}"}; do kill "$p" 2>/dev/null || true; done
}
trap cleanup EXIT

if [[ ! -x "$WINE_BIN" ]]; then echo "wine not found: $WINE_BIN" >&2; exit 2; fi
if [[ ! -d "$ROOT" ]]; then echo "root not found: $ROOT" >&2; exit 2; fi
if [[ ! -d "$DIST_DIR" ]]; then echo "dist not found: $DIST_DIR (build first)" >&2; exit 2; fi

# Ensure the display(s) are up BEFORE any wine starts (V6). Concurrent cases get ONE DISPLAY PER SLOT:
# the game pauses when its window loses X focus (NoFocusPause is off by default, S8), so cases sharing a
# display can freeze one another - each slot gets its own X server and its case is the only window on it.
# Two rules this host taught us (evidence/v6_per_case_display.txt, 2026-12-13):
#  - a slot must never run on a display with no server: a wine that cannot reach its display dies during
#    bootstrap and takes the OTHERS' window creation down with it (all three died with "Couldn't create
#    window" whenever one slot's display was dead - :79 here, held by another user's stale lock). So
#    every display is verified with xdpyinfo AFTER the start, an unstartable number is skipped, and no
#    wine is launched until every slot's display answers.
#  - slot 0 may reuse an already-served display (the old shared behaviour, and what the serial path
#    does); slots > 0 need a server of their own, so a foreign server is skipped.
SLOTS=1
if [ "$PARALLEL" -eq 1 ]; then
  SLOTS=$JOBS
  [ "$SLOTS" -gt "${#CASES[@]}" ] && SLOTS=${#CASES[@]}
fi
SLOT_DISP=()
USED_DISPS=" "
claim_display() {  # <number> <slot>: SLOT_DISP[slot]=":<number>" or the next usable number; 1 = none left
  local n="$1" slot="$2" t pid
  while [ "$n" -lt $(( ${DISPLAY_NUM#:} + 40 )) ]; do
    case "$USED_DISPS" in *" $n "*) n=$((n + 1)); continue;; esac
    if xdpyinfo -display ":$n" >/dev/null 2>&1; then
      if [ "$slot" -eq 0 ]; then
        SLOT_DISP[slot]=":$n"; USED_DISPS="$USED_DISPS$n "; return 0
      fi
      n=$((n + 1)); continue    # someone else's server: a slot of our own must be ours alone
    fi
    Xvfb ":$n" -screen 0 1280x1024x24 >"$LOGDIR/xvfb_gtr2_$n.log" 2>&1 &
    pid=$!
    XVFB_PIDS+=("$pid")
    for ((t = 0; t < 50; t++)); do  # up to ~5 s: xdpyinfo passing means the server really answers
      if xdpyinfo -display ":$n" >/dev/null 2>&1; then
        SLOT_DISP[slot]=":$n"; USED_DISPS="$USED_DISPS$n "; return 0
      fi
      kill -0 "$pid" 2>/dev/null || break  # Xvfb died (a foreign lock): stop waiting, try the next number
      sleep 0.1
    done
    kill "$pid" 2>/dev/null || true
    n=$((n + 1))
  done
  return 1
}
for ((s = 0; s < SLOTS; s++)); do
  claim_display $(( ${DISPLAY_NUM#:} + s )) "$s" || {
    echo "smoke: no usable X display for slot $s from :${DISPLAY_NUM#:} (40 numbers tried)" >&2
    exit 2
  }
done
echo "displays: ${SLOT_DISP[*]}" | tee -a "$SUMMARY"

# V6: a wine prefix PER SLOT when running concurrently (amended for the roster sweep: per-slot,
# not per-case - a slot's cases run strictly one after another, so they can share a prefix, and a
# 145-car sweep then warms 3 prefixes instead of 145). Wine's wineserver (one per prefix) stores
# the desktop's window records, and those hold X window ids - so two processes of ONE prefix on
# TWO different X servers unmap ids from the wrong server's id space and abort with X BadWindow
# before the session starts. Measured (evidence/v6_per_case_display.txt): shared prefix + 3
# displays = 1/3 cases crashed on every iteration; separate prefixes = 0/9. Serial runs (the gate
# protocol) keep the one shared prefix exactly as before - nothing is concurrent there to collide.
PREFIXES_DIR="${WINEPREFIXES:-${WINEPREFIX:-$WINEPREFIX_DEFAULT}-cases}"
if [ "$PARALLEL" -eq 1 ]; then
  mkdir -p "$PREFIXES_DIR"
  for ((s = 0; s < SLOTS; s++)); do
    p="$PREFIXES_DIR/slot$s"
    if [ ! -d "$p" ]; then
      # Warm it HERE, outside the cases' timeouts: the first wine in a fresh prefix runs wineboot
      # itself, which would otherwise eat into --timeout and shorten the measured distance.
      echo "wine prefix: slot$s first time (wineboot -u)" | tee -a "$SUMMARY"
      WINEPREFIX="$p" "$WINE_BIN" wineboot -u >"$LOGDIR/wineboot_slot$s.log" 2>&1 || \
        echo "warn: wineboot for slot$s failed; the cases will bootstrap their own prefix" | tee -a "$SUMMARY"
    fi
  done
fi

export DISPLAY="${SLOT_DISP[0]}"
PATH="$(dirname "$WINE_BIN"):$PATH"
export PATH

start_ts=$(date +%s)
pass=0; fail=0; total=${#CASES[@]}
echo "mode=$MODE jobs=$JOBS nice=$NICE_N ionice=$IONICE_C cases=$total nproc=$(ulimit -u) root=$ROOT" | tee -a "$SUMMARY"

# run_case <idx> <track> <veh> <name> [slot]: one wine race run; writes $RESULTS_DIR/<idx>
# (status, detail line, optional notfound line, optional meshes line) and keylines/stdout.
# With a slot (parallel runs), the case runs on that slot's own display ":base+slot" (V6) - its Xvfb
# is the only server there, so no other case can take its focus (S8's focus pause).
run_case() {
  local idx="$1" track="$2" veh="$3" name="$4" slot="${5:-}"
  local rundir="$RUN_DIR" extra=() disp="$DISPLAY"
  if [ "$PARALLEL" -eq 1 ]; then
    # Each concurrent case needs its own run dir: autotest.txt and log.txt are per run.
    rundir="$RUN_DIR/$name"
    mkdir -p "$rundir"
    extra=(--run "run/$name")
    if [ -n "$slot" ]; then disp="${SLOT_DISP[$slot]}"; fi
    # Seed the shared caches into a fresh run dir (roster sweep): the SPIR-V shaders (Wine cannot
    # compile them at runtime - without them a fresh dir renders nothing, J4), the rain-exposure /
    # rain-glass maps (baking one costs ~6.5 s PER CAR at load 10 - measured in the car-sweep
    # validation, where two fresh dirs blew their 90 s timeout inside the bake - and would eat
    # every case's timeout), and the catalog index. All are content-addressed by key, so the copy
    # is safe: a key this session does not use is simply ignored, a missing key bakes as before.
    # The ground cache is deliberately NOT copied (863 MB for all 34 tracks; rebuilding the one
    # track of a case costs ~1-3 s inside the normal track load).
    if [ -d "$RUN_DIR/cache" ] && [ ! -d "$rundir/cache" ]; then
      mkdir -p "$rundir/cache"
      for piece in spirv rainexp rainglass catalog.bin; do
        [ -e "$RUN_DIR/cache/$piece" ] && cp -r "$RUN_DIR/cache/$piece" "$rundir/cache/$piece"
      done
    fi
  fi
  local logfile="$rundir/log.txt"
  # The player's car: fxdrive is a fixed 15 s *effects* script whose own comment says "4 s of full
  # throttle on full lock (a slide: tyre smoke and skids)" (game/main.c). It never reads the racing
  # line, so it drives the player past the road edge - where GTR2's shipped ground stops (0
  # triangles in both our build and the game's own HAT_Dedicated) - and the relocator then loops
  # under gate 2's player-crash=0. Give the player to the AI instead: "Toggle AI Control"
  # (game/controls.c, pressed once at 20 s, after the green at ~11 s) makes the AI drive it along
  # the AI's line the way a player would, so player_path still grows for K5 and a player
  # crash-track now means a real problem rather than the harness steering off the road.
  # RF1 keeps fxdrive: its run stays on ground there (crash-track=0), so nothing is changed for it.
  cat > "$rundir/autotest.txt" <<TXT
track=$track
veh=$veh
race
drive
cmd=Toggle_AI_Control@20
carlog
TXT
  local t0 rc begin perf crash pcrash nan notfound meshes dt status
  t0=$(date +%s)
  : > "$logfile"
  local cmd_prefix=()
  if command -v nice >/dev/null 2>&1; then cmd_prefix+=(nice -n "$NICE_N"); fi
  if command -v ionice >/dev/null 2>&1; then cmd_prefix+=(ionice -c "$IONICE_C"); fi
  # Parallel cases each run in their own wine prefix (V6, per SLOT - see the note above the dispatch):
  # `env` sets it for the whole nice/ionice/timeout/wine chain; serial cases keep the script's
  # shared WINEPREFIX.
  local wpfx=()
  if [ -n "$slot" ]; then wpfx+=(WINEPREFIX="$PREFIXES_DIR/slot$slot"); fi
  set +e
  (cd "$DIST_DIR" && env DISPLAY="$disp" ${wpfx[@]+"${wpfx[@]}"} "${cmd_prefix[@]}" timeout "$TIMEOUT_S" "$WINE_BIN" rfpc.exe --root "$ROOT" ${extra[@]+"${extra[@]}"} --loglevel 2 > "$LOGDIR/rfpc_gtr2_${name}.stdout" 2>&1)
  rc=$?
  set -e
  begin=$(grep -c "session: Race begins" "$logfile" 2>/dev/null || true)
  perf=$(grep -c "perf drive" "$logfile" 2>/dev/null || true)
  crash=$(grep -c "why=crash-track" "$logfile" 2>/dev/null || true)
  # The degenerate-HAT bug was a continuous PLAYER crash-track relocation loop (car stuck at the start).
  # Occasional AI crash-track recoveries (airborne cars) are a legitimate game mechanic; fail on any player
  # crash-track, or a relocation loop (>= CRASH_LOOP threshold), or any NaN pose.
  pcrash=$(grep "why=crash-track" "$logfile" 2>/dev/null | grep -c " player " || true)
  nan=$(grep -c "why=nan-pose" "$logfile" 2>/dev/null || true)
  notfound=$(grep "Track not loaded\|autotest:.*not found" "$logfile" 2>/dev/null | head -1 || true)
  meshes=$(grep "track: .*meshes" "$logfile" 2>/dev/null | tail -1 || true)
  # carlog (K5): every quarter second each AI car's speed and lap; the player's own line has speed only.
  ai_lap=$(grep -oE 'carlog: .* lap [0-9]+' "$logfile" 2>/dev/null | grep -oE 'lap [0-9]+$' | grep -oE '[0-9]+' | sort -n | tail -1 || true)
  ai_lap=${ai_lap:-0}
  # K5: the race must actually start and the field must circulate. Calibrated on RF1 Toban (this host):
  # green at ~11 s, AI lap max 1, AI paths 3.4-4.8 km, player (AI-driven) 282 m; a stationary field gives
  # green only with paths ~0-1.1 km (teleport artifacts) — GTR2's current no-race state, task K12.
  green=$(grep -c '^green:' "$logfile" 2>/dev/null || true)
  ai_path=$(awk '/carlog: .* car [0-9]/ { id=$5; if (id in px) { dx=$9-px[id]; dz=$11-pz[id]; d[id]+=sqrt(dx*dx+dz*dz) } px[id]=$9; pz[id]=$11 } END { m=0; for (i in d) if (d[i]>m) m=d[i]; printf "%d", m+0 }' "$logfile" 2>/dev/null || echo 0)
  player_path=$(awk '/carlog: .* car -1 / { if (have) { dx=$9-px; dz=$11-pz; d+=sqrt(dx*dx+dz*dz) } px=$9; pz=$11; have=1 } END { printf "%d", d+0 }' "$logfile" 2>/dev/null || echo 0)
  # S4: relocations per simulated kilometre. carlog's ai_path is metres (the busiest AI car's path length).
  km=$(awk -v p="$ai_path" 'BEGIN{ printf "%.3f", p/1000 }')
  crash_per_km=$(awk -v c="$crash" -v k="$km" 'BEGIN{ if (k+0 <= 0) printf "inf"; else printf "%.2f", c/k }')
  # The gate: CRASH_LOOP as a floor, scaled up with the distance driven (ceil), so it is exactly CRASH_LOOP
  # at KM_REF km and never stricter than before.
  crash_gate=$(awk -v c="$crash" -v k="$km" -v r="$CRASH_LOOP" -v ref="$KM_REF" 'BEGIN{ t=r; s=r*k/ref; if (s>t) t=s; printf "%d", int(t+0.9999) }')
  player_v=$(grep -oE 'carlog: .* car -1 [0-9.]+' "$logfile" 2>/dev/null | grep -oE 'car -1 [0-9.]+$' | grep -oE '[0-9.]+$' | sort -g | tail -1 || true)
  player_v=${player_v:-0}
  dt=$(( $(date +%s) - t0 ))
  status=PASS
  if [[ "$begin" -lt 1 || "$perf" -lt 1 || "$pcrash" -gt 0 || "$crash" -ge "$crash_gate" || "$nan" -gt 0 || -n "$notfound" ]]; then status=FAIL; fi
  # K5 movement: no green, a field that never circulates, or a player that never moves = FAIL.
  if [[ "$green" -lt 1 || "$ai_path" -lt 2000 || "$player_path" -lt 20 ]]; then status=FAIL; fi
  {
    printf '%s\n' "$status"
    printf '[%s] %s track=%s rc=%s begin=%s perf=%s crash-track=%s crash_per_km=%s crash_gate=%s player-crash=%s nan-pose=%s green=%s ai_lap_max=%s ai_path=%s player_path=%s dt=%ss\n' \
      "$status" "$name" "$track" "$rc" "$begin" "$perf" "$crash" "$crash_per_km" "$crash_gate" "$pcrash" "$nan" "$green" "$ai_lap" "$ai_path" "$player_path" "$dt"
    printf '%s\n' "$notfound"
    printf '%s\n' "$meshes"
  } > "$RESULTS_DIR/$idx"
  (echo "# $name $track $veh rc=$rc begin=$begin perf=$perf crash-track=$crash nan-pose=$nan"; grep -n "Track not loaded\|autotest:.*not found\|session: Race begins\|perf drive\|track: .*meshes\|why=crash-track\|why=nan-pose" "$logfile" | head -8) > "$LOGDIR/gtr2_${name}_keylines.txt" || true
}

# emit_result <idx>: print the case's lines in case order and count it.
emit_result() {
  local f="$RESULTS_DIR/$1" st detail nf meshes
  st=$(sed -n 1p "$f"); detail=$(sed -n 2p "$f"); nf=$(sed -n 3p "$f"); meshes=$(sed -n 4p "$f")
  echo "$detail" | tee -a "$SUMMARY"
  if [ -n "$nf" ]; then echo "  $nf" | tee -a "$SUMMARY"; fi
  if [ -n "$meshes" ]; then echo "$meshes" | tee -a "$SUMMARY"; fi
  if [ "$st" = PASS ]; then pass=$((pass+1)); else fail=$((fail+1)); fi
}

# run_slot <slot> <idx...>: the cases of one display, one at a time, each on that slot's own X display.
run_slot() {
  local slot="$1" i
  shift
  for i in "$@"; do
    IFS='|' read -r track veh name <<< "${CASES[$((i - 1))]}"
    run_case "$i" "$track" "$veh" "$name" "$slot"
  done
}

idx=0
if [ "$PARALLEL" -eq 1 ]; then
  # One worker per slot, its cases serial on its own display: at most SLOTS cases run at once and never
  # two on one display (V6 - S8's candidate fix (a)). Static queues replace the old `jobs -rp` throttle,
  # which also counted the Xvfb processes (harmless with one display, a deadlock with SLOTS of them).
  slot_pids=()
  for ((s=0; s<SLOTS; s++)); do
    queue=()
    for ((i=s + 1; i<=total; i+=SLOTS)); do
      if [ "$SKIP_DONE" -eq 1 ] && [ -f "$RESULTS_DIR/$i" ]; then continue; fi  # W4: already have its verdict
      queue+=("$i")
    done
    if [ ${#queue[@]} -eq 0 ]; then continue; fi  # every case of this slot is done: no worker needed
    run_slot "$s" "${queue[@]}" &
    slot_pids+=($!)
    # Stagger the starts: wines bootstrapping on the prefix at the same instant race inside wine's own
    # window code and abort before the session starts (X BadWindow on X_UnmapWindow; reproduced with a
    # plain 3-way shell loop, no smoke involved - evidence/v6_per_case_display.txt). 1.5 s apart, clean.
    [ "$s" -lt $((SLOTS - 1)) ] && sleep 1.5
  done
  # Wait for the slot workers only. A bare `wait` waits for every background job of this shell, and the
  # Xvfb processes started above are among them - they live until the EXIT trap kills them, so a run
  # whose Xvfb started cleanly never returned (the hang S7 fixed; it had looked healthy only because a
  # leftover Xvfb on the display made the new one exit at once).
  for pid in "${slot_pids[@]}"; do wait "$pid" || true; done
  idx=1
  while [ "$idx" -le "$total" ]; do emit_result "$idx"; idx=$((idx+1)); done
else
  for case in "${CASES[@]}"; do
    IFS='|' read -r track veh name <<< "$case"
    idx=$((idx+1))
    if [ "$SKIP_DONE" -eq 1 ] && [ -f "$RESULTS_DIR/$idx" ]; then
      emit_result "$idx"  # W4: verdict already exists - count it, do not re-run
      continue
    fi
    run_case "$idx" "$track" "$veh" "$name"
    emit_result "$idx"
    sleep 0.2
  done
fi

elapsed=$(( $(date +%s) - start_ts ))
echo "result pass=$pass fail=$fail total=$total elapsed_s=$elapsed" | tee -a "$SUMMARY"
[[ $fail -eq 0 ]]
