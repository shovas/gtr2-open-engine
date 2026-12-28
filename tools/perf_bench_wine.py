#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Run the existing PC perf_bench through Wine without changing its Windows path.

Example:
  tools/perf_bench_wine.py --prefix "${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2" \
    --display :99 --icd /usr/share/vulkan/icd.d/nvidia_icd.x86_64.json \
    --out "${TMPDIR:-/tmp}/open-gtr2/perf-wine" --repeat 3 --nice 0 \
    --exe dist/rfpc/rfpc.exe --root "${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam" \
    --userdata "${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/UserData/Shovas" \
    --scenes dry --track 4Imol --rfm "" --veh 03004_GT_VIPER.car --opponents 0 \
    --scales 1 --fsaa 0 --window 1280x720 --camseq 0:0 --spans 1-2:cockpit --shots

The upstream tools/perf_bench.py remains the benchmark and result parser. This adapter only
translates process launching, host paths, environment, and optional CPU affinity.
"""

from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import shutil
import statistics
import subprocess
import sys
import time


ROOT = Path(__file__).resolve().parent.parent
PERF_BENCH = ROOT / "tools" / "perf_bench.py"
AFFINITY_PREFIX = ["cmd", "/c", "start", "/wait", "/b", "/affinity"]


def windows_path(path: str, winepath: str, env: dict[str, str]) -> str:
    result = subprocess.run(
        [winepath, "-w", str(Path(path).expanduser().resolve())],
        check=True,
        capture_output=True,
        text=True,
        env=env,
    )
    return result.stdout.strip()


def translated_args(cmd: list[str], winepath: str, env: dict[str, str]) -> tuple[list[str], str | None]:
    """Translate only the Windows process's executable, run, and install-root paths."""
    affinity = None
    args = list(cmd)
    if args[: len(AFFINITY_PREFIX)] == AFFINITY_PREFIX:
        if len(args) <= len(AFFINITY_PREFIX):
            raise ValueError("perf_bench emitted an incomplete cmd /affinity command")
        affinity = args[len(AFFINITY_PREFIX)]
        args = args[len(AFFINITY_PREFIX) + 1 :]

    if not args:
        raise ValueError("perf_bench emitted an empty command")
    args[0] = windows_path(args[0], winepath, env)
    i = 1
    while i < len(args):
        if args[i] in ("--run", "--root") and i + 1 < len(args):
            args[i + 1] = windows_path(args[i + 1], winepath, env)
            i += 2
        elif args[i].startswith("--root="):
            args[i] = "--root=" + windows_path(args[i].split("=", 1)[1], winepath, env)
            i += 1
        else:
            i += 1
    return args, affinity


def affinity_cpus(mask_text: str) -> str:
    """Map Windows mask bits in order onto CPUs available to this Linux process."""
    mask = int(mask_text, 16)
    if mask <= 0:
        raise ValueError("--affinity must be a nonzero hexadecimal processor mask")
    available = sorted(os.sched_getaffinity(0)) if hasattr(os, "sched_getaffinity") else list(range(os.cpu_count() or 1))
    chosen = [cpu for bit, cpu in enumerate(available) if mask & (1 << bit)]
    if not chosen:
        raise ValueError("--affinity mask selects no CPU in this process's available CPU set")
    return ",".join(str(cpu) for cpu in chosen)


def replace_option(argv: list[str], option: str, value: str) -> list[str]:
    out = list(argv)
    for i, arg in enumerate(out):
        if arg == option and i + 1 < len(out):
            out[i + 1] = value
            return out
        if arg.startswith(option + "="):
            out[i] = option + "=" + value
            return out
    return out + [option, value]


def summarize(results: list[dict[str, object]], label: str) -> dict[str, object]:
    samples: dict[str, list[float]] = {}
    for result in results:
        for view, values in result.get("views", {}).items():
            if isinstance(values, dict) and isinstance(values.get("frame"), (int, float)):
                samples.setdefault(str(view), []).append(float(values["frame"]))
    views = {}
    for view, frames in sorted(samples.items()):
        mean = statistics.fmean(frames)
        views[view] = {
            "n": len(frames),
            "frame_ms_mean": mean,
            "frame_ms_stdev": statistics.stdev(frames) if len(frames) > 1 else 0.0,
            "frame_ms_min": min(frames),
            "frame_ms_max": max(frames),
            "fps_from_mean_frame": 1000.0 / mean if mean > 0 else 0.0,
            "samples_frame_ms": frames,
        }
    return {
        "label": label,
        "measurement_class": "Wine/Linux measurement; not native Windows performance certification",
        "repeat_count": len(results),
        "views": views,
        "runs": results,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wine", default=os.path.join(os.environ.get("HOME", ""), "wine", "bin", "wine"))
    parser.add_argument("--winepath", default="")
    parser.add_argument("--prefix", default=os.environ.get("WINEPREFIX", ""))
    parser.add_argument("--display", default=os.environ.get("DISPLAY", ""))
    parser.add_argument("--icd", default=os.environ.get("VK_ICD_FILENAMES", ""))
    parser.add_argument("--out", required=True, help="host directory for repeat folders and summary")
    parser.add_argument("--repeat", type=int, default=1)
    parser.add_argument("--nice", type=int, default=10)
    parser.add_argument("--ionice", type=int, choices=range(0, 8), default=3)
    options, bench_args = parser.parse_known_args(argv)

    if options.repeat < 1:
        parser.error("--repeat must be at least 1")
    if not options.prefix:
        parser.error("--prefix or WINEPREFIX is required")
    wine = str(Path(options.wine).expanduser().resolve())
    winepath = options.winepath or str(Path(wine).with_name("winepath"))
    if not os.path.isfile(wine) or not os.access(wine, os.X_OK):
        parser.error("Wine executable is missing or not executable: " + wine)
    if not os.path.isfile(winepath) or not os.access(winepath, os.X_OK):
        parser.error("winepath is missing or not executable: " + winepath)
    for tool in ("nice", "ionice"):
        if shutil.which(tool) is None:
            parser.error(tool + " is required for the configured process priority")

    env = os.environ.copy()
    env["WINEPREFIX"] = str(Path(options.prefix).expanduser().resolve())
    if options.display:
        env["DISPLAY"] = options.display
    if options.icd:
        env["VK_ICD_FILENAMES"] = options.icd
    out_root = Path(options.out).expanduser().resolve()
    out_root.mkdir(parents=True, exist_ok=True)
    if not bench_args:
        parser.error("upstream perf_bench.py arguments are required (for example --exe and --userdata)")

    original_call = subprocess.call

    def wine_call(command: list[str], *args: object, **kwargs: object) -> int:
        translated, mask = translated_args(command, winepath, env)
        prefix = ["nice", "-n", str(options.nice), "ionice", "-c", str(options.ionice)]
        if mask is not None:
            taskset = shutil.which("taskset")
            if not taskset:
                raise RuntimeError("perf_bench requested affinity but taskset is unavailable")
            prefix.extend([taskset, "-c", affinity_cpus(mask)])
        return original_call(prefix + [wine, *translated], *args, env=env, **kwargs)

    subprocess.call = wine_call
    sys.path.insert(0, str(PERF_BENCH.parent))
    import perf_bench

    original_table = perf_bench.table

    def wine_table(*args: object, **kwargs: object) -> str:
        return original_table(*args, **kwargs).replace(
            "RTX 4090 measured", "Wine/Linux measured (not Windows certification)")

    perf_bench.table = wine_table

    all_runs: list[dict[str, object]] = []
    label = "wine-linux"
    for i in range(1, options.repeat + 1):
        repeat_out = out_root / ("repeat-%02d" % i)
        repeat_out.mkdir(parents=True, exist_ok=True)
        run_args = replace_option(bench_args, "--out", str(repeat_out))
        print("perf_bench_wine: starting repeat %d/%d" % (i, options.repeat), flush=True)
        started = time.monotonic()
        rc = perf_bench.main(["perf_bench.py", *run_args])
        print("perf_bench_wine: repeat %d completed in %.1f s (upstream rc=%d)" %
              (i, time.monotonic() - started, rc), flush=True)
        result_path = repeat_out / "results.json"
        if result_path.is_file():
            saved = json.loads(result_path.read_text())
            label = str(saved.get("label", label))
            for run in saved.get("runs", []):
                run["repeat"] = i
                all_runs.append(run)
            table_path = repeat_out / "table.txt"
            if table_path.is_file():
                table_path.write_text(table_path.read_text().replace(
                    "RTX 4090 measured", "Wine/Linux measured (not Windows certification)"))
        if rc:
            return rc

    summary = summarize(all_runs, label)
    (out_root / "wine_linux_summary.json").write_text(json.dumps(summary, indent=2) + "\n")
    lines = ["perf_bench_wine %s: Wine/Linux measurements, not Windows performance certification" % label,
             "run count: %d" % len(all_runs), "view                  n    fps(mean-frame)  frame-ms mean  stdev  min  max"]
    for view, row in summary["views"].items():
        lines.append("%-20s %3d %16.2f %14.2f %7.2f %5.2f %5.2f" % (
            view, row["n"], row["fps_from_mean_frame"], row["frame_ms_mean"],
            row["frame_ms_stdev"], row["frame_ms_min"], row["frame_ms_max"]))
    text = "\n".join(lines) + "\n"
    (out_root / "wine_linux_summary.txt").write_text(text)
    print(text, end="")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
