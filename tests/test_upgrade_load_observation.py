#!/usr/bin/env python3
"""Exercise actual upgrade loaders with controlled read_file outcomes."""
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix="upgrade-load-observation.") as temp:
    exe = pathlib.Path(temp) / "test"
    subprocess.run(["cc", "-std=c99", "-O0", "-ffunction-sections", "-fdata-sections",
                    "-I", str(repo / "game"), str(repo / "tests/test_upgrade_load_observation.c"),
                    str(repo / "game/upfile.c"), str(repo / "game/career.c"),
                    str(repo / "game/common.c"), "-Wl,--gc-sections", "-lm", "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
