#!/usr/bin/env bash
# AM2 Row 2 (unit T6): braking 100->0 km/h, matched both sides.
#
#   scripts/am_brake.sh --engine port [--n 3] [--start I] [--weather N] [--wcond X] [--drylog]
#
# Port mode (this script): the standing grid start on Imola's main straight, full throttle to
# ~140 km/h, release, FULL brake to standstill — the same car and track as AM2 row 1
# (SafetyCar, 4Imol), the same key mechanism am_diff uses (cmd= control holds, the keyboard
# path the original's A/X keys also take). Measured telemetry-first: the rfmap shared-memory
# map (T3's writer) read by telemread at 20 Hz — both crossings linearly interpolated
# (M2's lesson: no vision, no digit stacks).
#
#   t100_0 = t(speed crosses 0.3 m/s downward) - t(speed crosses 27.778 m/s downward)
#
# Original mode: NOT YET (the xdotool A/X press sequence through am_diff's UI navigation is
# the next step — orig_key exists in am_diff.sh; the original's brake key is scan code 44 = X,
# Control - Brake="(0, 44)" in the profile).
set -euo pipefail

REPO="$(cd "$(dirname "$0")/.." && pwd)"
SCRATCH="${TMPDIR:-/tmp}/open-gtr2"
EV="$SCRATCH/evidence/am_brake"
ROOT="$SCRATCH/game-installs/GTR2Steam"
PREFIX="$SCRATCH/wineprefix-gtr2"
WINE="$HOME/wine/bin/wine"
D=":99"
TRACK=4Imol
VEH=SafetyCar.car
ENGINE=port
N=3
START=1
PRESS=8          # throttle keydown (session clock, s)
HOLD_GIVEN=0     # 1 when --hold was passed (coast mode otherwise forces its 12 s)
HOLD=7           # throttle hold (s)  -> release at 15, ~105-110 km/h
                 #   (the grid->T1 straight is only ~160 m — measured by batch 2 run 1's
                 #    impact at (-428.7, 426): a 170 km/h run cannot stop before T1 without
                 #    steering, so the maneuver releases just past 100 and stops at ~113 m;
                 #    100->0 braking physics is the same, the margin is 47 m)
BRAKE_AT=15.5    # brake keydown (s) — 0.5 s after release, car still >100 km/h
BRAKE_HOLD=6     # brake hold (s)
MODE=brake       # brake (100->0, T6) | coast (150->130 after release, T7/AM2 row 3)
TRACK_COAST=4Monza  # the long straight: Imola's grid->T1 is 160 m (a coast hits the wall)
COAST_GEAR=neutral   # neutral (T24) | ingear (T7) — in-gear keeps drivetrain drag
# In-gear shift taps (seconds). Default 3 taps (10.0,12.5,15.0) — safe for Porsche GT3
# which reaches gear 3 with 3 taps / gear 4 with 4; select explicitly per car and verify
# logged gear stays the same through the measurement window (pre-registered measurement constraint).
COAST_SHIFT_AT="10.0 12.5 15.0"
WCOND=""             # empty = dry; e.g. 1.0 = full wet (autotest wcond=, AO4)
WEATHER=""           # optional session weather mode (autotest weather=, 0..3)
DRYLOG=0              # log the port's actual wetness on/off the racing line
TELMHZ=20            # telemread sample rate (20 default; set 5 for same-rate paired compare per #35)

while [ $# -gt 0 ]; do
  case "$1" in
    --engine) ENGINE="$2"; shift 2;;
    --n) N="$2"; shift 2;;
    --start) START="$2"; shift 2;;
    --press) PRESS="$2"; shift 2;;
    --hold) HOLD="$2"; HOLD_GIVEN=1; shift 2;;
    --brake-at) BRAKE_AT="$2"; shift 2;;
    --brake-hold) BRAKE_HOLD="$2"; shift 2;;
    --mode) MODE="$2"; shift 2;;
    --coast-gear) COAST_GEAR="$2"; shift 2;;
    --shift-at) COAST_SHIFT_AT="$2"; shift 2;;
    --hz) TELMHZ="$2"; shift 2;;
    --veh) VEH="$2"; shift 2;;
    --track) TRACK="$2"; TRACK_COAST="$2"; shift 2;;
    --wcond) WCOND="$2"; shift 2;;
    --weather) WEATHER="$2"; shift 2;;
    --drylog) DRYLOG=1; shift;;
    *) echo "unknown arg: $1" >&2; exit 2;;
  esac
done

say() { printf '%s %s\n' "$(date +%T)" "$*"; }
[ "$ENGINE" = port ] || { echo "original mode not yet: the xdotool A/X press sequence is the next step" >&2; exit 2; }
if [ "$MODE" = coast ]; then
  TRACK="$TRACK_COAST"   # long straight for the coast band (165->145 km/h, T24)
  [ "$HOLD_GIVEN" = 1 ] || HOLD=12  # T24: release at 20 -> peak ~175 so speed is still >=165 when the
                         # throttle finishes its ~0.25 s ramp (the pre-reg top-of-window gate);
                         # --hold overrides (wet needs longer accel: grip limits it, AO4)
fi

mkdir -p "$EV/port"

for i in $(seq "$START" "$((START + N - 1))"); do
  RUN="$REPO/dist/rfpc/run/brake$i"
  OUT="$EV/port/run$i"
  rm -rf "$RUN" "$OUT"; mkdir -p "$RUN" "$OUT"
  mkdir -p "$REPO/dist/rfpc/run/cache" 2>/dev/null || true
  cp -r "$REPO/dist/rfpc/run/cache" "$RUN/" 2>/dev/null || true
  {
    echo "track=$TRACK"
    echo "veh=$VEH"
    echo "opponents=0"
    if [ -n "$WEATHER" ]; then echo "weather=$WEATHER"; fi
    if [ -n "$WCOND" ]; then echo "wcond=$WCOND"; fi
    echo "race"
    echo "drive"
    echo "rfmap"
    if [ "$DRYLOG" = 1 ]; then echo "drylog"; fi
    echo "carlog"
    echo "cmd=Accelerate@${PRESS}+${HOLD}"
    # the brake press only in brake mode (coast: release at 18, then nothing)
    if [ "$MODE" = brake ]; then echo "cmd=Brake@${BRAKE_AT}+${BRAKE_HOLD}"; fi
    # T24 (the neutral coast): auto-shift OFF before neutral, then neutral 0.5 s before the
    # release (held 1.5 s) so the coast window is gear 0 from its first sample.
    # T7 in-gear coast uses COAST_GEAR=ingear (no neutral, no auto-shift toggle).
    if [ "$MODE" = coast ] && [ "$COAST_GEAR" = neutral ]; then
      echo "cmd=#63@17.00+0.20"
      NEU_AT=$(awk -v p="$PRESS" -v h="$HOLD" 'BEGIN{printf "%.2f", p+h-0.5}')
      echo "cmd=Neutral@${NEU_AT}+1.5"
    fi
    # GT cars may not auto-upshift in the default port config; ensure gears engage.
    # Shift schedule is explicit (default 3 taps) — verify logged gear is constant through the
    # measurement window; a 4th tap can move a car into a higher gear (pre-registered measurement constraint).
    # Applied for all modes that need acceleration (brake, ingear coast, neutral coast).
    # Neutral coast still shifts to neutral at NEU_AT after accel.
    if [ "$MODE" = brake ] || [ "$MODE" = coast ]; then
      for _sat in $COAST_SHIFT_AT; do
        echo "cmd=Shift_Up@${_sat}+0.2"
      done
    fi
  } > "$RUN/autotest.txt"
  if [ "$MODE" = coast ]; then
    say "port run $i: telemread + rfpc (coast: accel ${PRESS}+${HOLD}, release at $((PRESS + HOLD)), track $TRACK${WCOND:+, wcond $WCOND})"
  else
    say "port run $i: telemread + rfpc (accel ${PRESS}+${HOLD}, brake ${BRAKE_AT}+${BRAKE_HOLD}${WCOND:+, wcond $WCOND})"
  fi
  timeout 5 xdpyinfo -display "$D" >/dev/null 2>&1 || { Xvfb "$D" -screen 0 1280x1024x24 >/dev/null 2>&1 & sleep 2; }
  CSV="$OUT/telem.csv"
  (env WINEPREFIX="$PREFIX" timeout 150 "$WINE" "$REPO/build/telemread.exe" "Z:$CSV" \
      --seconds 60 --hz "$TELMHZ" > "$OUT/telemread.stdout" 2>&1) &
  TRD=$!
  sleep 2
  (cd "$REPO/dist/rfpc" && env DISPLAY="$D" WINEPREFIX="$PREFIX" \
      timeout 150 "$WINE" rfpc.exe --root "$ROOT" --run "run/brake$i" --loglevel 2 \
      > "$OUT/stdout.txt" 2>&1) || say "WARNING run $i: rfpc rc=$?"
  wait $TRD || true
  cp "$RUN/log.txt" "$OUT/log.txt" 2>/dev/null || { say "run $i: NO LOG"; continue; }
  grep -m1 "cmd: test item" "$OUT/log.txt" | sed 's/^/  /' || true
done

say "parsing (telemetry-first, 20 Hz map, both crossings; shared csv-module parser: tools/am_brake_parse.py)"
python3 "$REPO/tools/am_brake_parse.py" "$EV/port" --n "$N" --start "$START" --engine port --mode "$MODE"
say "done: $EV/port/result.txt"
