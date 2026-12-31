/* Production starting-vehicle token selection with fake ownership and random draw. */
#include "career.h"
#include "rfm.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
static int rand_calls,rand_value,adds,already_owned;
static char added[128];
static OwnedVehicle dummy;
static int game_rand(void){rand_calls++;return rand_value;}
OwnedVehicle *career_owned(Career *c,const char *p){(void)c;(void)p;return already_owned?&dummy:NULL;}
static OwnedVehicle *add_owned(Career *c,const char *path,int price,int free_vehicle){(void)c;assert(price==0&&free_vehicle==1);adds++;snprintf(added,sizeof(added),"%s",path);return &dummy;}
#include "starting_vehicle_body.inc"
static Rfm rfm;
static Career career;
static void reset(void){memset(&rfm,0,sizeof(rfm));rfm.starting_vehicle_count=1;rand_calls=rand_value=adds=already_owned=0;added[0]=0;}
static void run(const VehicleDeal *deals,int n){grant_starting_vehicles(&career,&rfm,deals,n);}
int main(void){char stem47[48],stem43[44],stem44[45],word[96];VehicleDeal deals[3]={{"prefix-car",stem47,0,0},{"suffix-car","Y",0,0},{"good-car","Good",0,0}};const char *only=getenv("STARTING_CASE");
 memset(stem47,'a',47);stem47[47]=0;memset(stem43,'b',43);stem43[43]=0;memset(stem44,'c',44);stem44[44]=0;
 if(only&&!strcmp(only,"prefix")){reset();snprintf(rfm.starting_vehicles[0],96,"%sY",stem47);run(deals,3);assert(!adds&&!rand_calls);return 0;}
 if(only&&!strcmp(only,"suffix")){reset();memset(word,'z',47);strcpy(word+47,"Good.veh");strcpy(rfm.starting_vehicles[0],word);run(deals,3);assert(!adds&&!rand_calls);return 0;}
 reset();strcpy(rfm.starting_vehicles[0],stem47);run(deals,3);assert(adds==1&&rand_calls==1&&!strcmp(added,"prefix-car"));
 reset();snprintf(rfm.starting_vehicles[0],96,"%sY",stem47);run(deals,3);assert(!adds&&!rand_calls);
 reset();memset(word,'z',47);strcpy(word+47,"Good.veh");strcpy(rfm.starting_vehicles[0],word);run(deals,3);assert(!adds&&!rand_calls);
 reset();memset(word,'z',47);strcpy(word+47,"Good.veh,Good.VeH");strcpy(rfm.starting_vehicles[0],word);run(deals,3);assert(adds==1&&rand_calls==1&&!strcmp(added,"good-car"));
 reset();deals[0].stem=stem43;snprintf(rfm.starting_vehicles[0],96,"%s.veh",stem43);run(deals,3);assert(adds==1&&rand_calls==1&&!strcmp(added,"prefix-car"));
 reset();deals[0].stem=stem44;snprintf(rfm.starting_vehicles[0],96,"%s.veh",stem44);run(deals,3);assert(!adds&&!rand_calls);
 reset();deals[0].stem="Alpha";deals[1].stem="Beta";strcpy(rfm.starting_vehicles[0],"  Alpha,\tBeta.VEH  ");rand_value=1;run(deals,3);assert(adds==1&&rand_calls==1&&!strcmp(added,"suffix-car"));
 reset();strcpy(rfm.starting_vehicles[0],"  , \t, ");run(deals,3);assert(!adds&&!rand_calls);
 reset();strcpy(rfm.starting_vehicles[0],"Good");already_owned=1;run(deals,3);assert(!adds&&rand_calls==1);
 reset();memset(rfm.starting_vehicles[0],'x',95);rfm.starting_vehicles[0][95]=0;run(deals,3);assert(!adds&&!rand_calls);
 puts("PASS starting vehicle token bounds");return 0;}
