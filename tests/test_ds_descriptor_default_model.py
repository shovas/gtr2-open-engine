#!/usr/bin/env python3
"""Actual descriptor, discovery, lesson, display and cleanup with synthetic I/O."""
import pathlib, subprocess, tempfile
r = pathlib.Path(__file__).resolve().parent.parent
s = (r/'game/drivingschool.c').read_text()
def get(src, anchor):
 i=src.index(anchor); b=src.index('{', i); depth=0
 for j in range(b,len(src)):
  if src[j]=='{': depth+=1
  elif src[j]=='}':
   depth-=1
   if not depth: return src[i:j+1]
 raise ValueError(anchor)
# Preserve this historical model's pre-99dr production bodies.
for name, ret in (("parse_dst", "int"), ("add_entry_from_ds", "void"), ("parse_ds_file", "int")):
 anchor = "static " + ret + " " + name + "("
 s = s.replace(get(s, anchor), (r / ("tests/fixtures/" + name + "_99dq_baseline.inc")).read_text().rstrip())
helpers='\n'.join(get((r/p).read_text(),a) for p,a in [('game/common.c','void str_copy('),('game/fsutil.c','const char *path_base('),('game/common.c','int str_ends_ci(')])
discovery=s[s.index('static int ds_stem('):s.index('\nint ds_count(')]
# One category and one entry in this fixture; markers are explicit test-only state.
track='if (strcasecmp(k, "Track") == 0) str_copy(out->track, sizeof(out->track), v);'
car='else if (strcasecmp(k, "Car") == 0) str_copy(out->car, sizeof(out->car), v);'
assert discovery.count(track)==discovery.count(car)==1
discovery=discovery.replace(track,'if (strcasecmp(k, "Track") == 0) { overflow_track = strlen(v) >= sizeof(out->track); str_copy(out->track, sizeof(out->track), v); }').replace(car,'else if (strcasecmp(k, "Car") == 0) { overflow_car = strlen(v) >= sizeof(out->car); str_copy(out->car, sizeof(out->car), v); }')
parse=get(s,'static int parse_ds_file(')
anchor='    if (!l->track_name[0]) str_copy(l->track_name, sizeof(l->track_name), e->track);'
assert parse.count(anchor)==1
candidate=parse.replace(anchor,'    if (candidate && ((!l->track_name[0] && overflow_track) || (!l->car_file[0] && overflow_car))) return 0;\n'+anchor)
# Candidate returns failure to unchanged ds_start, whose actual ds_stop owns cleanup.
chunks=[helpers,get(s,'static char *trim_line('),get(s,'static int split_kv('),discovery,get(s,'int ds_count('),get(s,'const DsEntry *ds_entry('),get(s,'int ds_best_grade(') if False else '',get(s,'int ds_describe('),get(s,'static void parse_ds_meta('),candidate,get(s,'void ds_stop('),get(s,'int ds_start(')]
with tempfile.TemporaryDirectory(prefix='ds-default.') as d:
 p=pathlib.Path(d);(p/'body.inc').write_text('\n'.join(chunks)); exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-Wall','-Wextra','-I'+str(p),'-I'+str(r/'game'),str(r/'tests/test_ds_descriptor_default_model.c'),'-o',str(exe)],check=True,timeout=20)
 subprocess.run([str(exe)],check=True,timeout=10)
