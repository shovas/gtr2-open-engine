#!/usr/bin/env python3
"""Exercise production camera parsers with controlled input."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=pathlib.Path(os.environ.get('CAMERA_SOURCE',repo/'game/race_cameras.c')).read_text()
a=s.index('static int floats_of(');b=s.index('\n/* The fixed cameras',a)
c=s.index('static void parse_cockpit(');d=s.index('\nchar g_veh_value[',c)
h=(repo/'game/race_internal.h').read_text();u=h.index('typedef struct LocalCam');v=h.index('} TrackCam;',u)+len('} TrackCam;')
with tempfile.TemporaryDirectory(prefix='camera-key-case.') as dirname:
 p=pathlib.Path(dirname);(p/'camera_types.inc').write_text(h[u:v]);(p/'camera_bodies.inc').write_text(s[a:b]+'\n'+s[c:d]);exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(p),'-I'+str(repo/'game'),str(repo/'tests/test_camera_numeric_key_case.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
