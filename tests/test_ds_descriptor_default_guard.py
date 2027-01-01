#!/usr/bin/env python3
"""Actual school scanner and lesson lifecycle under bounded fake I/O."""
import pathlib, subprocess, tempfile
r=pathlib.Path(__file__).resolve().parent.parent
s=(r/'game/drivingschool.c').read_text()
def get(src,anchor):
 i=src.index(anchor);b=src.index('{',i);depth=0
 for j in range(b,len(src)):
  if src[j]=='{':depth+=1
  elif src[j]=='}':
   depth-=1
   if not depth:return src[i:j+1]
 raise ValueError(anchor)
helpers='\n'.join(get((r/p).read_text(),a) for p,a in [('game/common.c','void str_copy('),('game/fsutil.c','const char *path_base('),('game/common.c','int str_ends_ci(')])
with tempfile.TemporaryDirectory(prefix='ds-guard.') as d:
 p=pathlib.Path(d)
 for baseline in (True,False):
  source=s
  if baseline:
   for name,ret in (('parse_dst','int'),('add_entry_from_ds','void'),('parse_ds_file','int')):
    anchor='static '+ret+' '+name+'('; body=get(source,anchor); old=(r/('tests/fixtures/'+name+'_99dq_baseline.inc')).read_text().rstrip();assert source.count(body)==1;source=source.replace(body,old)
  discovery=source[source.index('static int ds_stem('):source.index('\nint ds_count(')]
  chunks=[helpers,get(source,'static char *trim_line('),get(source,'static int split_kv('),discovery,get(source,'int ds_count('),get(source,'const DsEntry *ds_entry('),get(source,'int ds_describe('),get(source,'static void parse_ds_meta('),get(source,'static int parse_ds_file('),get(source,'void ds_stop('),get(source,'int ds_start(')]
  (p/'body.inc').write_text('\n'.join(chunks));exe=p/'test';cmd=['cc','-std=c99','-O0','-Wall','-Wextra','-I'+str(p),'-I'+str(r/'game')]
  if baseline:cmd.append('-DPINNED_BASELINE')
  subprocess.run(cmd+[str(r/'tests/test_ds_descriptor_default_guard.c'),'-o',str(exe)],check=True,timeout=20);subprocess.run([str(exe)],check=True,timeout=10)
