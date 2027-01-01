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
int main(void){char t63[64],t64[65],c255[256],c256[257],l[1500],d[400],badtrack[65];fill(t63,63,'T');fill(t64,64,'T');fill(c255,255,'C');fill(c256,256,'C');fill(badtrack,64,'D');
#ifdef PINNED_BASELINE
 const int reject=1;
#else
 const int reject=0;
#endif
 strcpy(d,"Filter=Z\nTrack=track\nCar=vehicle\n");
 snprintf(l,sizeof(l),"TrackName=%s\nCarFile=%s\nPos=(0,0,0)\n",t63,c255);run(d,l,1,0,0,t63,c255);
 snprintf(l,sizeof(l),"TrackName=%s\nPos=(0,0,0)\n",t64);run(d,l,reject,0,0,t63,"vehicle");
 snprintf(l,sizeof(l),"CarFile=%s\nPos=(0,0,0)\n",c256);run(d,l,reject,0,0,"track",c255);
 snprintf(l,sizeof(l),"TrackName=%s\nCarFile=%s\nPos=(0,0,0)\n",t64,c256);run(d,l,reject,0,0,t63,c255);
 snprintf(l,sizeof(l),"TrackName=%s\nTRACKNAME= short  //comment\r\nCarFile=%s\ncarfile= car  //comment\r\nPos=(0,0,0)\n",t64,c256);run(d,l,1,0,0,"short","car");
 snprintf(l,sizeof(l),"TrackName=short\nTrackName=%s\nCarFile=car\nCarFile=%s\nPos=(0,0,0)\n",t64,c256);run(d,l,reject,0,0,t63,c255);
 snprintf(l,sizeof(l),"TrackName=%s\nTrackName=\nCarFile=%s\nCarFile=\nPos=(0,0,0)\n",t64,c256);run(d,l,1,0,0,"track","vehicle");
 snprintf(d,sizeof(d),"Filter=Z\nTrack=%s\nCar=vehicle\n",badtrack);snprintf(l,sizeof(l),"TrackName=%s\nTrackName=\nPos=(0,0,0)\n",t64);run(d,l,0,1,0,"","");run(d,"TrackName=own\nPos=(0,0,0)\n",1,1,0,"own","vehicle");
 snprintf(l,sizeof(l),"TRACKNAME=%s\nTrackName=ok\ntRaCkNaMe=%s\nPos=(0,0,0)\n",t64,t64);run("Filter=Z\nTrack=track\nCar=vehicle\n",l,reject,0,0,t63,"vehicle");
 snprintf(l,sizeof(l),"CARFILE=%s\nCarFile=ok\ncArFiLe=%s\nPos=(0,0,0)\n",c256,c256);run("Filter=Z\nTrack=track\nCar=vehicle\n",l,reject,0,0,"track",c255);
 {char badcar[129];fill(badcar,128,'D');snprintf(d,sizeof(d),"Filter=Z\nTrack=track\nCar=%s\n",badcar);snprintf(l,sizeof(l),"CarFile=%s\nCarFile=\nPos=(0,0,0)\n",c256);run(d,l,0,0,1,"","");run(d,"CarFile=own\nPos=(0,0,0)\n",1,0,1,"track","own");}
 run("Filter=Z\n","Pos=(0,0,0)\n",1,0,0,"","");run("Filter=Z\nTrack=track\nCar=vehicle\n","Pos=(0,0,0)\n",1,0,0,"track","vehicle");
 puts("lesson metadata bounds matrix passed");return 0;}
