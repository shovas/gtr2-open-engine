#!/usr/bin/env bash
# AM2 Row 2 (unit T6): braking 100->0 km/h, matched both sides.
#
#   scripts/am_brake.sh --engine port [--n 3] [--start I]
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
HOLD=10          # throttle hold (s)  -> release at 18, ~140 km/h
BRAKE_AT=20      # brake keydown (s)
BRAKE_HOLD=6     # brake hold (s)

while [ $# -gt 0 ]; do
  case "$1" in
    --engine) ENGINE="$2"; shift 2;;
    --n) N="$2"; shift 2;;
    --start) START="$2"; shift 2;;
    --press) PRESS="$2"; shift 2;;
    --hold) HOLD="$2"; shift 2;;
    --brake-at) BRAKE_AT="$2"; shift 2;;
    --brake-hold) BRAKE_HOLD="$2"; shift 2;;
    *) echo "unknown arg: $1" >&2; exit 2;;
  esac
done

say() { printf '%s %s\n' "$(date +%T)" "$*"; }
[ "$ENGINE" = port ] || { echo "original mode not yet: the xdotool A/X press sequence is the next step" >&2; exit 2; }

mkdir -p "$EV/port"
X="$SCRATCH/xdotool/usr/bin/xdotool"

for i in $(seq "$START" "$((START + N - 1))"); do
  RUN="$REPO/dist/rfpc/run/brake$i"
  OUT="$EV/port/run$i"
  rm -rf "$RUN" "$OUT"; mkdir -p "$RUN" "$OUT"
  mkdir -p "$REPO/dist/rfpc/run/cache" 2>/dev/null || true
  cp -r "$REPO/dist/rfpc/run/cache" "$RUN/" 2>/dev/null || true
  cat > "$RUN/autotest.txt" <<EOF
track=$TRACK
veh=$VEH
race
drive
rfmap
carlog
cmd=Accelerate@${PRESS}+${HOLD}
cmd=Brake@${BRAKE_AT}+${BRAKE_HOLD}
EOF
  say "port run $i: telemread + rfpc (accel ${PRESS}+${HOLD}, brake ${BRAKE_AT}+${BRAKE_HOLD})"
  timeout 5 xdpyinfo -display "$D" >/dev/null 2>&1 || { Xvfb "$D" -screen 0 1280x1024x24 >/dev/null 2>&1 & sleep 2; }
  CSV="$OUT/telem.csv"
  (env WINEPREFIX="$PREFIX" timeout 150 "$WINE" "$REPO/build/telemread.exe" "Z:$CSV" \
      --seconds 60 --hz 20 > "$OUT/telemread.stdout" 2>&1) &
  TRD=$!
  sleep 2
  (cd "$REPO/dist/rfpc" && env DISPLAY="$D" WINEPREFIX="$PREFIX" \
      timeout 150 "$WINE" rfpc.exe --root "$ROOT" --run "run/brake$i" --loglevel 2 \
      > "$OUT/stdout.txt" 2>&1) || say "WARNING run $i: rfpc rc=$?"
  wait $TRD || true
  cp "$RUN/log.txt" "$OUT/log.txt" 2>/dev/null || { say "run $i: NO LOG"; continue; }
  grep -m1 "cmd: test item" "$OUT/log.txt" | sed 's/^/  /' || true
done

say "parsing (telemetry-first, 20 Hz map, both crossings interpolated)"
python3 - "$EV/port" "$N" "$START" <<'PYEOF'
import sys, pathlib, statistics
ev, n, start = pathlib.Path(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3])
vals, rows = [], []
for i in range(start, start + n):
    d = ev / f"run{i}"
    csv = d / "telem.csv"
    if not csv.is_file():
        print(f"run{i}: NO CSV"); continue
    speed = []
    with open(csv, newline="") as fh:
        hdr = fh.readline().rstrip("\n").split(",")
        try:
            si, ei = hdr.index("speed"), hdr.index("et")
        except ValueError:
            print(f"run{i}: columns {hdr}"); continue
        for line in fh:
            p = line.rstrip("\n").split(",")
            if len(p) == len(hdr):
                speed.append((float(p[ei]), float(p[si])))
    if len(speed) < 10:
        print(f"run{i}: only {len(speed)} samples"); continue
    # peak (end of the throttle phase) then the downward crossings
    pk = max(speed, key=lambda r: r[1])
    down = [r for r in speed if r[0] >= pk[0] and r[1] <= pk[1]]
    def cross(v):
        for (t1, s1), (t2, s2) in zip(down, down[1:]):
            if s1 >= v > s2:
                return t1 + (t2 - t1) * (s1 - v) / (s1 - s2)
        return None
    t100, t0 = cross(27.778), cross(0.3)
    if t100 is None or t0 is None:
        print(f"run{i}: crossings missing (peak {pk[1]*3.6:.1f} km/h at t={pk[0]:.2f})"); continue
    dt = t0 - t100
    vals.append(dt)
    rows.append(f"run{i}: peak {pk[1]*3.6:.1f} km/h @ t={pk[0]:.2f}s, t100={t100:.3f} t0={t0:.3f} -> 100->0 = {dt:.3f} s ({len(speed)} samples @20Hz)")
    print(rows[-1])
if vals:
    m = statistics.mean(vals)
    sp = max(vals) - min(vals)
    out = f"port 100->0: n={len(vals)} mean={m:.3f} s spread={sp:.3f} s values={[round(v,3) for v in vals]}"
    print(out)
    (ev / "result.txt").write_text("\n".join(rows) + "\n" + out + "\n")
else:
    print("NO VALID RUNS"); sys.exit(1)
PYEOF
say "done: $EV/port/result.txt"
