/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define DS_MAX_ENTRIES 8
typedef struct {char name[96],track[64],car[128],filter[32],txt_path[256];} DsCategory;
typedef struct {char title[128];} DsEntry;
typedef struct {struct {int is_dir;} st;char name[96];} PlatDirEntry;
static DsEntry g_entries[DS_MAX_ENTRIES];static int g_entry_count,g_cat_count,g_scanned,g_pick;
#ifndef PINNED_BASELINE
static int g_scan_early_failed;static unsigned g_scan_attempt_generation;
#endif
static unsigned generation=1;static int resolve_calls,opens,reads,closes,parse_calls,sub_calls;
static int resolve_fail,first_open_fail,second_open_fail,first_read_fail,parse_fail,empty_dir,bump_during_resolve,bump_during_open,two_lessons,sub_fail;
static unsigned modfs_generation(void){return generation;}
static int resolve_from(const char *root,const char *rel,char *out,size_t n){(void)root;(void)rel;resolve_calls++;if(bump_during_resolve){generation++;bump_during_resolve=0;}if(resolve_fail)return 0;snprintf(out,n,"school");return 1;}
static int plat_dir_open(const char *p){assert(!strcmp(p,"school"));opens++;if(opens%2==1){if(bump_during_open){generation++;bump_during_open=0;}return first_open_fail?-1:1;}return second_open_fail?-1:2;}
static int plat_dir_read(int fd,PlatDirEntry *de){reads++;if(first_read_fail&&fd==1)return -1;if(empty_dir)return 0;memset(de,0,sizeof(*de));if(fd==1&&reads==1){strcpy(de->name,"cat.dst");return 1;}if(fd==2&&reads==3){strcpy(de->name,"course");de->st.is_dir=1;return 1;}return 0;}
static int plat_dir_close(int fd){(void)fd;closes++;return 0;}
static int str_ends_ci(const char *s,const char *suffix){size_t a=strlen(s),b=strlen(suffix);return a>=b&&!strcasecmp(s+a-b,suffix);}
static int parse_dst(const char *p,DsCategory *cat){(void)p;parse_calls++;if(parse_fail)return 0;memset(cat,0,sizeof(*cat));strcpy(cat->name,"cat");strcpy(cat->filter,"lesson");return 1;}
static const char *path_base(const char *p){const char *s=strrchr(p,'/');return s?s+1:p;}
static void path_stem(const char *p,char *out,size_t cap){const char *dot=strrchr(p,'.');snprintf(out,cap,"%.*s",(int)(dot?dot-p:(ptrdiff_t)strlen(p)),p);}
static void scan_subdir_for_cats(const char *dir,const DsCategory *cats,int n){assert(!strcmp(dir,"school/course"));sub_calls++;if(n>0&&!sub_fail){assert(!strcmp(cats[0].filter,"lesson"));strcpy(g_entries[g_entry_count++].title,"lesson");if(two_lessons)strcpy(g_entries[g_entry_count++].title,"second");}}
static int cmp_entry(const void *a,const void *b){return strcmp(((const DsEntry*)a)->title,((const DsEntry*)b)->title);}
static void ds_log(const char *fmt,...){(void)fmt;}
#include "body.inc"
static void reset(void){memset(g_entries,0,sizeof(g_entries));g_entry_count=g_cat_count=g_scanned=g_pick=0;
#ifndef PINNED_BASELINE
 g_scan_early_failed=0;g_scan_attempt_generation=0;
#endif
 generation=1;resolve_calls=opens=reads=closes=parse_calls=sub_calls=0;resolve_fail=first_open_fail=second_open_fail=first_read_fail=parse_fail=empty_dir=bump_during_resolve=bump_during_open=two_lessons=sub_fail=0;}
static void rearm_io(void){opens=reads=0;}
static void initial_failure(int at_open){
 reset();resolve_fail=!at_open;first_open_fail=at_open;
 assert(!ds_scan(NULL)&&!ds_scan("")&&!resolve_calls&&!g_scanned);
 assert(ds_scan("root")==0&&g_scanned&&g_entry_count==0);assert(resolve_calls==1);
 assert(!ds_scan(NULL)&&!ds_scan("")&&resolve_calls==1);
 resolve_fail=first_open_fail=0;rearm_io();assert(ds_scan("root")==0&&resolve_calls==1);
 generation++;rearm_io();
#ifdef PINNED_BASELINE
 assert(ds_scan("root")==0&&resolve_calls==1);
#else
 assert(ds_scan("root")==1&&resolve_calls==2&&ds_categories()==1&&ds_entry(0)&&!strcmp(ds_entry(0)->title,"lesson"));
#endif
}
int main(void){
 initial_failure(0);initial_failure(1);
#ifndef PINNED_BASELINE
 reset();resolve_fail=1;assert(!ds_scan("root")&&resolve_calls==1);generation++;assert(!ds_scan("root")&&resolve_calls==2);assert(!ds_scan("root")&&resolve_calls==2);generation++;resolve_fail=0;rearm_io();assert(ds_scan("root")==1&&resolve_calls==3);
 reset();resolve_fail=1;bump_during_resolve=1;assert(!ds_scan("root")&&generation==2&&resolve_calls==1);resolve_fail=0;rearm_io();assert(ds_scan("root")==1&&resolve_calls==2);
 reset();first_open_fail=1;bump_during_open=1;assert(!ds_scan("root")&&generation==2);first_open_fail=0;rearm_io();assert(ds_scan("root")==1&&resolve_calls==2);
 reset();empty_dir=1;assert(!ds_scan("root"));generation++;empty_dir=0;rearm_io();assert(!ds_scan("root")&&resolve_calls==1);
 reset();two_lessons=1;assert(ds_scan("root")==2);ds_set_pick(1);generation++;rearm_io();assert(ds_scan("other")==2&&resolve_calls==1&&ds_pick()==1&&!strcmp(ds_entry(0)->title,"lesson")&&!strcmp(ds_entry(1)->title,"second"));
 reset();first_read_fail=1;assert(!ds_scan("root"));generation++;first_read_fail=0;rearm_io();assert(!ds_scan("root")&&resolve_calls==1);
 reset();parse_fail=1;assert(!ds_scan("root"));generation++;parse_fail=0;rearm_io();assert(!ds_scan("root")&&resolve_calls==1);
 reset();sub_fail=1;assert(!ds_scan("root")&&sub_calls==1);generation++;sub_fail=0;rearm_io();assert(!ds_scan("root")&&resolve_calls==1);
 reset();second_open_fail=1;assert(!ds_scan("root"));assert(ds_categories()==1);generation++;second_open_fail=0;rearm_io();assert(!ds_scan("root")&&resolve_calls==1);
 puts("school early-failure generation retry matrix passed");
#else
 puts("baseline early scan failures remained cached across generation");
#endif
 return 0;
}
