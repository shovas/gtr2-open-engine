#!/usr/bin/env python3
"""Model actual school launch and catalogue selectors under fake external services."""
import pathlib,subprocess,tempfile
r=pathlib.Path(__file__).resolve().parent.parent
def get(src,anchor):
 i=src.index(anchor);b=src.index('{',i);depth=0
 for j in range(b,len(src)):
  if src[j]=='{':depth+=1
  elif src[j]=='}':
   depth-=1
   if not depth:return src[i:j+1]
 raise ValueError(anchor)
s=(r/'game/drivingschool.c').read_text();apps=(r/'game/apps.c').read_text();replay=(r/'game/apps_replay.c').read_text();content=(r/'game/content.c').read_text();common=(r/'game/common.c').read_text();fs=(r/'game/fsutil.c').read_text();nav=(r/'game/nav.c').read_text();launch=(r/'game/apps_input.c').read_text()
chunks=[get(common,'void str_copy('),get(common,'int str_ends_ci('),get(common,'int str_contains_ci('),get(fs,'const char *path_base('),get(fs,'void parent_of('),get(s,'static char *trim_line('),get(s,'static int split_kv('),s[s.index('static int ds_stem('):s.index('\nint ds_count(')],get(s,'const DsEntry *ds_entry('),get(s,'int ds_pick('),get(s,'static void parse_ds_meta('),get(s,'static int parse_ds_file('),get(s,'void ds_stop('),get(s,'int ds_start('),get(s,'const DsLesson *ds_current('),get(content,'static int team_end('),get(content,'int content_row_car_count('),get(content,'const CatalogItem *content_row_car('),get(content,'const CatalogItem *content_selected_vehicle('),get(content,'const CatalogItem *content_selected_track('),get(content,'int content_select_vehicle('),get(replay,'const CatalogItem *vehicle_named('),get(apps,'int apps_test_vehicle('),get(apps,'int apps_pick_track('),get(apps,'void apps_set_game_mode('),get(nav,'void nav_set_game_mode(').replace('g_game_mode','g_nav_mode'),get(apps,'void plr_scene('),get(launch,'static int drivingschool_launch(')]
with tempfile.TemporaryDirectory(prefix='ds-launch.') as d:
 p=pathlib.Path(d);(p/'body.inc').write_text('\n'.join(chunks));exe=p/'test';subprocess.run(['cc','-std=c99','-O0','-Wall','-Wextra','-I'+str(p),'-I'+str(r/'game'),str(r/'tests/test_ds_launch_selection_model.c'),'-o',str(exe)],check=True,timeout=20);subprocess.run([str(exe)],check=True,timeout=10)
