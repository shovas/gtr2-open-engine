/* SPDX-License-Identifier: MPL-2.0
 * Production profile scan/open/create/delete with non-mutating path seams. */
#include "profile.h"
#include "plat.h"
#include "fsutil.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static int opens, finds, reads, mkdirs, writes, removes, rmdirs, scan_index, emit_entry;
static int find_success, write_success;
static char opened[1024], written[1024];
const char *plat_own_root(const char *root) { return root; }
int plat_dir_open(const char *p) { opens++; snprintf(opened,sizeof(opened),"%s",p); scan_index=0; return 1; }
int plat_dir_read(int fd, PlatDirEntry *e) { (void)fd; memset(e,0,sizeof(*e)); if (emit_entry && !scan_index++) { strcpy(e->name,"decoy.plr"); return 1; } return 0; }
int plat_dir_close(int fd) { (void)fd; return 0; }
int find_ci(const char *dir,const char *name,char *out,size_t cap) { finds++; if (!find_success) return 0; return snprintf(out,cap,"%s/%s",dir,name) < (int)cap; }
int read_file(const char *path,uint8_t **out,size_t *size) { static const char data[]="[ DRIVER ]\nValue=\"1\"\n"; (void)path; reads++; *size=sizeof(data)-1;*out=malloc(sizeof(data));if(!*out)return 0;memcpy(*out,data,sizeof(data));return 1; }
int write_file(const char *path,const void *data,size_t size) { (void)data;(void)size;writes++;snprintf(written,sizeof(written),"%s",path);return write_success; }
void make_dirs(const char *path) { (void)path; mkdirs++; }
void parent_of(const char *path,char *out,size_t cap) { const char *p=strrchr(path,'/');size_t n=p?(size_t)(p-path):0;if(n>=cap)n=cap-1;memcpy(out,path,n);out[n]=0; }
int plat_remove(const char *path) { (void)path;removes++;return 0; }
int plat_rmdir(const char *path) { (void)path;rmdirs++;return 0; }
uint64_t thread_now_us(void) { return 123; }
static void clear_counts(void) { opens=finds=reads=mkdirs=writes=removes=rmdirs=0;opened[0]=written[0]=0; }
static void root_of(char *root,size_t n) { memset(root,'r',n);root[n]=0; }
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1; } } while(0)
int main(void) {
 char root[700], name[21]; int r;
 if (getenv("ONLY_SCAN")) { emit_entry=1; clear_counts(); root_of(root,503); CHECK(profile_scan(root)==0 && (profile_scan_issues()&PROFILE_SCAN_PATH_LIMIT) && opens==0); return 0; }
 if (getenv("ONLY_OPEN")) { clear_counts(); root_of(root,500); CHECK(!profile_open(root,"ab") && !finds && !reads); return 0; }
 if (getenv("ONLY_CREATE_DIR")) { clear_counts();root_of(root,500);CHECK(profile_create(root,"ab","","","")==PROFILE_FAILED && !opens && !mkdirs && !writes);return 0; }
 if (getenv("ONLY_CREATE_FILE")) {memset(name,'a',20);name[20]=0;root_of(root,457);clear_counts();CHECK(profile_create(root,name,"","","")==PROFILE_FAILED && !opens && !mkdirs && !writes);return 0;}
 if (getenv("ONLY_DELETE")) {emit_entry=1;clear_counts();CHECK(profile_scan("R")==1 && profile_open("R","decoy"));clear_counts();root_of(root,502);CHECK(profile_delete(root,"decoy")==0 && !opens && !removes && !rmdirs && !strcmp(profile_current(),"decoy"));return 0;}
 emit_entry=1;clear_counts();root_of(root,503);
 CHECK(profile_scan(root)==0 && (profile_scan_issues()&PROFILE_SCAN_PATH_LIMIT) && opens==0);
 emit_entry=0;clear_counts();root_of(root,502);
 CHECK(profile_scan(root)==0 && profile_scan_issues()==0 && opens==1 && strlen(opened)==511);
 emit_entry=1;clear_counts();CHECK(profile_scan("R")==1);CHECK(profile_open("R","decoy"));CHECK(!strcmp(profile_current(),"decoy"));
 CHECK(!profile_open("R",profile_current()) && !profile_current()[0]);
 CHECK(profile_open("R","decoy"));
 clear_counts();root_of(root,503);CHECK(!profile_open(root,"decoy") && !profile_current()[0] && !opens && !finds && !reads);
 clear_counts();root_of(root,500);CHECK(!profile_open(root,"ab") && !finds && !reads);
 clear_counts();root_of(root,499);find_success=0;CHECK(!profile_open(root,"ab") && finds==1 && !reads);
 clear_counts();root_of(root,500);CHECK(profile_create(root,"ab","","","")==PROFILE_FAILED && !opens && !mkdirs && !writes);
 memset(name,'a',20);name[20]=0;root_of(root,457);clear_counts();CHECK(profile_create(root,name,"","","")==PROFILE_FAILED && !opens && !mkdirs && !writes);
 root_of(root,456);clear_counts();write_success=0;r=profile_create(root,name,"","","");CHECK(r==PROFILE_FAILED && mkdirs==1 && writes==1 && strlen(written)==511);
 emit_entry=1;clear_counts();CHECK(profile_scan("R")==1 && profile_open("R","decoy"));CHECK(!strcmp(profile_current(),"decoy"));
 clear_counts();root_of(root,502);CHECK(profile_delete(root,"decoy")==0 && !opens && !removes && !rmdirs && !strcmp(profile_current(),"decoy"));
 clear_counts();root_of(root,501);CHECK(profile_delete(root,"decoy")==0 && opens==1 && !removes && !rmdirs && !strcmp(profile_current(),"decoy"));
 clear_counts();emit_entry=0;write_success=1;CHECK(profile_create("R","alex","","","")==PROFILE_CREATED && mkdirs==1 && writes==1);
 puts("PASS profile path truncation");return 0;
}
