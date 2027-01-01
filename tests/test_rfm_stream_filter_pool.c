/* SPDX-License-Identifier: MPL-2.0 */
/* Actual pool and catalogue-admission bodies; candidate-only field is test-generated. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int stream_filter_prototype(const char *, const char *);
static int candidate_calls;
#ifdef STREAM_CANDIDATE
static int pool_candidate_match(const char *f, const char *p) { candidate_calls++; return stream_filter_prototype(f,p); }
#endif
#include "field_under_test.c"
Catalog *g_cat;
unsigned g_career_gen;
static Rfm rfm;
static int rfm_on = 1;
const Rfm *current_rfm(void) { return rfm_on ? &rfm : NULL; }
static int g_acc_listed,g_acc_count,g_acc_long,g_acc_same,g_acc_class,g_acc_refs,g_acc_pace;
#include "admission.inc"
static void need(int condition, const char *what) { if (!condition) { fprintf(stderr,"synthetic pool FAIL %s\n",what); exit(2); } }
static int has(int v) { for(int i=0;i<g_pool_count;i++) if(g_pool[i]==v) return 1; return 0; }
int main(void) {
    Catalog cat={0}; CatalogItem cars[7]={{0}}; char retained[2048], filter[1024];
    const char *properties[]={"2009 NotAI","2009 NO_AI","FULL","2009 NotAIExtra","2009 X|NO_AI","PACECAR","2009 nO_aI"};
    const char *paths[]={"GameData/Vehicles/a.veh","GameData/Vehicles/b.veh","GameData/Vehicles/c.veh","GameData/Vehicles/d.veh","GameData/Vehicles/e.veh","GameData/Vehicles/f.veh","GameData/Vehicles/g.veh"};
    need(fgets(retained,sizeof(retained),stdin)!=NULL,"input"); retained[strcspn(retained,"\r\n")]=0;
    cat.vehicles=cars; cat.vehicle_count=7; g_cat=&cat;
    for(int i=0;i<7;i++) { cars[i].classes=properties[i];cars[i].path=paths[i];cars[i].ref_need=999; }
    strcpy(rfm.vehicle_filter,"*"); accept_vehicles(&cat,"GameData/Vehicles",&rfm);
    for(int i=0;i<7;i++) need(cars[i].accepted,"actual admission wildcard");
    pool_make(retained,0);
#ifdef STREAM_CANDIDATE
    need(has(0) && has(3) && has(4) && has(2),"late 2009 term in candidate pool");
#else
    need(!has(0) && !has(3) && !has(4) && has(2),"legacy omits late term");
#endif
    need(!has(1) && !has(6),"NO_AI exclusions");
    int calls_before = candidate_calls; int count_before = g_pool_count;
    pool_make(retained,0); need(candidate_calls==calls_before && g_pool_count==count_before,"same-key cache hit");
    pool_make(retained,1); need(g_pool_mode==1 && g_pool_count==count_before,"championship mode rebuild");
#ifdef STREAM_CANDIDATE
    need(candidate_calls>calls_before,"candidate called on mode rebuild");
#endif
    strcpy(rfm.vehicle_filter,"2009"); accept_vehicles(&cat,"GameData/Vehicles",&rfm);
    g_career_gen++; pool_make(retained,0); need(!has(2),"catalogue exclusion remains upstream");
    rfm_on=0; accept_vehicles(&cat,"GameData/Vehicles",NULL); g_career_gen++;
    pool_make("UNMATCHED",0); need(g_pool_count==5 && !has(1) && !has(6),"no-rFm fallback excludes accepted NO_AI");
    strcpy(filter,"*"); for(int i=0;i<48;i++) strcat(filter,"|X"); strcat(filter," !2009");
    rfm_on=1; strcpy(rfm.vehicle_filter,"*"); accept_vehicles(&cat,"GameData/Vehicles",&rfm); g_career_gen++;
    pool_make(filter,0);
#ifdef STREAM_CANDIDATE
    need(!has(0) && !has(3) && !has(4),"late veto candidate");
#else
    need(has(0) && has(3) && has(4),"late veto legacy omitted");
#endif
    puts("POOL synthetic admission/cache/championship/fallback/late-terms PASS");
    return 0;
}
