#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0

"""Prepare a writable local test copy of a game install (outside git).

Safety defaults:
- Does NOT copy unless --execute is passed.
- Refuses destination inside the repo.
- Never modifies source.

Examples:
  python3 scripts/prepare_test_install.py --source ../isimotor/GTR2Steam --dest /path/to/GTR2Steam_copy --dry-run
  python3 scripts/prepare_test_install.py --source ../isimotor/RF1Vanilla --dest /path/to/RF1Vanilla_copy --execute
"""
from __future__ import annotations

import argparse
import os
import resource
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def physical_cores() -> int:
    try:
        out = subprocess.check_output(["lscpu", "-p=CPU,CORE,SOCKET"], text=True)
        cores = set()
        for line in out.splitlines():
            if not line or line.startswith('#'):
                continue
            p = line.split(',')
            if len(p) >= 3:
                cores.add((p[2], p[1]))
        if cores:
            return len(cores)
    except Exception:
        pass
    return os.cpu_count() or 1


def apply_priority(nice: int, ionice: int) -> None:
    try:
        os.nice(nice)
    except Exception as e:
        print(f"[warn] nice unavailable: {e}", flush=True)
    try:
        r = subprocess.run(["ionice", "-c", "3", "-n", str(ionice), "-p", str(os.getpid())],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print(f"[warn] ionice unavailable: {r.stderr.strip() or r.returncode}", flush=True)
    except Exception as e:
        print(f"[warn] ionice unavailable: {e}", flush=True)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", default="../isimotor/GTR2Steam", help="Source game install (read-only).")
    ap.add_argument("--dest", required=True, help="Destination directory (outside repo).")
    ap.add_argument("--mode", choices=["quick", "normal", "full"], default="quick",
                    help="quick=dry-run/validate, normal/full=copy when --execute given")
    ap.add_argument("--execute", action="store_true", help="Perform the copy (otherwise dry-run).")
    ap.add_argument("--jobs", type=int, default=physical_cores(), help="Reserved for future parallel copy/checks.")
    ap.add_argument("--nice", type=int, default=10)
    ap.add_argument("--ionice", type=int, default=3)
    ap.add_argument("--dry-run", action="store_true", help="Force dry-run (default unless --execute).")
    args = ap.parse_args()

    apply_priority(args.nice, args.ionice)
    t0 = time.monotonic()
    src = (ROOT / args.source).resolve() if not os.path.isabs(args.source) else Path(args.source).resolve()
    dst = (ROOT / args.dest).resolve() if not os.path.isabs(args.dest) else Path(args.dest).resolve()
    dry_run = args.dry_run or (not args.execute) or (args.mode == "quick" and not args.execute)

    print(f"[start] mode={args.mode} jobs={args.jobs} nice={args.nice} ionice_idle={args.ionice} dry_run={dry_run}", flush=True)
    print(f"[plan] source={src}", flush=True)
    print(f"[plan] dest={dst}", flush=True)

    if not src.exists():
        print(f"ERROR: source does not exist: {src}", flush=True)
        return 2
    if dst == ROOT or ROOT in dst.parents:
        print("ERROR: destination must be outside the repository", flush=True)
        return 2
    if src == dst:
        print("ERROR: source and destination are the same", flush=True)
        return 2

    # quick validation
    markers = ["GameData"]
    present = [m for m in markers if (src / m).exists()]
    missing = [m for m in markers if not (src / m).exists()]
    print(f"[check] markers_present={present} markers_missing={missing}", flush=True)

    if dry_run:
        print("[dry-run] no files copied. Re-run with --execute --mode normal (and an explicit --dest) to copy.", flush=True)
        elapsed = time.monotonic() - t0
        maxrss = resource.getrusage(resource.RUSAGE_SELF).ru_maxrss
        print(f"[result] status=OK dry_run=1 elapsed_s={elapsed:.3f} maxrss_kb={maxrss}", flush=True)
        return 0

    dst.mkdir(parents=True, exist_ok=True)
    # Use rsync if available for resumability/progress; fallback to shutil.copytree for new dest.
    rsync = shutil.which("rsync")
    cmd = None
    if rsync:
        cmd = [rsync, "-a", "--info=progress2", f"{src}/", f"{dst}/"]
        print(f"[exec] {' '.join(cmd)}", flush=True)
        proc = subprocess.Popen(cmd)
        last = 0.0
        while True:
            rc = proc.poll()
            now = time.monotonic()
            if now - last >= 1.0:
                print("[progress] rsync running...", flush=True)
                last = now
            if rc is not None:
                break
            time.sleep(0.2)
        if rc != 0:
            print(f"ERROR: rsync failed with exit code {rc}", flush=True)
            return rc
    else:
        print("[exec] rsync not found; using shutil.copytree (dest must be empty/new)", flush=True)
        if any(dst.iterdir()):
            print("ERROR: destination not empty and rsync unavailable", flush=True)
            return 2
        shutil.copytree(src, dst, dirs_exist_ok=True)

    elapsed = time.monotonic() - t0
    maxrss = resource.getrusage(resource.RUSAGE_SELF).ru_maxrss
    print(f"[result] status=OK dry_run=0 elapsed_s={elapsed:.3f} maxrss_kb={maxrss}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
