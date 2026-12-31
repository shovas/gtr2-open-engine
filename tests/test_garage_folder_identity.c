/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
#define FILES_MAX 4
static int g_folder_pick=0,g_folder_n=2,g_file_pick=0,g_garage_file_n=1;
static char g_folders[2][96],g_garage_files[FILES_MAX][96],g_rows[FILES_MAX][128],g_userdir[]="user",g_veh_class[]="A";
static struct { char key[16]; } g_trk;
static int lists,reads,removes,copies,loads,defaults,syncs;
static int str_eq(const char *a,const char *b){return !strcmp(a,b);}
static void settings_dir(char *out,size_t cap){snprintf(out,cap,"%s/Settings",g_userdir);}
static void join(char *out,size_t cap,const char *a,const char *b){snprintf(out,cap,"%s/%s",a,b);}
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static int cmp_text_ci(const void *a,const void *b){return strcasecmp(a,b);}
static int starts_ci(const char *a,const char *b){return strncasecmp(a,b,strlen(b))==0;}
static int dir_list(const char *dir,char **names){(void)dir;lists++;*names=malloc(10);memcpy(*names,"test.svm",9);return 1;}
static int read_file(const char *path,uint8_t **data,size_t *size){(void)path;reads++;*data=malloc(1);**data=0;*size=0;return 1;}
static void *xrealloc(void *p,size_t n){return realloc(p,n);}
static const char *text_next_line(const char *s,char *out,size_t cap){(void)cap;out[0]=0;return s;}
static int up_differs(unsigned a,unsigned b){(void)a;(void)b;return 0;}
static int garage_relevant_only(void){return 0;}
static int fake_remove(const char *path){(void)path;removes++;return 0;}
#define remove fake_remove
static void gal_file(const char *a,const char *b,char *out,size_t cap){snprintf(out,cap,"%s/%s",a,b);}
static void gal_load(void){}
static void gal_forget(const char *p){(void)p;}
static int gal_set(const char *p,const char *k,int n){(void)p;(void)k;(void)n;defaults++;return 1;}
static void trk_sync(void){syncs++;}
static int copy_file(const char *a,const char *b){(void)a;(void)b;copies++;return 1;}
static void garage_factory_defaults(void){}
static void garage_load_file(const char *p){(void)p;loads++;}
static const char *save_name(void){return "x";}
static int save_path(const char *n,char *p,size_t c){(void)n;(void)p;(void)c;return 0;}
static int save_to(const char *n){(void)n;return 0;}
static int file_exists(const char *p){(void)p;return 0;}
static void nav_open(const char *p){(void)p;}
#include "folder_bodies.inc"
static void seed(int n){memset(g_folders[0],'a',n);g_folders[0][n]=0;strcpy(g_folders[1],"target");strcpy(g_garage_files[0],"test.svm");g_folder_pick=0;g_file_pick=0;g_garage_file_n=1;lists=reads=removes=copies=loads=defaults=syncs=0;}
int main(void){char path[PATH_CAP];
 seed(94);files_scan();assert(g_garage_file_n==1&&g_file_pick==0);memset(g_folders[0],'a',95);g_folders[0][95]=0;lists=reads=0;files_scan();assert(!lists&&!reads&&!g_garage_file_n&&g_file_pick==-1);g_folders[0][94]=0;files_scan();assert(g_garage_file_n==1&&g_file_pick==-1);
 seed(95);files_scan();assert(!lists&&!reads&&!g_garage_file_n&&g_file_pick==-1);g_file_pick=0;g_garage_file_n=1;assert(!picked_path(path,sizeof(path)));assert(garage_click("APP_BUTTON_GARAGE_LOADSETUP")==1&&!loads);assert(!garage_drop_delete()&&!removes);assert(garage_button("APP_BUTTON_GARAGE_DELETESETUP")==-1&&!removes);assert(!garage_drop_folder(1,"x")&&!copies);assert(garage_click("APP_BUTTON_GARAGE_SETSETUPASDEFAULT")==1&&!defaults&&!syncs);
 seed(94);memset(g_folders[1],'b',95);g_folders[1][95]=0;assert(!garage_drop_folder(1,"x")&&!copies);
 seed(94);files_scan();assert(lists==1&&reads==1&&g_garage_file_n==1);g_file_pick=0;assert(picked_path(path,sizeof(path)));assert(garage_click("APP_BUTTON_GARAGE_LOADSETUP")==1&&loads==1);assert(garage_click("APP_BUTTON_GARAGE_SETSETUPASDEFAULT")==1&&defaults==1&&syncs==1);assert(garage_drop_folder(1,"x")&&copies==1);assert(garage_button("APP_BUTTON_GARAGE_DELETESETUP")==0&&removes==1);
 puts("garage folder identity: ok");return 0;}
