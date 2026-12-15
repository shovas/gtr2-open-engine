#!/usr/bin/env sh
# SPDX-License-Identifier: MPL-2.0
#
# lib_scratch.sh - the one place that decides where open-gtr2 tooling writes.
# Sourced by scripts/*.sh (both bash and sh ones - keep it POSIX). Not shipped in the
# release zip: scripts/ is repository tooling, the package only carries the game.
#
# Both locations derive from the standard TMPDIR, empty or unset -> /tmp (the
# ${VAR:-default} form covers both cases):
#
#   1. Ephemeral, one run only:   open_gtr2_tmpdir <name>
#        -> mktemp -d "${TMPDIR:-/tmp}/<name>.XXXXXX"
#        Random, mode 0700, created atomically - the standard for temp dirs, and the
#        reason a fixed /tmp name is not used: on this shared host /tmp/opencode already
#        belongs to another account (2026-12-15), and a predictable path in a
#        world-writable directory is a symlink-attack target.
#
#   2. State, found again next run:  open_gtr2_scratch
#        -> ${OPENGTR2_SCRATCH:-${TMPDIR:-/tmp}/open-gtr2}
#        Writable game installs, evidence, wine prefixes, kept build inputs. This CANNOT
#        be mktemp: the name must be stable for the next run and for the citations in
#        docs/ and knowledge/. It is created once with mode 0700 and re-validated on
#        every use - a path that is a symlink, is not a directory, or is owned by
#        another uid is a hard error, never a silent fallback.
#
# Usage:  . "$(dirname "${BASH_SOURCE[0]}")/lib_scratch.sh"      # bash
#         . "$(dirname "$0")/lib_scratch.sh"                     # sh
#         SCRATCH="$(open_gtr2_scratch)" || exit 1
#
# TMPDIR is a SHARED, HARD-CAPPED filesystem (other accounts write to it here), so:
#   * every temporary FILE or DIRECTORY gets a secure random name from mktemp - only the
#     state root is fixed, and only because it is 0700 and owner-validated;
#   * monitor the space - scripts/check_limits.sh reports the mount and the state root
#     against the 32/64 GiB policy;
#   * clean your own stale files as you go - open_gtr2_gc;
#   * start a big write only when open_gtr2_check_free says it fits, and treat ENOSPC as a
#     normal recoverable condition (stop, clean, resume), never as a reason to leave a
#     half-written tree behind.

# open_gtr2_usage [dir] - one line of scratch-filesystem usage (monitoring).
# Never fails: an unreadable df is reported and treated as "unknown", not as an error.
open_gtr2_usage() {
  _og2_dir="${1:-${TMPDIR:-/tmp}}"
  _og2_df=$(df -Pk "$_og2_dir" 2>/dev/null | awk 'NR==2 {print $2"|"$3"|"$4"|"$5"|"$6}')
  if [ -z "$_og2_df" ]; then
    printf 'scratch fs %s: usage unknown (df failed)\n' "$_og2_dir" >&2
    return 0
  fi
  _og2_oldifs=$IFS; IFS='|'
  # shellcheck disable=SC2086
  set -- $_og2_df
  IFS=$_og2_oldifs
  # $1 total KiB  $2 used KiB  $3 available KiB  $4 capacity  $5 mount
  printf 'scratch fs %s: %s used, %s free of %s (%s used)\n' "$5" "$4" \
    "$(awk -v k="$3" 'BEGIN{printf "%.1f GiB", k/1048576}')" \
    "$(awk -v k="$1" 'BEGIN{printf "%.1f GiB", k/1048576}')" \
    "$(awk -v k="$2" 'BEGIN{printf "%.1f GiB", k/1048576}')"
}

# open_gtr2_check_free <bytes> [label] - refuse to START work that will not fit.
# Two conditions, both about the filesystem we share with the other accounts:
#   * free < need + OG2_MIN_FREE (default 512 MiB) - finishing would leave no headroom
#   * the mount is >= OG2_FULL_PCT (default 90) full - do not add GiBs to a nearly full
#     shared filesystem even if our own slice would technically fit
# Prints an actionable message and returns 1. When df cannot be read it warns and returns
# 0: blocking on a missing tool would be worse than an honest ENOSPC later.
open_gtr2_check_free() {
  _og2_need="$1"
  _og2_what="${2:-this step}"
  _og2_minfree="${OG2_MIN_FREE:-536870912}"
  _og2_pctmax="${OG2_FULL_PCT:-90}"
  _og2_dir="${TMPDIR:-/tmp}"
  _og2_df=$(df -Pk "$_og2_dir" 2>/dev/null | awk 'NR==2 {print $2"|"$3"|"$4"|"$5"|"$6}')
  if [ -z "$_og2_df" ]; then
    printf 'lib_scratch: warning: free space for %s is unreadable (df failed); %s proceeds unverified\n' \
      "$_og2_dir" "$_og2_what" >&2
    return 0
  fi
  _og2_oldifs=$IFS; IFS='|'
  # shellcheck disable=SC2086
  set -- $_og2_df
  IFS=$_og2_oldifs
  _og2_total_k="$1"; _og2_used_k="$2"; _og2_avail_k="$3"; _og2_cap="$4"; _og2_mnt="$5"

  _og2_avail_b=$((_og2_avail_k * 1024))
  _og2_want=$((_og2_need + _og2_minfree))
  if [ "$_og2_avail_b" -lt "$_og2_want" ]; then
    printf 'lib_scratch: not enough space in %s for %s:\n' "$_og2_mnt" "$_og2_what" >&2
    printf '  need %s + %s floor = %s, but only %s free (%s of %s used)\n' \
      "$(awk -v b="$_og2_need" 'BEGIN{printf "%.1f GiB", b/1073741824}')" \
      "$(awk -v b="$_og2_minfree" 'BEGIN{printf "%.1f GiB", b/1073741824}')" \
      "$(awk -v b="$_og2_want" 'BEGIN{printf "%.1f GiB", b/1073741824}')" \
      "$(awk -v b="$_og2_avail_b" 'BEGIN{printf "%.1f GiB", b/1073741824}')" \
      "$_og2_cap" "$(awk -v k="$_og2_total_k" 'BEGIN{printf "%.1f GiB", k/1048576}')" >&2
    printf '  clean your own stale files first (open_gtr2_gc), then retry - this is recoverable, not fatal\n' >&2
    return 1
  fi
  _og2_pct=$((_og2_used_k * 100 / _og2_total_k))
  if [ "$_og2_pct" -ge "$_og2_pctmax" ]; then
    printf 'lib_scratch: %s is %s%% full (cap %s%%): %s would add to a nearly full SHARED filesystem\n' \
      "$_og2_mnt" "$_og2_pct" "$_og2_pctmax" "$_og2_what" >&2
    printf '  clean your own stale files first (open_gtr2_gc), then retry\n' >&2
    return 1
  fi
  return 0
}

# open_gtr2_gc [days] - remove THIS uid's stale per-run directories (default: older than 3 days).
# Only the mktemp patterns this project creates, only our own files, never the state root,
# never another account's. Safe to run at any time; the heavy writers run it as they start.
open_gtr2_gc() {
  _og2_days="${1:-3}"
  _og2_dir="${TMPDIR:-/tmp}"
  _og2_uid=$(id -u)
  _og2_n=0
  for _og2_pat in 'msvc-full.*' 'msvc-build.*' 'verify-release.*' 'gtr2-ui-smoke.*' \
                  'pycache.*' 'fuzzclang.*' 'assets.*'; do
    for _og2_f in "$_og2_dir"/$_og2_pat; do
      { [ -d "$_og2_f" ] || [ -L "$_og2_f" ]; } || continue
      [ "$(stat -c %u "$_og2_f" 2>/dev/null)" = "$_og2_uid" ] || continue
      [ -n "$(find "$_og2_f" -maxdepth 0 -mtime "+$_og2_days" 2>/dev/null)" ] || continue
      if rm -rf "$_og2_f" 2>/dev/null; then
        _og2_n=$((_og2_n + 1))
        printf 'lib_scratch: gc removed %s\n' "$_og2_f"
      fi
    done
  done
  printf 'lib_scratch: gc removed %s stale per-run dir(s) older than %s day(s) in %s\n' \
    "$_og2_n" "$_og2_days" "$_og2_dir"
  unset _og2_days _og2_dir _og2_uid _og2_n _og2_pat _og2_f
  return 0
}

open_gtr2_tmpdir() {
  mktemp -d "${TMPDIR:-/tmp}/${1:-scratch}.XXXXXX"
}

open_gtr2_scratch() {
  # Runs inside $( ), so the variables below never leak into the caller.
  _og2_root="${OPENGTR2_SCRATCH:-${TMPDIR:-/tmp}/open-gtr2}"

  if [ -L "$_og2_root" ]; then
    printf 'lib_scratch: refusing a symlinked scratch root: %s\n' "$_og2_root" >&2
    return 1
  fi
  if [ -e "$_og2_root" ] && [ ! -d "$_og2_root" ]; then
    printf 'lib_scratch: scratch root is not a directory: %s\n' "$_og2_root" >&2
    return 1
  fi
  if [ ! -e "$_og2_root" ]; then
    # umask 077 + explicit -m: never world/group readable, even if mkdir's -m races.
    if ! ( umask 077 && mkdir -m 700 "$_og2_root" ) 2>/dev/null && [ ! -d "$_og2_root" ]; then
      printf 'lib_scratch: cannot create the scratch root: %s\n' "$_og2_root" >&2
      return 1
    fi
  fi
  if [ "$(stat -c %u "$_og2_root" 2>/dev/null || printf missing)" != "$(id -u)" ]; then
    printf 'lib_scratch: refusing a scratch root not owned by uid %s: %s\n' "$(id -u)" "$_og2_root" >&2
    return 1
  fi
  printf '%s\n' "$_og2_root"
}
