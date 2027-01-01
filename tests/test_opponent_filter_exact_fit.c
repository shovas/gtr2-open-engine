/* SPDX-License-Identifier: MPL-2.0 */
/* Production class-filter bodies with real profile parser/writer and synthetic data. */
#include "apps_internal.h"
#include "profile.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
char g_sp_filter[1024];char g_player_name[64]="test";Career g_career;
static int saves;
int __real_profile_save(void);
int __wrap_profile_save(void){saves++;return __real_profile_save();}
static void need(int ok,const char *why){if(!ok){fprintf(stderr,"FAIL: %s\n",why);exit(1);}}
int main(int argc,char **argv){
 static char names[24][48];char expected[1024]="",all[1025],readback[1024],small[2];
 static const char *const keys[]={"CURNT Allowed Vehicles","PRACT Allowed Vehicles","QUICK Allowed Vehicles","GPRIX Allowed Vehicles"};
 need(argc==2 && profile_open(argv[1],"test"),"open profile");strcpy(g_career.path,"test.cch");
 for(int i=0;i<21;i++){snprintf(names[i],sizeof(names[i]),"%02d%045d",i,0);strcat(expected,"|");strcat(expected,names[i]);}
 strcpy(names[21],"FOURTEEN_CHARS");strcat(expected,"|");strcat(expected,names[21]);
 need(strlen(expected)==1023,"construct exact-fit selection");g_opp_name=names;g_opp_count=22;
 if(getenv("EXACT_TICKS")){
  strcpy(g_sp_filter,expected);classes_ticks();classes_to_filter();
  need(!strcmp(g_sp_filter,expected),"classes_to_filter exact 1024-byte fit");return 0;
 }
 memset(all,0x5a,sizeof(all));classes_all(all,1024);
 need(!strcmp(all,expected) && all[1024]=='Z',"classes_all exact 1024-byte fit");
 if(getenv("EXACT_ONLY"))return 0;
 memset(all,0x5a,sizeof(all));classes_all(all,1023);
 need(strlen(all)==1008 && all[1023]=='Z',"classes_all one-byte-short preserves stop and canary");
 small[0]='A';small[1]='Z';classes_all(small,0);need(small[0]=='A'&&small[1]=='Z',"cap zero no write");
 classes_all(NULL,0);classes_all(NULL,1);classes_all(small,1);need(small[0]==0&&small[1]=='Z',"cap one terminates only");
 strcpy(names[22],names[21]);strcpy(names[21],"UNCHECKED_LONG_NAME_");g_opp_count=23;
 strcpy(g_sp_filter,expected);classes_ticks();
 for(int i=0;i<21;i++)need(g_opp_on[i],"early class selected");
 need(!g_opp_on[21] && g_opp_on[22],"unchecked class before exact-fit selected token");
 g_pool_valid=1;saves=0;classes_to_filter();
 need(!strcmp(g_sp_filter,expected)&&!g_pool_valid&&saves==1,"tick reconstruction exact and single save");
 need(profile_open(argv[1],"test"),"reopen profile");
 for(int i=0;i<4;i++)need(profile_get(keys[i],readback,sizeof(readback)) && !strcmp(readback,expected),"reopened exact-fit profile key");
 g_opp_on[21]=1;g_opp_on[22]=1;g_pool_valid=1;saves=0;classes_to_filter();expected[1008]=0;
 need(!strcmp(g_sp_filter,expected)&&!g_pool_valid&&saves==1,"selected overflow stops before later fitting class");
 puts("PASS exact-fit opponent filters, guards, save/reopen and overflow");return 0;
}
