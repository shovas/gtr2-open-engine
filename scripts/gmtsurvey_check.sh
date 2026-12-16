#!/usr/bin/env bash
# AI3 (2026-12-15): a recurring structural check on the GTR2 material decode (AE1's work).
#
# Why structural invariants instead of a baseline file: a baseline needs refreshing whenever a
# change legitimately moves the rows (AC2's refresh policy), which invites "re-baseline to green".
# These four assertions are properties of the DECODE itself - a regression that forces materials
# back to one shader / one stage (the pre-AE1 heuristics) cannot pass them, and honest content
# changes (new tracks/cars) still do:
#   1. enough materials counted (the race's own content was read at all)
#   2. >= 5 distinct shader families   (pre-AE1: exactly 1, the forced L0DIFFUSET0)
#   3. >= 5 distinct stage types       (pre-AE1: exactly 1, everything type=1)
#   4. stages / materials >= 2         (pre-AE1: 1.0, one forced stage each; AE1: ~5.8)
# If an assertion ever legitimately moves, the number changes HERE, next to this rationale.
#
# usage: gmtsurvey_check.sh [--mode quick|normal|full] [--census FILE] [--root PATH]
#   --mode quick    no wine run: assert over --census (or the newest saved census) only; if none
#                   exists, skip with a reason (exit 0) - quick is seconds, never minutes.
#   --mode normal   run one bounded GTR2 race census (~3 min) then assert (the default).
#   --mode full     same as normal (no deeper variant yet).
set -u
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

PROJ=$(cd "$(dirname "$0")/.." && pwd)
MODE=normal
CENSUS=""
ROOT=""
while [ $# -gt 0 ]; do
  case "$1" in
    --mode) MODE="${2:-}"; shift 2;;
    --census) CENSUS="${2:-}"; shift 2;;
    --root) ROOT="${2:-}"; shift 2;;
    -h|--help) sed -n '2,20p' "$0"; exit 0;;
    *) echo "unknown arg: $1" >&2; exit 2;;
  esac
done
case "$MODE" in quick|normal|full) ;; *) echo "invalid --mode: $MODE" >&2; exit 2;; esac

EV="${TMPDIR:-/tmp}/open-gtr2/evidence/gmtsurvey_check"
mkdir -p "$EV"
OUT="${CENSUS:-$EV/gmtsurvey_race.txt}"

run_census() {
  # One bounded race census, same words as AE1's verification (evidence/ae1_verify): the race's
  # own content is what gmtsurvey counts with track= set (PORTING, gmtsurvey).
  local root="${ROOT:-${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam}"
  local wine="$HOME/wine/bin/wine"
  local prefix="${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2"
  local dist="$PROJ/dist/rfpc"
  local run="$dist/run/gmtsurvey_check"
  [ -x "$wine" ] || { echo "gmtsurvey_check: wine not found at $wine" >&2; return 2; }
  [ -f "$dist/rfpc.exe" ] || { echo "gmtsurvey_check: no dist/rfpc/rfpc.exe (build first)" >&2; return 2; }
  mkdir -p "$run"
  printf 'log nopad\ntrack=4Dubai\nveh=03004_GT_VIPER.car\nrace\ndrive\ngmtsurvey\n' > "$run/autotest.txt"
  if [ -d "$dist/run/cache" ] && [ ! -d "$run/cache" ]; then
    mkdir -p "$run/cache"
    local p
    for p in spirv rainexp rainglass catalog.bin; do
      [ -e "$dist/run/cache/$p" ] && cp -r "$dist/run/cache/$p" "$run/cache/$p"
    done
  fi
  local d="" n
  for n in 95 96 97 98; do
    xdpyinfo -display ":$n" >/dev/null 2>&1 || { d=":$n"; break; }
  done
  [ -n "$d" ] || d=":99"
  Xvfb "$d" -screen 0 1280x1024x24 > "$EV/xvfb.log" 2>&1 &
  local xp=$!
  sleep 2
  ( cd "$dist" && env DISPLAY="$d" WINEPREFIX="$prefix" nice -n 10 ionice -c 3 \
      timeout 300 "$wine" rfpc.exe --root "$root" --run "run/gmtsurvey_check" --loglevel 2 \
      > "$EV/run.stdout" 2>&1 )
  local rc=$?
  kill "$xp" 2>/dev/null || true
  if [ -f "$run/gmtsurvey.txt" ]; then
    cp "$run/gmtsurvey.txt" "$OUT"
    echo "gmtsurvey_check: census $(wc -l < "$OUT") lines (run rc=$rc; 124 = the bounded timeout, expected)"
    return 0
  fi
  echo "gmtsurvey_check: NO gmtsurvey.txt (run rc=$rc) - stdout tail:" >&2
  tail -8 "$EV/run.stdout" >&2
  return 1
}

if [ "$MODE" = quick ]; then
  if [ ! -f "$OUT" ]; then
    echo "gmtsurvey_check: quick mode, no saved census at $OUT - run --mode normal first (skipped, not failed)"
    exit 0
  fi
elif ! run_census; then
  exit 1
fi

[ -f "$OUT" ] || { echo "gmtsurvey_check: no census to assert on at $OUT" >&2; exit 1; }

M=$(grep -c '^M ' "$OUT")
S=$(grep -c '^S ' "$OUT")
SH=$(grep '^M ' "$OUT" | grep -oE 'shader=[^ ]+' | sort -u | wc -l)
TY=$(grep '^S ' "$OUT" | grep -oE 'type=[0-9]+' | sort -u | wc -l)
RATIO=$(awk -v s="$S" -v m="$M" 'BEGIN{ if (m==0) print 0; else printf "%.2f", s/m }')

fail=0
chk() { # chk <label> <actual> <op> <wanted>
  local ok
  case "$3" in
    '>=' ) ok=$(( $2 >= $4 ));;
    '<=' ) ok=$(( $2 <= $4 ));;
    * ) echo "gmtsurvey_check: bad op $3" >&2; exit 2;;
  esac
  if [ "$ok" -eq 1 ]; then
    printf 'ok   %-28s %s %s\n' "$1" "$3" "$4"
  else
    printf 'FAIL %-28s got %s, want %s %s\n' "$1" "$2" "$3" "$4"
    fail=1
  fi
}
echo "=== gmtsurvey structural assertions ($OUT) ==="
chk "materials counted"      "$M" '>=' 1000
chk "distinct shader families" "$SH" '>=' 5
chk "distinct stage types"   "$TY" '>=' 5
echo "info stages/materials = $RATIO (pre-AE1 was 1.00)"
if awk -v r="$RATIO" 'BEGIN{ exit !(r >= 2.0) }'; then
  echo "ok   stages/materials          >= 2.00"
else
  echo "FAIL stages/materials          got $RATIO, want >= 2.00"
  fail=1
fi
if [ "$fail" -eq 0 ]; then
  echo "gmtsurvey_check: PASS (decode live: $SH shader families, $TY stage types, $S stages over $M materials)"
  exit 0
fi
echo "gmtsurvey_check: FAIL - the GTR2 material decode looks regressed (one shader / one stage = the pre-AE1 heuristics)" >&2
exit 1
