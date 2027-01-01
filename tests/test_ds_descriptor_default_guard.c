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
#include "body.inc"
static void fill(char*s,int n,char c){memset(s,c,(size_t)n);s[n]=0;}
static void run(const char*d,const char*l,int expected_z,int track_bad,int car_bad,const char *want_track,const char *want_car){
 char display[512],expected[512]; memset(g_entries,0,sizeof(g_entries));g_entry_count=g_cat_count=g_scanned=g_pick=g_scan_early_failed=0;root_opens=root_index=sub_index=0;strcpy(descriptor,d);strcpy(lesson,l);strcpy(descriptor_b,"Filter=A\nTrack=valid\nCar=vehicle\n");strcpy(lesson_b,"Pos=(0,0,0)\n");
 assert(ds_scan("root")==2);assert(!strcmp(ds_entry(0)->category,"a")&&!strcmp(ds_entry(1)->category,"z"));
#ifndef PINNED_BASELINE
 assert(!ds_entry(0)->track_overflow&&!ds_entry(0)->car_overflow);assert(ds_entry(1)->track_overflow==track_bad&&ds_entry(1)->car_overflow==car_bad);
#else
 (void)track_bad;(void)car_bad;
#endif
 assert(ds_describe(1,display,sizeof(display))==1);snprintf(expected,sizeof(expected),"%s\nTrack: %s\nCar: %s",ds_entry(1)->title,ds_entry(1)->track,ds_entry(1)->car);assert(!strcmp(display,expected));
 assert(ds_start(0,DS_MODE_TRAIN)&&g_status.active&&g_lesson.samples&&!strcmp(g_lesson.track_name,"valid")&&!strcmp(g_lesson.car_file,"vehicle"));
 for(int attempt=0;attempt<2;attempt++) {
  assert(ds_start(1,DS_MODE_TRAIN)==expected_z);
  if(expected_z)assert(g_status.active&&g_lesson.samples&&!strcmp(g_lesson.track_name,want_track)&&!strcmp(g_lesson.car_file,want_car));
  else assert(!g_lesson.samples&&!g_status.active);
 }
 assert(ds_start(0,DS_MODE_TRAIN)&&g_status.active&&g_lesson.samples&&!strcmp(g_lesson.track_name,"valid")&&!strcmp(g_lesson.car_file,"vehicle"));ds_stop();assert(!g_lesson.samples&&!g_status.active);
}
int main(void){char t63[64],t64[65],c127[128],c128[129],d[1024];fill(t63,63,'T');fill(t64,64,'T');fill(c127,127,'C');fill(c128,128,'C');
#ifdef PINNED_BASELINE
 const int reject=1;
#else
 const int reject=0;
#endif
 snprintf(d,sizeof(d),"Filter=Z\nTrack=%s\nCar=%s\n",t63,c127);run(d,"Pos=(0,0,0)\n",1,0,0,t63,c127);
 snprintf(d,sizeof(d),"Filter=Z\nTrack=%s\nCar=ok\n",t64);run(d,"Pos=(0,0,0)\n",reject,1,0,t63,"ok");run(d,"TrackName=own\nPos=(0,0,0)\n",1,1,0,"own","ok");run(d,"TrackName=own\nTrackName=\nPos=(0,0,0)\n",reject,1,0,t63,"ok");
 snprintf(d,sizeof(d),"Filter=Z\nTrack=ok\nCar=%s\n",c128);run(d,"Pos=(0,0,0)\n",reject,0,1,"ok",c127);run(d,"CarFile=own\nPos=(0,0,0)\n",1,0,1,"ok","own");run(d,"CarFile=own\nCarFile=\nPos=(0,0,0)\n",reject,0,1,"ok",c127);
 snprintf(d,sizeof(d),"Filter=Z\nTrack=%s\nCar=%s\n",t64,c128);run(d,"TrackName=own\nCarFile=own\nPos=(0,0,0)\n",1,1,1,"own","own");run(d,"TrackName=own\nPos=(0,0,0)\n",reject,1,1,"own",c127);run(d,"CarFile=own\nPos=(0,0,0)\n",reject,1,1,t63,"own");
 snprintf(d,sizeof(d),"Filter=Z\nTrack=%s\nTrack=ok\nCar=%s\nCar=\n",t64,c128);run(d,"Pos=(0,0,0)\n",1,0,0,"ok","");
 snprintf(d,sizeof(d),"Filter=Z\nTrack=ok\nTrack=%s\nCar=ok\nCar=%s\n",t64,c128);run(d,"Pos=(0,0,0)\n",reject,1,1,t63,c127);run("Filter=Z\nTrack=\n", "Pos=(0,0,0)\n",1,0,0,"","");run("Filter=Z\n", "TrackName=ok\n",0,0,0,"","");
 puts("descriptor default guard matrix passed");return 0;}
