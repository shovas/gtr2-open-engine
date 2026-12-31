#!/usr/bin/env python3
"""Compile exact production formatter bodies, isolated from rendering."""
import pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=(repo/'game/hud.c').read_text()
def extract(anchor):
 start=s.index(anchor);return s[start:s.index('\n}\n',start)+3]
helper='static int hud_time_parts('
bodies=(extract(helper) if helper in s else '')+''.join(extract(x) for x in ('static void fmt_time(', 'static void fmt_gap(', 'static void gtr2_time('))
with tempfile.TemporaryDirectory(prefix='hud-time-carry.') as tmp:
 p=pathlib.Path(tmp);(p/'hud_time_bodies.inc').write_text(bodies);exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),'-I'+str(p),str(repo/'tests/test_hud_time_carry.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
