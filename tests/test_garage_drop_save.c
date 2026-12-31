/* SPDX-License-Identifier: MPL-2.0 */
/* Production garage drop/copy/picked-path bodies with controlled storage seams. */
#include "common.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
char g_userdir[PATH_CAP], g_folders[2][96], g_garage_files[2][96];
int g_folder_n=2,g_folder_pick=0,g_garage_file_n=1,g_file_pick=0;
static int read_failure, write_failure, reads, writes, removes, refreshes, target_exists;
static char target[64], seen_from[PATH_CAP], seen_to[PATH_CAP];
static void settings_dir(char *out,size_t cap){snprintf(out,cap,"%s/Settings",g_userdir);}
static int read_file(const char *p,uint8_t **out,size_t *size){
 reads++;str_copy(seen_from,sizeof(seen_from),p);if(read_failure)return 0;
 *size=6;*out=malloc(6);if(!*out)return 0;memcpy(*out,"SOURCE",6);return 1;
}
static int write_file(const char *p,const void *data,size_t size){
 writes++;str_copy(seen_to,sizeof(seen_to),p);if(write_failure || strlen(p)>302)return 0;
 if(size>=sizeof(target))return 0;memcpy(target,data,size);target[size]=0;target_exists=1;return 1;
}
static int fake_remove(const char *p){(void)p;removes++;target_exists=0;target[0]=0;return 0;}
static void files_scan(void){refreshes++;}
#define remove fake_remove
#include "garage_drop_bodies.inc"
#undef remove
static void seed(void){strcpy(g_userdir,"root/UserData/Player");strcpy(g_folders[0],"From");strcpy(g_folders[1],"To");strcpy(g_garage_files[0],"setup.svm");strcpy(target,"OLD");target_exists=1;read_failure=write_failure=reads=writes=removes=refreshes=0;seen_from[0]=seen_to[0]=0;}
static int check(int v,const char *s){if(!v)fprintf(stderr,"FAIL: %s\n",s);return v;}
int main(void){int ok=1,r;char longname[96];
 seed();read_failure=1;r=garage_drop_folder(1,"new");ok&=check(!r&&target_exists&&!strcmp(target,"OLD")&&!removes&&!writes&&!refreshes,"failed source read preserves target, no refresh");
 seed();write_failure=1;r=garage_drop_folder(1,"new");ok&=check(!r&&target_exists&&!strcmp(target,"OLD")&&!removes&&reads==1&&writes==1&&!refreshes,"failed write preserves target, no refresh");
 seed();r=garage_drop_folder(1,"new");ok&=check(r&&target_exists&&!strcmp(target,"SOURCE")&&!removes&&reads==1&&writes==1&&refreshes==1,"successful copy replaces target and refreshes");
 ok&=check(!strcmp(seen_from,"root/UserData/Player/Settings/From/setup.svm")&&!strcmp(seen_to,"root/UserData/Player/Settings/To/new.svm"),"exact source/destination paths");
 seed();r=garage_drop_folder(0,"setup");ok&=check(!r&&!reads&&!writes&&!removes&&!refreshes&&target_exists,"self drop no operation");
 seed();target_exists=0;target[0]=0;r=garage_drop_folder(1,"new");ok&=check(r&&target_exists&&!strcmp(target,"SOURCE")&&!removes&&refreshes==1,"new destination written");
 seed();r=garage_drop_folder(2,"new");ok&=check(!r&&!reads&&!writes&&!removes&&!refreshes,"invalid folder no operation");
 seed();r=garage_drop_folder(1,NULL);ok&=check(!r&&!reads&&!writes&&!removes&&!refreshes,"null name no operation");
 seed();g_file_pick=-1;r=garage_drop_folder(1,"new");ok&=check(!r&&!reads&&!writes&&!removes&&!refreshes,"missing selection no operation");g_file_pick=0;
 seed();{char tiny[3];ok&=check(!picked_path(tiny,sizeof(tiny)),"short picked-path output rejected");}
 seed();memset(g_userdir,'x',311);g_userdir[311]=0;memset(g_folders[0],'s',95);g_folders[0][95]=0;memset(g_garage_files[0],'f',95);g_garage_files[0][95]=0;r=garage_drop_folder(1,"new");ok&=check(!r&&!reads&&!writes&&!removes&&!refreshes,"overlong source rejected before I/O");
 seed();memset(g_userdir,'x',250);g_userdir[250]=0;memset(longname,'n',36);longname[36]=0;r=garage_drop_folder(1,longname);ok&=check(!r&&strlen(seen_to)==303&&reads==1&&writes==1&&!removes&&!refreshes&&target_exists&&!strcmp(target,"OLD"),"shared writer target limit preserves old file");
 seed();memset(g_userdir,'x',400);g_userdir[400]=0;memset(g_folders[1],'d',95);g_folders[1][95]=0;memset(longname,'n',30);longname[30]=0;r=garage_drop_folder(1,longname);ok&=check(!r&&!reads&&!writes&&!removes&&!refreshes,"overlong destination rejected before I/O");
 seed();memset(g_userdir,'x',sizeof(g_userdir)-1);g_userdir[sizeof(g_userdir)-1]=0;r=garage_drop_folder(1,"new");ok&=check(!r&&!reads&&!writes&&!removes&&!refreshes,"truncated user directory rejected before I/O");
 if(!ok)return 1;puts("PASS garage drop copy");return 0;
}
