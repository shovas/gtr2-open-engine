/* SPDX-License-Identifier: MPL-2.0 */
/* Unmodified pool_make with deterministic catalog, matcher and allocators. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { int accepted, matches; const char *classes; } CatalogItem;
typedef struct { int vehicle_count; CatalogItem vehicles[3]; } Catalog;
static Catalog catalog, *g_cat=&catalog;
static int g_pool_valid,g_pool_mode=-1,*g_pool,g_pool_count,g_pool_cap;
static unsigned g_pool_gen,g_career_gen=1;
static char *g_pool_filter;
static int allocs,reallocs,frees,match_calls,accept_calls,rfm=1;
static void *xmalloc(size_t n){void *p=malloc(n);if(!p)abort();allocs++;return p;}
static void *xrealloc(void *p,size_t n){void *q=realloc(p,n);if(!q)abort();reallocs++;return q;}
static void counted_free(void *p){if(p)frees++;free(p);}
static int car_in_pool(const CatalogItem *c,const char *filter){(void)filter;match_calls++;return c->matches;}
static int has_no_ai(const char *classes){(void)classes;return 0;}
static int content_vehicle_accepted(const CatalogItem *c){accept_calls++;return c->accepted;}
static const void *current_rfm(void){return rfm ? &catalog : NULL;}
#define free counted_free
#include "pool.inc"
#undef free
static void check(int ok,const char *msg){if(!ok){fprintf(stderr,"FAIL %s\n",msg);exit(1);}}
int main(void){
 char *old_cache;int *old_pool;int before;
 catalog.vehicle_count=3;catalog.vehicles[0].matches=1;catalog.vehicles[2].matches=1;
 pool_make("GT",0);
 check(g_pool_valid && g_pool_gen==1 && g_pool_mode==0 && !strcmp(g_pool_filter,"GT") && g_pool_count==2 && g_pool[0]==0 && g_pool[1]==2,"initial state");
 check(allocs==2 && reallocs==1 && frees==1 && match_calls==3,"initial ownership");
 old_cache=g_pool_filter;old_pool=g_pool;pool_make("GT",0);
 check(g_pool_filter==old_cache && g_pool==old_pool && allocs==2 && reallocs==1 && frees==1 && match_calls==3,"same key hit");
 pool_make("OTHER",0);check(g_pool==old_pool && !strcmp(g_pool_filter,"OTHER") && allocs==4 && frees==3 && match_calls==6 && g_pool_count==2,"changed filter rebuild");
 g_career_gen++;pool_make("OTHER",0);
 check(g_pool_gen==2 && allocs==6 && frees==5 && match_calls==9,"generation rebuild");
 pool_make("OTHER",1);
 check(g_pool_mode==1 && allocs==8 && frees==7 && match_calls==12,"mode rebuild");
 old_cache=g_pool_filter;g_cat=NULL;before=allocs;pool_make("OTHER",1);
 check(g_pool_filter==old_cache && g_pool_count==2 && allocs==before,"null catalog same key hit");
 pool_make("MISS",1);check(g_pool_filter==old_cache && g_pool_count==2 && g_pool_valid && allocs==before,"null catalog changed key retains old cache");
 g_cat=&catalog;rfm=0;catalog.vehicles[0].matches=catalog.vehicles[2].matches=0;catalog.vehicles[1].accepted=1;
 pool_make("NONE",0);check(g_pool_count==1 && g_pool[0]==1 && accept_calls==3,"no rfm accepted fallback");
 catalog.vehicles[1].accepted=0;g_career_gen++;pool_make("NONE",0);
 check(g_pool_count==3 && g_pool[0]==0 && g_pool[1]==1 && g_pool[2]==2 && accept_calls==6,"no rfm all fallback");
 old_cache=g_pool_filter;rfm=1;pool_make("NONE",0);
 check(g_pool_filter==old_cache && g_pool_count==3,"rfm alone not a cache key in isolated body");
 g_pool_valid=0;pool_make("NONE",0);check(g_pool_count==0 && g_pool_valid,"invalidated empty with rfm");
 g_pool_valid=0;pool_make(NULL,0);
 check(!strcmp(g_pool_filter,"") && g_pool_count==0,"null filter cached as empty");
 old_cache=g_pool_filter;before=allocs;pool_make("",0);
 check(g_pool_filter==old_cache && allocs==before && g_pool_count==0,"valid empty cache hit");
 pool_make("*",0);check(!strcmp(g_pool_filter,"*") && allocs==before+2 && g_pool_count==0,"star has distinct raw cache key");
 counted_free(g_pool_filter);counted_free(g_pool);check(frees==allocs+reallocs,"owned allocations released");
 puts("PASS production pool_make synthetic lifecycle");return 0;
}
