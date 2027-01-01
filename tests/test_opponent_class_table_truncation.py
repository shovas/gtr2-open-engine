#!/usr/bin/env python3
"""Exercise production opponent table construction with synthetic catalogue entries."""
import os
import pathlib
import subprocess
import tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
source=pathlib.Path(os.environ.get('FIELD_SOURCE',repo/'game/apps_field.c')).read_text()
def extract(anchor):
    start=source.index(anchor);brace=source.index('{',start);depth=0
    for i in range(brace,len(source)):
        if source[i]=='{': depth+=1
        elif source[i]=='}':
            depth-=1
            if not depth:return source[start:i+1]
    raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='opp-class-table.') as tmp:
    folder=pathlib.Path(tmp)
    names=['static int opp_flag(', 'static void opp_add_class(']
    if 'static void opp_each_token(' in source:
        names+=['static void opp_each_token(']
    names+=['static void opp_add_classes(' if 'static void opp_add_classes(' in source else 'static void add_class_cb(']
    names+=['static int class_listed(', 'static int rfm_admits(', 'static void classes_build(void) {', 'void classes_ticks(']
    body='\n'.join(extract(n) for n in names)
    if 'struct ClassPick {' in source:
        start=source.index('struct ClassPick {'); end=source.index('\nstatic void first_class_cb(',start)
        body+='\n'+source[start:end]+'\n'+extract('static void first_class_cb(')
    body+='\n'+extract('static void first_class(')
    (folder/'opponent_table_body.inc').write_text(body)
    exe=folder/'test'
    subprocess.run(['cc','-std=c99','-O0','-I'+str(folder),str(repo/'tests/test_opponent_class_table_truncation.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
