#!/usr/bin/env python3
"""Exercise production learning completion and report hook with fake storage."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
ai = pathlib.Path(os.environ.get('AI_LEARN_SOURCE', repo/'game/ai_learn.c')).read_text()
race = pathlib.Path(os.environ.get('RACE_SOURCE', repo/'game/race.c')).read_text()
def extract(source, anchor):
    start=source.index(anchor); brace=source.index('{',start); depth=0
    for i in range(brace,len(source)):
        if source[i]=='{': depth+=1
        elif source[i]=='}':
            depth-=1
            if not depth: return source[start:i+1]
    raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='ai-learn-report.') as tmp:
    folder=pathlib.Path(tmp)
    anchor='static int lrn_write(' if 'static int lrn_write(' in ai else 'static void lrn_write('
    (folder/'learn_write.inc').write_text(extract(ai,anchor)+'\n'+extract(ai,'const char *ai_learn_file('))
    (folder/'learn_event.inc').write_text(extract(race,'void learn_event('))
    (folder/'learn_lap.inc').write_text(extract(ai,'void lrn_lap('))
    exe=folder/'test'
    subprocess.run(['cc','-std=c99','-O0','-I'+str(folder),str(repo/'tests/test_ai_learn_write_report.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
