/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "drivingschool.h"
#include "plat.h"
#include "content.h"
typedef struct {char name[96],track[64],car[128],filter[32],txt_path[256];int track_overflow,car_overflow;} DsCategory;
static DsEntry g_entries[DS_MAX_ENTRIES];static int g_entry_count,g_cat_count,g_scanned,g_pick,g_scan_early_failed;
static unsigned g_scan_attempt_generation;static DsLesson g_lesson;static DsStatus g_status;
static int g_pose_started,g_test_follow_mode,g_clock_set,g_ds_have_prev;static double g_last_clock;static float g_next_log_t,g_next_follow_log;
static int root_opens,root_index,sub_index;
static char descriptor[2048],descriptor_b[2048],lesson[2048],lesson_b[2048];
static unsigned modfs_generation(void){return 1;}
static int resolve_from(const char*a,const char*b,char*c,size_t n){(void)a;(void)b;snprintf(c,n,"school");return 1;}
int plat_dir_open(const char*p){if(!strcmp(p,"school")){root_index=0;return ++root_opens==1?1:2;}sub_index=0;return 3;}
int plat_dir_read(int d,PlatDirEntry*e){memset(e,0,sizeof(*e));if(d==1&&root_index<2){strcpy(e->name,root_index++?"a.dst":"z.dst");return 1;}if(d==2&&!root_index++){strcpy(e->name,"course");e->st.is_dir=1;return 1;}if(d==3&&sub_index<2){strcpy(e->name,sub_index++?"A.ds":"Z.ds");return 1;}return 0;}
int plat_dir_close(int d){(void)d;return 0;}
int plat_stat(const char*p,PlatStat*s){(void)p;(void)s;return -1;}
static int read_file(const char*p,uint8_t**o,size_t*n){const char*t;if(strstr(p,"z.dst"))t=descriptor;else if(strstr(p,"a.dst"))t=descriptor_b;else if(strstr(p,"Z.ds"))t=lesson;else if(strstr(p,"A.ds"))t=lesson_b;else return 0;*n=strlen(t);*o=malloc(*n+1);assert(*o);memcpy(*o,t,*n+1);return 1;}
static void ds_log(const char*p,...){(void)p;}
static void phys_clear_impact_max(void){}
int ds_best_grade(int i){(void)i;return 0;} float ds_best_time(int i){(void)i;return 0;}

#define PATH_CAP 512
#define GAME_MODE_PRACTICE 1
#define APPS_REQ_LOAD_TRACK 1
static Catalog storage,*g_cat=&storage;static CatalogItem tracks[3],cars[4];static int vistracks[3],visible[4];static TreeRow rows[3];
static char g_player_name[32]="player",g_game_root[32]="root",g_msg[256];static int g_request,g_game_mode,g_nav_mode,profile_writes,profile_saves,settings_calls,weather_calls;static char scene[512],setting_keys[8][64],profile_keys[8][64];static float setting_values[8];static int weather_value;
static int profile_set_text(const char *section,const char *key,const char *value){snprintf(profile_keys[profile_writes],sizeof(profile_keys[0]),"%s/%s",section,key);profile_writes++;if(!strcmp(section,"SCENE")&&!strcmp(key,"Scene Description"))snprintf(scene,sizeof(scene),"%s",value);return 1;}
static void profile_save(void){profile_saves++;}
static void settings_test_value(const char*k,float v){snprintf(setting_keys[settings_calls],sizeof(setting_keys[0]),"%s",k);setting_values[settings_calls++]=v;}
static void race_test_weather(int v){weather_value=v;weather_calls++;}
int rfm_config_value(const char*a,const char*b,const char*c,char*d,size_t n){(void)a;(void)b;(void)c;snprintf(d,n,"tracks");return 1;}
static int find_ci(const char*a,const char*b,char*c,size_t n){(void)a;(void)b;(void)c;(void)n;return 0;}
#include "body.inc"
static void init(void){
 memset(&storage,0,sizeof(storage));memset(tracks,0,sizeof(tracks));memset(cars,0,sizeof(cars));memset(rows,0,sizeof(rows));
 tracks[0].path="school/decoy/decoy.gdb";tracks[0].label="Old Circuit";tracks[0].stem="decoy";tracks[1].path="school/real/real.gdb";tracks[1].label="Wanted Circuit";tracks[1].stem="real";vistracks[0]=0;vistracks[1]=1;
 cars[0].path="cars/old.veh";cars[1].path="cars/wanted.veh";cars[2].path="cars/other/duplicate.veh";cars[3].path="cars/visible/duplicate.veh";
 for(int i=0;i<4;i++){cars[i].team="team";cars[i].category="class";visible[i]=i;}rows[0].team_first=0;
 storage.tracks=tracks;storage.track_count=2;storage.visible_tracks=vistracks;storage.visible_track_count=2;storage.vehicles=cars;storage.vehicle_count=4;storage.visible=visible;storage.visible_count=2;storage.rows=rows;storage.row_count=1;storage.track_pick=storage.row_pick=storage.vehicle_pick=0;
 g_entry_count=g_cat_count=g_scanned=g_pick=g_scan_early_failed=0;root_opens=root_index=sub_index=0;profile_writes=profile_saves=settings_calls=weather_calls=g_request=0;g_game_mode=g_nav_mode=0;scene[0]=g_msg[0]=0;
 strcpy(descriptor,"Filter=Z\n");strcpy(descriptor_b,"Filter=A\n");strcpy(lesson_b,"Pos=(0,0,0)\n");
}
static void launch_case(const char*track,const char*car,int selected_t,int selected_c){
 init();if(!strcmp(car,"duplicate.veh"))visible[1]=3;if(!strcmp(car,"hidden.veh")){cars[2].path="cars/hidden.veh";visible[1]=3;}snprintf(lesson,sizeof(lesson),"TrackName=%s\nCarFile=%s\nWeatherMode=1\nPos=(0,0,0)\n",track,car);assert(ds_scan("root")==2);g_pick=1;assert(drivingschool_launch(DS_MODE_TRAIN));assert(g_status.active&&g_lesson.samples);assert(content_selected_track(g_cat)==&tracks[selected_t]);assert(content_selected_vehicle(g_cat)==&cars[selected_c]);assert(g_request==APPS_REQ_LOAD_TRACK&&g_game_mode==1&&g_nav_mode==1&&settings_calls==2&&weather_calls==1);assert(profile_saves==2&&profile_writes==4);assert(!strcmp(setting_keys[0],"Private Test Day")&&setting_values[0]==1&&!strcmp(setting_keys[1],"QUICK Opponents")&&setting_values[1]==0&&weather_value==1);assert(!strcmp(profile_keys[0],"Game Options/Settings Type")&&!strcmp(profile_keys[1],"SCENE/Scene File")&&!strcmp(profile_keys[2],"SCENE/AI Database File")&&!strcmp(profile_keys[3],"SCENE/Scene Description"));assert(!strcmp(scene,tracks[selected_t].stem));ds_stop();
}
/* Test-only exact, unique visible-identity concept: no selector, mutation or policy claim. */
static int preflight(const char *track,const char *car){int t=0,c=0,visible_car=0;
 if(*track){for(int i=0;i<storage.visible_track_count;i++)if(!strcasecmp(tracks[vistracks[i]].label,track))t++;if(t!=1)return 0;}
 if(*car){for(int i=0;i<storage.vehicle_count;i++)if(!strcasecmp(path_base(cars[i].path),car)){c++;for(int j=0;j<storage.visible_count;j++)if(visible[j]==i)visible_car++;}if(c!=1||visible_car!=1)return 0;}
 return 1;
}
static void preflight_checks(void){init();visible[1]=3;int prior_t=storage.track_pick,prior_r=storage.row_pick,prior_v=storage.vehicle_pick;
 assert(!preflight("missing-track","missing.veh"));assert(!preflight("Wanted Circuit","duplicate.veh"));assert(!preflight("Circuit",""));assert(preflight("Wanted Circuit",""));assert(preflight("",""));
 assert(storage.track_pick==prior_t&&storage.row_pick==prior_r&&storage.vehicle_pick==prior_v&&!profile_writes&&!profile_saves&&!settings_calls&&!weather_calls&&!g_request);
}
int main(void){
 launch_case("missing-track","missing.veh",0,0);launch_case("missing-track","wanted.veh",0,1);launch_case("Wanted Circuit","missing.veh",1,0);launch_case("Wanted Circuit","hidden.veh",1,0);launch_case("Wanted Circuit","wanted.veh",1,1);launch_case("Circuit","wanted.veh",0,1);launch_case("","",0,0);launch_case("Wanted Circuit","duplicate.veh",1,0);
 init();visible[1]=3;cars[2].path="cars/hidden.veh";assert(vehicle_named("hidden.veh")==&cars[2]);assert(apps_test_vehicle("hidden.veh")==1&&content_selected_vehicle(g_cat)==&cars[0]);init();visible[1]=3;assert(vehicle_named("duplicate.veh")==&cars[2]);assert(apps_test_vehicle("duplicate.veh")==1&&content_selected_vehicle(g_cat)==&cars[0]);assert(!apps_test_vehicle("absent.veh")&&content_selected_vehicle(g_cat)==&cars[0]);assert(!apps_pick_track("absent")&&content_selected_track(g_cat)==&tracks[0]);
 preflight_checks();puts("actual school launch selectors with fake external effects passed");return 0;
}
