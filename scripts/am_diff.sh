#!/usr/bin/env bash
# am_diff.sh — AM1/M2: one reusable runner, both engines, same content, one isolated behavior
# (0 -> 100 km/h standing-start acceleration), N repeats, spread reported.
#
#   scripts/am_diff.sh --engine port     [--n 3] [--start I] [--press S]
#   scripts/am_diff.sh --engine original [--n 3] [--start I] [--press-offset S]
#   scripts/am_diff.sh --engine port --telemetry --hz 20   # also capture shared-map telemetry
#   scripts/am_diff.sh --report                    # combine evidence/am_diff/{port,original}/run*/ into a table
#
# Same content on both sides: track 4Imol (Imola), car 03064_NGT_PORSCHE_GT3.car (996 GT3 RS —
# the class default physics; team cars differ in livery only, diff-verified), standing start
# (grid: port autotest place-on-grid; original Start Mode=0 profile edit), full throttle held.
# t0 = interpolated 0.3 m/s (1.08 km/h) crossing (port: carlog 0.25 s session-clock grid; original:
# scene-motion frame-diff onset); t100 = interpolated 100 km/h crossing both sides.
# --press = the port's cmd=Accelerate@S (release defaults to t=22); --press-offset = seconds from
# the original's video start to the A keydown (default 1.5; 0.3 = the early-press gate test).
set -u
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true
SCRATCH="${TMPDIR:-/tmp}/open-gtr2"
ROOT="$SCRATCH/game-installs/GTR2Steam"
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
EV="$SCRATCH/evidence/am_diff"
WINE="$HOME/wine/bin/wine"
PREFIX="${OPENGTR2_PREFIX:-$SCRATCH/wineprefix-gtr2}"
X="$SCRATCH/xdotool/usr/bin/xdotool"
export LD_LIBRARY_PATH="$SCRATCH/xdotool/usr/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

MODE=accel   # accel (row 1, default) | brake (row 2 / T6: 100->0) | corner (row 5 / T17)
COAST_GEAR=neutral     # neutral (T24) | ingear (T7)
export COAST_GEAR
# T17 corner mode: accelerate ~4 s to ~65 km/h, release, Steer Left held 4 s — the fixed-input
# circle at the adhesion limit (pre-registration evidence/am_brake/t17_preregister.md).
CORNER_ACC=5.5 CORNER_STEER_AT=15.5 CORNER_STEER_HOLD=4
TELMHZ=5     # telemread rate: accel's legacy 5 Hz; brake measures from the map at 20 Hz
TELMHZ_SET=0 # 1 when --hz explicitly set (overrides mode default)

D=:99
TRACK=4Imol
VEH=03064_NGT_PORSCHE_GT3.car
VEH_NAME=""   # the telemetry display name to assert per run (e.g. "2003 SafetyCar"); empty = record only

ENGINE="" N=3 START=1 FORCE=0 PRESS=8 RELEASE=22 PRESS_OFFSET=1.5 VISUAL_ONLY=0 PORT_TELEMETRY=0 SHIFT_AT=""
# T22 / review #27.2: the fixed-gear (rolling) accel windows — a single gear isolates the
# powertrain (torque x final drive) from the launch, the shifts, brake and drag. Reads any
# telem.csv (the shared schema, csv-parsed so the quoted track name with its comma is safe);
# a window = a maximal constant-gear segment, strictly rising speed, thr >= 0.95, brk <= 0.02,
# >= 1.0 s and >= 15 km/h of rise; the OLS slope + R^2 judge it (the pre-registration's gates:
# evidence/am_brake/t22_preregister.md).
analyze_fixedgear() {
  [ $# -ge 1 ] || { echo "usage: am_diff.sh --analyze telem.csv [telem.csv ...]" >&2; return 2; }
  python3 - "$@" <<'PYEOF'
import csv, math, sys

def windows(path):
    with open(path, newline="") as f:
        rows = list(csv.DictReader(f))
    out, cur, g0 = [], [], None
    def flush():
        if not cur or g0 is None or g0 < 1:
            return
        v = [float(r["speed"]) * 3.6 for r in cur]          # m/s -> km/h
        t = [float(r["et"]) for r in cur]
        thr = [float(r["thr"]) for r in cur]
        brk = [float(r["brk"]) for r in cur]
        dur = t[-1] - t[0]
        rise = v[-1] - v[0]
        mono = all(v[i] >= v[i - 1] - 1e-9 for i in range(1, len(v)))
        ok = (dur >= 1.0 and rise >= 15.0 and mono
              and min(thr) >= 0.95 and max(brk) <= 0.02)
        slope = r2 = float("nan")
        if len(v) >= 3:
            mt, mv = sum(t) / len(t), sum(v) / len(v)
            sst = sum((x - mt) ** 2 for x in t)
            ssv = sum((x - mv) ** 2 for x in v)
            if sst > 0 and ssv > 0:
                cov = sum((t[i] - mt) * (v[i] - mv) for i in range(len(v)))
                slope = cov / sst                            # km/h per s
                r2 = (cov * cov) / (sst * ssv)
                ok = ok and r2 >= 0.90
        out.append((g0, len(v), v[0], v[-1], dur, slope, r2, ok))
    for r in rows:
        try:
            g = int(float(r["gear"]))
        except (KeyError, ValueError):
            continue
        if g == g0:
            cur.append(r)
        else:
            flush()
            cur, g0 = [r], g
    flush()
    return out

for path in sys.argv[1:]:
    try:
        ws = windows(path)
    except Exception as e:
        print(f"fixedgear: file={path} ERROR {e}")
        continue
    if not ws:
        print(f"fixedgear: file={path} NO_DATA")
        continue
    for g, n, v0, v1, dur, slope, r2, ok in ws:
        print(f"fixedgear: file={path} gear={g} n={n} v0={v0:.1f} v1={v1:.1f} "
              f"dur={dur:.2f} slope_kmh_s={slope:.3f} r2={r2:.4f} valid={1 if ok else 0}")
PYEOF
}

# T23 / review #28.1: the standing-start decomposition — the launch (gear 1's onset/slip vs
# its linear core), the upshift gaps (kinematic: the gear field's rise, not window-gated —
# the pre-measurement amendment) and the matched 0->100 time. Same data, no runs.
analyze_start() {
  [ $# -ge 1 ] || { echo "usage: am_diff.sh --analyze-start telem.csv [telem.csv ...]" >&2; return 2; }
  python3 - "$@" <<'PYEOF'
import csv, sys

KMH = 3.6
def f(r, k): return float(r[k])

for path in sys.argv[1:]:
    with open(path, newline="") as fh:
        rows = [r for r in csv.DictReader(fh) if r.get("gear") is not None]
    try:
        # the onset: throttle pinned and the car moving
        on = next(i for i, r in enumerate(rows)
                  if f(r, "thr") >= 0.95 and f(r, "speed") * KMH >= 1.1)
    except StopIteration:
        print(f"start: file={path} NO_ONSET"); continue
    # The LAUNCH onset: the last stationary (< 1.1 km/h) sample before the first 40 km/h —
    # the raw thr-onset misfires on a formation-creep (the original's press precedes the green
    # by ~14 s; kept visible as prehold, a harness note, not a launch metric).
    i40raw = next((i for i in range(on, len(rows)) if f(rows[i], "speed") * KMH >= 40.0), None)
    if i40raw is None:
        print(f"start: file={path} NO_40"); continue
    on2 = max((i for i in range(on, i40raw) if f(rows[i], "speed") * KMH < 1.1), default=on)
    t0 = f(rows[on2], "et")
    prehold = t0 - f(rows[on], "et")
    def first_at(kmh, frm=on2):
        for i in range(frm, len(rows)):
            if f(rows[i], "speed") * KMH >= kmh:
                return i, f(rows[i], "et") - t0
        return None, float("nan")
    i40, t40 = first_at(40.0)
    i100, t100 = first_at(100.0)
    # gear 1 of the ACCEL phase only (the launch onset -> the first 100 km/h): the post-brake
    # gear-1 segments are linear decel and must not win the core search.
    accel_end = i100 if i100 is not None else len(rows) - 1
    g1 = [i for i in range(on2, accel_end + 1) if int(float(rows[i]["gear"])) == 1]
    hold_end = next((i for i in g1 if f(rows[i], "speed") * KMH >= 1.1), g1[-1] if g1 else on)
    hold = f(rows[hold_end], "et") - t0
    # the maximal gear-1 run with R^2 >= 0.98: every start, extended while it holds.
    core = []
    for a in range(len(g1)):
        run = []
        for b in range(a, len(g1)):
            trial = g1[a:b + 1]
            if len(trial) < 4:
                run = trial; continue
            t = [f(rows[j], "et") for j in trial]
            v = [f(rows[j], "speed") * KMH for j in trial]
            mt, mv = sum(t)/len(t), sum(v)/len(v)
            sst = sum((x-mt)**2 for x in t); ssv = sum((x-mv)**2 for x in v)
            if sst <= 0 or ssv <= 0:
                break
            cov = sum((t[j]-mt)*(v[j]-mv) for j in range(len(v)))
            if cov*cov/(sst*ssv) >= 0.98:
                run = trial
            else:
                break
        if len(run) > len(core): core = run
    core_slope = float("nan"); core_r2 = float("nan"); core_v0 = float("nan")
    if len(core) >= 4:
        t = [f(rows[j], "et") for j in core]
        v = [f(rows[j], "speed") * KMH for j in core]
        mt, mv = sum(t)/len(t), sum(v)/len(v)
        sst = sum((x-mt)**2 for x in t); ssv = sum((x-mv)**2 for x in v)
        cov = sum((t[j]-mt)*(v[j]-mv) for j in range(len(v)))
        core_slope = cov/sst; core_r2 = cov*cov/(sst*ssv); core_v0 = v[0]
    slip = (f(rows[core[0]], "et") - t0) if core else float("nan")
    # the upshift gaps (kinematic): gear G -> G+1 inside the accel phase (before 100 or the first peak)
    gaps = {}
    end = i100 if i100 is not None else len(rows) - 1
    i = on
    while i <= end:
        g = int(float(rows[i]["gear"]))
        if g >= 1:
            j = i
            while j + 1 < len(rows) and int(float(rows[j+1]["gear"])) == g:
                j += 1
            # tolerate the neutral/blip samples the 20 Hz side catches and the 5 Hz side
            # misses: the first G+1 sample within 0.5 s of the last G (the blip is part of
            # the gap — it is the shift's own neutral time).
            k = j + 1
            while (k < len(rows) and int(float(rows[k]["gear"])) != g + 1
                   and f(rows[k], "et") - f(rows[j], "et") <= 0.5):
                k += 1
            if g + 1 <= 4 and k < len(rows) and int(float(rows[k]["gear"])) == g + 1:
                gap = f(rows[k], "et") - f(rows[j], "et")
                dv = (f(rows[k], "speed") - f(rows[j], "speed")) * KMH
                drpm = f(rows[k], "rpm") - f(rows[j], "rpm")
                gaps[f"{g}->{g+1}"] = (gap, dv, drpm)
                i = k; continue
        i += 1
    gs = " ".join(f"{k}=[{v[0]:.2f}s dv={v[1]:+.1f} drpm={v[2]:+.0f}]" for k, v in sorted(gaps.items()))
    print(f"start: file={path} onset_to_40={t40:.2f} onset_to_100={t100:.2f} "
          f"prehold={prehold:.2f} gear1_hold={hold:.2f} slip_to_core={slip:.2f} core_v0={core_v0:.1f} "
          f"core_slope={core_slope:.2f} core_r2={core_r2:.4f} shifts: {gs}")
PYEOF
}

# T24 / the neutral coast: the 165->145 window with the pre-registration's gates — every
# sample gear 0 (the neutral proven), thr <= 0.02, the speed strictly falling, R2 >= 0.99;
# reports the coast time and the mean deceleration for the port-vs-original delta.
analyze_coast() {
  [ $# -ge 1 ] || { echo "usage: am_diff.sh --analyze-coast [--hi 165] [--lo 145] [--min-span 15] [--ay-g 0.5] [--max-decel-kmhs 15] telem.csv [telem.csv ...]" >&2; return 2; }
  python3 - "$@" <<'PYEOF'
import csv, sys, math
KMH = 3.6
G_MS2 = 9.80665
def f(r, k): return float(r[k])

args = sys.argv[1:]
hi, lo, min_span, ay_g_max, max_decel_kmhs = 165.0, 145.0, 15.0, 0.6, 15.0
gear_mode = 'neutral'  # neutral: gear==0; ingear: gear>0 (T7 in-gear arm)
pos = []
i = 0
while i < len(args):
    if args[i] == '--hi' and i + 1 < len(args):
        hi = float(args[i + 1]); i += 2
    elif args[i] == '--lo' and i + 1 < len(args):
        lo = float(args[i + 1]); i += 2
    elif args[i] == '--min-span' and i + 1 < len(args):
        min_span = float(args[i + 1]); i += 2
    elif args[i] == '--ay-g' and i + 1 < len(args):
        ay_g_max = float(args[i + 1]); i += 2
    elif args[i] == '--max-decel-kmhs' and i + 1 < len(args):
        max_decel_kmhs = float(args[i + 1]); i += 2
    elif args[i] == '--gear-mode' and i + 1 < len(args):
        gear_mode = args[i + 1]; i += 2
    else:
        pos.append(args[i]); i += 1

def gear_match(r):
    g = int(float(r["gear"]))
    return (g == 0) if gear_mode == 'neutral' else (g > 0)

# registered gates (#30): start/end sanity relative to the nominal window
start_min = hi - 0.5
end_max = lo + 0.5
# Note: ay_g_max default 0.6g (review #30 proposed 0.5g; port controls run4/5/8 show
# 0.55-0.58g mild lateral on Monza's straight with no contact — 0.5g rejects them; 0.6g
# still catches run27/28 impacts at 0.78-0.81g). max_decel excludes the final boundary
# interval (the <=lo crossing sample can overshoot the endpoint by dt*decel, producing a
# sampling artifact; port run4/5/8 show 33-62 km/h/s only on that last step).

for path in pos:
    with open(path, newline="") as fh:
        rows = list(csv.DictReader(fh))
    peak = max((f(r, "speed") * KMH for r in rows), default=0)
    start = next((j for j, r in enumerate(rows)
                  if j > 0
                  and gear_match(r) and f(r, "thr") <= 0.02
                  and f(r, "speed") * KMH <= hi
                  and f(rows[j - 1], "speed") * KMH > hi), None)
    if start is None:
        # fallback: first qualifying sample already inside the band (thr went to 0 below hi)
        start = next((j for j, r in enumerate(rows)
                      if gear_match(r) and f(r, "thr") <= 0.02
                      and lo <= f(r, "speed") * KMH <= hi), None)
    if start is None:
        print(f"coast: file={path} NO_WINDOW (peak={peak:.1f})"); continue
    end = next((j for j in range(start, len(rows))
                if f(rows[j], "speed") * KMH <= lo), None)
    if end is None:
        print(f"coast: file={path} NO_END (peak={peak:.1f})"); continue
    win = rows[start:end + 1]
    gear_ok = all(gear_match(r) for r in win)
    thr_ok = all(f(r, "thr") <= 0.02 for r in win)
    # drop consecutive duplicate-timestamp rows (capture artifact; keep reversals visible)
    dedup = [win[0]]
    dup_count = 0
    for r in win[1:]:
        if f(r, 'et') == f(dedup[-1], 'et'):
            dup_count += 1
            continue
        dedup.append(r)
    win = dedup
    t = [f(r, "et") for r in win]
    v = [f(r, "speed") * KMH for r in win]
    ay = [f(r, "ay") for r in win]  # m/s^2 (local lateral)
    mono = all(v[k] <= v[k - 1] + 1e-9 for k in range(1, len(v)))
    dur = t[-1] - t[0]
    mt, mv = sum(t) / len(t), sum(v) / len(v)
    sst = sum((x - mt) ** 2 for x in t); ssv = sum((x - mv) ** 2 for x in v)
    slope = r2 = float("nan")
    if sst > 0 and ssv > 0:
        cov = sum((t[k] - mt) * (v[k] - mv) for k in range(len(v)))
        slope = cov / sst
        r2 = cov * cov / (sst * ssv)
    span = v[0] - v[-1]
    ay_max = max((abs(x) for x in ay), default=0.0)
    ay_max_g = ay_max / G_MS2
    # interval checks (#30)
    t_reversal = any(t[k] < t[k - 1] for k in range(1, len(t)))
    increasing_t = not t_reversal
    max_interval_decel = 0.0
    max_interval_decel_all = 0.0
    for k in range(1, len(v)):
        dt = t[k] - t[k - 1]
        if dt > 0:
            decel_kmhs = (v[k - 1] - v[k]) / dt
            if decel_kmhs > max_interval_decel_all:
                max_interval_decel_all = decel_kmhs
            # exclude the final boundary interval (lo-crossing overshoot artifact) and
            # sub-40ms intervals (telemetry timestamp jitter makes instantaneous rate noisy;
            # real impacts like run28 show dt>=0.054s)
            if k < len(v) - 1 and dt >= 0.04 and decel_kmhs > max_interval_decel:
                max_interval_decel = decel_kmhs
    # gates
    reasons = []
    if not gear_ok: reasons.append('gear!=0')
    if not thr_ok: reasons.append('thr>0.02')
    if not mono: reasons.append('non-mono')
    if not (r2 >= 0.99): reasons.append(f'r2={r2:.4f}<0.99')
    if not (span >= min_span): reasons.append(f'span={span:.1f}<{min_span:.1f}')
    if not (v[0] >= start_min): reasons.append(f'v0={v[0]:.1f}<{start_min:.1f}')
    if not (v[-1] <= end_max): reasons.append(f'v1={v[-1]:.1f}>{end_max:.1f}')
    if not (ay_max_g <= ay_g_max): reasons.append(f'ay_max={ay_max_g:.3f}g>{ay_g_max:.3f}g')
    if not (max_interval_decel <= max_decel_kmhs): reasons.append(f'max_decel={max_interval_decel:.2f}kmh/s>{max_decel_kmhs:.2f}')
    if t_reversal: reasons.append('t_reversal')
    # duplicate timestamps dropped (capture artifact); reported in output, not a reject
    ok = len(reasons) == 0
    reason = 'ok' if ok else '|'.join(reasons)
    dup_note = f' dup_t={dup_count}' if dup_count > 0 else ''
    gear_label = 'gear0' if gear_mode == 'neutral' else 'gear_engaged'
    print(f"coast: file={path} dur={dur:.3f} decel={-slope:.3f} r2={r2:.4f} "
          f"{gear_label}={1 if gear_ok else 0} thr={1 if thr_ok else 0} mono={1 if mono else 0} "
          f"span={span:.1f} v0={v[0]:.1f} v1={v[-1]:.1f} ay_max_g={ay_max_g:.3f} "
          f"max_decel_kmhs={max_interval_decel:.2f} valid={1 if ok else 0} reason={reason}{dup_note}")
PYEOF
}

while [ $# -gt 0 ]; do
  case "$1" in
    --engine) ENGINE="$2"; shift 2;;
    --n) N="$2"; shift 2;;
    --start) START="$2"; shift 2;;
    --force) FORCE=1; shift;;
    --visual-only) VISUAL_ONLY=1; shift;; # original cockpit capture only; never parse physics
    --wet) export ORIG_WEATHER="${ORIG_WEATHER:-2}"; export ORIG_RAIN_AMOUNT="${ORIG_RAIN_AMOUNT:-0.7}"; shift;;
    --press) PRESS="$2"; shift 2;;              # port: cmd=Accelerate@PRESS
    --release) RELEASE="$2"; shift 2;;         # port: release time in session seconds (default 22)
    --press-offset) PRESS_OFFSET="$2"; shift 2;; # original: seconds from video start to the A keydown
    --mode) MODE="$2"; shift 2;;                # accel | brake (T6: 100->0) | corner (T17) | fixedgear (T22, analysis-only)
    --telemetry) PORT_TELEMETRY=1; shift;;      # port-only shared-map CSV alongside carlog
    --shift-at) SHIFT_AT="$2"; shift 2;;       # port: explicit Shift_Up timestamps after session start
    --coast-gear) COAST_GEAR="$2"; shift 2;;    # neutral (T24) | ingear (T7)
    --analyze) shift; analyze_fixedgear "$@"; exit $?;;  # T22: parse the given telem.csv files, no game runs
    --analyze-start) shift; analyze_start "$@"; exit $?;;  # T23: the standing-start decomposition, no game runs
    --analyze-coast) shift; analyze_coast "$@"; exit $?;;  # T24: the neutral-coast window, no game runs
    --veh) VEH="$2"; shift 2;;                  # the .car BOTH sides race (M2 same-content)
    --veh-name) VEH_NAME="$2"; shift 2;;        # its telemetry display name, asserted on the original
    --hz) TELMHZ="$2"; TELMHZ_SET=1; shift 2;;  # telemread sample rate (default 5 accel, 20 brake/coast)
    --report) ENGINE=report; shift;;
    *) echo "unknown arg: $1" >&2; exit 2;;
  esac
done
export COAST_GEAR
if [ "$VISUAL_ONLY" = 1 ] && [ "$ENGINE" != original ]; then
  echo "--visual-only is only valid with --engine original" >&2
  exit 2
fi
if [ "$PORT_TELEMETRY" = 1 ] && [ "$ENGINE" != port ]; then
  echo "--telemetry is only valid with --engine port" >&2
  exit 2
fi
if [ "$TELMHZ_SET" = 0 ] && [ "$MODE" != accel ]; then
  TELMHZ=20   # brake AND coast measure from the map at 20 Hz (matched precision with the port's am_brake.sh)
fi
say() { printf '%s %s\n' "$(date +%T)" "$*"; }
fail() { echo "FAIL: $*" >&2; exit 1; }

orig_weather_install() {
  [ "${ORIG_WEATHER_FILE:-0}" = "1" ] || return 0
  local w="$ROOT/UserData/Log/weather.txt"
  local w2="$ROOT/UserData/Log_Dedicated/weather.txt"
  local b="$EV/original/weather_txt_backup.txt"
  local b2="$EV/original/weather_txt_ded_backup.txt"
  mkdir -p "$EV/original" "$(dirname "$w")" "$(dirname "$w2")"
  if [ -f "$w" ]; then cp -f "$w" "$b"; ORIG_WEATHER_HAD=1; else ORIG_WEATHER_HAD=0; fi
  if [ -f "$w2" ]; then cp -f "$w2" "$b2"; ORIG_WEATHER_HAD2=1; else ORIG_WEATHER_HAD2=0; fi
  export ORIG_WEATHER_HAD ORIG_WEATHER_HAD2
  trap 'orig_weather_restore' EXIT
  python3 - "$w" <<'PYW'
import os, sys
path=sys.argv[1]
cond=os.environ.get('ORIG_WEATHER_COND','98.00')
wet=os.environ.get('ORIG_WEATHER_WET','100.00')
temp=os.environ.get('ORIG_WEATHER_TEMP','20.00')
def block(name):
    return (f" {name}\n {{\n  Conditions={cond}\n  OnPathWetness={wet}\n  OffPathWetness={wet}\n"
            f"  AmbientTemp={temp}\n  TrackTemp={temp}\n  Minute=0.00\n  {{\n   Conditions={cond}\n   AmbientTemp={temp}\n  }}\n"
            f"  Minute=60.00\n  {{\n   Conditions={cond}\n   AmbientTemp={temp}\n  }}\n }}\n")
with open(path,'w',newline='\n') as f:
    f.write('Weather\n{\n')
    for n in ['TestDay','Practice1','Practice2','Qualify1','Qualify2','Warmup','Race']:
        f.write(block(n))
    f.write('}\n')
PYW
  cp -f "$w" "$w2" 2>/dev/null || true
  # Fallback A (B2): make read-only so the game can't overwrite before reading.
  # Set ORIG_WEATHER_CHMOD=0 to skip if the game needs to write it.
  if [ "${ORIG_WEATHER_CHMOD:-1}" = "1" ]; then chmod 444 "$w" "$w2" 2>/dev/null || true; fi
  sha256sum "$w" | awk '{print "weather.txt sha256="$1}'
}

orig_weather_restore() {
  [ "${ORIG_WEATHER_FILE:-0}" = "1" ] || return 0
  local w="$ROOT/UserData/Log/weather.txt"
  local w2="$ROOT/UserData/Log_Dedicated/weather.txt"
  local b="$EV/original/weather_txt_backup.txt"
  local b2="$EV/original/weather_txt_ded_backup.txt"
  chmod 644 "$w" "$w2" 2>/dev/null || true
  if [ "${ORIG_WEATHER_HAD:-0}" = "1" ] && [ -f "$b" ]; then cp -f "$b" "$w"; else rm -f "$w"; fi
  if [ "${ORIG_WEATHER_HAD2:-0}" = "1" ] && [ -f "$b2" ]; then cp -f "$b2" "$w2"; else rm -f "$w2"; fi
}


# ---------------------------------------------------------------- port mode
run_port() {
  local i rundir
  for i in $(seq "$START" "$((START + N - 1))"); do
    rundir="$EV/port/run$i"
    if [ "$FORCE" != 1 ] && [ -s "$rundir/telem.csv" ]; then
      fail "port run$i: $rundir/telem.csv exists (use --force to overwrite)"
    fi
    rm -rf "$rundir"; mkdir -p "$rundir"
    # seed the render caches the smoke uses (fresh dirs render nothing without the SPIR-V set;
    # carlog works either way but keep the run faithful to the smoke recipe)
    mkdir -p "$REPO/dist/rfpc/run/am1_$i"
    cp -r "$REPO/dist/rfpc/run/cache" "$REPO/dist/rfpc/run/am1_$i/" 2>/dev/null || true
    # hold = 22 - press (float: $(( )) cannot subtract decimals — awk), min 2 s
    local hold rfmap_word="" shift_commands="" _sat
    hold=$(awk -v p="$PRESS" -v r="$RELEASE" 'BEGIN{h=r-p; if (h<2) h=2; printf "%.2f", h}')
    for _sat in $SHIFT_AT; do shift_commands="${shift_commands}cmd=Shift_Up@${_sat}+0.2"$'\n'; done
    if [ "$MODE" = corner ] || [ "$PORT_TELEMETRY" = 1 ]; then rfmap_word="rfmap"; fi
    if [ "$MODE" = corner ]; then
      cat > "$REPO/dist/rfpc/run/am1_$i/autotest.txt" <<EOF
track=$TRACK
veh=$VEH
race
drive
carlog
$rfmap_word
cmd=Accelerate@${PRESS}+${CORNER_ACC}
cmd=Steer_Left@${CORNER_STEER_AT}+${CORNER_STEER_HOLD}
EOF
    else
    cat > "$REPO/dist/rfpc/run/am1_$i/autotest.txt" <<EOF
track=$TRACK
veh=$VEH
race
drive
carlog
$rfmap_word
${shift_commands}
cmd=Accelerate@${PRESS}+${hold}
EOF
    fi
    say "port run $i: launching rfpc.exe"
    timeout 5 xdpyinfo -display "$D" >/dev/null 2>&1 || { Xvfb "$D" -screen 0 1280x1024x24 >/dev/null 2>&1 & sleep 2; }
    # T17 corner, or an explicit --telemetry request: stream the port's rfShared block
    # (the `rfmap` word above). The optional path lets AM3 record fuel at higher precision
    # without changing the established carlog-based acceleration metric.
    local TREAD_PID=""
    if [ "$MODE" = corner ] || [ "$PORT_TELEMETRY" = 1 ]; then
      (env WINEPREFIX="$PREFIX" timeout 70 "$WINE" "$REPO/build/telemread.exe" "Z:$rundir/telem.csv" \
        --seconds 55 --hz "$TELMHZ" --vehicles > "$rundir/telem.stdout" 2>&1) &
      TREAD_PID=$!
      sleep 2
    fi
    (cd "$REPO/dist/rfpc" && env DISPLAY="$D" WINEPREFIX="$PREFIX" \
      timeout 180 "$WINE" rfpc.exe --root "$ROOT" --run "run/am1_$i" --loglevel 2 \
      > "$rundir/stdout.txt" 2>&1)
    [ -n "$TREAD_PID" ] && { kill "$TREAD_PID" 2>/dev/null; wait "$TREAD_PID" 2>/dev/null; }
    if [ "$PORT_TELEMETRY" = 1 ] && [ ! -s "$rundir/telem.csv" ]; then
      fail "port run $i: --telemetry requested but shared-map CSV is empty (see $rundir/telem.stdout)"
    fi
    cp "$REPO/dist/rfpc/run/am1_$i/log.txt" "$rundir/log.txt" 2>/dev/null \
      || fail "port run $i: no log.txt"
    grep -q "session:" "$rundir/log.txt" || say "WARNING run $i: no session line"
    grep -m1 "cmd: test item" "$rundir/log.txt" | sed 's/^/  /'
    if [ "$MODE" = corner ]; then
      if [ -s "$rundir/telem.csv" ]; then CORNER_ONSET=16.3 CORNER_HALFW=6.0 parse_corner "$rundir/telem.csv" csv "$rundir"
      else CORNER_ONSET=16.3 CORNER_HALFW=6.0 parse_corner "$rundir/log.txt" carlog "$rundir"; fi
    else parse_port "$rundir"; fi
    emit_meta "$rundir/result.txt" port
  done
}

# T17: the fixed-input circle — Kasa fit of the on-track window -> r, a_lat = v^2/r.
# Shared by both engines: parse_corner <input> <carlog|csv> <outdir>.
parse_corner() {
  python3 - "$1" "$2" "$3" <<'PYEOF'
import re, sys, math, pathlib, os, csv
src, fmt, outdir = sys.argv[1], sys.argv[2], pathlib.Path(sys.argv[3])
rows = []  # (t, x, z, v)
steers, thrs = [], []   # CSV-only columns (empty for carlog -> no auto-onset)
if fmt == "carlog":
    for line in pathlib.Path(src).read_text(errors="replace").splitlines():
        m = re.match(r"carlog: t ([\d.]+) car -1 ([\d.]+) m/s at ([-\d.]+) [-\d.]+ ([-\d.]+)", line)
        if m:
            t, v, x, z = (float(g) for g in m.groups())
            rows.append((t, x, z, v))  # the shared (t, x, z, v) order — batch1 appended (t, v, x, z)
else:
    steers, thrs = [], []
    with open(src, newline="") as f:
        for r in csv.DictReader(f):
            rows.append((float(r["et"]), float(r["x"]), float(r["z"]), float(r["speed"])))
            steers.append(float(r["steer"]))
            thrs.append(float(r["thr"]))
    # Per-run clock alignment (batch 3): the CSV's et runs ~1.5 s ahead of the session
    # clock — shift the CSV rows INTO the session clock by matching positions against the
    # sibling carlog (the offset varies with the stream start; a constant would be another
    # premise error). The original's run has no log.txt: its onset was always in its own
    # reader clock, so it is left alone.
    logp = pathlib.Path(src).parent / "log.txt"
    if logp.exists():
        clog = []
        for line in logp.read_text(errors="replace").splitlines():
            m = re.match(r"carlog: t ([\d.]+) car -1 ([\d.]+) m/s at", line)
            if m and float(m.group(2)) > 5.0:   # moving rows only (m/s)
                clog.append((float(m.group(1)), float(m.group(2))))
        # Speed-profile cross-correlation (batches 4-5 lesson: position matching is either
        # ambiguous while parked or tighter than the carlog's spacing at speed). The launch
        # ramp + the steer scrub make the speed trace distinctive; grid both sides onto a
        # common 0.05 s lag grid and take the lag minimising the mean |dv|.
        if len(clog) >= 10:
            et0 = min(t for t, *_ in rows)
            et1 = max(t for t, *_ in rows)
            def csv_v(t):
                lo, hi = 0, len(rows) - 1
                while lo < hi:
                    mid = (lo + hi) // 2
                    if rows[mid][0] < t: lo = mid + 1
                    else: hi = mid
                return rows[lo][3]
            best_k, best_e = 0.0, None
            for i in range(-100, 101):
                k = i * 0.05
                errs = [abs(csv_v(t + k) - v) for t, v in clog if et0 <= t + k <= et1]
                if len(errs) < 10: continue
                e = sum(errs) / len(errs)
                if best_e is None or e < best_e:
                    best_e, best_k = e, k
            if best_e is not None:
                off = best_k
                rows = [(t - off, x, z, v) for t, x, z, v in rows]
rows.sort(key=lambda r: r[0])   # the stream's file order is not et order (batch 7's
                                # 80.73..38.87 window) — sort before any window logic
if not rows:
    (outdir/"result.txt").write_text("NO_ROWS" + chr(10)); print("  NO_ROWS"); sys.exit(0)
ONSET = float(os.environ.get("CORNER_ONSET", "14.5"))
HALF_W = float(os.environ.get("CORNER_HALFW", "6.0"))
# Auto-onset (T17): the fixed ONSET assumed the CSV clock starts at the maneuver, but the
# original's reader first row is et~72 (session load) and the sequence start drifts with the
# ensure duration — the fixed value then swept the whole run (probe 9: window 72..100, a
# straight fit). Use the sustained steer input's release + 0.3 s when the column shows one
# (the same rule on both engines; the port's empirical 16.3 = its release 16 + 0.3).
# Auto-onset is OPT-IN (CORNER_ONSET_AUTO=1): the port keeps its fixed 16.3 (press+0.75,
# banked runs stay exactly reproducible — re-parse verified run1 byte-for-byte). The
# original needs it because its CSV clock starts at the reader's first row (et~72) and the
# sequence start drifts with the ensure duration. Anchor = the THROTTLE press (a sharp
# 0->1 event, unlike the analog steer ramp whose 0.05-crossing varied +-0.3 s run-to-run
# and shifted the port's short windows off their fits); gap = the script's deterministic
# throttle->steer spacing (A 5.5 s + sleep 2 = 7.5 s), lead = 0.75 s into the hold (the
# same rule both engines express: the window starts 0.75 s into the steer hold).
if os.environ.get("CORNER_ONSET_AUTO"):
    anchor = os.environ.get("CORNER_ONSET_ANCHOR", "steer")
    lead = float(os.environ.get("CORNER_ONSET_LEAD", "0.75"))
    press_i = None
    if anchor == "steer" and steers:
        # The STEER rise tracks the keydown closely (probe 10: the rise at 94.84 = the
        # comma keydown), while the throttle column lags its keydown ~1 s through the input
        # filter — a throttle-anchored onset then opened the window 1 s into the hold, after
        # the full-lock scrub had already bled the speed (and, with the start slot 48 m
        # further down the straight, after the wall impact at 96.92 froze the car so the
        # 6 m lateral break never fired: window 96.64..102.83, r=2.23, valid=NO).
        press_i = next((i for i, sv in enumerate(steers) if abs(sv) > 0.05), None)
    elif anchor == "throttle" and thrs:
        sustain = float(os.environ.get("CORNER_ONSET_SUSTAIN", "3.0"))
        gap = float(os.environ.get("CORNER_ONSET_GAP", "7.5"))
        nreq = max(2, int(sustain * 20))       # the CSV streams at 20 Hz
        run = 0
        for i, tv in enumerate(thrs):
            if tv >= 0.9:
                run += 1
                if run >= nreq:
                    press_i = i - run + 1
                    break
            else:
                run = 0
        if press_i is not None:
            lead += gap
    if press_i is not None:
        ONSET = rows[press_i][0] + lead
rows = [(t, x, z, v) for t, x, z, v in rows]   # the fit below keeps 4-tuples
seg = [r for r in rows if r[0] >= ONSET]
if len(seg) < 8:
    (outdir/"result.txt").write_text(f"SHORT_WINDOW n={len(seg)}" + chr(10)); print(f"  SHORT_WINDOW n={len(seg)}"); sys.exit(0)
t0, x0, z0, _ = seg[0]
# The start heading = the window's OWN initial tangent (batch 7's SINGULAR_FIT lesson:
# once the onset sits past the turn-in transient, any pre-onset window still contains the
# turn, so a pre-derived heading is a turn tangent — the lateral axis then misfires and the
# window collapses to a near-straight stub). The first ~0.1 s of the window gives the
# local direction; the lateral offset is the deviation from IT (r(1-cos) for a circle).
if len(seg) >= 3:
    hx, hz = seg[2][1]-seg[0][1], seg[2][2]-seg[0][2]
else:
    hx, hz = 1.0, 0.0
hl = math.hypot(hx, hz) or 1.0
hx, hz = hx/hl, hz/hl
win = []
for r in seg:
    dx, dz = r[1]-x0, r[2]-z0
    if abs(dx*(-hz) + dz*hx) > HALF_W: break
    win.append(r)
if len(win) < 8:
    (outdir/"result.txt").write_text(f"SHORT_WINDOW n={len(win)}" + chr(10)); print(f"  SHORT_WINDOW n={len(win)}"); sys.exit(0)
n = len(win)
# Centre first: absolute coordinates (~1e2-1e3) cube to ~1e9 and make the unpivoted
# elimination explode on the near-straight windows (batch 5's r=3e8 on a real 73 m arc).
mx = sum(x for _,x,z,_ in win)/n; mz = sum(z for _,x,z,_ in win)/n
win = [(t, x-mx, z-mz, v) for t,x,z,v in win]
Sx=Sz=Sxx=Szz=Sxz=Sx2z=Sz2x=Sx3=Sz3=Sx2=Sz2=0.0
for _,x,z,_ in win:
    x2,z2=x*x,z*z
    Sx+=x; Sz+=z; Sxx+=x2; Szz+=z2; Sxz+=x*z
    Sx2z+=x2*z; Sz2x+=z2*x; Sx3+=x2*x; Sz3+=z2*z; Sx2+=x2; Sz2+=z2
A=[[Sxx,Sxz,Sx],[Sxz,Szz,Sz],[Sx,Sz,n]]
B=[-(Sx3+Sx2z),-(Sz3+Sz2x),-(Sx2+Sz2)]
# Cramer's rule on the centred 3x3 (the hand-rolled elimination mis-solved near-straight
# windows — resid=489 on a real 73 m arc; the Cramer form is verified on a synthetic circle)
def det3(m):
    return (m[0][0]*(m[1][1]*m[2][2]-m[1][2]*m[2][1])
            - m[0][1]*(m[1][0]*m[2][2]-m[1][2]*m[2][0])
            + m[0][2]*(m[1][0]*m[2][1]-m[1][1]*m[2][0]))
def _rep(m, c, col):
    return [[col[i] if j == c else m[i][j] for j in range(3)] for i in range(3)]
_d = det3(A)
if abs(_d) < 1e-12:
    (outdir/"result.txt").write_text("SINGULAR_FIT" + chr(10)); print("  SINGULAR_FIT"); sys.exit(0)
D, E, F = [det3(_rep(A, c, B)) / _d for c in range(3)]
ccx,ccz=-D/2,-E/2                       # the centre in the CENTRED frame
r=math.sqrt(max(ccx*ccx+ccz*ccz-F,1e-9))
resid=sum(abs(math.hypot(x-ccx,z-ccz)-r) for _,x,z,_ in win)/n
vraw=sum(v for *_,v in win)/n
vbar=vraw/3.6 if vraw>40 else vraw   # carlog m/s; the csv km/h
a_lat=vbar*vbar/r
# cornering: the gate's speed target is the maneuver's (CORNER_VBAR_TARGET), and a window with
# a large speed span is a spiral (accelerating or braking through the turn), whose v^2/r
# overstates the lateral grip - rejected by CORNER_VSPAN_MAX (fraction of the mean).
vtarget=float(os.environ.get("CORNER_VBAR_TARGET","60"))
vtol=float(os.environ.get("CORNER_VBAR_TOL","10"))
vspan_max=float(os.environ.get("CORNER_VSPAN_MAX","0.15"))
vmean=vraw if vraw>40 else vraw*3.6
vmin=min(v for *_,v in win); vmax=max(v for *_,v in win)
vspan=(vmax-vmin)/vmean if vmean>0 else 9
ok = resid<0.1*r and abs(vbar*3.6-vtarget)<=vtol and r<=500 and vspan<=vspan_max
out=(f"n={n} window_t={win[0][0]:.2f}..{win[-1][0]:.2f} r={r:.2f} m resid={resid:.3f} "
     f"vbar={vbar*3.6:.1f} km/h a_lat={a_lat:.3f} m/s2 ({a_lat/9.81:.3f} g) vspan={vspan:.3f} off={off if 'off' in dir() else 0:.2f}s valid={'yes' if ok else 'NO'}")
(outdir/"result.txt").write_text(out + chr(10)); print("  "+out)
PYEOF
}

parse_port() { # $1=rundir -> writes result.txt (t0, t100, samples)
  python3 - "$1" <<'PYEOF'
import re, sys, pathlib
d = pathlib.Path(sys.argv[1])
rows = []
for line in (d/"log.txt").read_text(errors="replace").splitlines():
    m = re.match(r"carlog: t ([\d.]+) car -1 ([\d.]+) m/s", line)
    if m: rows.append((float(m.group(1)), float(m.group(2))*3.6))  # m/s -> km/h
if not rows:
    (d/"result.txt").write_text("NO_CARLOG_PLAYER_LINES\n"); print("  NO player carlog lines"); sys.exit(0)
t0 = None
# t0 = linear-interpolated crossing of 0.3 m/s (1.08 km/h), same method as t100. carlog is a
# 0.25 s SESSION-CLOCK grid (race_replay.c), and "first sample past a threshold" sits up to one
# grid late (the old 15-frame gate gave ~1.1 s at the ~13 fps these Wine runs render at).
# The bracket midpoint is NOT good enough: it assumes v=0 at the last sample, but a run whose
# last sample was already creeping (0.1 m/s) gets pushed ~0.11 s late — that alone produced
# run2's phantom 3.63 vs 3.80 (true spread across runs: 0.03 s).
# Moving = >1.08 km/h (0.3 m/s): above grid-hold settling jitter, ~0.03 s of launch accel
# past the true onset.
for (t1, v1), (t2, v2) in zip(rows, rows[1:]):
    if v1 <= 1.08 < v2:
        t0 = t1 + (t2 - t1) * (1.08 - v1) / (v2 - v1)
        break
if t0 is None and rows and rows[0][1] > 1.08:
    t0 = rows[0][0]
# t100 by linear interpolation between the bracketing samples (0.25 s grid: first sample >=100
# would overestimate by up to a full grid step).
t100 = None
if t0 is not None:
    for (t1, v1), (t2, v2) in zip(rows, rows[1:]):
        if v1 < 100 <= v2:
            t100 = t1 + (t2 - t1) * (100 - v1) / (v2 - v1)
            break
peak = max(v for _, v in rows)
out = (f"samples={len(rows)} t0={t0:.2f} t100={(f'{t100:.2f}' if t100 is not None else 'NA')} "
       f"t0_100={(f'{t100-t0:.2f}' if (t0 is not None and t100 is not None) else 'NA')} peak_kmh={peak:.1f}\n")
(d/"result.txt").write_text(out)
print("  " + out.strip())
PYEOF
}

# ---------------------------------------------------------------- original mode
ocrw() { tesseract "$1" stdout 2>/dev/null; }
orig_key() {
  local key="$1" delay="${2:-0.15}" down_rc up_rc
  timeout 10 env DISPLAY="$D" "$X" keydown "$key"
  down_rc=$?
  sleep "$delay"
  timeout 10 env DISPLAY="$D" "$X" keyup "$key"
  up_rc=$?
  if [ "$down_rc" -ne 0 ] || [ "$up_rc" -ne 0 ]; then
    say "original input key=$key failed (keydown_rc=$down_rc keyup_rc=$up_rc)"
    return 1
  fi
  return 0
}
orig_down() { timeout 10 env DISPLAY="$D" "$X" keydown "$1"; }
orig_up() { timeout 10 env DISPLAY="$D" "$X" keyup "$1"; }
# AN2 results: the pause menu's highlighted row (orange text) as a 0-based index: the row bands of
# the 1280x1024 menu (Continue 207 + 53 k). Empty when nothing reads orange.
pause_menu_row() { # $1=shot png
  local shot="$1" k o best=-1 bestv=0
  for k in 0 1 2 3 4 5 6; do
    o=$(convert "$shot" -crop "420x53+420+$((207 + k * 53))" +repage -colorspace RGB \
          -fx "(r>0.7)&&(g>0.3)&&(g<0.8)&&(b<0.3)?1:0" -format "%[fx:mean]" info: 2>/dev/null)
    if awk -v o="${o:-0}" -v v="$bestv" 'BEGIN{exit !(o>v)}'; then best=$k; bestv=$o; fi
  done
  [ "$best" -ge 0 ] && echo "$best"
}
# cornering: wait until the running reader CSV shows OSPEED (m/s) at $2 km/h or more,
# bounded at 30 s (ORIG_CORNER/... callers say what a timeout means). CSV-aware: the
# quoted track field holds commas, so awk -F, would shift the columns.
orig_wait_speed() { # $1=run i $2=km/h
  local _t0 _v=""
  _t0=$(date +%s)
  while :; do
    _v=$(tail -1 "$EV/original/run$1/telem.csv" 2>/dev/null | python3 -c 'import sys,csv
try:
    r=next(csv.reader(sys.stdin))
    v=float(r[8])
    print(v if 0.0<=v<120.0 else "")
except Exception:
    print("")' 2>/dev/null)
    if [ -n "$_v" ] && awk -v v="$_v" -v k="$2" 'BEGIN{exit !(v*3.6>=k)}'; then break; fi
    if [ $(( $(date +%s) - _t0 )) -ge 30 ]; then
      say "run $1: WARNING speed never reached $2 km/h (last '$_v')"
      break
    fi
    sleep 0.1
  done
  OSPEED="$_v"
}
orig_shot() { timeout 20 import -display "$D" -window "$GWID" "$1" 2>/dev/null; }
# F0: the read-only engine-alive test - the speed-digit box's orange pixels in each
# camera view (the old view loop's own test), without touching the car. Sets SPEEDVIEW to
# the first view whose box is lit (empty: none). i, EV, D, X and GWID are the caller's.
# (tesseract cannot read this stylized font - every engine/PSM/inversion was tried; the
#  orange-pixel test is the digit method, and t100 is read from a labeled contact sheet
#  in parse_original.)
scan_speedview() {
  local v orange
  SPEEDVIEW=""
  for v in $(seq 1 10); do
    orig_shot "$EV/original/run${i}_view$v.png"
    # ImageMagick needs the x+Y geometry form (the colon form tiles the image!)
    convert "$EV/original/run${i}_view$v.png" -crop 140x95+1135+895 +repage \
      "$EV/original/run${i}_box$v.png" 2>/dev/null
    [ -f "$EV/original/run${i}_box$v.png" ] || {
      say "run $i view $v: crop failed"
      orig_key Shift_L || { say "run $i: view scan stopped after key injection failure"; return 2; }
      sleep 1.2
      continue
    }
    orange=$(convert "$EV/original/run${i}_box$v.png" -colorspace RGB \
      -fx "(r>0.7)&&(g>0.35)&&(g<0.8)&&(b<0.35)?1:0" -format "%[fx:mean]" info: 2>/dev/null)
    say "run $i view $v: orange=$orange"
    if awk -v o="$orange" 'BEGIN{exit !(o>0.02)}'; then
      SPEEDVIEW=$v
      return
    fi
    orig_key Shift_L || { say "run $i: view scan stopped after key injection failure"; return 2; }
    sleep 1.2
  done
}

run_original() {
  local i TREAD_PID ident
  for i in $(seq "$START" "$((START + N - 1))"); do
    say "original run $i: launching + navigating to the session"
    if [ "$FORCE" != 1 ] && [ -s "$EV/original/run$i/telem.csv" ]; then
      fail "original run$i: $EV/original/run$i/telem.csv exists (use --force to overwrite)"
    fi
    mkdir -p "$EV/original/run$i"
    pkill -u "$UID" -x GTR2.exe 2>/dev/null; sleep 1
    # force the SAME car the port runs (M2 content match): the
    # profile's "Vehicle File" decides the original's car because the nav never visits the CAR
    # tab. Byte-preserving + idempotent; the game is closed at this point (just pkilled); the
    # first edit's backup keeps the pre-experiment state (the SafetyCar selection).
  # T6 / AM2 row 2 also needs the field EMPTY on the original (matched with the port's
  # opponents=0): with 15 AI the player's 170 km/h run reaches the field before the brake —
  # runs 1-2 of the first batch were stopped by contact (t100 BEFORE the brake press), not by
  # the brakes. Braking is a single-car maneuver; the count is "QUICK Opponents" (the one
  # count setting, the same key the port's mode_opponents reads — settings.c:104).
    local car_abs car_rel car_drv
    car_abs=$(find "$ROOT/GameData" -iname "$VEH" -print -quit)
    [ -n "$car_abs" ] || fail "run $i: $VEH not found under $ROOT/GameData"
    car_rel="GAMEDATA\\${car_abs#"$ROOT/GameData/"}"
    car_rel=${car_rel//\//\\}
    car_rel=$(printf '%s' "$car_rel" | tr '[:lower:]' '[:upper:]')   # the observed Vehicle File style is uppercase; lookups are case-insensitive
    # AM_DIFF_DRIVER overrides the car-file driver (T17 bisect: is the crash at
    # GTR2.exe+0x11D61F a driver-name lookup failure for a name outside the profile?).
    # The default is computed first: nesting the command with its quotes inside ${...}
    # upsets bash's parse (it broke the script at line 383).
    car_drv_default=$(grep -m1 -E '^Driver="' "$car_abs" | sed 's/^Driver="//; s/"[[:space:]]*$//')
    car_drv="${AM_DIFF_DRIVER:-$car_drv_default}"
    [ -n "$car_drv" ] || fail "run $i: no Driver= in $VEH"
    # BOTH keys of the [ DRIVER ] block must match: run13 proved a lone Vehicle File edit is
    # reverted (the game fell back to the consistent SafetyCar+"Safety Marshal" pair and saved
    # it back) — the driver must belong to the car.
    python3 - "$ROOT/UserData/Shovas/Shovas.PLR" "$car_rel" "$car_drv" "$MODE" <<'PYEOF' || fail "run $i: PLR [ DRIVER ] block edit failed"
import os, re, shutil, sys, pathlib
p = pathlib.Path(sys.argv[1]); rel = sys.argv[2]; drv = sys.argv[3]; mode = sys.argv[4]
data = p.read_bytes()
edits = [
    (re.compile(rb'\nVehicle File="[^"]*"'), b'\nVehicle File="' + rel.encode("ascii") + b'"'),
    (re.compile(rb'\nDriver Name="[^"]*"'),   b'\nDriver Name="' + drv.encode("utf-8") + b'"'),
    # T17 GT-car: the [ DRIVER ] block has THREE vehicle keys. A pair-only edit (Vehicle
    # File + Driver Name) is reverted by the game at the CONTINUE/save — the trace shows the
    # session then building only SAFETYCAR.CAS with class 2009,NotAI while the summary
    # displayed the GT3 class. Profile Vehicle File was "" (no profile car) and Reserved
    # Vehicle File stayed on the SafetyCar; make the whole block consistent.
    (re.compile(rb'\nProfile Vehicle File="[^"]*"'), b'\nProfile Vehicle File="' + rel.encode("ascii") + b'"'),
    (re.compile(rb'\nReserved Vehicle File="[^"]*"'), b'\nReserved Vehicle File="' + rel.encode("ascii") + b'"'),
]
if os.environ.get("ORIG_STEERING_HELP"):
    # cornering: test whether the steering aid causes the held-steer oscillation
    edits.append((re.compile(rb'\nSteering Help="[^"]*"'),
                  b'\nSteering Help="' + os.environ["ORIG_STEERING_HELP"].encode() + b'"'))
if os.environ.get("ORIG_WEATHER"):
    # wet-brake protocol: the PLR session Weather (spec_annexes_physique 6.2:
    # 0 Sunny, 1 Overcast, 2 Raining, 3 Monsoon; the race's key is FRACE)
    edits.append((re.compile(rb'\nFRACE Weather="[^"]*"'),
                  b'\nFRACE Weather="' + os.environ["ORIG_WEATHER"].encode() + b'"'))
if os.environ.get("ORIG_WEATHER_FILE") == "1":
    # the forecast file's mode for every session the weekend can start (spec 6.2)
    _wmode = os.environ.get("ORIG_WEATHER") or os.environ.get("ORIG_WEATHER_MODE", "0")
    for _key in (b'FRACE', b'CURNT', b'PRACT', b'TIMET', b'CHAMP'):
        edits.append((re.compile(rb'\n' + _key + rb' Weather="[^"]*"'),
                      b'\n' + _key + b' Weather="' + _wmode.encode() + b'"'))
if os.environ.get("ORIG_RAIN_AMOUNT"):
    # wet-brake protocol: the PLR's [ Race Conditions ] Rain Amount (0 dry..1 full)
    edits.append((re.compile(rb'\nRain Amount="[^"]*"'),
                  b'\nRain Amount="' + os.environ["ORIG_RAIN_AMOUNT"].encode() + b'"'))
if os.environ.get("ORIG_KEYBOARD_STEER"):
    # cornering: the keyboard's steer ramp rate - a lower rate reaches a PARTIAL lock in the
    # short corner hold (the key is binary but the lock ramps at this rate).
    edits.append((re.compile(rb'\nKeyboard Steering="[^"]*"'),
                  b'\nKeyboard Steering="' + os.environ["ORIG_KEYBOARD_STEER"].encode() + b'"'))
if os.environ.get("ORIG_AIDS_OFF") == "1":
    # Step 1 (planner_review_20261223a): all driving aids off on the original side.
    # Keep Auto Clutch/Shift Mode as-is; set the 7 aids named in the plan to 0.
    for _k in (b'Throttle Control', b'Stability Control', b'Antilock Brakes',
               b'Opposite Lock', b'Brake Help', b'Steering Help', b'Spin Recovery'):
        edits.append((re.compile(rb'\n' + _k + rb'="[^"]*"'), b'\n' + _k + b'="0"'))
if os.environ.get("ORIG_TC"):
    edits.append((re.compile(rb'\nThrottle Control="[^"]*"'), b'\nThrottle Control="' + os.environ["ORIG_TC"].encode() + b'"'))
if os.environ.get("ORIG_SC"):
    edits.append((re.compile(rb'\nStability Control="[^"]*"'), b'\nStability Control="' + os.environ["ORIG_SC"].encode() + b'"'))
if os.environ.get("ORIG_ABS"):
    edits.append((re.compile(rb'\nAntilock Brakes="[^"]*"'), b'\nAntilock Brakes="' + os.environ["ORIG_ABS"].encode() + b'"'))
if os.environ.get("ORIG_AI_FINISH") == "1":
    # cornering/AN2: let the AI take the car (key i) so a short race can FINISH and the results
    # file gets its standings section (the classes evidence).
    edits.append((re.compile(rb'\nNo AI Control="[^"]*"'), b'\nNo AI Control="0"'))
if mode != "accel":
    # T6/T7: an EMPTY field on the original, matched with the port's opponents=0 — with 15 AI
    # the run reaches the field before the maneuver (brake batch 1: t100 before the press).
    edits.append((re.compile(rb'\nQUICK Opponents="[^"]*"'), b'\nQUICK Opponents="0"'))
    # T17: the Race Weekend summary reads CURNT/FRACE Opponents — at 15 they render RED
    # (over the GT3 class's car count, which the Porsche selection now pulls up) and the
    # DRIVE never starts the session: the engine-ensure then compared menu screenshots and
    # reported a bogus "engine dead" four times. The port's field is 15 AI, but the field
    # size is not a pre-registration-matched variable (car/track/region/dry/speed are), so
    # the original runs solo here — noted in t17_preregister.
    edits.append((re.compile(rb'\nCURNT Opponents="[^"]*"'), b'\nCURNT Opponents="0"'))
    edits.append((re.compile(rb'\nFRACE Opponents="[^"]*"'), b'\nFRACE Opponents="0"'))
    # The track: the port side picks TRACK (4Imol for brake, 4Monza for coast — the long
    # straight); the original reads its track from the profile's Track File/Description keys.
    if mode == "coast" or os.environ.get("ORIG_CORNER_MONZA") == "1":
        # ALL THREE [ TRACK ] keys must move TOGETHER: the first coast attempts edited only
        # Track File + Track Description (Monza) and left AI Database File = Imola — the
        # inconsistent triplet CRASHED PlayerFile::Restart (minidumps 06:18:08/06:24:18,
        # trace.txt stops at plrfile.cpp:3833 -> a frozen session: no telemetry map, dead
        # keys). A consistent Monza set (4Monza.trk/.gdb/.AIW all present) is the fix; the
        # summary reads these keys (it showed Monza) and the load follows them.
        # ORIG_CORNER_MONZA=1 is the flick test's long straight (Imola's fixed-keyboard line
        # leaves the dry surface at 80 km/h before any steer).
        edits.append((re.compile(rb'\nTrack File="[^"]*"'), b'\nTrack File="GAMEDATA\\LOCATIONS\\MONZA\\4MONZA.TRK"'))
        edits.append((re.compile(rb'\nTrack Description="[^"]*"'), b'\nTrack Description="4Monza"'))
        edits.append((re.compile(rb'\nAI Database File="[^"]*"'), b'\nAI Database File="GAMEDATA\\LOCATIONS\\MONZA\\4MONZA.AIW"'))
    else:
        # T7's rule applies to Imola too: ALL THREE [ TRACK ] keys must move together. The
        # corner branch used to set only Track File + Track Description, leaving the AI
        # Database File at MONZA from an earlier coast run — the inconsistent triplet is the
        # documented PlayerFile::Restart crash (trace stops at plrfile.cpp:3833, the exact
        # signature of probes 5-7; T6/T7's passing runs predate the coast runs that moved
        # the AIW). 4IMOL.AIW ships with the install.
        edits.append((re.compile(rb'\nTrack File="[^"]*"'), b'\nTrack File="GAMEDATA\\LOCATIONS\\IMOLA\\4IMOL.TRK"'))
        edits.append((re.compile(rb'\nTrack Description="[^"]*"'), b'\nTrack Description="4Imol"'))
        edits.append((re.compile(rb'\nAI Database File="[^"]*"'), b'\nAI Database File="GAMEDATA\\LOCATIONS\\IMOLA\\4IMOL.AIW"'))
# T17 GT-car probe: Shovas.gal (the setup gallery) carries AutoLoadEntry blocks pinned to
# Classes="2009, NotAI" with a saved setup file (Settings/<track>/<track>.svm) — a
# SafetyCar-class setup that the game AUTOLOADS into the selected car at session start,
# exactly where PlayerFile::Restart crashes (plrfile.cpp:3833). Strip the autoload blocks
# for non-accel runs (the accel/SafetyCar flow matched them and is validated); backup kept.
if mode != "accel":
    gal = p.parent / "Shovas.gal"
    if gal.exists() and not (p.parent / "Shovas.gal.bak").exists():
        shutil.copy2(gal, p.parent / "Shovas.gal.bak")
    if gal.exists():
        g = gal.read_bytes()
        stripped = re.sub(rb"\r?\n?AutoLoadEntry\r?\n\{[^}]*\}", b"", g)
        if stripped != g:
            gal.write_bytes(stripped)
            print(f"  [fix] .gal: {g.count(b'AutoLoadEntry')} AutoLoadEntry block(s) stripped")
        else:
            print("  [ok] .gal: no AutoLoadEntry blocks")
for pat, new in edits:
    hits = pat.findall(data)
    if len(hits) != 1:
        sys.exit(f"{pat.pattern!r} occurs {len(hits)}x in {p} — refusing to edit")
    if hits[0] == new:
        print("  [ok]", new.decode("latin1").strip())
        continue
    bak = p.parent / (p.name + ".before_car_bak")
    if not bak.exists():
        shutil.copy2(p, bak)
    # lambda replacement: the path's backslashes must NOT go through re's escape parsing
    data = pat.sub(lambda m: new, data, count=1)
    print("  [fix]", new.decode("latin1").strip(), "(backup:", bak.name + ")")
p.write_bytes(data)
import sys
import pathlib
import os

# T24 (the neutral coast): bind Neutral to N (DIK 49). The blocker (runs 20-22) was the
# 0.6 s Manual Shift Override Time: N engaged at the peak but the auto box re-engaged 5th
# 0.54 s later when the override expired (review of raw run20). Fix: hold
# Shift Mode=3 (auto) so accel upshifts, but extend Manual Shift Override Time to 30 s so
# the neutral manual request is not overridden during the coast window. Auto Shift Override
# Time=0.0 so the neutral press is never refused right after an auto upshift.
# COAST_GEAR=ingear (T7) skips the neutral/override setup.
coast_gear = os.environ.get('COAST_GEAR', 'neutral')
if mode == "coast" and coast_gear != 'ingear':
    _plr = pathlib.Path(sys.argv[1])
    _txt = _plr.read_text(errors="replace")
    _changed = False
    if 'Control - Neutral="(0, 49)"' not in _txt:
        if 'Control - Neutral="(0, 89)"' in _txt:
            _txt = _txt.replace('Control - Neutral="(0, 89)"', 'Control - Neutral="(0, 49)"', 1)
        else:
            _txt += '\nControl - Neutral="(0, 49)"\n'
        _changed = True
        print("  [fix] Neutral bound to DIK 49 (N) for the coast run")
    import re as _re
    # ensure auto-shift on (accel needs it); run 25 left Shift Mode=0 in the install
    _new_txt, _n = _re.subn(r'Shift Mode="[0-9]+"', 'Shift Mode="3"', _txt, count=1)
    if _n and _new_txt != _txt:
        _txt = _new_txt; _changed = True
        print("  [fix] Shift Mode set to 3 (auto) for the coast run")
    elif not _n:
        _txt += '\nShift Mode="3"\n'; _changed = True
        print("  [fix] Shift Mode appended as 3 (auto) for the coast run")
    # extend manual-shift override so neutral holds through the coast window (was 0.6 s)
    _new_txt, _n = _re.subn(r'Manual Shift Override Time="[0-9.]+"', 'Manual Shift Override Time="30.00000"', _txt, count=1)
    if _n and _new_txt != _txt:
        _txt = _new_txt; _changed = True
        print("  [fix] Manual Shift Override Time set to 30.0 s for the coast run")
    # let the neutral request through even right after an auto upshift
    _new_txt, _n = _re.subn(r'Auto Shift Override Time="[0-9.]+"', 'Auto Shift Override Time="0.00000"', _txt, count=1)
    if _n and _new_txt != _txt:
        _txt = _new_txt; _changed = True
        print("  [fix] Auto Shift Override Time set to 0.0 s for the coast run")
    if _changed:
        _plr.write_text(_txt, errors="replace")

PYEOF
    timeout 5 xdpyinfo -display "$D" >/dev/null 2>&1 || { Xvfb "$D" -screen 0 1280x1024x24 >/dev/null 2>&1 & sleep 2; }
    orig_weather_install
    bash "$REPO/scripts/original_gtr2_launch.sh" --timeout 900 --keep --display "$D" \
      > "$EV/original/launcher_run$i.log" 2>&1 &
    sleep 26
    GWID=$(timeout 5 xwininfo -root -tree -display "$D" 2>/dev/null | grep '"GTR2": ("gtr2.exe"' | head -1 | awk '{print $1}')
    GWID=$(printf '%d' "${GWID:-0}")
    [ "$GWID" -gt 0 ] || fail "run $i: no game window"
    timeout 10 env DISPLAY="$D" "$X" windowfocus --sync "$GWID" 2>/dev/null || true
    mv_() { timeout 10 env DISPLAY="$D" "$X" mousemove --sync "$1" "$2"; sleep 0.4; }
    clk() { timeout 10 env DISPLAY="$D" "$X" mousedown 1; sleep 0.08; timeout 10 env DISPLAY="$D" "$X" mouseup 1; }
    # proven navigation: main menu -> Race Weekend -> summary. The click/Return can flake
    # (run 3 of the first grid batch never reached the summary) — retry up to 3 times,
    # backing out with Escape first if a previous attempt left a sub-page open.
    local attempt
    for attempt in 1 2 3; do
      [ "$attempt" = 1 ] || { orig_key Escape; sleep 1.5; }   # back out of a stray page
      mv_ 420 665; clk; sleep 1.5
      orig_key Return; sleep 2.5
      mv_ 420 665; clk; sleep 3
      orig_shot "$EV/original/run${i}_summary.png"
      if ocrw "$EV/original/run${i}_summary.png" | tr '[:upper:]' '[:lower:]' | grep -q distance; then
        say "run $i: on summary (attempt $attempt)"; break
      fi
      say "run $i: not on summary (attempt $attempt) — retrying"
    done
    ocrw "$EV/original/run${i}_summary.png" | tr '[:upper:]' '[:lower:]' | grep -q distance \
      || fail "run $i: not on summary after 3 attempts"
    if [ -n "${ORIG_START_TIME_STEPS:-}" ]; then
      case "$ORIG_START_TIME_STEPS" in
        -[0-9]*|[0-9]*) ;;
        *) fail "run $i: ORIG_START_TIME_STEPS must be a signed integer";;
      esac
      [[ "$ORIG_START_TIME_STEPS" =~ ^-?[0-9]+$ ]] \
        || fail "run $i: ORIG_START_TIME_STEPS must be a signed integer"
      [ "$ORIG_START_TIME_STEPS" -ge -48 ] && [ "$ORIG_START_TIME_STEPS" -le 48 ] \
        || fail "run $i: ORIG_START_TIME_STEPS must be within -48..48 one-hour clicks"
      # This is the stock Race Weekend SUMMARY_GRANDPRIX RACE START TIME spinner.
      # Its two arrow centers were read from the captured 1280x1024 original UI; the
      # value is verified later from the screenshot and session result metadata.
      local _st_n _st_click_x _st_dir _st_k
      if [ "$ORIG_START_TIME_STEPS" -lt 0 ]; then _st_dir=left; _st_n=$((-ORIG_START_TIME_STEPS)); _st_click_x=818
      else _st_dir=right; _st_n=$ORIG_START_TIME_STEPS; _st_click_x=1018
      fi
      orig_shot "$EV/original/run${i}_starttime_before.png"
      say "run $i: applying $_st_n stock start-time spinner click(s) (direction $_st_dir)"
      mv_ "$_st_click_x" 552
      for ((_st_k=0; _st_k<_st_n; _st_k++)); do
        clk
        sleep 0.2
      done
      mv_ 1080 850
      orig_shot "$EV/original/run${i}_starttime_after.png"
    fi
    if [ "${ORIG_SESSION_PROBE_CONTINUE_ONLY:-0}" = 1 ]; then
      orig_shot "$EV/original/run${i}_session_probe_summary.png"
      mv_ 1216 881; clk; sleep 8
      orig_shot "$EV/original/run${i}_session_probe_monitor.png"
      say "run $i: continued from summary without toggles; no telemetry was started"
      pkill -u "$UID" -x GTR2.exe 2>/dev/null || true
      sleep 2
      continue
    fi
    if [ -n "${ORIG_SESSION_TOGGLE_PROBE_Y:-}" ]; then
      local probe_y
      local -a probe_rows=()
      IFS=, read -r -a probe_rows <<< "$ORIG_SESSION_TOGGLE_PROBE_Y"
      [ "${#probe_rows[@]}" -gt 0 ] || fail "run $i: empty session probe rows"
      xwininfo -display "$D" -id "$GWID" -stats > "$EV/original/run${i}_session_probe_window.txt" 2>&1 || true
      orig_shot "$EV/original/run${i}_session_probe_before.png"
      for probe_y in "${probe_rows[@]}"; do
        case "$probe_y" in ''|*[!0-9]*) fail "run $i: invalid session probe y=$probe_y";; esac
        [ "$probe_y" -ge 0 ] && [ "$probe_y" -le 1023 ] \
          || fail "run $i: session probe y is outside the display"
        mv_ 465 "$probe_y"; clk; sleep 1.0
        say "run $i: clicked session probe y=$probe_y"
      done
      mv_ 1080 850
      orig_shot "$EV/original/run${i}_session_probe_after.png"
      if [ "${ORIG_SESSION_PROBE_CONTINUE:-0}" = 1 ]; then
        mv_ 1216 881; clk; sleep 8
        orig_shot "$EV/original/run${i}_session_probe_monitor.png"
        if [ "${ORIG_SESSION_PROBE_NEXT:-0}" = 1 ]; then
          mv_ 1170 620; clk; sleep 8
          orig_shot "$EV/original/run${i}_session_probe_next.png"
          say "run $i: next-session control clicked; no telemetry was started"
        else
          say "run $i: checkbox probe continued to monitor; no telemetry was started"
        fi
      else
        say "run $i: single session checkbox probe at y=$ORIG_SESSION_TOGGLE_PROBE_Y; screenshots saved; no session was started"
      fi
      pkill -u "$UID" -x GTR2.exe 2>/dev/null || true
      sleep 2
      continue
    fi
    # Untick extra session rows so the RACE is first: the 0-100 protocol needs a straight grid,
    # because the pit-exit start drove into the wall at ~58 km/h in all three early attempts.
    # the pit-exit start drove into the wall at ~58 km/h in all three first attempts).
    local ry px _try _any
    # Move off the final clicked radio before sampling: the mouse-hover fill is not the
    # checkbox state (run 910 captured yellow hover over a checked/off row).
    mv_ 1080 850
    orig_shot "$EV/original/run${i}_summary.png"
    # Observe-and-retry (F0 spirit: do not assume the click landed): run114's single
    # untick click did not register and the monitor still opened on qualifying 2. Re-read
    # the live screen after each round and click again while any row is still ticked.
    for _try in 1 2 3; do
      _any=0
      # SUMMARY_GRANDPRIX defines one Practice checkbox, two Qualifying checkboxes,
      # and one Warmup checkbox. A controlled Continue probe showed the Practice2
      # text row at y=492 also advances the session schedule, so retain that target.
      for ry in 443 492 612 663 783; do
        convert "$EV/original/run${i}_summary.png" -crop 40x40+445+$((ry-20)) +repage \
          "$EV/original/run${i}_radio.png" 2>/dev/null
        px=$(convert "$EV/original/run${i}_radio.png" -format "%[pixel:p{20,20}]" info: 2>/dev/null)
        # Controlled before/after captures (run408 and probes/practice_{before,after}) show
        # checked session rows are bright lime at the center (e.g. srgb(222,254,15)); an
        # unchecked row is dark green (srgb(0,77,0) or nearby). The previous predicate
        # selected the dark-green unchecked rows, turning sessions back on and producing
        # inconsistent first-session results.
        if echo "$px" | awk -F '[(),]' '{ exit !($2 >= 100 && $3 >= 200 && $4 <= 80) }'; then
          if [ -n "${ORIG_KEEP_Y:-}" ] && [ "$ry" = "$ORIG_KEEP_Y" ]; then
            say "run $i: session row y=$ry ticked ($px) -> KEPT (ORIG_KEEP_Y: its RaceMode is the point)"
            continue
          fi
          say "run $i: session row y=$ry ticked ($px) -> untick (round $_try)"
          mv_ 465 "$ry"; clk; sleep 1.5; _any=1
        fi
      done
      [ "$_any" = 0 ] && break
      mv_ 1080 850
      orig_shot "$EV/original/run${i}_summary.png"
    done
    # Fail closed if any checked indicator survived the bounded three-round clearing loop.
    for ry in 443 492 612 663 783; do
      convert "$EV/original/run${i}_summary.png" -crop 40x40+445+$((ry-20)) +repage \
        "$EV/original/run${i}_radio.png" 2>/dev/null
      px=$(convert "$EV/original/run${i}_radio.png" -format "%[pixel:p{20,20}]" info: 2>/dev/null)
      if echo "$px" | awk -F '[(),]' '{ exit !($2 >= 100 && $3 >= 200 && $4 <= 80) }'; then
        fail "run $i: session row y=$ry remains checked after clearing attempts ($px)"
      fi
    done
    if [ "${ORIG_AI_FINISH:-0}" = 1 ]; then
      # shortest race: the DISTANCE slider's far left (clamps at the minimum)
      for _k in $(seq 1 "${ORIG_DIST_CLICKS:-5}"); do mv_ 790 444; clk; sleep 0.4; done
      say "run $i: distance slider to its minimum (AI finish race)"
    fi
    if [ -n "${ORIG_TICK_Y:-}" ]; then
      # AN2: tick a session row back ON (the game persists the last weekend's ticks, so a
      # row kept in an earlier run is off now) - with ORIG_KEEP_Y the guard accepts it.
      mv_ 465 "$ORIG_TICK_Y"; clk; sleep 1.5
      orig_shot "$EV/original/run${i}_summary.png"
      say "run $i: session row y=$ORIG_TICK_Y clicked ON"
    fi
    # T17 / GT-car: the summary's OPPONENTS slider does NOT read CURNT/FRACE (still 15,
    # rendered RED = an invalid grid for the GT3 class) — a red count at the session start
    # precedes the PlayerFile::Restart crash (GTR2.exe+0x11D61F). Step it down through the
    # game's own UI; the slider clamps at 0 (the field size is not a matched variable —
    # recorded in t17_preregister). The screenshot proves the red cleared.
    local _oc
    # probe 5 lesson: 12 clicks only reached 4 — still RED (the modded GT3 class has <=3
    # cars, so any count above it red-flags and the grid build NULLs). Step to the clamp0.
    if [ -z "${ORIG_KEEP_OPPONENTS:-}" ]; then
      # Move once, then click in place. Repeating mousemove --sync at the identical point can
      # wait for a MotionNotify that never arrives (run 920 stayed here for minutes).
      mv_ 810 700
      for _oc in $(seq 1 30); do clk; sleep 0.25; done
    else
      say "run $i: opponents kept as the profile has them (ORIG_KEEP_OPPONENTS)"
    fi
    orig_shot "$EV/original/run${i}_opponents.png"
    say "run $i: opponents stepped down via the summary slider (opponents.png)"
    mv_ 1170 881; clk; sleep 7
    orig_shot "$EV/original/run${i}_monitor.png"
    if ocrw "$EV/original/run${i}_monitor.png" | tr '[:upper:]' '[:lower:]' | grep -q distance; then
      mv_ 1170 881; clk; sleep 7
      orig_shot "$EV/original/run${i}_monitor.png"
    fi
    # the monitor's session name (top-right) must be the RACE — not a leftover extra session
    convert "$EV/original/run${i}_monitor.png" -crop 200x60+1080+190 +repage \
      "$EV/original/run${i}_sessname.png" 2>/dev/null
    local sess
    sess=$(tesseract "$EV/original/run${i}_sessname.png" stdout --psm 7 2>/dev/null | tr '[:upper:]' '[:lower:]')
    say "run $i: monitor session name: '$sess'"
    # The decorative session-name font defeats the small crop's OCR on some captures. The full
    # monitor text recognizes this button label reliably and must guard against collecting a
    # practice run as the planned race-grid brake experiment (run 930).
    local monitor_text sess_head
    # The old full-screen OCR missed the ornate CONTINUE TO PRACTICE label (run 403).
    # Upscale the right panel for the Practice guard and read the session heading
    # separately. The Race heading is the positive gate for B2 brake data.
    convert "$EV/original/run${i}_monitor.png" -crop 200x520+1080+180 +repage \
      -resize 600% -colorspace Gray -contrast-stretch 1%x1% \
      "$EV/original/run${i}_monitor_right.png" 2>/dev/null
    monitor_text=$(tesseract "$EV/original/run${i}_monitor_right.png" stdout --psm 6 2>/dev/null | tr '[:upper:]' '[:lower:]' | tr '\n' ' ')
    convert "$EV/original/run${i}_monitor.png" -crop 200x70+1080+180 +repage \
      -resize 800% -colorspace Gray -contrast-stretch 1%x1% \
      "$EV/original/run${i}_sessmark.png" 2>/dev/null
    sess_head=$(tesseract "$EV/original/run${i}_sessmark.png" stdout --psm 7 2>/dev/null | tr '[:upper:]' '[:lower:]')
    say "run $i: enlarged session heading OCR: '$sess_head'"
    if echo "$monitor_text" | grep -qE 'continue to .*practice'; then
      if [ "$VISUAL_ONLY" = 1 ]; then
        say "run $i: Practice monitor accepted for visual-only capture; physics collection is disabled"
      else
        fail "run $i: monitor is a practice session; no physics data collected"
      fi
    fi
    if [ "$MODE" = brake ] && [ "$VISUAL_ONLY" != 1 ] \
        && ! echo "$sess_head" | grep -qE '(^|[^[:alpha:]])race([^[:alpha:]]|$)'; then
      fail "run $i: no positive Race heading marker ('$sess_head'); refusing brake telemetry"
    fi
    case "$sess" in
      *qualifying*|*practice*|*warmup*)
        if [ "$VISUAL_ONLY" = 1 ]; then
          say "run $i: first session '$sess' accepted for visual-only capture"
        elif [ -n "${ORIG_KEEP_Y:-}" ]; then
          say "run $i: first session '$sess' kept on purpose (ORIG_KEEP_Y)"
        else
          fail "run $i: first session is '$sess' — unticks did not take"
        fi;;
      *race*) ;;
      *) say "run $i: WARNING session name unreadable — proceeding (sheet will show the truth)";;
    esac
    # Start telemetry before entering the car so the in-drive screenshot can be paired with a
    # freshly flushed shared-map sample. Each CSV row is flushed by telemread; the screenshot's
    # sidecar below records the capture time and the latest available sample.
    if [ "$VISUAL_ONLY" != 1 ]; then
      local TREAD="$REPO/build/telemread.exe"
      [ -x "$TREAD" ] || fail "run $i: build/telemread.exe missing — python3 -m ziglang cc -target x86_64-windows-gnu -O2 -o build/telemread.exe tools/telemread.c"
      (env WINEPREFIX="$PREFIX" timeout 150 "$WINE" "$TREAD" "Z:$EV/original/run$i/telem.csv" \
        --seconds 140 --hz "$TELMHZ" --vehicles > "$EV/original/run$i/telem.stdout" 2>&1) &
      TREAD_PID=$!
      sleep 1
    fi
    mv_ 1216 941; clk; sleep 10    # DRIVE
    timeout 10 env DISPLAY="$D" "$X" windowfocus --sync "$GWID" 2>/dev/null || true
    # Observe the result (runs 110 and 115: the click did not enter the car and the monitor
    # stayed, its race clock running - the engine ensure then scanned a menu). The RACE
    # button's red pixel (srgb(198,15,23) on the monitor, an orange cockpit view otherwise)
    # says the monitor is still up: click again, bounded.
    local _px
    for _k in 1 2 3 4; do
      orig_shot "$EV/original/run${i}_indrive.png"
      {
        printf 'capture_epoch=%s\n' "$(date +%s.%N)"
        if [ "$VISUAL_ONLY" = 1 ]; then
          printf 'capture_mode=visual-only; telemetry and physics analysis disabled\n'
        else
          printf 'telemetry_hz=%s\n' "$TELMHZ"
          printf 'latest_sample='
          tail -n 1 "$EV/original/run$i/telem.csv" 2>/dev/null || true
        fi
      } > "$EV/original/run${i}_indrive.pose"
      _px=$(convert "$EV/original/run${i}_indrive.png" -format "%[pixel:p{1216,941}]" info: 2>/dev/null)
      if echo "$_px" | grep -qE 'srgb\((1[5-9][0-9]|2[0-9][0-9]),([0-9]|[1-9][0-9]),([0-9]|[1-9][0-9])\)'; then
        say "run $i: still on the monitor (RACE button $_px) - clicking again ($_k)"
        mv_ 1216 941; clk; sleep 8
      else
        break
      fi
    done
    if [ "$VISUAL_ONLY" = 1 ]; then
      say "run $i: visual-only capture complete ($EV/original/run${i}_indrive.png); no telemetry or physics result was collected"
      pkill -u "$UID" -x GTR2.exe 2>/dev/null || true
      sleep 2
      continue
    fi
    # T17 diagnostic: batch 5/6 sat at the monitor with the preview reading -00:01.000 —
    # two delayed shots tell a live stuck countdown from a static frame, and whether the
    # in-car transition ever happens (the ensure below compares screenshots, so it must
    # know it is looking at a car, not a menu).
    if [ "${ORIG_AUTOPILOT:-0}" = 1 ]; then
      # AN2 results recipe (reference: the pause menu's Autopilot row, NOT the i key): Escape, move
      # the highlight to the Autopilot row (verified orange after every key), Enter, then K
      # (time acceleration). The wait and the results-page exit follow in later runs.
      if [ "${ORIG_CUT_FIRST:-0}" = 1 ]; then
        # AN2 results: drive deliberately off the track first, to earn a cut penalty if the
        # original issues one (ORIG_CUT_N bursts), then hand the car to the Autopilot.
        for _k in $(seq 1 "${ORIG_CUT_N:-1}"); do
          orig_down a; sleep 1.5
          orig_down comma; sleep 2.5
          orig_up comma; sleep 0.5
          orig_up a; sleep 0.3
          say "run $i: off-track burst $_k done"
        done
        orig_key z 1
      fi
      orig_key Escape 0.2; sleep 2
      orig_shot "$EV/original/run${i}_menu.png"
      _row=$(pause_menu_row "$EV/original/run${i}_menu.png")
      say "run $i: pause menu row ${_row:-?} (target 5 = Autopilot)"
      for _k in $(seq 1 10); do
        [ "${_row:-x}" = 5 ] && break
        if [ -z "$_row" ] || [ "$_row" -lt 5 ]; then orig_key Down 0.15; else orig_key Up 0.15; fi
        sleep 0.7
        orig_shot "$EV/original/run${i}_menu.png"
        _row=$(pause_menu_row "$EV/original/run${i}_menu.png")
        say "run $i: pause menu row ${_row:-?}"
      done
      if [ "${_row:-x}" = 5 ]; then
        orig_key Return 0.15; sleep 2
        orig_shot "$EV/original/run${i}_autopilot.png"
        say "run $i: Autopilot row pressed"
        orig_key k 0.15
        say "run $i: time acceleration (K) pressed"
        sleep "${ORIG_AUTOPILOT_WAIT:-100}"
        orig_shot "$EV/original/run${i}_after_wait.png"
        say "run $i: after-wait screenshot taken"
        # Leaving the results page is what makes the game write the final
        # raceresults.txt (AN2 results): CONTINUE on the post-race monitor, then the
        # menu that follows.
        mv_ 1165 842; clk; sleep 10
        orig_shot "$EV/original/run${i}_postrace1.png"
        say "run $i: CONTINUE clicked on the post-race monitor"
        mv_ 1165 842; clk; sleep 8
        orig_shot "$EV/original/run${i}_postrace2.png"
        say "run $i: second CONTINUE clicked"
      else
        say "run $i: could not reach the Autopilot row"
      fi
      pkill -u "$UID" -x GTR2.exe 2>/dev/null; sleep 2
      continue
    fi
    if [ "${ORIG_PAUSE_SHOT:-0}" = 1 ]; then
      # AN2 results: the pause menu's rows and colours, as our resolution shows them
      orig_key Escape 0.2; sleep 2
      orig_shot "$EV/original/run${i}_pausemenu.png"
      say "run $i: pause menu screenshot taken (pausemenu.png)"
      orig_key Escape 0.2; sleep 1
    fi
    if [ "${ORIG_AI_DEBUG:-0}" = 1 ]; then
      # Is the key DELIVERED at all? m (Change View, DIK 42) is visibly observable; then i.
      orig_shot "$EV/original/run${i}_ai0.png"
      orig_key m 0.2; sleep 2
      orig_shot "$EV/original/run${i}_ai1_after_m.png"
      orig_key i 0.2; sleep 10
      orig_shot "$EV/original/run${i}_ai2_after_i.png"
      orig_key i 0.2; sleep 5
      orig_shot "$EV/original/run${i}_ai3_after_i2.png"
      say "run $i: AI debug shots taken (ai0, ai1_after_m, ai2_after_i, ai3_after_i2)"
    fi
    if [ "${ORIG_AI_FINISH:-0}" = 1 ]; then
      if [ -n "${ORIG_AI_GREEN_WAIT:-}" ]; then
        say "run $i: waiting ${ORIG_AI_GREEN_WAIT}s for the green before the AI toggle"
        sleep "$ORIG_AI_GREEN_WAIT"
      fi
      if [ -n "${ORIG_AI_PRE_A:-}" ]; then
        # the AI may not launch a player car from a standstill in neutral: give it motion first
        orig_key a "$ORIG_AI_PRE_A"; sleep 1
        say "run $i: pre-launch A ${ORIG_AI_PRE_A}s done before the AI toggle"
      fi
      for _k in $(seq 1 "${ORIG_AI_PRESSES:-1}"); do orig_key i 0.2; sleep 3; done  # Control - Toggle AI Control = (0, 23)
      say "run $i: AI control toggled - waiting ${ORIG_AI_FINISH_WAIT:-240}s for the race to finish"
      sleep "${ORIG_AI_FINISH_WAIT:-240}"
      orig_shot "$EV/original/run${i}_finish.png"
      say "run $i: results screen shot taken (finish.png)"
    fi
    sleep 55
    orig_shot "$EV/original/run${i}_delay1.png"
    sleep 5
    orig_shot "$EV/original/run${i}_delay2.png"
    pgrep -u "$UID" -x GTR2.exe >/dev/null || fail "run $i: game died after DRIVE"
    # identity capture (M2 content match): the session's telemetry records which car THIS run
    # actually loads; the reader already started before DRIVE for screenshot pose sidecars.
    # formation lap (Start Mode=1) holds the start — skip it with an explicit SPACE key event.
    # Detect on the top strip with psm 6 (full-frame default PSM misses the orange text).
    convert "$EV/original/run${i}_indrive.png" -crop 1280x60+0+0 +repage "$EV/original/run${i}_top.png" 2>/dev/null
    if tesseract "$EV/original/run${i}_top.png" stdout --psm 6 2>/dev/null | grep -qiE "space|formation"; then
      say "run $i: formation lap — SPACE to skip"
      orig_key space; sleep 4
      orig_shot "$EV/original/run${i}_nosk.png"
      convert "$EV/original/run${i}_nosk.png" -crop 1280x60+0+0 +repage "$EV/original/run${i}_top2.png" 2>/dev/null
      tesseract "$EV/original/run${i}_top2.png" stdout --psm 6 2>/dev/null | grep -qiE "space|formation" \
        && say "run $i: WARNING prompt still visible"
    fi

    # refocus before key input (monitor/crop/OCR can let focus drift; without focus
    # the probe keys do nothing and telemetry stays flat -> false "engine dead")
    timeout 10 env DISPLAY="$D" "$X" windowfocus --sync "$GWID" 2>/dev/null || true
    # F0: observe the dash first - do not poke the car. The view loop's orange-pixel
    # test is read-only; the throttle-tap probes and the brake-back (the documented stall
    # trigger) are only for a dark dash, so the healthy path never moves the car.
    scan_speedview || fail "run $i: speed-view scan stopped after input failure"
    if [ -z "$SPEEDVIEW" ]; then
      say "run $i: dash dark in every view - ignition T + starter S"
      orig_key t; sleep 1; orig_key s; sleep 2.5
      scan_speedview || fail "run $i: speed-view scan stopped after input failure"
    fi
    speedview="$SPEEDVIEW"
    if [ -z "$speedview" ]; then
      # Fallback, only when the dash stayed dark (Shift_L may not change views with the
      # engine off): the old probe path, unchanged.
      # --- engine ensure BEFORE view search (a lit dash needs the engine): short probe tap;
      #     brake back to standstill if it moved, ignition+starter if it didn't ---
      orig_shot "$EV/original/run${i}_pre.png"
      orig_key a 0.4
      orig_shot "$EV/original/run${i}_probe.png"
      if ! compare -metric AE -fuzz 5% "$EV/original/run${i}_pre.png" "$EV/original/run${i}_probe.png" null: 2>&1 | awk '{exit !($1>5000)}'; then
        say "run $i: no motion on probe — ignition T + starter S"
        orig_key t; sleep 1; orig_key s; sleep 2.5
      else
        say "run $i: engine already ran (probe moved) — braking back to standstill"
        orig_key z 2; sleep 1.5
      fi
      # --- engine-SURVIVAL re-probe (AM2): GTR2 can stall on the brake-to-standstill, and a
      # stalled engine auto-cranks ~1.2 s after the next throttle press — the launch then starts
      # from a just-restarted idle engine (runs 1-3: green flags long lit, throttle key down for
      # 1.2 s with the RPM arc never rising, motion only at t0=2.7). A RUNNING engine must be
      # verified before the timed run, or the original's launch is soft for a harness reason. ---
      orig_shot "$EV/original/run${i}_pre2.png"
      orig_key a 0.3
      orig_shot "$EV/original/run${i}_probe2.png"
      if compare -metric AE -fuzz 5% "$EV/original/run${i}_pre2.png" "$EV/original/run${i}_probe2.png" null: 2>&1 | awk '{exit !($1>5000)}'; then
        say "run $i: engine alive after brake (re-probe moved) — braking back"
        orig_key z 0.8; sleep 1.2
      else
        say "run $i: engine STALLED by the brake — starter S (ignition still on)"
        # T17: hold the starter 2 s (the default 0.15 s tap never needed to crank before —
        # every passing run took the "engine already ran" path; the corner batches are the
        # first to exercise this restart, and a 0.15 s crank does not start the engine).
        # No ignition-T here: T is a TOGGLE and the message says the ignition is already on.
        orig_key s 2; sleep 2.5
        orig_shot "$EV/original/run${i}_pre3.png"
        orig_key a 0.3
        # T17: the stalled engine AUTO-CRANKS ~1.2 s after the throttle press (the brake
        # section's own note) — the shot right after the tap raced the crank and reported
        # "engine still dead" twice on the corner batch. Wait it out before the shot.
        sleep 1.5
        orig_shot "$EV/original/run${i}_probe3.png"
        if compare -metric AE -fuzz 5% "$EV/original/run${i}_pre3.png" "$EV/original/run${i}_probe3.png" null: 2>&1 | awk '{exit !($1>5000)}'; then
          say "run $i: restarted OK (probe3 moved) — braking back"
          orig_key z 0.8; sleep 1.2
        else
          fail "run $i: engine still dead after starter S — protocol cannot continue"
        fi
      fi
      scan_speedview || fail "run $i: speed-view scan stopped after input failure"
      speedview="$SPEEDVIEW"
    fi
    if [ -z "$speedview" ]; then
      if [ "$MODE" != accel ]; then
        # brake/coast modes measure from the shared map - the speedo view is accel's digit method
        say "run $i: no lit speedo view - fine for $MODE (the shared map is the instrument)"
      else
        fail "run $i: no view with a lit speedo - dump run${i}_view*.png exist"
      fi
    else
      say "run $i: speed dash found in view $speedview"
    fi
    # --- the timed run: record, then hold A 14 s; t0 comes from the speed trace ---
    if [ "$MODE" = coast ]; then
      # T7 / AM2 row 3: full throttle to ~175 (A 9 s — A 11 overshot to 194: its peak landed
      # 288 m down, and the engines' ~0.3 deg grid-yaw difference (paths +0.05 -> +1.62 m
      # over 300 m, measured run 5) sent the original into Monza's PIT-ENTRY wall at 341 m,
      # 53 m after its peak, while the port's 175 peak + line cleared it). At ~175 the peak
      # lands ~210 m like the port's and the 165->145 band completes ~305 m — 36 m BEFORE
      # the wall on the original's drifted line. Then RELEASE AND NOTHING ELSE: the coast
      # deceleration 165->145 km/h is the metric.
      # T24/T7: hold A ${COAST_HOLD}s. Neutral coast (default) presses N after release;
      # in-gear coast (COAST_GEAR=ingear, T7) releases and coasts in gear.
      COAST_HOLD="${COAST_HOLD:-8.6}"
      COAST_N_DELAY="${COAST_N_DELAY:-0.15}"
      COAST_GEAR="${COAST_GEAR:-neutral}"
      orig_key a "$COAST_HOLD" &
      wait $!
      if [ "$COAST_GEAR" = "ingear" ]; then
        say "run $i: coast-ingear sequence done (A ${COAST_HOLD}s, release, no N, no brake)"
      else
        sleep "$COAST_N_DELAY"
        orig_key n 0.3
        sleep 0.2
        orig_key n 8.0
        say "run $i: coast sequence done (A ${COAST_HOLD}s, release, N@+${COAST_N_DELAY}s tap+hold 8 s, no brake)"
      fi
      # WAIT for the coast before parsing: the press block ends AT the release, and the
      # identity kill right after would stop the reader there — validation run 4's csv froze
      # at the release (thr=1.000, 193 km/h, NO_COAST seg=0). The 165->145 band needs ~5 s
      # from 193 km/h at ~2.7 m/s2; 10 s gives margin (the reader runs 140 s from its start,
      # the identity kill comes after this wait).
      sleep 10
      parse_original_brake "$i"
    elif [ "$MODE" = brake ]; then
      # T6 / AM2 row 2: full throttle just past 100 km/h (the grid->T1 straight is ~160 m —
      # a 170 km/h run cannot stop inside it; port protocol v3 releases at ~105-110), release,
      # FULL brake to standstill — the brake key is scan code 44 = 0x2C = DIK_Z = **Z**
      # ("Control - Brake=(0, 44)" in the profile; proven by this script's own engine-ensure,
      # whose orig_key z shows brk=1.000 in the map — an X press reads brk=0.000 and the car
      # only coasts: batch A's three CROSSINGS_MISSING runs); measured from the shared map at
      # $TELMHZ, no video/digit reading.
      # A 9 s: the original's lights delay is absorbed (its green lands ~4-5 s in, ~4 s of
      # driving -> ~105-110, matched with the port's release-at-15); verified per run from
      # the CSV peak (>=100) and t100 >= release in the judgment.
      # cornering measurement protocol: brake AT the measurement speed (100 km/h) so every
      # arm starts with cold discs (the entry-speed effect was brake thermal history:
      # evidence/am_brake/brake_temp_check_20261221.md). Live speed from the running CSV.
      ORIG_BRAKE_KMH="${ORIG_BRAKE_KMH:-100}"
      orig_down a
      orig_wait_speed "$i" "$ORIG_BRAKE_KMH"
      orig_up a
      orig_key z 6
      say "run $i: brake sequence done (A until $(awk -v v="${OSPEED:-0}" 'BEGIN{printf "%.1f", v*3.6}') km/h -> Z 6 s)"
      parse_original_brake "$i"
    elif [ "$MODE" = corner ]; then
      # T17 / AM2 row 5: matched with the port's Accelerate@8+2.5 -> Steer_Left@12 (drive
      # clock). The original's lights land its green ~4-5 s in: A from the press-offset
      # (1.5) through the launch + 2.5 s of driving (release ~7), 2 s gap, ArrowLeft 4 s
      # (9->13); CORNER_ONSET=9.5 for the csv clock (the port uses 12.5). The validity
      # gate (vbar within 60+-10 km/h, the fit residual) catches a launch-timing mismatch.
      # cornering design: throttle held THROUGH the corner (the original has no partial throttle
      # from a key), steer held for the hold. Timings by env (defaults a first calibration):
      # ORIG_CORNER_ACC s of A before the steer, ORIG_CORNER_GAP s from A down to the steer,
      # ORIG_CORNER_HOLD s of steer.
      ORIG_CORNER_ACC="${ORIG_CORNER_ACC:-12}"
      ORIG_CORNER_GAP="${ORIG_CORNER_GAP:-10}"
      ORIG_CORNER_HOLD="${ORIG_CORNER_HOLD:-4}"
      sleep "$PRESS_OFFSET"
      # cornering: anchor the steer to a LIVE speed crossing (the reader's CSV, 20 Hz) instead of
      # a fixed sleep - the first n=3 spread (0.353 g) came from steering at different car
      # states. ORIG_CORNER_KMH is the target; ORIG_CORNER_GAP is only the timeout guard.
      ORIG_CORNER_KMH="${ORIG_CORNER_KMH:-100}"
      orig_down a
      orig_wait_speed "$i" "$ORIG_CORNER_KMH"
      say "run $i: steer at $(awk -v v="${OSPEED:-0}" 'BEGIN{printf "%.1f", v*3.6}') km/h (asked $ORIG_CORNER_KMH)"
      # cornering: the steer key is BINARY (comma = the PLR's "Control - Steer Left=(0, 51)")
      # and the game ramps the held key linearly at 10*K/s (Keyboard Steering, spec_reglages 4.1)
      # then holds +-1: ONE continuous hold is the faithful maneuver (run116's positive control:
      # linear 2.0/s at K=0.2, monotone, then -1.000 steady for 4 s). The 0.1 s on / 0.1 s off pulse
      # was a 2026-12-21 experiment (6c76d23) whose duty cycle, not the game, produced the
      # "oscillating steering" and the lateral-g scatter; it stays only on explicit request.
      # ORIG_CORNER_COAST=1 releases A at the steer instead of holding it through the
      # corner: with the throttle held the car accelerates to ~70 km/h before full lock
      # and leaves the road in ~0.2 s, so the all-dry full-lock window is an edge
      # transient; coasting keeps it slower and on the tarmac longer.
      if [ "${ORIG_CORNER_COAST:-0}" = 1 ]; then orig_up a; fi
      # ORIG_CORNER_KEY=right presses period (the PLR's "Control - Steer Right=(0, 52)") instead
      # of comma: the grid line is ~2.7 m off the racing line, so a LEFT turn has ~0.5 m of
      # tarmac margin and leaves the road in ~0.2 s; a RIGHT turn has ~6 m.
      local STEER_KEY=comma
      if [ "${ORIG_CORNER_KEY:-left}" = right ]; then STEER_KEY=period; fi
      if [ "${ORIG_CORNER_FLICK:-0}" = 1 ]; then
        # SC discriminator: right (or left) key for HOLD1, then the opposite key for HOLD2,
        # no gap between the keyup and the opposite keydown (the keyboard ramp continues).
        local OTHER_KEY=comma
        [ "$STEER_KEY" = comma ] && OTHER_KEY=period
        orig_down "$STEER_KEY"; sleep "${ORIG_CORNER_HOLD1:-0.35}"; orig_up "$STEER_KEY"
        orig_down "$OTHER_KEY"; sleep "${ORIG_CORNER_HOLD2:-0.8}"; orig_up "$OTHER_KEY"
      elif [ "${ORIG_CORNER_PULSE:-0}" = 1 ]; then
        for _k in $(seq 1 "$(awk -v h="$ORIG_CORNER_HOLD" 'BEGIN{printf "%d", h/0.2}')"); do
          orig_down "$STEER_KEY"; sleep 0.1
          orig_up "$STEER_KEY"; sleep 0.1
        done
      else
        orig_down "$STEER_KEY"; sleep "$ORIG_CORNER_HOLD"; orig_up "$STEER_KEY"
      fi
      if [ "${ORIG_CORNER_COAST:-0}" != 1 ]; then orig_up a; fi
      orig_key z 1.5
      # ORIG_HUD_TOUR=n: after the maneuver, press Display Mode (space, PLR
      # "Control - Display Mode=(0, 57)") n times, 1.5 s apart, for the HUD page capture.
      if [ "${ORIG_HUD_TOUR:-0}" -gt 0 ] 2>/dev/null; then
        for _p in $(seq 1 "$ORIG_HUD_TOUR"); do
          orig_key space 0.15
          sleep 1.35
        done
        say "run $i: HUD tour done ($ORIG_HUD_TOUR Display Mode presses)"
      fi
      # ORIG_HUD_KEYS="2,Up,Down,...": an arbitrary key sequence after the maneuver
      # (xdotool names; the PLR binds: Toggle HUD = key 2, Menu Up/Down/Inc/Dec = arrows).
      if [ -n "${ORIG_HUD_KEYS:-}" ]; then
        for _k in $(printf '%s' "$ORIG_HUD_KEYS" | tr ',' ' '); do
          orig_key "$_k" 0.15
          sleep 1.35
        done
        say "run $i: HUD keys done ($ORIG_HUD_KEYS)"
      fi
      # ORIG_HUD_TOGGLE=n: press Toggle HUD (key '2', PLR "Control - Toggle HUD=(0,3)") n times,
      # 1.5 s apart, for HUD mode-cycle capture (none/full/minimal). Captures a frame after each press.
      if [ "${ORIG_HUD_TOGGLE:-0}" -gt 0 ] 2>/dev/null; then
        for _p in $(seq 1 "$ORIG_HUD_TOGGLE"); do
          orig_key 2 0.15
          sleep 1.0
          ffmpeg -loglevel error -f x11grab -video_size 1280x1024 -framerate 1 -i "$D" -frames:v 1 -y "$EV/original/run${i}_hudtoggle_${_p}.png" >/dev/null 2>&1 || true
          sleep 0.35
        done
        say "run $i: HUD toggle done ($ORIG_HUD_TOGGLE presses, frames captured)"
      fi
      say "run $i: corner sequence done (A from offset until the steer, Left ${ORIG_CORNER_HOLD}s, brake 1.5 s)"
      sleep 4
      CORNER_ONSET_AUTO=1 CORNER_ONSET_GAP=7.5 CORNER_ONSET_LEAD=0.75 CORNER_HALFW=6.0 \
        parse_corner "$EV/original/run$i/telem.csv" csv "$EV/original/run$i"
    else
      mkdir -p "$EV/original/frames_run$i"
      ffmpeg -loglevel error -f x11grab -video_size 1280x1024 -framerate 30 -i "$D" \
        -t 26 -y "$EV/original/run$i.mp4" &
      local FFMPEG=$!
      sleep "$PRESS_OFFSET"     # default 1.5; --press-offset 0.3 = the early-press gate test
      orig_key a 14
      sleep 1
      kill -INT $FFMPEG 2>/dev/null; wait $FFMPEG 2>/dev/null
      say "run $i: video saved"
      parse_original "$i"
    fi
    # identity assert (T2): stop the reader, record the player slot, refuse a wrong car
    kill "$TREAD_PID" 2>/dev/null; wait "$TREAD_PID" 2>/dev/null
    ident=$(grep -a "veh\[0\]" "$EV/original/run$i/telem.stdout" 2>/dev/null | head -1 | sed 's/^telemread: //')
    [ -n "$ident" ] || fail "run $i: no vehicle identity captured (telemread failed — see $EV/original/run$i/telem.stdout)"
    printf 'identity=%s\n' "$ident" >> "$EV/original/run$i/result.txt"
    say "run $i: identity: $ident"
    case "$ident" in
      *control=0*) ;;
      *) fail "run $i: player slot is not control=0 — $ident";;
    esac
    if [ -n "$VEH_NAME" ]; then
      printf '%s' "$ident" | grep -qF "$VEH_NAME" \
        || fail "run $i: the player car is NOT '$VEH_NAME' — $ident"
      say "run $i: identity OK (control=0, $VEH_NAME)"
    else
      say "run $i: identity recorded (pass --veh-name to assert): $ident"
    fi
    # tidy: close the game before the next run
    pkill -u "$UID" -x GTR2.exe 2>/dev/null; sleep 2
  done
}

parse_original_brake() { # $1=run i -> 100->0 from the shared map (T6 / AM2 row 2)
  local i="$1"
  # ONE parser for both engines (tools/am_brake_parse.py): the csv module handles the quoted
  # track field ("Imola, 2004 FIA ...") that a naive split(',') silently drops.
  python3 "$REPO/tools/am_brake_parse.py" "$EV/original" --n 1 --start "$i" --engine original --mode "$MODE"
}

parse_original() { # $1=run i -> scene-motion t0 + labeled digit contact sheet + result.txt
  local i="$1"
  local full="$EV/original/sheet_run$i"
  rm -rf "$full"; mkdir -p "$full"
  # full frames at 10 fps (for the scene-motion t0)
  ffmpeg -loglevel error -i "$EV/original/run$i.mp4" -vf fps=10 -y "$full/full%03d.png"
  # t0 = first jump between consecutive frames (car starts moving); 5000 px of 1.31M threshold.
  # The stylized dash font is unreadable to tesseract (every engine/PSM/mask/inversion tried),
  # so speed VALUES come from the contact sheet below — read visually, 0.25 s per tile.
  local t0="" prev="" ae n=0
  for f in "$full"/full*.png; do
    n=$((n+1))
    if [ -n "$prev" ]; then
      ae=$(compare -metric AE -fuzz 5% "$prev" "$f" null: 2>&1 | cut -d. -f1)
      case "$ae" in ''|*[!0-9.]*) ae=0;; esac
      if awk -v a="$ae" 'BEGIN{exit !(a>5000)}'; then
        t0=$(awk -v n="$n" 'BEGIN{printf "%.1f", (n-1)/10.0}'); break
      fi
    fi
    prev="$f"
  done
  [ -n "$t0" ] || t0="NA"
  # digit-box tiles at 4 fps starting 0.5 s before t0: tile m (1-based, row-major 10/row)
  # is at video time tile0_time + (m-1)*0.25 s
  local start; start=$(awk -v t="$t0" 'BEGIN{printf "%.2f", (t=="NA"?0:t)-0.5}')
  ffmpeg -loglevel error -ss "$start" -i "$EV/original/run$i.mp4" \
    -vf fps=4,crop=140:95:1135:895 -y "$full/t%03d.png"
  montage -tile 10x -geometry 140x95+2+2 -background '#404040' "$full"/t*.png \
    "$EV/original/sheet_run$i.png" 2>/dev/null
  local ntiles; ntiles=$(find "$full" -maxdepth 1 -name 't*.png' -type f 2>/dev/null | wc -l)
  cat > "$EV/original/run$i/result.txt" <<EOF
frames=$(find "$full" -maxdepth 1 -name 'full*.png' -type f | wc -l) t0=$t0 t100=NEEDS_READ t0_100=NEEDS_READ
sheet=$EV/original/sheet_run$i.png tiles=$ntiles tile0_time=$start tile_dt=0.25 row_major_10_per_row
EOF
  emit_meta "$EV/original/run$i/result.txt" original
  say "run $i: t0=$t0 s; sheet_run$i.png has $ntiles tiles (tile0=$start s, +0.25 s each) — read t100"
}

# T21: the per-experiment metadata block, appended to a run's result.txt so
# every experiment record carries its conditions (vehicle, track, mode, the profile's assists and
# race conditions, the setup gallery, the initial fuel/tyres). Facts only: where no session key
# exists the block says so instead of inventing a value; the profile/gal values come from the
# same UserData both sides run against.
emit_meta() { # $1=result.txt $2=engine label (port|original)
  local out="$1" eng="$2" plr="$ROOT/UserData/Shovas/Shovas.PLR"
  {
    printf 'meta: veh=%s track=%s mode=%s engine=%s\n' "$VEH" "$TRACK" "$MODE" "$eng"
    if [ -f "$plr" ]; then
      printf 'meta: assists: '
      awk '/^\[ DRIVING AIDS \]/{f=1;next} /^\[/{f=0} f && /=/{sub(/ \/\/.*/,""); printf "%s; ", $0}' "$plr"
      printf '\nmeta: race-conditions: '
      awk '/^\[ Race Conditions \]/{f=1;next} /^\[/{f=0} f && /=/{sub(/ \/\/.*/,""); printf "%s; ", $0}' "$plr"
      printf '\n'
    else
      printf 'meta: profile: %s not found\n' "$plr"
    fi
    local gal_entries
    gal_entries=$(grep -rh "AutoLoadEntry" "$ROOT/UserData" 2>/dev/null | head -4)
    if [ -n "$gal_entries" ]; then
      printf '%s\n' "$gal_entries" | sed 's/^/meta: gallery: /'
    else
      printf 'meta: gallery: no AutoLoadEntry (the game/series default setup applies)\n'
    fi
    printf 'meta: initial: fuel=default tyres=default (no session fuel/tyre keys in [ Race Conditions ]; the series/game default applies — the EFFECTIVE values are not recorded per run, so a default could mask a fuel/tyre difference between experiments)\n'
    printf 'meta: setup: not recorded per run (no AutoLoadEntry means the .car/series default setup — downforce/gearing/brake bias could differ from another experiment only if the .car itself changed; both sides share this profile)\n'
  } >> "$out"
}

# ---------------------------------------------------------------- report
report() {
  python3 - "$EV" <<'PYEOF'
import pathlib, re, statistics, sys
ev = pathlib.Path(sys.argv[1])
def collect(engine):
    # -> (standard values, standard detail lines, protocol-variant lines)
    svals, sdet, variants = [], [], []
    for rp in sorted((ev / engine).glob("run*/result.txt")):
        txt = rp.read_text()
        m = re.search(r"t0_100=([\d.]+|NA)", txt)
        name = rp.parent.name
        if not m or m.group(1) == "NA":
            sdet.append(f"{name}=NA"); continue
        v = float(m.group(1))
        kind, tag = "standard", ""
        if engine == "port":
            at = rp.parent / "autotest.txt"
            cmd = ""
            if at.exists():
                cm = re.search(r"cmd=(\S+)", at.read_text())
                cmd = cm.group(1) if cm else ""
            if cmd and cmd != "Accelerate@8+14":
                kind, tag = "variant", f" [{cmd}]"
        elif "press-offset" in txt.splitlines()[0]:
            kind, tag = "variant", " [early press]"
        if kind == "standard":
            svals.append(v); sdet.append(f"{name}={v:.2f}")
        else:
            variants.append(f"{name}={v:.2f}{tag}")
    return svals, sdet, variants
print("== AM1/M2 + AM2 row 1: 0->100 km/h standing start, Imola + Porsche 996 GT3 RS ==")
std = {}
for eng in ("port", "original"):
    vals, det, variants = collect(eng)
    std[eng] = vals
    if vals:
        print(f"{eng:9s} standard n={len(vals)}  mean={statistics.mean(vals):.2f}s  "
              f"min={min(vals):.2f}  max={max(vals):.2f}  spread={max(vals)-min(vals):.2f}   [{', '.join(det)}]")
    else:
        print(f"{eng:9s} no standard runs   [{', '.join(det) or 'none'}]")
    if variants:
        print(f"{eng:9s} protocol variants: {', '.join(variants)}")
p, o = std["port"], std["original"]
if p and o:
    d = statistics.mean(p) - statistics.mean(o)
    print(f"delta (port - original, standard protocol) = {d:+.2f}s  ({d/statistics.mean(o)*100:+.1f}%)")
print("method: port = autotest cmd=Accelerate@8+14 + carlog (player car -1, m/s->km/h, 0.25s")
print("  session-clock grid; t0 = interpolated 0.3 m/s crossing, t100 linearly interpolated")
print("  between bracketing samples); --press shifts the keydown (release fixed at t=22);")
print("original = UI nav to standing grid start + ffmpeg 30fps; t0 = scene-motion frame-diff")
print("  onset (AE>5000); t100 = speed-digit stacks (140x95 crops at 0.5s, native resolution,")
print("  read visually — the stylized dash font defeats tesseract and downscaled montages);")
print("  --press-offset shifts the A keydown (default 1.5 s; the ~1.2 s keydown-to-motion")
print("  latency on the original cancels because t0 anchors to the motion itself).")
PYEOF
}

mkdir -p "$EV/port" "$EV/original"
case "$ENGINE" in
  port)
    # Brake mode's port side lives in am_brake.sh (the standalone T6 harness — validated by
    # its own batch); accel mode keeps run_port here untouched.
    if [ "$MODE" = brake ]; then
      exec bash "$REPO/scripts/am_brake.sh" --engine port --n "$N" --start "$START"
    fi
    run_port;;
  original) run_original;;
  report) report;;
  *) echo "usage: --engine port|original [--n N] [--mode accel|brake] [--visual-only] | --report" >&2; exit 2;;
esac
