#!/usr/bin/env python3
"""Actual school discovery bodies with bounded synthetic directory I/O."""
import pathlib,subprocess,tempfile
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
trim=get(s,'static char *trim_line(')+'\n'+get(s,'static int split_kv(')
helpers='\n'.join(get((r/p).read_text(),name) for p,name in [('game/common.c','void str_copy('),('game/fsutil.c','const char *path_base('),('game/fsutil.c','void path_stem('),('game/common.c','int str_ends_ci(')])
start=s.index('static int ds_stem(');end=s.index('\nint ds_count(',start)
current=s[start:end];baseline=(r/'tests/fixtures/parse_dst_99dm_baseline.inc').read_text()
readbacks='\n'.join(get(s,x) for x in ('int ds_count(', 'int ds_categories(', 'const DsEntry *ds_entry(', 'int ds_pick(', 'void ds_set_pick('))
with tempfile.TemporaryDirectory(prefix='ds-discovery.') as d:
 p=pathlib.Path(d)
 for old in (True,False):
  discovery=current.replace(get(current,'static int parse_dst('),baseline.rstrip()) if old else current
  discovery=discovery.replace('scan_subdir_for_cats(sub, cats, ncats);','(fixture_observe_category(cats, ncats), scan_subdir_for_cats(sub, cats, ncats));')
  (p/'bodies.inc').write_text(helpers+'\n'+trim+'\n'+discovery+'\n'+readbacks+'\n'+get(s,'int ds_start('))
  exe=p/'test';cmd=['cc','-std=c99','-O0','-Wall','-Wextra','-I'+str(p),'-I'+str(r/'game')]
  if old:cmd.append('-DPINNED_BASELINE')
  cmd += [str(r/'tests/test_ds_descriptor_filter_bounds.c'),'-o',str(exe)]
  subprocess.run(cmd,check=True,timeout=20);subprocess.run([str(exe)],check=True,timeout=10)
