#!/usr/bin/env python3
"""Compare real GAL class producer and fixed lookup with no-upgrade fakes."""
import pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=(repo/'game/garage_setups.c').read_text();a=(repo/'game/apps.c').read_text()
def extract(src,anchor):
 start=src.index(anchor);brace=src.index('{',start);depth=0
 for i in range(brace,len(src)):
  if src[i]=='{':depth+=1
  elif src[i]=='}':
   depth-=1
   if not depth:return src[start:i+1]
 raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='gal-class-identity.') as d:
 p=pathlib.Path(d)
 (p/'gal_bodies.inc').write_text(extract(a,'static const char *gal_vehicle_classes(')+'\n'+'\n'.join(extract(s,x) for x in ('int gal_type(', 'const char *gal_classes(', 'static GalEntry *gal_add(', 'static int gal_fits(', 'int garage_fixed_setup(', 'int gal_set(')))
 exe=p/'test';subprocess.run(['cc','-std=c99','-O0','-I'+str(p),str(repo/'tests/test_fixed_setup_class_identity.c'),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
