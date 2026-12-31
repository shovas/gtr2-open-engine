#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
#define NET_SLOTS 1
#define NET_CHAT_MAX 256
#define NET_NAME_MAX 64
static char g_userdir[PATH_CAP], g_garage_root[PATH_CAP], g_player[64], g_header[64], g_fav[64];
static int g_gal_read, g_gal_n;
static int occupied, writes, fail_write, mkdirs, scans, removals, shown, logs;
static char seen[PATH_CAP], listing[1024], translation[160] = "Received";
static struct {int used; char name[32];} g_slot[NET_SLOTS] = {{1,"Sender"}};
static void str_copy(char *o,size_t n,const char *s){if(n)snprintf(o,n,"%s",s);}
static const char *user_root(const char *s){return s;}
static const char *lang_tr(const char *s){return strcmp(s,"Received") ? s : translation;}
static void settings_dir(char *o,size_t n){snprintf(o,n,"%s/Settings",g_userdir);}
static void join(char *o,size_t n,const char *a,const char *b){snprintf(o,n,"%s/%s",a,b);}
static int file_exists(const char *p){int i=0;const char *s=strrchr(p,'/');if(s)sscanf(s,"/Sender%d.svm",&i);return i>0&&i<=occupied;}
static int write_text(const char *p,const char *s){(void)s;writes++;str_copy(seen,sizeof(seen),p);return !fail_write;}
static void fake_mkdir(const char *p){(void)p;mkdirs++;}
#define MAKE_DIR(p) fake_mkdir(p)
static void folders_scan(void){scans++;}
static void files_scan(void){scans++;}
static int dir_list(const char *p,char **out){(void)p;*out=malloc(strlen(listing)+2);memcpy(*out,listing,strlen(listing)+2);return listing[0]?1:0;}
static int fake_remove(const char *p){(void)p;removals++;return 0;}
#define remove fake_remove
static double settings_value(const char *k,double v){(void)k;(void)v;return 1;}
static void netsvm_file_base(const char *name,char *out,size_t cap){str_copy(out,cap,name);}
static void net_say(const char *fmt,...){(void)fmt;logs++;}
static void show(const char *s){(void)s;shown++;}
#include "garage_received_bodies.inc"
#undef remove
static void reset(void){strcpy(g_userdir,"root/UserData/Player");strcpy(translation,"Received");occupied=writes=fail_write=mkdirs=scans=removals=shown=logs=0;seen[0]=listing[0]=listing[1]=0;}
int main(void){char out[PATH_CAP], root[PATH_CAP+1], base[PATH_CAP+1];
 reset();occupied=98;assert(garage_received_save("Sender","DATA",out,sizeof(out))==1);assert(writes==1&&strstr(out,"Sender99.svm")&&scans==2);
 reset();occupied=99;assert(!garage_received_save("Sender","DATA",out,sizeof(out)));assert(!writes&&!mkdirs&&!scans&&!out[0]);
 reset();fail_write=1;assert(!garage_received_save("Sender","DATA",out,sizeof(out)));assert(writes==1&&!scans&&!out[0]);
 reset();memset(base,'x',sizeof(base)-1);base[sizeof(base)-1]=0;assert(!garage_received_save(base,"DATA",out,sizeof(out)));assert(!writes&&!mkdirs&&!scans);
 reset();{size_t n=PATH_CAP-1-strlen("/Settings/Received/Sender01.svm");memset(g_userdir,'x',n);g_userdir[n]=0;assert(garage_received_save("Sender","DATA",out,sizeof(out))&&strlen(seen)==PATH_CAP-1);g_userdir[n]='x';g_userdir[n+1]=0;writes=mkdirs=scans=0;assert(!garage_received_save("Sender","DATA",out,sizeof(out))&&!writes&&!mkdirs&&!scans);}
 reset();memset(g_userdir,'x',sizeof(g_userdir)-1);g_userdir[sizeof(g_userdir)-1]=0;assert(!garage_received_save("Sender","DATA",out,sizeof(out)));assert(!writes&&!mkdirs&&!scans);assert(!garage_received_clear()&&!removals);
 reset();memset(root,'x',sizeof(root)-1);root[sizeof(root)-1]=0;garage_set_player(root,"Player","");assert(!g_userdir[0]);assert(!garage_received_save("Sender","DATA",out,sizeof(out))&&!writes);
 reset();strcpy(listing,"good.svm");listing[strlen(listing)+1]=0;assert(garage_received_clear()==1&&removals==1&&scans==2);
 reset();memset(g_userdir,'x',480);g_userdir[480]=0;memset(listing,'z',40);strcpy(listing+40,".svm");listing[strlen(listing)+1]=0;assert(!garage_received_clear()&&!removals&&!scans);
 reset();memset(translation,'z',120);translation[120]=0;assert(!garage_received_save("Sender","DATA",out,sizeof(out))&&!writes);assert(!garage_received_clear()&&!removals);
 reset();strcpy(translation,"Recus");assert(garage_received_save("Sender","DATA",out,sizeof(out))&&strstr(out,"/Settings/Recus/Sender01.svm"));
 reset();occupied=99;svm_keep(0,"DATA");assert(!writes&&!shown&&logs==1);
 reset();svm_keep(0,"DATA");assert(writes==1&&shown==1&&logs==1);
 puts("PASS received setup safety");return 0;
}
