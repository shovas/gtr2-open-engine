/* Production garage save and button handlers; fake storage and UI calls. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PATH_CAP 512
static struct {int modified;} g_gar;
static int g_garage_veh,g_ready,g_folder_pick,g_folder_n,g_file_pick,g_garage_file_n;
static char g_userdir[PATH_CAP],g_folders[1][96],g_garage_files[1][32],g_cur_name[128],typed[600],stored[32];
static int exists,fail_write,lookups,writes,scans,opens,removes;
static int str_eq(const char *a,const char *b){return !strcmp(a,b);}
static void str_copy(char *o,size_t c,const char *s){if(c)snprintf(o,c,"%s",s);}
static const char *save_name(void){return typed;}
static int file_exists(const char *p){(void)p;lookups++;return exists;}
static char *svm_text(const void *g,const void *v){char *p=malloc(4);(void)g;(void)v;assert(p);memcpy(p,"NEW",4);return p;}
static int write_text(const char *p,const char *text){(void)p;writes++;if(fail_write)return 0;str_copy(stored,sizeof(stored),text);return 1;}
static void files_scan(void){scans++;}
static void nav_open(const char *p){assert(!strcmp(p,"GARAGE_SAVE_FILE_OVERWRITE_CONFIRMATION"));opens++;}
/* Baseline save_path used settings_dir, replaced by checked direct construction. */
static void settings_dir(char *p,size_t cap){snprintf(p,cap,"%s/Settings",g_userdir);}
static int picked_path(char *p,size_t cap){(void)p;(void)cap;return 0;}
static int fake_remove(const char *p){(void)p;removes++;return 0;}
#define remove fake_remove
static void gal_file(const char *f,const char *n,char *p,size_t cap){(void)f;(void)n;(void)p;(void)cap;}
static void gal_load(void){}
static void gal_forget(const char *f){(void)f;}
#include "garage_save_bodies.inc"
#undef remove
static void reset(void){g_ready=1;g_folder_pick=0;g_folder_n=1;g_file_pick=0;g_garage_file_n=1;strcpy(g_userdir,"user");strcpy(g_folders[0],"track");strcpy(typed,"name");strcpy(g_cur_name,"previous");strcpy(stored,"OLD");g_gar.modified=1;exists=fail_write=lookups=writes=scans=opens=removes=0;}
int main(void){char path[PATH_CAP];size_t fit=PATH_CAP-1-strlen("/Settings/track/name.svm");const char *only=getenv("GARAGE_SAVE_CASE");
 reset();fail_write=1;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1);assert(lookups==1&&writes==1&&!scans&&!opens&&g_gar.modified&&!strcmp(g_cur_name,"previous")&&!strcmp(stored,"OLD"));if(only)return 0;
 reset();fail_write=1;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUPCONFIRMATION")==-1);assert(!lookups&&writes==1&&!scans&&g_gar.modified&&!strcmp(g_cur_name,"previous")&&!strcmp(stored,"OLD"));
 reset();assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==0);assert(lookups==1&&writes==1&&scans==1&&!g_gar.modified&&!strcmp(g_cur_name,"name")&&!strcmp(stored,"NEW"));
 reset();assert(garage_button("APP_BUTTON_GARAGE_SAVESETUPCONFIRMATION")==0);assert(!lookups&&writes==1&&scans==1&&!g_gar.modified&&!strcmp(stored,"NEW"));
 reset();exists=1;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1);assert(lookups==1&&opens==1&&!writes&&!scans&&g_gar.modified&&!strcmp(stored,"OLD"));
 reset();g_ready=0;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1&&!lookups&&!writes&&!scans);
 reset();g_folder_pick=-1;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1&&!lookups&&!writes&&!scans);
 /* 94 bytes fit with room to establish identity; 95 may be a truncated longer folder. */
 reset();memset(g_folders[0],'a',94);g_folders[0][94]=0;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==0&&writes==1);
 reset();memset(g_folders[0],'a',95);g_folders[0][95]=0;exists=1;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1&&!lookups&&!writes&&!scans&&!opens);
 reset();g_userdir[0]=0;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1&&!lookups&&!writes&&!scans);
 reset();typed[0]=0;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1&&!lookups&&!writes&&!scans);
 reset();memset(g_userdir,'x',fit);g_userdir[fit]=0;assert(save_path("name",path,sizeof(path))&&strlen(path)==511);assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==0&&writes==1);
 reset();memset(g_userdir,'x',fit+1);g_userdir[fit+1]=0;assert(!save_path("name",path,sizeof(path)));assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1&&!lookups&&!writes&&!scans);
 reset();memset(g_userdir,'x',511);g_userdir[511]=0;assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP")==-1&&!lookups&&!writes&&!scans);
 reset();assert(garage_button("unrelated")==0&&!writes&&!lookups&&!scans);free(NULL);puts("PASS garage save failure");return 0;}
