/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
#define FILES_MAX 16
static int g_folder_pick=0,g_folder_n=1,g_file_pick=-1,g_garage_file_n;
static char g_folders[1][96]={"track"},g_garage_files[FILES_MAX][96],g_rows[FILES_MAX][128],g_userdir[PATH_CAP]="user",g_veh_class[]="A";
static char entries[5][110], decoy[96], removed[PATH_CAP];
static int relevant,reads,decoy_reads,removes;
static void settings_dir(char *out,size_t cap){snprintf(out,cap,"%s/Settings",g_userdir);}
static void join(char *out,size_t cap,const char *a,const char *b){snprintf(out,cap,"%s/%s",a,b);}
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static int cmp_text_ci(const void *a,const void *b){return strcasecmp(a,b);}
static int starts_ci(const char *a,const char *b){return strncasecmp(a,b,strlen(b))==0;}
static int dir_list(const char *dir,char **names){size_t n=0;int i;char *p;assert(!strcmp(dir,"user/Settings/track"));for(i=0;i<5;i++)n+=strlen(entries[i])+1;p=malloc(n);*names=p;for(i=0;i<5;i++){size_t l=strlen(entries[i])+1;memcpy(p,entries[i],l);p+=l;}return 5;}
static int read_file(const char *path,uint8_t **data,size_t *size){const char *base=strrchr(path,'/')+1;const char *text="VehicleClassSetting=\"A\"\nUpgradeSetting=(0,0)\n";reads++;if(!strcmp(base,decoy))decoy_reads++;*size=strlen(text);*data=malloc(*size+1);memcpy(*data,text,*size+1);return 1;}
static void *xrealloc(void *p,size_t n){void *q=realloc(p,n);assert(q);return q;}
static const char *text_next_line(const char *s,char *out,size_t cap){const char *e=strchr(s,'\n');size_t n=e?(size_t)(e-s):strlen(s);if(n>=cap)n=cap-1;memcpy(out,s,n);out[n]=0;return e?e+1:s+strlen(s);}
static int up_differs(unsigned a,unsigned b){(void)a;(void)b;return 0;}
static int garage_relevant_only(void){return relevant;}
static int fake_remove(const char *path){removes++;snprintf(removed,sizeof(removed),"%s",path);return 0;}
#define remove fake_remove
static void gal_file(const char *a,const char *b,char *out,size_t cap){snprintf(out,cap,"%s/%s",a,b);}
static void gal_load(void){}
static void gal_forget(const char *p){(void)p;}
#include "garage_filename_bodies.inc"
static void make_entry(char *p,size_t len,char c,const char *ext){memset(p,c,len-4);memcpy(p+len-4,ext,5);}
int main(void){int i;char path[PATH_CAP];
 make_entry(entries[0],95,'a',".svm");make_entry(entries[1],96,'b',".svm");make_entry(entries[2],99,'c',".svm");make_entry(entries[3],100,'d',".svm");strcpy(entries[4],"z.SVM");
 memcpy(decoy,entries[1],95);decoy[95]=0;
 files_scan();assert(g_garage_file_n==2&&reads==2&&!decoy_reads);assert(!strcmp(g_garage_files[0],entries[0])&&!strcmp(g_garage_files[1],entries[4]));
 g_file_pick=0;assert(picked_path(path,sizeof(path)));assert(strstr(path,entries[0]));assert(garage_drop_delete());assert(removes==1&&strstr(removed,entries[0])&&!strstr(removed,decoy));
 relevant=1;reads=decoy_reads=0;files_scan();assert(g_garage_file_n==2&&reads==2&&!decoy_reads);for(i=0;i<g_garage_file_n;i++)assert(strstr(g_rows[i],"\t"));
 puts("garage filename fit: ok");return 0;}
