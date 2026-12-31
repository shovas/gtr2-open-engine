/* Production known_rfms and startup choice, with non-mutating storage seams. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
typedef struct {char file[64];} Rfm;
typedef struct {Rfm *items;int count,cap;} RfmList;
static Rfm entries[2]={{"Old.rfm"},{"New.rfm"}};
static RfmList g_rfms={entries,2,2};
static int g_rfm,reads,writes,fail_write,exists,open_calls,save_calls,menu_calls;
static char g_game_root[700]="root",stored[1024],last_path[PATH_CAP];
static const char *plat_own_root(const char *r){return r;}
static void *xmalloc(size_t n){void *p=malloc(n);assert(p);return p;}
static int read_file(const char *p,uint8_t **out,size_t *size){reads++;snprintf(last_path,sizeof(last_path),"%s",p);if(!exists)return 0;*size=strlen(stored);*out=malloc(*size+1);assert(*out);memcpy(*out,stored,*size+1);return 1;}
static int write_file(const char *p,const void *data,size_t n){writes++;snprintf(last_path,sizeof(last_path),"%s",p);if(fail_write)return 0;assert(n<sizeof(stored));memcpy(stored,data,n);stored[n]=0;exists=1;return 1;}
static void open_mod(int index){open_calls++;g_rfm=index;}
static void save_choice(void){save_calls++;}
static void apps_menus_entered(void){menu_calls++;}
#include "known_rfm_body.inc"
static void startup_choice(void){int fresh;
#include "known_rfm_caller.inc"
}
static void reset(void){strcpy(g_game_root,"root");strcpy(stored,"// header\r\nOld.rfm\r\n");exists=1;g_rfm=0;g_rfms.count=2;reads=writes=fail_write=open_calls=save_calls=menu_calls=0;}
int main(void){size_t root_fit=PATH_CAP-1-strlen("/UserData/KnownRFMs.ini");
 reset();fail_write=1;startup_choice();assert(reads==1&&writes==1&&!open_calls&&!save_calls&&!menu_calls&&g_rfm==0&&!strcmp(stored,"// header\r\nOld.rfm\r\n"));fail_write=0;startup_choice();assert(reads==2&&writes==2&&open_calls==1&&save_calls==1&&menu_calls==1&&g_rfm==1&&strstr(stored,"New.rfm"));g_rfm=0;startup_choice();assert(reads==3&&writes==2&&open_calls==1&&g_rfm==0);
 reset();strcpy(stored,"old.RFM\r\nNEW.rfm\r\n");startup_choice();assert(reads==1&&!writes&&!open_calls);
 reset();exists=0;startup_choice();assert(reads==1&&writes==1&&exists&&!open_calls&&g_rfm==0);
 reset();exists=0;fail_write=1;startup_choice();assert(reads==1&&writes==1&&!open_calls&&!exists);
 reset();memset(g_game_root,'x',root_fit);g_game_root[root_fit]=0;startup_choice();assert(reads==1&&writes==1&&strlen(last_path)==PATH_CAP-1&&open_calls==1);
 reset();memset(g_game_root,'x',root_fit+1);g_game_root[root_fit+1]=0;startup_choice();assert(!reads&&!writes&&!open_calls);
 reset();g_rfms.count=0;startup_choice();assert(reads==1&&!writes&&!open_calls);
 puts("PASS known RFM write failure");return 0;}
