#!/usr/bin/env python3
"""Test production vehicle class parser and fixed-setup consumer with fake I/O."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=pathlib.Path(os.environ.get('AI_FIELD_SOURCE',repo/'game/ai_field.c')).read_text()
a=s.index('void ai_veh_classes(');b=s.index('\nint veh_for(',a)
with tempfile.TemporaryDirectory(prefix='fixed-setup-class.') as d:
 p=pathlib.Path(d);(p/'class_bodies.inc').write_text(s[a:b]);exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I'+str(p),str(repo/'tests/test_fixed_setup_class_key.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
