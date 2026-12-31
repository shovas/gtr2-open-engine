/* Production controller migration bodies, with non-mutating filesystem seams. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
#define PORT_XINPUT_PADS 1
#define PORT_ALL_CONTROLLERS 2
#define PLAT_JOY_SLOTS_MAX 8
#define PLAT_JOY_SLOTS 3
#define PLAT_VITA 1
#define CTL_COUNT 1
static char g_player[64],g_path[PATH_CAP],g_slots_path[PATH_CAP];
static int g_game=1,g_game_test,g_slots,g_read_pairs;
static char test_path[PATH_CAP]="root/UserData/Alice/Controller.ini";
static char original[128]="[CONTROLS]\n[ Input ]\noriginal\n", backup[128];
static int exists=1, backup_failure, remove_failure, backups, removes, defaults_writes, memory_saves, base_loads, flushes, pending_flush;
typedef struct {char name[32];} PlatJoyInfo;
typedef struct {int unused;} SettingDef;
static int ctrl_keys_hook(const char *player);
static void str_copy(char *out,size_t cap,const char *s){snprintf(out,cap,"%s",s);}
static void tables(void){}
static void game_path(const char *player,char *out,size_t cap){(void)player;str_copy(out,cap,test_path);}
static float port_fixed(int p){(void)p;return 0;}
static int port_on(int p){(void)p;return 0;}
static void slots_path(const char *p,char *out,size_t cap){(void)p;str_copy(out,cap,"slots");}
static int plat_joy_memory(const char *p){(void)p;return 0;}
static void ffb_enumerate(void){}
static void dev_lock(void){}
static void dev_unlock(void){}
static int read_file(const char *path,uint8_t **text,size_t *size){(void)path;if(!exists)return 0;*size=strlen(original);*text=malloc(*size+1);memcpy(*text,original,*size+1);return 1;}
static int port_format(const uint8_t *p,size_t n){return n>=10&&!memcmp(p,"[CONTROLS]",10);}
static int write_file(const char *path,const void *data,size_t n){(void)path;backups++;if(backup_failure)return 0;assert(n<sizeof(backup));memcpy(backup,data,n);backup[n]=0;return 1;}
static int plat_remove(const char *path){(void)path;removes++;if(remove_failure)return -1;exists=0;original[0]=0;return 0;}
static int read_bindings(const char *p,int *h){(void)p;(void)h;return exists;}
static void ctl_log(const char *format,...){(void)format;}
static void game_load_base(void){base_loads++;}
static int write_ctrl_file(const char *p,int a,int b,int c){(void)p;(void)a;(void)b;(void)c;defaults_writes++;strcpy(original,"defaults");exists=1;return 1;}
static int dev_info(int n,PlatJoyInfo *j){(void)n;(void)j;return 0;}
static const SettingDef *settings_find(const char *p){(void)p;return NULL;}
static void settings_set(const SettingDef *d,float f){(void)d;(void)f;}
static void plat_joy_memory_save(void){memory_saves++;}
static double settings_value(const char *s,double d){(void)s;return d;}
static void basic_labels(void){}
static void plat_keyboard_flags(int f){(void)f;}
static void ffb_reset(void){}
static void settings_controller_flush(void){flushes++;if(pending_flush)(void)ctrl_keys_hook("Alice");}
static int plat_id(void){return 0;}
#include "controller_migration_bodies.inc"
static void reset(void){strcpy(test_path,"root/UserData/Alice/Controller.ini");strcpy(original,"[CONTROLS]\n[ Input ]\noriginal\n");backup[0]=0;exists=1;backup_failure=remove_failure=backups=removes=defaults_writes=memory_saves=base_loads=flushes=pending_flush=0;g_path[0]=g_slots_path[0]=0;}
int main(void){
 reset();backup_failure=1;pending_flush=1;game_load("Alice");assert(exists&&strstr(original,"original")&&backups==1&&!removes&&!defaults_writes&&!g_path[0]&&!g_slots_path[0]);controls_save();assert(!ctrl_keys_hook("Alice")&&!defaults_writes&&!memory_saves);
 backup_failure=0;pending_flush=0;game_load("Alice");assert(backups==2&&removes==1&&strstr(backup,"original")&&defaults_writes>=1&&exists);
 reset();remove_failure=1;game_load("Alice");assert(exists&&strstr(original,"original")&&backups==1&&removes==1&&!defaults_writes&&!g_path[0]);controls_save();assert(!defaults_writes);
 reset();memset(test_path,'x',sizeof(test_path)-1);test_path[sizeof(test_path)-1]=0;game_load("Alice");assert(exists&&strstr(original,"original")&&!backups&&!removes&&!defaults_writes&&!g_path[0]);
 reset();strcpy(original,"[ Joystick ]\nnormal\n");game_load("Alice");assert(exists&&strstr(original,"normal")&&!backups&&!removes&&!defaults_writes);
 reset();exists=0;game_load("Alice");assert(!backups&&!removes&&defaults_writes>=1&&exists);
 puts("PASS controller migration failure");return 0;
}
