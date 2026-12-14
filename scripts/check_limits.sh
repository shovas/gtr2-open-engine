#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# Host resource-limit headroom - run BEFORE creating or running heavy tools (builds, release
# chains, N-way parallel smokes, sweeps, thread pools, anything that forks a lot).
#
#   scripts/check_limits.sh [--mode quick|normal|full]
#
#   --mode  accepted for the recurring-check convention (AGENTS.md); all modes behave
#           identically - this check is seconds either way.
# Exit 0: headroom is fine. Exit 1: a hard ceiling has <10% headroom (or is already
# exhausted) - do not start the heavy job; reduce --jobs or wait.
#
# WHY THIS EXISTS - the incident of 2026-12-13 (this session): while a 3-way Wine sweep ran
# under host load 22, three different tools died with the same EAGAIN signature:
#   check_docs.py        RuntimeError: can't start new thread          (pthread_create)
#   check_tracked_assets fork: retry: Resource temporarily unavailable (fork)
#   the harness itself   failed to spawn terminal ... Resource temporarily unavailable
# Root cause: the WHOLE harness chain (opencode -> opencode-pty -> bash -> every tool) runs
# with `Max processes (NPROC) soft=500 hard=1000` (see /proc/self/limits), and **Linux counts
# THREADS against RLIMIT_NPROC** - one rfpc.exe process carries ~49 threads, the pty ~24, so
# three concurrent Wine cases plus a small thread pool crosses 500 without any single process
# looking big. Measured at the time: ~427/500 threads with the sweep running.
#
# The ceilings that matter on this host (checked below):
#   ulimit -u            RLIMIT_NPROC  - THIS USER's THREADS (500 soft / 1000 hard here)
#   ulimit -n            RLIMIT_NOFILE - open files per process (524288 here)
#   kernel.threads-max   system-wide thread ceiling; kernel.pid_max - process ceiling
#   cgroup pids.max      per-slice ceiling (walked up from /proc/self/cgroup)
#   MemAvailable         memory that can actually be handed out (free(1)'s "free" excludes cache)
#   load average/nproc   CPU saturation - a loaded host also fails smoke FLOORS (discipline trap)
set -uo pipefail

MODE=normal
usage() { echo "usage: $0 [--mode quick|normal|full]"; }
while [[ $# -gt 0 ]]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    -h|--help) usage; exit 0;;
    *) echo "unknown arg: $1" >&2; usage >&2; exit 2;;
  esac
done
case "$MODE" in quick|normal|full) ;; *) echo "invalid --mode: $MODE" >&2; exit 2;; esac

ME=$(id -u)
FAIL=()
WARN=()

# Authoritative per-user counts from /proc: `ps -u $USER -eLf` is ambiguous (it can return the
# whole system), and the NPROC accounting is per-thread-group vs per-thread depending on kernel -
# so report BOTH numbers and judge against the threads, which is what Linux charges here.
my_procs=0
my_tasks=0
for d in /proc/[0-9]*; do
  uid=$(awk '/^Uid:/{print $2}' "$d/status" 2>/dev/null) || continue
  [ "$uid" = "$ME" ] || continue
  my_procs=$((my_procs + 1))
  t=$(awk '/^Threads:/{print $2}' "$d/status" 2>/dev/null)
  my_tasks=$((my_tasks + ${t:-0}))
done

ul_nproc=$(ulimit -u)
ul_nofile=$(ulimit -n)
ul_mem=$(ulimit -v)

pct() { # pct <used> <max> -> integer percent (max unlimited/non-numeric -> 0)
  case "$2" in ''|*[!0-9]*) echo 0;; *) awk -v u="$1" -v m="$2" 'BEGIN{ if (m==0) print 0; else printf "%d", (u*100)/m }';; esac
}
check() { # check <label> <used> <max> <unit> <hard?>
  local label="$1" used="$2" max="$3" unit="$4" p
  p=$(pct "$used" "$max")
  local line
  line=$(printf '%-46s %s/%s %s (%s%%)' "$label" "$used" "$max" "$unit" "$p")
  if [ "$5" = hard ] && [ "$p" -ge 90 ]; then
    echo "$line  <-- CRITICAL"
    FAIL+=("$label: $used/$max")
  elif [ "$5" = hard ] && [ "$p" -ge 75 ]; then
    echo "$line  <-- tight"
    WARN+=("$label: $used/$max")
  else
    echo "$line"
  fi
}

echo "check_limits mode=$MODE  user=$(id -un)  nproc_cpu=$(nproc)  $(date -Is)"
echo
echo "-- this session's rlimits (the binding ones are NPROC and NOFILE) --"
check "RLIMIT_NPROC threads (ulimit -u)" "$my_tasks" "$ul_nproc" "threads" hard
check "RLIMIT_NPROC processes (ulimit -u)" "$my_procs" "$ul_nproc" "procs" hard
check "RLIMIT_NOFILE open files (ulimit -n)" "$(find "/proc/$$/fd" -mindepth 1 -maxdepth 1 | wc -l)" "$ul_nofile" "files" hard
echo "RLIMIT_AS virtual memory (ulimit -v)          $ul_mem"
echo
echo "-- system-wide ceilings --"
tmax=$(cat /proc/sys/kernel/threads-max)
globs=$(ps -eLf --no-headers 2>/dev/null | wc -l)
check "kernel.threads-max (global threads)" "$globs" "$tmax" "threads" hard
echo "kernel.pid_max                                $(cat /proc/sys/kernel/pid_max)"
echo "file-nr open (global)                         $(cut -f1 /proc/sys/fs/file-nr)"
echo
echo "-- my cgroup (walked up from /proc/self/cgroup for pids.max) --"
cg=$(cut -d: -f3 /proc/self/cgroup)
base=/sys/fs/cgroup
p="$base$cg"
found=0
while [ -n "$p" ] && [ "$p" != "$base" ] && [ "$found" -eq 0 ]; do
  if [ -f "$p/pids.max" ]; then
    check "cgroup pids (current/max)" "$(cat "$p/pids.current" 2>/dev/null)" "$(cat "$p/pids.max")" "pids" hard
    found=1
  fi
  p=$(dirname "$p")
done
[ "$found" -eq 0 ] && echo "cgroup pids: no pids controller exposed"
echo
echo "-- memory and load --"
avail=$(awk '/MemAvailable/{print $2}' /proc/meminfo)
echo "MemAvailable                                   $((avail / 1024)) MiB of $(( $(awk '/MemTotal/{print $2}' /proc/meminfo) / 1024 )) MiB"
read -r l1 _ < /proc/loadavg
cpus=$(nproc)
awk -v l="$l1" -v c="$cpus" 'BEGIN{ printf "load average (1m)                            %.2f on %d cpus%s\n", l, c, (l>c*0.9 ? "  <-- saturated" : "") }'
echo
echo "-- derived: safe --jobs for racing smokes (measured 2026-12-13) --"
# A racing case costs ~100 tasks (rfpc 49 + explorer 22 + plugplay 16 + winedevice 11 +
# services 10 ...); fixed overhead (harness + pty + shells + Xvfb) ~150. --jobs is PARALLELISM
# (concurrent tasks), not batching: safe_jobs = (NPROC - reserve) / cost_per_case.
RESERVE=150
CASE_COST=100
case "$ul_nproc" in ''|*[!0-9]*) echo "NPROC unlimited - no derived cap needed";;
  *) safe=$(( (ul_nproc - RESERVE) / CASE_COST )); [ "$safe" -lt 1 ] && safe=0
     echo "reserve=$RESERVE tasks, cost=$CASE_COST tasks/case -> safe --jobs = $safe (of NPROC $ul_nproc)"
     echo "  (--jobs > $safe risks EAGAIN: 'can't start new thread' / 'fork: Resource temporarily unavailable')";;
esac
if [ "$ul_nproc" != unlimited ] && [ "$(ulimit -H -u)" != unlimited ] && [ "$(ulimit -H -u)" -gt "$ul_nproc" ] 2>/dev/null; then
  echo "tip: soft is below hard - a launch script can raise it without root:  ulimit -u $(ulimit -H -u)"
fi
echo
if [ ${#FAIL[@]} -gt 0 ]; then
  echo "check_limits: FAIL - do not launch heavy jobs: ${FAIL[*]}"
  [ ${#WARN[@]} -gt 0 ] && echo "  tight: ${WARN[*]}"
  exit 1
fi
if [ ${#WARN[@]} -gt 0 ]; then
  echo "check_limits: OK with tight headroom - ${WARN[*]} (reduce --jobs or wait)"
  exit 0
fi
echo "check_limits: OK - headroom is fine for a heavy launch"
exit 0
