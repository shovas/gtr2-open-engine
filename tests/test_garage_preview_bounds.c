/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
#define FILES_MAX 8
static int g_folder_pick=0,g_folder_n=1,g_file_pick=0,g_garage_file_n;
static char g_folders[1][96],g_garage_files[FILES_MAX][96],g_rows[FILES_MAX][128],g_userdir[PATH_CAP],g_veh_class[]="A";
static int lists,reads,missing;static char listed[PATH_CAP],readpath[PATH_CAP];
static void settings_dir(char *out,size_t cap){snprintf(out,cap,"%s/Settings",g_userdir);}
static void join(char *out,size_t cap,const char *a,const char *b){snprintf(out,cap,"%s/%s",a,b);}
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static int cmp_text_ci(const void *a,const void *b){return strcasecmp(a,b);}
static int starts_ci(const char *a,const char *b){return strncasecmp(a,b,strlen(b))==0;}
static int dir_list(const char *dir,char **names){lists++;snprintf(listed,sizeof(listed),"%s",dir);if(missing){*names=0;return -1;}*names=malloc(6);memcpy(*names,"a.svm",6);return 1;}
static int read_file(const char *path,uint8_t **data,size_t *size){reads++;snprintf(readpath,sizeof(readpath),"%s",path);*data=malloc(1);**data=0;*size=0;return 1;}
static void *xrealloc(void *p,size_t n){return realloc(p,n);}
static const char *text_next_line(const char *s,char *out,size_t cap){(void)cap;out[0]=0;return s;}
static int up_differs(unsigned a,unsigned b){(void)a;(void)b;return 0;}
static int garage_relevant_only(void){return 0;}
#include "files_scan.inc"
static void seed(size_t dirlen,int folderlen){size_t userlen=dirlen-strlen("/Settings/")-(size_t)folderlen;assert(userlen<sizeof(g_userdir));memset(g_userdir,'u',userlen);g_userdir[userlen]=0;memset(g_folders[0],'f',folderlen);g_folders[0][folderlen]=0;g_folder_pick=0;g_file_pick=0;g_garage_file_n=1;lists=reads=missing=0;listed[0]=readpath[0]=0;}
int main(void){size_t base;int cases[]={399,400,505,506,511,512};int i;
 for(i=0;i<6;i++){base=(size_t)cases[i];seed(base,94);files_scan();if(base>=512){assert(!lists&&!reads&&!g_garage_file_n&&g_file_pick==-1);}else{assert(lists==1&&strlen(listed)==base);if(base+6<512){assert(reads==1&&strlen(readpath)==base+6&&g_garage_file_n==1);}else{assert(!reads&&!g_garage_file_n&&g_file_pick==-1);}}}
 seed(399,5);files_scan();assert(g_garage_file_n==1&&g_file_pick==0);
 memset(g_userdir,'u',497);g_userdir[497]=0;lists=reads=0;files_scan();assert(!lists&&!reads&&!g_garage_file_n&&g_file_pick==-1);
 g_userdir[384]=0;files_scan();assert(g_garage_file_n==1&&g_file_pick==-1);
 seed(399,5);missing=1;files_scan();assert(lists==1&&!reads&&!g_garage_file_n&&g_file_pick==-1);
 g_userdir[0]=0;g_file_pick=0;files_scan();assert(g_file_pick==-1);
 puts("garage preview bounds: ok");return 0;}
