/* SPDX-License-Identifier: MPL-2.0 */
/* Test-only staged design using production catalogue/matcher bodies, not production pool state. */
#define main original_notai_fixture_main
#include "test_notai_pool_discriminator.c"
#undef main

typedef enum { MODEL_ERROR=-1, MODEL_EMPTY=0, MODEL_READY=1 } ModelStatus;
typedef struct { int visible[16], count, valid, fallback_calls, no_rfm; unsigned generation; char key[2048]; } Model;
static ModelStatus staged(Model *m,const char *filter,int no_rfm,int fail_at) {
    int stage[16],n=0,eligible=0;char expr[2056];
    if(m->valid && m->generation==g_career_gen && m->no_rfm==no_rfm && !strcmp(m->key,filter))return m->count?MODEL_READY:MODEL_EMPTY;
    m->count=0;m->valid=0;
    if(g_cat->vehicle_count<0 || g_cat->vehicle_count>16)return MODEL_ERROR;
    int written=snprintf(expr,sizeof(expr),"%s !NO_AI",*filter?filter:"*");
    if(written<0 || (size_t)written>=sizeof(expr) || strlen(filter)>=sizeof(m->key))return MODEL_ERROR;
    for(int i=0;i<g_cat->vehicle_count;i++){
        CatalogItem *c=&g_cat->vehicles[i];int matches=0;
        if(!content_vehicle_accepted(c)||has_no_ai(c->classes))continue;
        if(eligible++==fail_at)return MODEL_ERROR;
        if(rfm_filter_match_checked(expr,c->classes,&matches)!=RFM_MATCH_OK)return MODEL_ERROR;
        if(matches){if(n>=16)return MODEL_ERROR;stage[n++]=i;}
    }
    if(!n && no_rfm){
        m->fallback_calls++;
        for(int i=0;i<g_cat->vehicle_count;i++)if(content_vehicle_accepted(&g_cat->vehicles[i]))stage[n++]=i;
        if(!n)for(int i=0;i<g_cat->vehicle_count;i++)stage[n++]=i;
    }
    memcpy(m->visible,stage,(size_t)n*sizeof(*stage));m->count=n;strcpy(m->key,filter);
    m->generation=g_career_gen;m->no_rfm=no_rfm;m->valid=1;
    return n?MODEL_READY:MODEL_EMPTY;
}
int main(void){
 Catalog cat={0};CatalogItem cars[4]={{0}};Model m={0};char retained[2048],long_filter[600];int checked_match=0;
 const char *props[]={"FULL","2009 NotAI","FULL","FULL NO_AI"};
 const char *paths[]={"GameData/Vehicles/a.veh","GameData/Vehicles/b.veh","GameData/Vehicles/c.veh","GameData/Vehicles/d.veh"};
 expect(fgets(retained,sizeof(retained),stdin)!=NULL,"retained filter");retained[strcspn(retained,"\r\n")]=0;
 cat.vehicles=cars;cat.vehicle_count=4;g_cat=&cat;
 for(int i=0;i<4;i++){cars[i].path=paths[i];cars[i].classes=props[i];cars[i].ref_need=999;}
 strcpy(rfm.vehicle_filter,"*");accept_vehicles(&cat,"GameData/Vehicles",&rfm);
 expect(staged(&m,"FULL",0,-1)==MODEL_READY && m.count==2 && m.valid,"initial complete success");
 expect(staged(&m,"FULL",0,0)==MODEL_READY && m.count==2,"matching cache avoids rebuild");
 g_career_gen++;
 expect(staged(&m,"FULL",0,1)==MODEL_ERROR && !m.valid && m.count==0,"generation change invalidates cached pool on error");
 expect(staged(&m,"FULL",0,-1)==MODEL_READY && m.count==2,"generation retry succeeds");
 for(int fail=0;fail<3;fail++){
  int fallback_before=m.fallback_calls;
  expect(staged(&m,retained,1,fail)==MODEL_ERROR,"first/middle/last checked error");
  expect(!m.valid && m.count==0 && m.fallback_calls==fallback_before,"no partial/stale/fallback publication");
  expect(staged(&m,retained,0,-1)==MODEL_READY && m.count==3 && m.valid,"successful full retry");
  expect(m.visible[0]==0 && m.visible[1]==1 && m.visible[2]==2,"retained 74-term selection/order");
  expect(staged(&m,"FULL",0,-1)==MODEL_READY && m.count==2,"reestablish prior cached pool");
 }
 expect(staged(&m,"NOT_PRESENT",0,-1)==MODEL_EMPTY && m.count==0 && m.valid,"valid empty distinct from error");
 expect(staged(&m,"NOT_PRESENT_2",1,-1)==MODEL_READY && m.count==4 && m.fallback_calls==1,"intentional no-rFm fallback");
 /* Catalogue admission still uses the legacy capped matcher before this model. */
 strcpy(long_filter,"FULL");for(int i=0;i<47;i++)strcat(long_filter,"|X");strcat(long_filter,"|2009");
 strcpy(rfm.vehicle_filter,long_filter);accept_vehicles(&cat,"GameData/Vehicles",&rfm);
 expect(!cars[1].accepted && rfm_filter_match_checked(long_filter,cars[1].classes,&checked_match)==RFM_MATCH_OK && checked_match,
        "legacy admission removes a candidate the checked matcher would accept");
 m.valid=0;expect(staged(&m,long_filter,0,-1)==MODEL_READY && m.count==2,"checked pool cannot recover rejected catalogue candidate");
 for(int i=0;i<4;i++)cars[i].accepted=0;
 expect(staged(&m,"EMPTY_FALLBACK",1,-1)==MODEL_READY && m.count==4,"no-rFm fallback to all when none accepted");
 puts("PASS test-only staged pool transition; production callers unchanged");return 0;
}
