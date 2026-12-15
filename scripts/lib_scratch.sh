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
