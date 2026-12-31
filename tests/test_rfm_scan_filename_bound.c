/* Production rFm scan_dir with fake directory listing and read operations. */
#include "rfm.h"
#include "plat.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
typedef struct {char name[256];int dir;} Entry;
static Entry root[16],child[2];
static int root_n,child_n,pos[2],opens,closes,reads,allocs,parses;
static void add(Entry *list,int *n,const char *name,int dir){snprintf(list[*n].name,sizeof(list[*n].name),"%s",name);list[*n].dir=dir;(*n)++;}
static void make_name(char *out,size_t total,char prefix,char change){assert(total>=5&&total<=255);memset(out,prefix,total-4);if(change)out[total-5]=change;memcpy(out+total-4,".rfm",5);}
int plat_dir_open(const char *path){opens++;if(!strcmp(path,"root")){pos[0]=0;return 0;}pos[1]=0;return 1;}
int plat_dir_read(int fd,PlatDirEntry *e){Entry *l=fd?child:root;int n=fd?child_n:root_n;assert(fd==0||fd==1);if(pos[fd]>=n)return 0;memset(e,0,sizeof(*e));snprintf(e->name,sizeof(e->name),"%s",l[pos[fd]].name);e->st.is_dir=l[pos[fd]++].dir;return 1;}
int plat_dir_close(int fd){(void)fd;closes++;return 0;}
void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static char *read_all(const char *path){char *p;reads++;if(strstr(path,"bad.rfm"))return NULL;p=malloc(2);assert(p);memcpy(p,"x",2);return p;}
static void parse_rfm(Rfm *rfm,char *text){(void)rfm;assert(!strcmp(text,"x"));parses++;}
static int list_room(RfmList *l){if(l->count<l->cap)return 1;allocs++;l->items=realloc(l->items,(size_t)(l->cap+1)*sizeof(*l->items));assert(l->items);l->cap++;return 1;}
#undef LIST_ROOM
#define LIST_ROOM(p,cap,need) ((void)(p),(void)(cap),(void)(need),list_room(list))
#include "rfm_scan_body.inc"
static void clear(RfmList *l){free(l->items);memset(l,0,sizeof(*l));root_n=child_n=opens=closes=reads=allocs=parses=0;}
int main(void){RfmList list={0};char name[256],valid[256],longdir[256];size_t lengths[]={64,67,68,255};size_t i;
 if(getenv("RFM_ONLY_68")){make_name(name,68,'a',0);add(root,&root_n,name,0);scan_dir("root",&list,0);assert(!list.count&&!reads&&!allocs);clear(&list);puts("PASS isolated 68-byte name");return 0;}
 for(i=0;i<sizeof(lengths)/sizeof(lengths[0]);i++){make_name(name,lengths[i],'a',0);add(root,&root_n,name,0);}scan_dir("root",&list,0);assert(!list.count&&!reads&&!allocs&&opens==1&&closes==1);clear(&list);
 add(root,&root_n,"Short.rfm",0);make_name(valid,63,'v',0);add(root,&root_n,valid,0);
 for(i=0;i<sizeof(lengths)/sizeof(lengths[0]);i++){make_name(name,lengths[i],'a',0);add(root,&root_n,name,0);}
 make_name(name,68,'q','X');add(root,&root_n,name,0);make_name(name,68,'q','Y');add(root,&root_n,name,0);
 add(root,&root_n,"bad.rfm",0);add(root,&root_n,"other.txt",0);add(root,&root_n,".hidden.rfm",0);
 memset(longdir,'d',64);longdir[64]=0;add(root,&root_n,longdir,1);add(child,&child_n,"Child.rfm",0);
 scan_dir("root",&list,0);assert(list.count==3&&reads==4&&parses==3&&opens==2&&closes==2);
 assert(!strcmp(list.items[0].file,"Short.rfm")&&!strcmp(list.items[0].stem,"Short"));
 assert(!strcmp(list.items[1].file,valid)&&strlen(list.items[1].stem)==59&&list.items[1].stem[59]==0);
 assert(!strcmp(list.items[2].file,"Child.rfm")&&!strcmp(list.items[2].stem,"Child"));
 qsort(list.items,(size_t)list.count,sizeof(*list.items),cmp_rfm);assert(!strcmp(list.items[0].file,"Child.rfm")&&!strcmp(list.items[1].file,"Short.rfm")&&!strcmp(list.items[2].file,valid));
 clear(&list);memset(longdir,'d',255);longdir[255]=0;add(root,&root_n,longdir,1);add(child,&child_n,"Child.rfm",0);scan_dir("root",&list,0);assert(list.count==1&&reads==1&&opens==2&&closes==2&&!strcmp(list.items[0].file,"Child.rfm"));
 clear(&list);puts("PASS rFm scan filename bounds");return 0;}
