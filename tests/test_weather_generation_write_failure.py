#!/usr/bin/env python3
"""Run the production seeded-weather publication path with controlled I/O."""
import os
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('WEATHER_SOURCE', repo / 'game/weather_fx.c')).read_text()

def extract(anchor):
    start = source.index(anchor)
    brace = source.index('{', start)
    depth = 0
    for i in range(brace, len(source)):
        if source[i] == '{':
            depth += 1
        elif source[i] == '}':
            depth -= 1
            if not depth:
                return source[start:i + 1]
    raise ValueError(anchor)

with tempfile.TemporaryDirectory(prefix='weather-generation.') as tmp:
    directory = pathlib.Path(tmp)
    bodies = [extract(a) for a in ('static int mode4_make(const char *root, const char *gdb_path, const Rfm *rfm, unsigned seed) {',
                                   'unsigned wfx_mode4_seed(', 'int wfx_mode4_again(', 'int wfx_mode4_block(')]
    (directory / 'weather_generation_bodies.inc').write_text('\n'.join(bodies))
    exe = directory / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(directory),
                    str(repo / 'tests/test_weather_generation_write_failure.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
