#!/usr/bin/env python3
"""Exercise the production scanner against deterministic directory fakes."""
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='profile-scan-issues.') as tmp:
    exe = pathlib.Path(tmp) / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections',
                    '-I' + str(repo / 'game'), str(repo / 'tests/test_profile_scan_issues.c'),
                    str(repo / 'game/profile.c'), str(repo / 'game/common.c'),
                    '-Wl,--gc-sections', '-Wl,--wrap=snprintf', '-lm', '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
