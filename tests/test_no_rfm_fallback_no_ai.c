/* SPDX-License-Identifier: MPL-2.0 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include FIELD_SOURCE
Catalog *g_cat;
unsigned g_career_gen;
static Rfm rfm;static int rfm_on;
const Rfm *current_rfm(void){return rfm_on?&rfm:NULL;}
int content_vehicle_accepted(const CatalogItem *c){return c->accepted;}
static void check(int ok,const char *what){if(!ok){fprintf(stderr,"FAIL %s\n",what);exit(1);}}
static int has(int n){int i;for(i=0;i<g_pool_count;i++)if(g_pool[i]==n)return 1;return 0;}
static void fresh(void){g_career_gen++;pool_make("UNMATCHED",0);}
int main(void){
 Catalog cat={0};CatalogItem cars[7]={{0}};int i;
 const char *classes[]={"GT","NO_AI","nO_aI,GT","NotAI","X|NO_AI",NULL,"x\tNo_Ai"};
 cat.vehicles=cars;cat.vehicle_count=7;g_cat=&cat;
 for(i=0;i<7;i++){cars[i].classes=classes[i];cars[i].accepted=1;}
 fresh();
#ifdef PINNED_BASELINE
 check(g_pool_count==7&&has(1)&&has(2)&&has(6),"baseline accepted fallback admits NO_AI");
#else
 check(g_pool_count==4&&g_pool[0]==0&&g_pool[1]==3&&g_pool[2]==4&&g_pool[3]==5,"accepted fallback order and token decoys");
#endif
 for(i=0;i<7;i++)cars[i].accepted=0;cars[1].accepted=1;fresh();
#ifdef PINNED_BASELINE
 check(g_pool_count==1&&has(1),"baseline accepted-only NO_AI");
#else
 check(g_pool_count==0,"accepted-only NO_AI forbids second pass");
#endif
 cars[1].accepted=0;fresh();
#ifdef PINNED_BASELINE
 check(g_pool_count==7&&has(1),"baseline no accepted falls back all");
#else
 check(g_pool_count==4&&g_pool[0]==0&&g_pool[1]==3&&g_pool[2]==4&&g_pool[3]==5,"unaccepted fallback excludes NO_AI");
#endif
 for(i=0;i<7;i++)cars[i].classes="no_ai";fresh();
#ifdef PINNED_BASELINE
 check(g_pool_count==7,"baseline all NO_AI");
#else
 check(g_pool_count==0,"all NO_AI empty");
#endif
 cat.vehicle_count=0;fresh();check(g_pool_count==0,"empty catalogue");
 cat.vehicle_count=2;cars[0].classes="GT";cars[0].accepted=1;cars[1].classes="NO_AI";cars[1].accepted=1;
 rfm_on=1;fresh();check(g_pool_count==0,"present rFm no fallback");
 g_career_gen++;pool_make("GT",0);check(g_pool_count==1&&g_pool[0]==0,"ordinary matching excludes NO_AI");
 rfm_on=0;g_career_gen++;pool_make("GT",0);check(g_pool_count==1,"matching no-rFm pool unchanged");
 cars[0].classes="NO_AI";pool_make("GT",0);check(g_pool_count==1,"cache retains old state until invalidated");
 g_career_gen++;pool_make("GT",0);
#ifdef PINNED_BASELINE
 check(g_pool_count==2,"baseline invalidated fallback");
#else
 check(g_pool_count==0,"invalidated fallback empty");
#endif
 free(g_pool);free(g_pool_filter);puts("synthetic no-rFm fallback matrix passed");return 0;
}
