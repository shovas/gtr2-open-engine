#!/bin/bash
# SPDX-License-Identifier: MPL-2.0
# Copyright (c) 2026 retromodding90 and the Open-rFactor contributors
# build.sh <src dir> <out exe> [extra flags...]: the physics harness with the standard command (and extra flags).
#   tools/simtest/build.sh game build/sim.exe
#   tools/simtest/build.sh --cc gcc game build/sim.exe
# zig cc (pip install ziglang), -ffp-contract=off as the console computes (its VFPv3 has no FMA). simmath.c (the
# simulation's mathematical functions) joins the command when the sources have it. Prints the compiler's output
# only when it fails, and exits with the compiler's status: a failed build is never reported as success.
# zig/clang 21.1.0 crashes on mbody.c (a frontend crash, not a code error): the script then retries the same
# command with the host cc (gcc), which builds it with orf_ffbcal.c + orf_ffbtune.c. --cc CMD (or SIMTEST_CC)
# picks the first compiler instead.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
CC_CMD=()
if [ -n "${SIMTEST_CC:-}" ]; then
  read -r -a CC_CMD <<< "$SIMTEST_CC"
elif command -v zig >/dev/null 2>&1; then
  CC_CMD=(zig cc)
elif command -v python3 >/dev/null 2>&1; then
  CC_CMD=(python3 -m ziglang cc)
else
  CC_CMD=(python -m ziglang cc)
fi
ARGS=()
while [ $# -gt 0 ]; do
  case "$1" in
    --cc) read -r -a CC_CMD <<< "$2"; shift 2;;
    --cc=*) read -r -a CC_CMD <<< "${1#--cc=}"; shift;;
    *) ARGS+=("$1"); shift;;
  esac
done
[ ${#ARGS[@]} -ge 2 ] || { echo "usage: $0 [--cc CMD] <src dir> <out exe> [extra flags...]" >&2; exit 2; }
SRC="${ARGS[0]}"; OUT="${ARGS[1]}"; EXTRA=("${ARGS[@]:2}")
MATH=()
[ -f "$SRC/simmath.c" ] && MATH+=("$SRC/simmath.c")
# simmath_trig.c (the trigonometry, from simmath.c) joins it when the sources have it.
[ -f "$SRC/simmath_trig.c" ] && MATH+=("$SRC/simmath_trig.c")

# deform.c (the dents of the bodies and of their collision hulls) joins it when the sources have it.
[ -f "$SRC/deform.c" ] && MATH+=("$SRC/deform.c")
# port.c (the port's choices the physics reads: ~Hub Damage) joins it when the physics reads it; the harness runs the
# PC's column (sim.c's plat_id), HUB=0 the game's rule.
grep -q '"port.h"' "$SRC/physics.c" && MATH+=("$SRC/port.c")
# water.c (~Standing Water's map, which the physics reads under the wheels; none in the harness: no track) joins it when
# the sources have it.
[ -f "$SRC/water.c" ] && MATH+=("$SRC/water.c")
# ffbmodel.c (the force feedback's pure functions: the ffb mode's curves) joins it when the sources have it.
[ -f "$SRC/ffbmodel.c" ] && MATH+=("$SRC/ffbmodel.c")
# padsteer.c (the pad's steering column: the padsteer mode) joins it when the sources have it.
[ -f "$SRC/padsteer.c" ] && MATH+=("$SRC/padsteer.c")
# steerfile.c (the power steering's boost, the steering files' text) joins it when the sources have it.
[ -f "$SRC/steerfile.c" ] && MATH+=("$SRC/steerfile.c")
# upfile.c (the upgrade file as the game reads it) joins it when the sources have it.
[ -f "$SRC/upfile.c" ] && MATH+=("$SRC/upfile.c")
# The multibody's written-out solver and vector form (mbody_unrolled.c, mbody_vector.c) join it when the sources have
# them (before, they were in mbody.c).
[ -f "$SRC/mbody_unrolled.c" ] && MATH+=("$SRC/mbody_unrolled.c")
[ -f "$SRC/mbody_vector.c" ] && MATH+=("$SRC/mbody_vector.c")
# The physics' other files (physics.c split by system: physics_*.c, physics_harness.c the harness's own) join it when
# the sources have them.
PHYS=()
for f in "$SRC"/physics_*.c; do [ -f "$f" ] && PHYS+=("$f"); done
# The garage's other files (garage.c split by system: garage_*.c) join it when the sources have them.
GARAGE=()
for f in "$SRC"/garage_*.c; do [ -f "$f" ] && GARAGE+=("$f"); done

# The wheel's calibration (platforms/pc/shared/orf_ffbcal.c: the wheels on the desk of the ffbloop and ffbcal modes)
# joins it when the repository has it.
[ -f "$SRC/../platforms/pc/shared/orf_ffbcal.c" ] && MATH+=("$SRC/../platforms/pc/shared/orf_ffbcal.c" "$SRC/../platforms/pc/shared/orf_ffbtune.c")

compile() {
  "${CC_CMD[@]}" -O1 -Wall -ffp-contract=off -DPHYS_HARNESS "${EXTRA[@]}" -I"$SRC" -I"$SRC/../platforms/pc/shared" \
    "$HERE/sim.c" "$SRC/physics.c" "${PHYS[@]}" "$SRC/mbody.c" "$SRC/weather.c" "$SRC/garage.c" "${GARAGE[@]}" \
    "$SRC/common.c" "$SRC/vehrefs.c" "${MATH[@]}" -o "$OUT" -lm
}

LOG=$(mktemp)
compile >"$LOG" 2>&1
rc=$?
if [ $rc -ne 0 ] && grep -qiE "frontend command failed with exit code 139|segmentation fault" "$LOG" && grep -qi "mbody" "$LOG"; then
  echo "build.sh: the ${CC_CMD[*]} frontend crashed on mbody.c; retrying with the host cc (gcc builds it)" >&2
  CC_CMD=("${HOST_CC:-cc}")
  echo "build.sh: ${CC_CMD[*]} -O1 -Wall -ffp-contract=off -DPHYS_HARNESS ${EXTRA[*]} -I$SRC -I$SRC/../platforms/pc/shared ... -o $OUT" >&2
  compile >"$LOG" 2>&1
  rc=$?
fi
if [ $rc -ne 0 ]; then
  cat "$LOG" >&2
  echo "build.sh: FAILED (exit $rc)" >&2
fi
rm -f "$LOG"
exit $rc

