/* SPDX-License-Identifier: MPL-2.0 */
/* Unmodified production pool and reload bodies; all platform/catalogue seams faked. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { int matches,accepted; const char *classes; } CatalogItem;
typedef struct { int vehicle_count,track_count;CatalogItem vehicles[3]; } Catalog;
typedef struct { char file[64],path[64]; } Rfm;
typedef struct { int count; } Rfms;
typedef struct { char path[64]; } Career;
static Catalog cat,*g_cat=&cat;static Rfm series={{0},{0}};static Rfms g_rfms;static Career g_career;
static char g_game_root[64],g_upgrades_for[64];static int g_rfm=0,g_pool_valid,g_pool_mode=-1,*g_pool,g_pool_count,g_pool_cap;
static unsigned g_pool_gen,g_career_gen=1;static char *g_pool_filter;
static int recovered,new_count,match_calls,scan_calls,open_calls,remount_calls,order[16],norder;
static int scan_valid,scan_count,realloc_calls; static int *scan_pool; static char *scan_filter;
static void mark(int n){order[norder++]=n;}
static void *xmalloc(size_t n){void *p=malloc(n);if(!p)abort();return p;}
static void *xrealloc(void *p,size_t n){void *q=realloc(p,n);if(!q)abort();realloc_calls++;return q;}
static int car_in_pool(const CatalogItem *v,const char *f){(void)f;match_calls++;return v->matches;}
static int has_no_ai(const char *classes){(void)classes;return 0;}
static int content_vehicle_accepted(const CatalogItem *v){return v->accepted;}
static const Rfm *current_rfm(void){return g_rfm>=0?&series:NULL;}
static const Rfm *apps_rfm(void){return current_rfm();}
static void str_copy(char *out,size_t n,const char *s){snprintf(out,n,"%s",s);}
static uint64_t thread_now_us(void){return 100;}
static int plat_mods_disabled(void){return 0;}
static void apps_log(const char *s){(void)s;}
static void modfs_remount(const char *root,int disabled,const char *path,void (*log)(const char *)){(void)root;(void)disabled;(void)path;(void)log;remount_calls++;mark(1);}
static void career_save(Career *c){(void)c;mark(2);}
static void career_close(Career *c){(void)c;mark(3);}
static void content_scan(const char *s){(void)s;mark(4);scan_calls++;scan_valid=g_pool_valid;scan_count=g_pool_count;scan_pool=g_pool;scan_filter=g_pool_filter;memset(&cat,0,sizeof(cat));cat.vehicle_count=new_count;if(new_count>1)cat.vehicles[1].matches=1;}
static void rfm_scan(const char *s,Rfms *r){(void)s;mark(5);r->count=recovered;series.file[0]=0;}
static int rfm_find(const Rfms *r,const char *file){(void)r;mark(6);if(strcmp(file,"prior.rfm"))abort();return recovered?0:-1;}
static void deals_build(void){mark(7);}
static void sound_files_changed(void){mark(8);}
/* open_mod is intentionally partial: actual end-of-call generation bump only. */
static void open_mod(int index){(void)index;mark(9);open_calls++;g_career_gen++;}
#include "pool.inc"
#include "reload.inc"
static void check(int b,const char *s){if(!b){fprintf(stderr,"FAIL %s\n",s);exit(1);}}
static void seed(void){g_rfm=0;g_pool_valid=0;cat.vehicle_count=3;cat.vehicles[0].matches=1;cat.vehicles[1].matches=0;cat.vehicles[2].matches=1;strcpy(series.file,"prior.rfm");strcpy(series.path,"path");strcpy(g_career.path,"career");g_upgrades_for[0]='x';pool_make("GT",0);check(g_pool_count==2 && g_pool[0]==0 && g_pool[1]==2,"seed pool");norder=0;}
static void check_order(int with_open){static const int expected[]={1,2,3,4,5,6,7,8,9};int i;check(norder==(with_open?9:8),"event count");for(i=0;i<norder;i++)check(order[i]==expected[i],"source ordering");}
int main(void){int before,old_realloc;unsigned gen;int *old_pool;char *old_filter;
 seed();new_count=2;recovered=0;gen=g_career_gen;before=match_calls;old_pool=g_pool;old_filter=g_pool_filter;old_realloc=realloc_calls;lists_reload_ex("case",1);check_order(0);
 check(scan_calls==1 && remount_calls==1 && open_calls==0 && g_rfm==-1 && g_career_gen==gen && !g_pool_valid && g_pool_count==0 && g_upgrades_for[0]==0,"missing reload invalidates");
 check(!scan_valid && scan_count==0 && scan_pool==old_pool && scan_filter==old_filter,"pool cleared before scan with storage retained");
 pool_make("GT",0);check(match_calls==before+2 && g_pool_count==1 && g_pool[0]==1 && g_pool==old_pool && realloc_calls==old_realloc,"same key rebuild and pool allocation reuse");
 seed();g_rfm=-1;new_count=2;recovered=0;gen=g_career_gen;before=match_calls;lists_reload_ex("case",0);
 check(norder==6 && order[0]==2 && order[1]==3 && order[2]==4 && order[3]==5 && order[4]==7 && order[5]==8,"no-prior-rfm ordering skips remount and lookup");
 check(!scan_valid && scan_count==0 && !g_pool_valid && g_pool_count==0,"no-prior-rfm invalidated before scan");
 pool_make("GT",0);check(g_career_gen==gen && match_calls==before+2 && g_pool_count==1 && g_pool[0]==1,"no-prior-rfm rebuild");
 seed();new_count=2;recovered=1;gen=g_career_gen;before=match_calls;lists_reload_ex("case",1);check_order(1);
 check(open_calls==1 && g_rfm==0 && g_career_gen==gen+1 && !scan_valid && scan_count==0,"rediscovered fake open generation and pre-scan clear");pool_make("GT",0);
 check(match_calls==before+2 && g_pool_count==1 && g_pool[0]==1,"rediscovered rebuild");
 seed();new_count=0;recovered=0;lists_reload_ex("case",1);check_order(0);check(!scan_valid && scan_count==0 && g_pool_count==0,"empty catalogue pre-scan clear");
 pool_make("GT",0);check(g_pool_count==0 && g_pool_valid,"empty fallback");
 seed();new_count=2;recovered=0;lists_reload_ex("case",1);cat.vehicles[1].matches=0;cat.vehicles[1].accepted=1;
 pool_make("GT",0);check(g_pool_count==1 && g_pool[0]==1,"no-rfm accepted fallback after reload");
 cat.vehicles[1].accepted=0;g_pool_valid=0;pool_make("GT",0);check(g_pool_count==2 && g_pool[0]==0 && g_pool[1]==1,"no-rfm all fallback");
 free(g_pool_filter);free(g_pool);puts("PASS production reload/pool bodies with controlled seams");return 0;
}
