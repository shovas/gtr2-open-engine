/* SPDX-License-Identifier: MPL-2.0
 * Production VFS directory merge with a controlled physical-listing seam. */
#ifndef VFS_TEST_LEGACY
#define RFV_TEST_CHECKED_DIR 1
#endif
#include "../game/modfs_open.c"
#include <stdio.h>
#include <strings.h>

ModfsIndex g_modfs;
int g_idx_on=1;
static Node nodes[4];
static const char *names[]={"","dir","a","same"};
static int node_present,filter_mode,physical_status,read_error,read_index,physical_open,dummy_open,close_calls,close_fail,dummy_mods_missing,dummy_root_error;
void idx_lock(void){}
void idx_unlock(void){}
void thread_mutex_lock(ThreadMutex *m){(void)m;}
void thread_mutex_unlock(ThreadMutex *m){(void)m;}
int node_of(const char *p){(void)p;return node_present?1:-1;}
const char *node_name(int n){return names[n];}
int child_of(int n,const char *name){(void)n;return !strcasecmp(name,"same")?3:-1;}
int only_listed(const char *p,char *rel,size_t cap){(void)p;str_copy(rel,cap,"fake");return filter_mode!=0;}
int entry_left_out(const char *rel,const char *name){(void)rel;return filter_mode==1&&!strcmp(name,"z");}
int stock_path(const char *rel){(void)rel;return filter_mode==2?STOCK_NOT:STOCK_GAME;}
unsigned hash_ci(const char *s,int32_t parent){unsigned h=2166136261u;(void)parent;for(;*s;s++){unsigned char c=(unsigned char)*s;if(c>='A'&&c<='Z')c+=32;h=(h^c)*16777619u;}return h;}
int nt_order(const char *a,const char *b){return strcasecmp(a,b);}
#ifndef VFS_TEST_LEGACY
int plat_sys_dir_open_checked(const char *path){(void)path;if(physical_status<0)return physical_status;physical_open=1;read_index=0;return 10;}
#endif
int plat_sys_dir_open(const char *path){
 if(!strcmp(path,"/mods")){if(dummy_mods_missing)return -1;dummy_open=1;return 20;}
 if(!strcmp(path,"/root")){if(dummy_root_error)return -1;dummy_open=1;return 20;}
 if(physical_status<0)return -1;physical_open=1;read_index=0;return 10;
}
int plat_sys_dir_read(int fd,PlatDirEntry *out){
 if(fd!=10||!physical_open)return -1;
 if(read_error&&read_index==1)return -1;
 if(physical_status==2||read_index>=2)return 0;
 memset(out,0,sizeof(*out));str_copy(out->name,sizeof(out->name),read_index++?"z":"same");return 1;
}
int plat_sys_dir_close(int fd){close_calls++;if(fd==10)physical_open=0;else if(fd==20)dummy_open=0;else return -1;return close_fail?-1:0;}
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1;}}while(0)
static void reset(void){if(physical_open||dummy_open||g_dwins){fprintf(stderr,"FAIL leaked fixture handle\n");exit(3);}memset(&g_modfs,0,sizeof(g_modfs));memset(nodes,0,sizeof(nodes));g_modfs.live=1;g_modfs.nodes=nodes;strcpy(g_modfs.mods,"/mods");strcpy(g_modfs.root,"/root");nodes[1].is_dir=1;nodes[1].child=2;nodes[2].next=3;nodes[3].next=-1;nodes[2].arc=nodes[3].arc=-1;nodes[2].is_dir=nodes[3].is_dir=1;node_present=1;filter_mode=0;physical_status=1;read_error=read_index=close_calls=close_fail=dummy_mods_missing=dummy_root_error=0;g_idx_on=1;}
static int contents(int fd,const char *a,const char *b,const char *c){PlatDirEntry e;const char *want[]={a,b,c};int i=0;while(plat_dir_read(fd,&e)>0){if(i>=3||!want[i]||strcmp(e.name,want[i]))return 0;i++;}return i==(c?3:b?2:a?1:0);}
int main(void){int fd;
 if(getenv("TEST_OPEN_ERROR_ONLY")){reset();physical_status=PLAT_DIR_ERROR;CHECK(plat_dir_open("/virtual")<0&&!physical_open&&!dummy_open&&!g_dwins);puts("PASS hard open error");return 0;}
 if(getenv("TEST_READ_ERROR_ONLY")){reset();read_error=1;CHECK(plat_dir_open("/virtual")<0&&close_calls==1&&!physical_open&&!g_dwins);puts("PASS partial read error");return 0;}
 reset();fd=plat_dir_open("/virtual");CHECK(fd>=0&&contents(fd,"a","same","z"));CHECK(!plat_dir_close(fd));
 reset();physical_status=PLAT_DIR_UNRESOLVED;fd=plat_dir_open("/virtual");CHECK(fd>=0&&dummy_open&&contents(fd,"a","same",NULL));CHECK(!plat_dir_close(fd));
 reset();physical_status=PLAT_DIR_UNRESOLVED;dummy_mods_missing=1;fd=plat_dir_open("/virtual");CHECK(fd>=0&&dummy_open&&contents(fd,"a","same",NULL));CHECK(!plat_dir_close(fd));
 reset();filter_mode=2;fd=plat_dir_open("/virtual");CHECK(fd>=0&&dummy_open&&!physical_open&&contents(fd,"a","same",NULL));CHECK(!plat_dir_close(fd));
 reset();filter_mode=1;fd=plat_dir_open("/virtual");CHECK(fd>=0&&contents(fd,"a","same",NULL));CHECK(!plat_dir_close(fd));
 reset();physical_status=2;fd=plat_dir_open("/virtual");CHECK(fd>=0&&contents(fd,"a","same",NULL));CHECK(!plat_dir_close(fd));
#ifndef VFS_TEST_LEGACY
 reset();physical_status=PLAT_DIR_ERROR;CHECK(plat_dir_open("/virtual")<0&&!physical_open&&!dummy_open&&!g_dwins);
 reset();physical_status=-99;CHECK(plat_dir_open("/virtual")<0&&!physical_open&&!dummy_open&&!g_dwins);
#else
 reset();physical_status=PLAT_DIR_ERROR;fd=plat_dir_open("/virtual");CHECK(fd>=0&&dummy_open&&contents(fd,"a","same",NULL));CHECK(!plat_dir_close(fd));
#endif
 reset();read_error=1;CHECK(plat_dir_open("/virtual")<0&&close_calls==1&&!physical_open&&!g_dwins);
 reset();read_error=1;close_fail=1;CHECK(plat_dir_open("/virtual")<0&&close_calls==1&&!g_dwins);
 reset();fd=plat_dir_open("/virtual");CHECK(fd>=0);close_fail=1;CHECK(plat_dir_close(fd)<0&&!g_dwins&&close_calls==1);
 reset();physical_status=PLAT_DIR_UNRESOLVED;dummy_mods_missing=1;dummy_root_error=1;CHECK(plat_dir_open("/virtual")<0&&!g_dwins);
 reset();{int i;for(i=0;i<64;i++)g_dwin[i].fd=100+i;g_dwin_top=64;g_dwins=64;CHECK(plat_dir_open("/virtual")<0&&close_calls==1&&!physical_open);g_dwin_top=0;g_dwins=0;}
 reset();node_present=0;physical_status=PLAT_DIR_UNRESOLVED;CHECK(plat_dir_open("/virtual")==-1&&!dummy_open);
 reset();g_idx_on=0;physical_status=1;fd=plat_dir_open("/virtual");CHECK(fd==10);CHECK(!plat_dir_close(fd));
 reset();puts("PASS VFS physical listing status");return 0;
}
