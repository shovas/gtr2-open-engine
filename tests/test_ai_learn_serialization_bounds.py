#!/usr/bin/env python3
"""Exercise production AI learning serializer with synthetic offsets and storage."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('AI_LEARN_SOURCE', repo / 'game/ai_learn.c')).read_text()
anchor = 'static int lrn_write(const Bot *b) {' if 'static int lrn_write(const Bot *b) {' in source else 'static void lrn_write(const Bot *b) {'
start = source.index(anchor)
end = source.index('\nconst char *ai_learn_file(', start)
with tempfile.TemporaryDirectory(prefix='ai-learn-serialize.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'ai_learn_write.inc').write_text(source[start:end])
    exe = folder / 'test'
    subprocess.run(['cc','-std=c99','-O0','-I'+str(folder),str(repo/'tests/test_ai_learn_serialization_bounds.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
