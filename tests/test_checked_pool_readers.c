/* SPDX-License-Identifier: MPL-2.0 */
/* Current unmodified bodies; fake pool/row/draw, not a proposed implementation. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { char path[24], label[24], stem[24]; } CatalogItem;
typedef struct { CatalogItem vehicles[3]; } Catalog;
typedef struct { char selected; } Row;
static Catalog cat, *g_cat = &cat;
static int g_pool[3],g_pool_count,g_opp_list_pick,g_rf_count,g_field_on,g_field_n,g_field_champ,g_game_mode;
static CatalogItem *g_rf_item[3];
static int g_field[8]; static char g_field_name[8][24];
static int outcome, fallback, calls, rows, room, draws, requested=2, replay, private_day;
static Row row[3];
#define GAME_MODE_PRACTICE 0
#define ROW_LEAF 1
/* 0=success, 1=legitimate empty, 2=injected error; 3=error retaining old count.
   No-rFm fallback is simulated, not an actual catalogue or pool_make test. */
static void pool_fill(void) { calls++; if(outcome==0 || (outcome==1 && fallback)) {g_pool_count=2;g_pool[0]=0;g_pool[1]=1;} else if(outcome!=3) g_pool_count=0; }
static Row *push_row(const char *s,int type,int a,int n){(void)s;(void)type;(void)a;(void)n;return &row[rows++];}
static int replay_field_on(void){return replay;}
static float settings_value(const char *s,float d){(void)s;(void)d;return (float)private_day;}
static int mode_opponents(void){return requested;}
static void *xmalloc(size_t n){void *p=malloc(n);if(!p)abort();return p;}
static const char *apps_vehicle_path(void){return "player";}
static void field_room(int n){(void)n;room++;}
/* Actual draw's empty-pool early return; nonempty deterministic fake, not its algorithm. */
static int draw_from_pool(int n,const char *const *t,int nt,int *out){(void)n;(void)t;(void)nt;draws++;if(!g_pool_count)return 0;*out=g_pool[0];return 1;}
static const char *veh_driver(const CatalogItem *v){return v->label;}
static void str_copy(char *d,size_t n,const char *s){snprintf(d,n,"%s",s);}
#include "list.inc"
#include "count.inc"
#include "add.inc"
#include "nth.inc"
#include "file.inc"
static void check(int v,const char *s){if(!v){fprintf(stderr,"FAIL %s\n",s);exit(1);}}
static void clear(void){calls=rows=room=draws=0; memset(row,0,sizeof(row));}
int main(void){
 strcpy(cat.vehicles[0].label,"A");strcpy(cat.vehicles[1].label,"B");strcpy(cat.vehicles[0].path,"a");strcpy(cat.vehicles[1].path,"b");
 g_game_mode=1;g_opp_list_pick=1;outcome=0;rows_opponent_cars();check(rows==2 && row[1].selected,"successful list");
 clear();outcome=2;rows_opponent_cars();check(rows==0&&calls==1,"hidden error clear list");
 clear();outcome=1;rows_opponent_cars();check(rows==0,"empty list same as error");
 clear();outcome=0;pool_fill();outcome=3;rows_opponent_cars();check(rows==2,"stale count hypothetical visible");
 clear();outcome=2;check(apps_ai_count()==0,"hidden error count");outcome=1;check(apps_ai_count()==0,"empty count");check(ai_nth(0)==NULL,"empty pool has no AI item");
 outcome=0;requested=0;check(apps_ai_count()==0,"zero requested with nonempty pool");requested=2;
 outcome=1;fallback=1;check(apps_ai_count()==2 && ai_nth(1)==&cat.vehicles[1],"simulated no-rfm fallback");fallback=0;
 outcome=2;g_field_on=1;g_field_n=1;g_field[0]=0;g_field_champ=0;clear();
 check(ai_nth(1)==NULL && g_field_n==1 && calls==1 && room==1 && draws==1,"add AI hidden error preserves field count but allocates/draws");
 clear();check(ai_nth(1)==NULL && calls==1 && draws==1 && g_field_n==1,"repeated failed add attempts again");
 clear();check(apps_ai_file(1,NULL,0)==0 && calls==1 && draws==1,"file output guard follows add attempt");
 g_field_champ=1;clear();check(ai_nth(1)==NULL && calls==0 && room==0,"champ bypass");
 g_field_champ=0;outcome=0;clear();check(ai_nth(1)==&cat.vehicles[0] && g_field_n==2 && calls==1 && draws==1,"add AI success");
 clear();check(apps_ai_count()==2 && calls==0,"active field count bypass");
 g_field_on=0;replay=1;g_rf_count=1;g_rf_item[0]=&cat.vehicles[1];clear();check(apps_ai_count()==1 && ai_nth(0)==g_rf_item[0] && calls==0,"replay bypass");
 replay=0;g_game_mode=GAME_MODE_PRACTICE;private_day=1;clear();check(apps_ai_count()==0 && calls==0,"private day bypass");
 puts("PASS actual readers with synthetic pool seam");return 0;
}
