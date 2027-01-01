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
static int read_file(const char *p,uint8_t **out,size_t *n){const char *content="Filter=L\nTrack=track\nCar=car\n";reads++;snprintf(last_read,sizeof(last_read),"%s",p);*n=strlen(content);*out=malloc(*n+1);assert(*out);memcpy(*out,content,*n+1);return 1;}
static void ds_log(const char *p,...){(void)p;}
void ds_stop(void){memset(&g_lesson,0,sizeof(g_lesson));memset(&g_status,0,sizeof(g_status));}
static int parse_ds_file(const char *p,const DsEntry *e,DsLesson *l){lesson_starts++;snprintf(last_lesson,sizeof(last_lesson),"%s",p);snprintf(l->title,sizeof(l->title),"%s",e->title);return 1;}
static void phys_clear_impact_max(void){}
/* Observation-only callback at the actual scanner-to-subdirectory boundary. */
static void fixture_observe_category(const DsCategory *cats,int n){category_seen=n;if(n)snprintf(observed_category_txt,sizeof(observed_category_txt),"%s",cats[0].txt_path);}
#include "bodies.inc"
static void reset(void){memset(g_entries,0,sizeof(g_entries));g_entry_count=g_cat_count=g_scanned=g_pick=g_scan_early_failed=0;g_scan_attempt_generation=0;generation=1;root[0]=0;nr=nd=nf=root_open_count=read_index=sub_index=reads=stats=opens=lesson_starts=stat_exists=category_seen=0;observed_category_txt[0]=0;last_read[0]=last_stat[0]=last_open[0]=last_lesson[0]=0;}
static void category(DsCategory *c,const char *name){memset(c,0,sizeof(*c));snprintf(c->name,sizeof(c->name),"%s",name);strcpy(c->filter,"L");strcpy(c->txt_path,"fallback.txt");}
int main(void){
 DsCategory c;char stem[140],name[120],sub[256],out[96],expected[512];size_t i;
 reset();category(&c,"Cat");fill(stem,95,'L');snprintf(name,sizeof(name),"%s.ds",stem);add_entry_from_ds(&c,"dir",name);
#ifdef PINNED_BASELINE
 assert(g_entry_count==1&&strlen(g_entries[0].title)>0);
 reset();category(&c,"Cat");fill(sub,251,'d');add_entry_from_ds(&c,sub,"L.ds");
 assert(g_entry_count==1&&strlen(g_entries[0].ds_path)==255&&stats==1);
 reset();fill(root,249,'r');strcpy(root_files[0],"ab.dst");strcpy(root_files[1],"a.dst");nr=2;ds_scan("root");assert(reads==2);
 puts("baseline publishes truncated lesson and reads clipped category path");
#else
 assert(g_entry_count==1&&strlen(g_entries[0].title)==101);assert(!strcmp(g_entries[0].txt_path,"fallback.txt"));
 fill(stem,96,'L');snprintf(name,sizeof(name),"%s.ds",stem);{int before=stats;add_entry_from_ds(&c,"dir",name);assert(g_entry_count==1&&stats==before);}
 category(&c,"12345678901234567890123456789");fill(stem,95,'L');snprintf(name,sizeof(name),"%s.ds",stem);add_entry_from_ds(&c,"dir",name);assert(g_entry_count==2&&strlen(g_entries[1].title)==127);
 category(&c,"123456789012345678901234567890");{int before=stats;add_entry_from_ds(&c,"dir",name);assert(g_entry_count==2&&stats==before);}
 category(&c,"Cat");fill(sub,250,'d');stats=0;add_entry_from_ds(&c,sub,"L.ds");assert(g_entry_count==3&&strlen(g_entries[2].ds_path)==255&&stats==0&&!strcmp(g_entries[2].txt_path,"fallback.txt"));
 fill(sub,251,'d');add_entry_from_ds(&c,sub,"L.ds");assert(g_entry_count==3&&stats==0);
 fill(sub,249,'d');stat_exists=1;add_entry_from_ds(&c,sub,"L.ds");assert(g_entry_count==4&&stats==1&&strlen(last_stat)==255&&!strcmp(last_stat,g_entries[3].txt_path));
 assert(ds_stem("folder/.ds",out,sizeof(out))&&!strcmp(out,".ds"));assert(ds_stem("x\\a.b.ds",out,sizeof(out))&&!strcmp(out,"a.b"));assert(ds_stem("noext",out,sizeof(out))&&!strcmp(out,"noext"));
 for(i=0;i<(size_t)g_entry_count;i++)assert(strlen(g_entries[i].title)<128&&strlen(g_entries[i].ds_path)<256);
 {int before=stats;g_entry_count=DS_MAX_ENTRIES;add_entry_from_ds(&c,"dir","L.ds");assert(g_entry_count==DS_MAX_ENTRIES&&stats==before);g_entry_count=4;}
 fill(expected,250,'d');strcat(expected,"/L.ds");assert(!lesson_starts);assert(ds_start(2,DS_MODE_ATTEMPT)&&lesson_starts==1&&!strcmp(last_lesson,expected)&&strlen(last_lesson)==255);
 /* A category path at 255 bytes is read; a 256-byte predecessor is not. */
 reset();fill(root,249,'r');strcpy(root_files[0],"ab.dst");strcpy(root_files[1],"a.dst");nr=2;assert(ds_scan("root")==0);snprintf(expected,sizeof(expected),"%s/a.dst",root);assert(reads==1&&strlen(last_read)==255&&!strcmp(last_read,expected)&&ds_categories()==1);
 /* Category stem boundary uses the full entry name, not a clipped basename. */
 reset();strcpy(root,"r");fill(stem,96,'A');snprintf(root_files[0],256,"%s.dst",stem);fill(stem,95,'A');snprintf(root_files[1],256,"%s.dst",stem);nr=2;ds_scan("root");assert(reads==1&&ds_categories()==1&&strlen(last_read)==101);
 /* A 250-byte root and dotfile .dst give a fitting category but overflowing optional .dst.txt. */
 reset();fill(root,250,'r');strcpy(root_files[0],".dst");nr=1;strcpy(sub_dirs[0],"d");nd=1;ds_scan("root");
 snprintf(expected,sizeof(expected),"%s/.dst",root);assert(reads==1&&!strcmp(last_read,expected)&&category_seen==1&&!observed_category_txt[0]&&!stats);
 /* Subdirectory path overflow is skipped, exact-fit following directory opened. */
 reset();fill(root,251,'r');strcpy(sub_dirs[0],"abcd");strcpy(sub_dirs[1],"abc");nd=2;ds_scan("root");snprintf(expected,sizeof(expected),"%s/abc",root);assert(opens==3&&strlen(last_open)==255&&!strcmp(last_open,expected));
 /* Full scanner: overflow lesson skipped, subsequent valid entry published. */
 reset();strcpy(root,"school");strcpy(root_files[0],"cat.dst");nr=1;strcpy(sub_dirs[0],"course");nd=1;fill(stem,96,'L');snprintf(sub_files[0],256,"%s.ds",stem);strcpy(sub_files[1],"L.ds");nf=2;assert(ds_scan("root")==1&&ds_count()==1&&ds_categories()==1&&!strcmp(ds_entry(0)->ds_path,"school/course/L.ds")&&!strcmp(ds_entry(0)->txt_path,"school/cat.txt"));
 puts("school discovery bounds and following entry passed");
#endif
 return 0;
}
