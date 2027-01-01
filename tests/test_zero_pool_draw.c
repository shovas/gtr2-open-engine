/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "opponents.h"
typedef struct {const char *path,*classes;} CatalogItem;
typedef struct {CatalogItem *vehicles;} Catalog;
static Catalog cat,*g_cat=&cat;static int g_pool_count,*g_pool,logs;
static void apps_log(const char *s){assert(s);logs++;}
static void *xmalloc(size_t n){(void)n;abort();}
static const char *content_field(const CatalogItem *c,const char *k){(void)c;(void)k;abort();}
static const char *veh_driver(const CatalogItem *c){(void)c;abort();}
static void lookups_set(void){abort();}
static int draw_caps(OppCap *c,int n){(void)c;(void)n;abort();}
static const char *apps_vehicle_path(void){abort();}
static int talent_q(const char *d,float *q,void *c){(void)d;(void)q;(void)c;abort();}
int opponents_draw(const OppCandidate *c,int nc,int n,const char *const *t,int nt,const char *v,const OppCap *a,int na,OppTalent f,void *x,int *o){(void)c;(void)nc;(void)n;(void)t;(void)nt;(void)v;(void)a;(void)na;(void)f;(void)x;(void)o;abort();}
#include "draw.inc"
int main(void){int out=42;assert(draw_from_pool(1,NULL,0,&out)==0&&out==42&&logs==1);assert(draw_from_pool(0,NULL,0,&out)==0&&logs==1);g_cat=NULL;assert(draw_from_pool(1,NULL,0,&out)==0&&logs==1);puts("actual zero-pool draw early return passed");return 0;}
