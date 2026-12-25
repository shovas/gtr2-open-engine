#!/usr/bin/env bash
# Hold the shared runtime lock for exactly the lifetime of a foreground runtime command.
# Persistent game launchers should use their wait-for-exit option (e.g. original_gtr2_launch.sh
# --keep --wait-exit) so the command does not detach while the game still owns the display.
set -u

usage() {
  echo "usage: $0 OWNER PURPOSE -- COMMAND [ARG ...]" >&2
  exit 2
}

[ "$#" -ge 4 ] || usage
OWNER="$1"
PURPOSE="$2"
shift 2
[ "$1" = "--" ] || usage
shift
[ "$#" -gt 0 ] || usage

LOCK="docs/locks/runtime.lock"
mkdir -p "$(dirname "$LOCK")"
if [ -e "$LOCK" ]; then
  echo "runtime lock held:" >&2
  cat "$LOCK" >&2
  exit 2
fi

PID=$$
if ! (set -o noclobber; printf 'owner=%s\npid=%s\npurpose=%s\nacquired=%s\n' \
  "$OWNER" "$PID" "$PURPOSE" "$(date '+%Y-%m-%d %H:%M:%S %z')" > "$LOCK") 2>/dev/null; then
  echo "could not acquire runtime lock (another runner won the race)" >&2
  exit 2
fi

# shellcheck disable=SC2317 # Called by the EXIT trap.
cleanup() {
  if [ -f "$LOCK" ] && grep -Fxq "pid=$PID" "$LOCK" && grep -Fxq "owner=$OWNER" "$LOCK"; then
    rm -f "$LOCK"
    rmdir "$(dirname "$LOCK")" 2>/dev/null || true
  fi
}
trap 'cleanup' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

printf 'runtime lock acquired: owner=%s pid=%s purpose=%s\n' "$OWNER" "$PID" "$PURPOSE"
"$@"
RC=$?
printf 'runtime command exited: owner=%s pid=%s rc=%s\n' "$OWNER" "$PID" "$RC"
exit "$RC"
