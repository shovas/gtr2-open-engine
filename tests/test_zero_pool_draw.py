#!/usr/bin/env python3
"""Execute actual zero-pool draw early return with unreachable-call traps."""
import pathlib,subprocess,tempfile
r=pathlib.Path(__file__).resolve().parent.parent
s=(r/'game/apps_field.c').read_text();i=s.index('int draw_from_pool(');b=s.index('{',i);d=0
for j in range(b,len(s)):
 if s[j]=='{':d+=1
 elif s[j]=='}':
  d-=1
  if not d:break
with tempfile.TemporaryDirectory(prefix='zero-pool-draw.') as tmp:
 p=pathlib.Path(tmp);(p/'draw.inc').write_text(s[i:j+1]);exe=p/'test'
 subprocess.run(['cc','-std=c99','-Wall','-Wextra','-Werror','-I'+str(p),'-I'+str(r/'game'),str(r/'tests/test_zero_pool_draw.c'),'-o',str(exe)],check=True,timeout=20)
 subprocess.run([str(exe)],check=True,timeout=10)
