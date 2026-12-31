#!/usr/bin/env python3
"""Run production track comparator and tree bodies on synthetic catalogue values."""
import os
import pathlib
import subprocess
import tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
source=pathlib.Path(os.environ.get('CONTENT_SOURCE',repo/'game/content.c')).read_text()
def extract(anchor):
    start=source.index(anchor);brace=source.index('{',start);depth=0
    for i in range(brace,len(source)):
        if source[i]=='{': depth+=1
        elif source[i]=='}':
            depth-=1
            if not depth:return source[start:i+1]
    raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='track-sort-key.') as tmp:
    folder=pathlib.Path(tmp)
    pool=source[source.index('#define POOL_BLOCK'):source.index('/* ---- reading the files ---- */')]
    names=['static const char *track_event(']
    if 'static int cmp_joined(' in source:names.append('static int cmp_joined(')
    names+=['static int cmp_catalog_track(', 'static int category_level(', 'static TreeRow *new_row(', 'static void build_track_rows(']
    (folder/'track_sort_bodies.inc').write_text(pool+'\n'+'\n'.join(extract(n) for n in names))
    exe=folder/'test'
    subprocess.run(['cc','-std=c99','-O0','-I'+str(repo/'game'),'-I'+str(folder),str(repo/'tests/test_track_sort_key_truncation.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
