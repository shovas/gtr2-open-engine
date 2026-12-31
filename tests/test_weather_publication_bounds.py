#!/usr/bin/env python3
"""Production weather generation, publication and retry with fake storage/config."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=pathlib.Path(os.environ.get('WEATHER_SOURCE',repo/'game/weather_fx.c')).read_text()
def extract(anchor):
 start=s.index(anchor);brace=s.index('{',start);depth=0
 for i in range(brace,len(s)):
  if s[i]=='{':depth+=1
  elif s[i]=='}':
   depth-=1
   if not depth:return s[start:i+1]
 raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='weather-publication-bounds.') as d:
 p=pathlib.Path(d);(p/'weather_bodies.inc').write_text('\n'.join(extract(a) for a in ('static int mode4_make(const char *root, const char *gdb_path, const Rfm *rfm, unsigned seed) {','unsigned wfx_mode4_seed(','int wfx_mode4_again(','int wfx_mode4_block(')));exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I'+str(p),str(repo/'tests/test_weather_publication_bounds.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
