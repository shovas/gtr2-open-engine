#!/usr/bin/env python3
"""Compile and run the isolated held-file control flow against host fakes."""
import pathlib
import subprocess
import tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='held-file-prototype.') as tmp:
    exe=pathlib.Path(tmp)/'test'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-I',str(repo/'tests'),str(repo/'tests/test_results_held_file_prototype.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
