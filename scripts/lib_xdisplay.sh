# shellcheck shell=bash
# lib_xdisplay.sh — shared X-display selection for this user's automation.
# Leftover project Xvfb displays are OURS to reap/reuse (AGENTS.md); never another session's
# display (:X0 belongs to someone else). Sourced, not executed.
#
#   D=$(open_gtr2_display)            # print a display: alive+ours, or a dead slot to start
#   D=$(open_gtr2_display ":99")      # pinned display, returned as-is
#
# The caller starts Xvfb on a dead slot (keeps process ownership in the caller's shell).
open_gtr2_display() {
  local pinned="${1:-}" n ours d=""
  if [ -n "$pinned" ]; then
    printf '%s\n' "$pinned"; return 0
  fi
  ours=$(pgrep -u "$UID" -a Xvfb 2>/dev/null | grep -oE ':[0-9]+' | sort -u)
  for n in 90 91 92 94 95 96 97 98 99; do
    if ! timeout 3 xdpyinfo -display ":$n" >/dev/null 2>&1; then d=":$n"; break; fi
    if echo "$ours" | grep -qx ":$n"; then d=":$n"; break; fi   # alive + ours -> reuse
  done
  [ -n "$d" ] || d=$(echo "$ours" | head -1)                    # all slots busy: any of ours
  [ -n "$d" ] || return 1
  printf '%s\n' "$d"
}
