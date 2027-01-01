/* SPDX-License-Identifier: MPL-2.0 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../game/apps_field.c"
Catalog *g_cat;
unsigned g_career_gen;
static Rfm rfm;
static int rfm_on=1;
const Rfm *current_rfm(void) { return rfm_on ? &rfm : NULL; }
static int g_acc_listed,g_acc_count,g_acc_long,g_acc_same,g_acc_class,g_acc_refs,g_acc_pace;
#include "admission.inc"
static void expect(int b,const char *m){if(!b){fprintf(stderr,"FAIL %s\n",m);exit(1);}}
static int has(int x){for(int i=0;i<g_pool_count;i++)if(g_pool[i]==x)return 1;return 0;}
static void run_pool(const char *f){g_career_gen++;pool_make(f,0);}
int main(void){
    Catalog cat={0}; CatalogItem cars[7]={{0}}; char retained[2048],filter[1024];
    const char *properties[]={"2009 NotAI","2009 NO_AI","FULL","2009 NotAIExtra","2009 X|NO_AI","PACECAR","2009 nO_aI"};
    const char *paths[]={"GameData/Vehicles/a.veh","GameData/Vehicles/b.veh","GameData/Vehicles/c.veh","GameData/Vehicles/d.veh","GameData/Vehicles/e.veh","GameData/Vehicles/f.veh","GameData/Vehicles/g.veh"};
    expect(fgets(retained,sizeof(retained),stdin)!=NULL,"retained input read");retained[strcspn(retained,"\r\n")]=0;
    cat.vehicles=cars;cat.vehicle_count=7;g_cat=&cat;
    for(int i=0;i<7;i++){cars[i].classes=properties[i];cars[i].path=paths[i];cars[i].ref_need=999;}
    strcpy(rfm.vehicle_filter,"2009");accept_vehicles(&cat,"GameData/Vehicles",&rfm);
    expect(cars[0].accepted && cars[1].accepted && !cars[2].listed && cars[5].listed && !cars[5].accepted,"actual 2009 rFm admission and separate PACECAR list");
    run_pool("*");expect(has(0)&&!has(1)&&!has(2)&&has(3)&&has(4)&&!has(5)&&!has(6),"pool wildcard over restricted admission");
    strcpy(rfm.vehicle_filter,"*");accept_vehicles(&cat,"GameData/Vehicles",&rfm);
    for(int i=0;i<7;i++)expect(cars[i].accepted,"wildcard catalog acceptance");
    run_pool("*");expect(has(0)&&!has(1)&&has(2)&&has(3)&&has(4)&&has(5)&&!has(6),"present rFm wildcard pool exact exclusion");
    run_pool(retained);expect(!has(0)&&!has(1)&&has(2),"retained long filter cap omits late 2009/NotAI");
    strcpy(filter,"FULL");for(int i=0;i<46;i++)strcat(filter,"|X");strcat(filter,"|2009");
    run_pool(filter);expect(has(0)&&!has(1)&&has(2)&&has(3)&&has(4),"48th positive term selected and NO_AI excluded");
    strcpy(filter,"FULL");for(int i=0;i<47;i++)strcat(filter,"|X");strcat(filter,"|2009");
    run_pool(filter);expect(!has(0)&&!has(1)&&has(2)&&!has(3)&&!has(4),"49th positive term omitted");
    cars[0].path="GameData/Teams/TrackVehicles/Safetycar/SafetyCar.car";
    strcpy(rfm.vehicle_filter,"2009");accept_vehicles(&cat,"GameData/Vehicles",&rfm);
    expect(!cars[0].listed && !cars[0].accepted,"Teams candidate outside VehiclesDir excluded with restricted rFm filter");
    strcpy(rfm.vehicle_filter,"*");accept_vehicles(&cat,"GameData/Vehicles",&rfm);
    expect(cars[0].listed && cars[0].accepted,"Teams candidate accepted by wildcard catalogue branch");
    run_pool("*");expect(has(0),"accepted Teams candidate reaches wildcard pool");
    rfm_on=0;accept_vehicles(&cat,"GameData/Vehicles",NULL);
    expect(cars[0].listed && cars[0].accepted,"no-rFm wildcard catalogue admission of Teams candidate");
    run_pool("*");expect(has(0)&&!has(1)&&has(2),"no-rFm matching pool has no fallback");
    run_pool("UNMATCHED");expect(g_pool_count==5 && !has(1)&&!has(6),"no-rFm empty-pool fallback excludes NO_AI");
    puts("PASS synthetic actual catalogue admission and NotAI pool discriminator");return 0;
}
