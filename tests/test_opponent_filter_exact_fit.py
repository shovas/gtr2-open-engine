#!/usr/bin/env python3
"""Build actual app/profile code; optional --baseline checks the pinned old source."""
import os,pathlib,subprocess,sys,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='opp-exact-fit.') as d:
 p=pathlib.Path(d);profile=p/'UserData/test/test.plr';profile.parent.mkdir(parents=True)
 text='[ DRIVER ]\n'+''.join(k+'="old"\n' for k in ('CURNT Allowed Vehicles','PRACT Allowed Vehicles','QUICK Allowed Vehicles','GPRIX Allowed Vehicles'))
 profile.write_text(text)
 def compile_field(src,out):
  subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),str(src),str(root/'tests/test_opponent_filter_exact_fit.c'),str(root/'game/profile.c'),str(root/'game/common.c'),str(root/'tests/opponent_filter_file_shim.c'),'-Wl,--gc-sections','-Wl,--wrap=profile_save','-lm','-o',str(out)],check=True,timeout=30)
 if sys.argv[1:] == ['--baseline']:
  # Optional historical check needs this commit; the normal regression needs no Git history.
  old=p/'old_field.c';old.write_bytes(subprocess.check_output(['git','show','cd642a7c69fbd70f19c4acdaa9bfa3b8a4610d29:game/apps_field.c'],cwd=root))
  baseline=p/'baseline';compile_field(old,baseline);env=os.environ.copy();env['EXACT_ONLY']='1'
  r=subprocess.run([str(baseline),str(p)],env=env,text=True,capture_output=True,timeout=10)
  if not r.returncode or 'classes_all exact 1024-byte fit' not in r.stderr:raise RuntimeError('baseline did not expose exact-fit failure')
  env.pop('EXACT_ONLY');env['EXACT_TICKS']='1'
  r=subprocess.run([str(baseline),str(p)],env=env,text=True,capture_output=True,timeout=10)
  if not r.returncode or 'classes_to_filter exact 1024-byte fit' not in r.stderr:raise RuntimeError('baseline did not expose tick exact-fit failure')
  profile.write_text(text)
  print('PASS both baseline exact-fit failures reproduced',flush=True)
 elif sys.argv[1:]:
  raise SystemExit('usage: test_opponent_filter_exact_fit.py [--baseline]')
 exe=p/'test';compile_field(root/'game/apps_field.c',exe);subprocess.run([str(exe),str(p)],check=True,timeout=10)
