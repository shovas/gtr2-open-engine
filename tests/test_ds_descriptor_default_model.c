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
typedef struct {char name[96],track[64],car[128],filter[32],txt_path[256];} DsCategory;
static DsEntry g_entries[DS_MAX_ENTRIES];static int g_entry_count,g_cat_count,g_scanned,g_pick,g_scan_early_failed;
static unsigned g_scan_attempt_generation;static DsLesson g_lesson;static DsStatus g_status;
static int g_pose_started,g_test_follow_mode,g_clock_set,g_ds_have_prev;static double g_last_clock;static float g_next_log_t,g_next_follow_log;
static int candidate,overflow_track,overflow_car,root_opens,root_index,sub_index;
static char descriptor[2048],lesson[2048];
static unsigned modfs_generation(void){return 1;}
static int resolve_from(const char*a,const char*b,char*c,size_t n){(void)a;(void)b;snprintf(c,n,"school");return 1;}
int plat_dir_open(const char*p){if(!strcmp(p,"school")){root_index=0;return ++root_opens==1?1:2;}sub_index=0;return 3;}
int plat_dir_read(int d,PlatDirEntry*e){memset(e,0,sizeof(*e));if(d==1&&!root_index++){strcpy(e->name,"cat.dst");return 1;}if(d==2&&!root_index++){strcpy(e->name,"course");e->st.is_dir=1;return 1;}if(d==3&&!sub_index++){strcpy(e->name,"L.ds");return 1;}return 0;}
int plat_dir_close(int d){(void)d;return 0;}
int plat_stat(const char*p,PlatStat*s){(void)p;(void)s;return -1;}
static int read_file(const char*p,uint8_t**o,size_t*n){const char*t;if(strstr(p,".dst"))t=descriptor;else if(strstr(p,".ds"))t=lesson;else return 0;*n=strlen(t);*o=malloc(*n+1);assert(*o);memcpy(*o,t,*n+1);return 1;}
static void ds_log(const char*p,...){(void)p;}
static void phys_clear_impact_max(void){}
int ds_best_grade(int i){(void)i;return 0;} float ds_best_time(int i){(void)i;return 0;}
#include "body.inc"
static void fill(char*s,int n,char c){memset(s,c,(size_t)n);s[n]=0;}
static void check(const char*desc,const char*les,int ot,int oc,int should_start,const char*track,const char*car){
 char display[512],expected[512];memset(g_entries,0,sizeof(g_entries));g_entry_count=g_cat_count=g_scanned=g_pick=g_scan_early_failed=0;root_opens=root_index=sub_index=overflow_track=overflow_car=0;strcpy(descriptor,desc);strcpy(lesson,les);
 assert(ds_scan("root")==1);assert(overflow_track==ot&&overflow_car==oc);assert(ds_describe(0,display,sizeof(display))==1);snprintf(expected,sizeof(expected),"%s\nTrack: %s\nCar: %s",ds_entry(0)->title,ds_entry(0)->track,ds_entry(0)->car);assert(!strcmp(display,expected));
 assert(ds_start(0,DS_MODE_TRAIN)==should_start);if(should_start){assert(!strcmp(g_lesson.track_name,track));assert(!strcmp(g_lesson.car_file,car));assert(g_lesson.samples);}else assert(!g_lesson.samples&&!g_status.active);ds_stop();assert(!g_lesson.samples);
}
int main(void){char t63[64],t64[65],c127[128],c128[129],d[1024],l[1024];fill(t63,63,'T');fill(t64,64,'T');fill(c127,127,'C');fill(c128,128,'C');
 for(candidate=0;candidate<=1;candidate++){
 snprintf(d,sizeof(d),"Filter=L\nTrack=%s\nCar=%s\n",t63,c127);check(d,"Pos=(0,0,0)\n",0,0,1,t63,c127);
 snprintf(d,sizeof(d),"Filter=L\nTrack=%s\nCar=car\n",t64);check(d,"Pos=(0,0,0)\n",1,0,!candidate,t63,"car");
 check(d,"TrackName=override\nPos=(0,0,0)\n",1,0,1,"override","car");check(d,"TrackName=override\nTrackName=\nPos=(0,0,0)\n",1,0,!candidate,t63,"car");
 snprintf(d,sizeof(d),"Filter=L\nTrack=track\nCar=%s\n",c128);check(d,"Pos=(0,0,0)\n",0,1,!candidate,"track",c127);check(d,"CarFile=override\nPos=(0,0,0)\n",0,1,1,"track","override");check(d,"CarFile=override\nCarFile=\nPos=(0,0,0)\n",0,1,!candidate,"track",c127);
 snprintf(d,sizeof(d),"Filter=L\nTrack=%s\nTrack=ok\nCar=%s\nCar=ok\n",t64,c128);check(d,"Pos=(0,0,0)\n",0,0,1,"ok","ok");
 snprintf(d,sizeof(d),"Filter=L\nTrack=ok\nTrack=%s\nCar=ok\nCar=%s\n",t64,c128);snprintf(l,sizeof(l),"TrackName=override\nCarFile=override\nPos=(0,0,0)\n");check(d,l,1,1,1,"override","override");check(d,"TrackName=override\nPos=(0,0,0)\n",1,1,!candidate,"override",c127);check(d,"CarFile=override\nPos=(0,0,0)\n",1,1,!candidate,t63,"override");check(d,"Pos=(0,0,0)\n",1,1,!candidate,t63,c127);
 check("Filter=L\nTrack=\n", "Pos=(0,0,0)\n",0,0,1,"","");check("Filter=L\n", "TrackName=abc\n",0,0,0,"","");
 }puts("descriptor fallback baseline and test-only candidate passed");return 0;}
