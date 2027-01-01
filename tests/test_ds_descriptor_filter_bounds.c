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
typedef struct DsCategory {char name[96],track[64],car[128],filter[32],txt_path[256];int track_overflow,car_overflow;} DsCategory;
static DsEntry g_entries[DS_MAX_ENTRIES];static int g_entry_count,g_cat_count,g_scanned,g_pick,g_scan_early_failed;
static unsigned g_scan_attempt_generation,generation=1;
static DsLesson g_lesson;static DsStatus g_status;static int g_clock_set;static double g_last_clock;static float g_next_log_t,g_next_follow_log;
static char root[256],root_files[3][256],sub_dirs[3][256],sub_files[3][256],last_read[512],last_stat[512],last_open[512],last_lesson[512];
static int nr,nd,nf,root_open_count,read_index,sub_index,reads,stats,opens,lesson_starts,stat_exists,category_seen;
static char observed_category_txt[256];
static void fill(char *p,int n,char c){memset(p,c,(size_t)n);p[n]=0;}
static unsigned modfs_generation(void){return generation;}
static int resolve_from(const char *r,const char *p,char *out,size_t n){(void)r;(void)p;snprintf(out,n,"%s",root);return 1;}
int plat_dir_open(const char *p){opens++;snprintf(last_open,sizeof(last_open),"%s",p);if(!strcmp(p,root)){root_open_count++;read_index=0;return root_open_count==1?1:2;}sub_index=0;return 3;}
int plat_dir_read(int d,PlatDirEntry *e){const char *s=NULL;memset(e,0,sizeof(*e));if(d==1&&read_index<nr)s=root_files[read_index++];else if(d==2&&read_index<nd){s=sub_dirs[read_index++];e->st.is_dir=1;}else if(d==3&&sub_index<nf)s=sub_files[sub_index++];if(!s)return 0;snprintf(e->name,sizeof(e->name),"%s",s);return 1;}
int plat_dir_close(int d){(void)d;return 0;}
int plat_stat(const char *p,PlatStat *st){stats++;snprintf(last_stat,sizeof(last_stat),"%s",p);st->is_dir=0;return stat_exists?0:-1;}
static char single_text[1024],bad_text[1024],good_text[1024];
static int read_file(const char *p,uint8_t **out,size_t *n){const char *content=strstr(p,"bad.dst")?bad_text:strstr(p,"good.dst")?good_text:single_text;reads++;snprintf(last_read,sizeof(last_read),"%s",p);*n=strlen(content);*out=malloc(*n+1);assert(*out);memcpy(*out,content,*n+1);return 1;}
static void ds_log(const char *p,...){(void)p;}
void ds_stop(void){memset(&g_lesson,0,sizeof(g_lesson));memset(&g_status,0,sizeof(g_status));}
static int parse_ds_file(const char *p,const DsEntry *e,DsLesson *l){lesson_starts++;snprintf(last_lesson,sizeof(last_lesson),"%s",p);snprintf(l->title,sizeof(l->title),"%s",e->title);return 1;}
static void phys_clear_impact_max(void){}
/* Observation-only callback at the actual scanner-to-subdirectory boundary. */
static void fixture_observe_category(const DsCategory *cats,int n){category_seen=n;if(n)snprintf(observed_category_txt,sizeof(observed_category_txt),"%s",cats[0].txt_path);}
#include "bodies.inc"
static void reset(void){memset(g_entries,0,sizeof(g_entries));g_entry_count=g_cat_count=g_scanned=g_pick=g_scan_early_failed=0;g_scan_attempt_generation=0;generation=1;root[0]=0;nr=nd=nf=root_open_count=read_index=sub_index=reads=stats=opens=lesson_starts=stat_exists=category_seen=0;observed_category_txt[0]=0;last_read[0]=last_stat[0]=last_open[0]=last_lesson[0]=0;}
static void category(DsCategory *c,const char *name){memset(c,0,sizeof(*c));snprintf(c->name,sizeof(c->name),"%s",name);strcpy(c->filter,"L");strcpy(c->txt_path,"fallback.txt");}
static int parse(const char *text,DsCategory *c){snprintf(single_text,sizeof(single_text),"%s",text);return parse_dst("cat.dst",c);}
int main(void){
 DsCategory c;char p31[32],p32[33],text[1024],bad_lesson[64];
 fill(p31,31,'A');fill(p32,32,'A');
 snprintf(text,sizeof(text),"Track=track\r\nCar=car\r\nFiLtEr=%s  \t//comment\r\n",p31);assert(parse(text,&c)&&!strcmp(c.filter,p31)&&!strcmp(c.track,"track")&&!strcmp(c.car,"car"));
 snprintf(text,sizeof(text),"Filter=%s\n",p32);
#ifdef PINNED_BASELINE
 assert(parse(text,&c)&&!strcmp(c.filter,p31));
#else
 assert(!parse(text,&c));
#endif
 snprintf(text,sizeof(text),"Filter=%s\nfIlTeR=SHORT\r\n",p32);assert(parse(text,&c)&&!strcmp(c.filter,"SHORT"));
 snprintf(text,sizeof(text),"Filter=SHORT\nFilter=%s\n",p32);
#ifdef PINNED_BASELINE
 assert(parse(text,&c)&&!strcmp(c.filter,p31));
#else
 assert(!parse(text,&c));
#endif
 snprintf(text,sizeof(text),"Filter=%s\nFilter=\n",p32);assert(!parse(text,&c));
 snprintf(text,sizeof(text),"Filter=%s\nFilter=SHORT\nFilter=%s\nFILTER=OK //comment\r\n",p32,p32);assert(parse(text,&c)&&!strcmp(c.filter,"OK"));
 assert(!parse("Track=track\n",&c));assert(!parse("Filter= \t\r\n",&c));
 /* Actual scanner sees invalid clipped-prefix category before valid one. */
 reset();strcpy(root,"school");strcpy(root_files[0],"bad.dst");strcpy(root_files[1],"good.dst");nr=2;
 snprintf(bad_text,sizeof(bad_text),"Filter=%s\n",p32);strcpy(good_text,"Filter=A\n");
 strcpy(sub_dirs[0],"course");nd=1;snprintf(bad_lesson,sizeof(bad_lesson),"%sB.ds",p31);strcpy(sub_files[0],bad_lesson);strcpy(sub_files[1],"Aother.ds");nf=2;
 assert(ds_scan("root")==2&&ds_count()==2);
#ifdef PINNED_BASELINE
 assert(ds_categories()==2);assert(!strcmp(ds_entry(0)->category,"bad")&&strstr(ds_entry(0)->ds_path,bad_lesson));assert(!strcmp(ds_entry(1)->category,"good")&&strstr(ds_entry(1)->ds_path,"Aother.ds"));
 puts("baseline attaches clipped filter prefix to unintended lesson");
#else
 assert(ds_categories()==1);assert(!strcmp(ds_entry(0)->category,"good")&&!strcmp(ds_entry(1)->category,"good"));
 assert(strstr(ds_entry(0)->ds_path,bad_lesson)&&strstr(ds_entry(1)->ds_path,"Aother.ds"));
 puts("final filter bounds and following-category scanner passed");
#endif
 return 0;
}
