/* Production rFm parser and career selection; fake RNG/ownership, no file I/O. */
#include "career.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "rfm_source.inc"
static int rand_calls,rand_value,adds;
static char added[64];
static OwnedVehicle dummy;
static int game_rand(void){rand_calls++;return rand_value;}
OwnedVehicle *career_owned(Career *c,const char *p){(void)c;(void)p;return NULL;}
static OwnedVehicle *add_owned(Career *c,const char *path,int price,int free_vehicle){(void)c;assert(price==0&&free_vehicle==1);adds++;snprintf(added,sizeof(added),"%s",path);return &dummy;}
#include "career_select.inc"
static Rfm rfm;
static Career career;
static VehicleDeal deals[3]={{"alpha-car","Alpha",0,0},{"good-car","Good",0,0},{"decoy-car","GoodX",0,0}};
static void reset(void){memset(&rfm,0,sizeof(rfm));rand_calls=adds=0;rand_value=1;added[0]=0;}
static void parse_value(const char *value){char line[512];int n=snprintf(line,sizeof(line),"StartingVehicle=\"%s\"\n",value);assert(n>=0&&(size_t)n<sizeof(line));parse_rfm(&rfm,line);}
static void select_cars(void){grant_starting_vehicles(&career,&rfm,deals,3);}
int main(void){char value[300];int len;const char *only=getenv("FIELD_CASE");
 if(only&&!strcmp(only,"partial")){reset();memset(value,'x',89);strcpy(value+89," GoodXX");parse_value(value);select_cars();assert(!adds&&!rand_calls);return 0;}
 for(len=94;len<=95;len++){reset();memset(value,'x',(size_t)len-5);strcpy(value+len-5," Good");parse_value(value);assert(strlen(rfm.starting_vehicles[0])==(size_t)len);select_cars();assert(adds==1&&!strcmp(added,"good-car"));}
 reset();memset(value,'x',89);strcpy(value+89," GoodXX");parse_value(value);assert(strlen(value)==96&&strlen(rfm.starting_vehicles[0])==90);select_cars();assert(!adds&&!rand_calls);
 reset();strcpy(value,"Alpha,");memset(value+6,'x',83);strcpy(value+89,",GoodXX");parse_value(value);assert(strlen(value)==96&&strlen(rfm.starting_vehicles[0])==90);select_cars();assert(adds==1&&rand_calls==1&&!strcmp(added,"alpha-car"));
 reset();memset(value,'x',90);strcpy(value+90," Good,tail");parse_value(value);assert(strlen(rfm.starting_vehicles[0])==95);select_cars();assert(adds==1&&!strcmp(added,"good-car"));
 {const char delimiters[]={' ', '\t', ','};int j;for(j=0;j<3;j++){reset();memset(value,'x',90);memcpy(value+90," Good",5);value[95]=delimiters[j];strcpy(value+96,"tail");parse_value(value);assert(strlen(rfm.starting_vehicles[0])==95);select_cars();assert(adds==1&&!strcmp(added,"good-car"));}}
 reset();memset(value,'x',94);strcpy(value+94,",Good");parse_value(value);assert(strlen(rfm.starting_vehicles[0])==95);select_cars();assert(!adds&&!rand_calls);
 reset();strcpy(value,"Alpha,");memset(value+6,'x',195);value[201]=0;parse_value(value);assert(strlen(rfm.starting_vehicles[0])==6);select_cars();assert(adds==1&&!strcmp(added,"alpha-car"));
 reset();parse_value("Alpha,Good");select_cars();assert(adds==1&&rand_calls==1&&!strcmp(added,"good-car"));
 reset();parse_value("Alpha");parse_value("Good");select_cars();assert(adds==2&&rand_calls==2&&!strcmp(added,"good-car"));
 puts("PASS starting vehicle field truncation");return 0;}
