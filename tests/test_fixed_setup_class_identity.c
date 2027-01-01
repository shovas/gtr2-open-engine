/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
typedef struct {const char *path,*classes;} CatalogItem;
typedef struct {const char *name;} UpgradeClass;
typedef struct {int class_count;UpgradeClass classes[8];} UpgradeSet;
typedef struct {char track[96],classes[160];int session;char file[PATH_CAP];} GalEntry;
static CatalogItem car;static void *g_cat;static UpgradeSet g_upgrades;static int g_career;
static GalEntry *g_gal;static int g_gal_n,g_gal_cap,g_session_kind;static char g_fav[PATH_CAP],g_userdir[]="user";
static struct {char key[96];} g_trk;
static const char *(*g_class_fn)(void);static char g_veh_class[96];static int writes;
static const CatalogItem *content_selected_vehicle(void *cat){(void)cat;return &car;}
static void refresh_upgrades(void){}
static void *career_owned(void *c,const char *p){(void)c;(void)p;return NULL;}
static const char *score_class = "";
static const char *upgrades_score_class(UpgradeSet *s,void *o){(void)s;(void)o;return score_class;}
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static void *xrealloc(void *p,size_t n){void *q=realloc(p,n);assert(q);return q;}
static void gal_load(void){}static void gal_write(void){writes++;}static void trk_sync(void){}
static void gal_port_path(const char *file,char *out,size_t cap){str_copy(out,cap,file);}
static int file_exists(const char *path){return !strncmp(path,"known/",6);}
static void gal_forget(const char *path){(void)path;assert(!"unexpected missing synthetic file");}
#include "gal_bodies.inc"
int main(void){char out[PATH_CAP];
 car.path="car.veh";car.classes="A,B";strcpy(g_trk.key,"TRACK");g_class_fn=gal_vehicle_classes;g_session_kind=0;
 assert(!strcmp(gal_classes(),"A B"));assert(!gal_set("known/base","TRACK",1)&&writes==1&&g_gal_n==1);
 assert(!strcmp(g_gal[0].classes,"A B"));assert(!garage_fixed_setup("A,B",out,sizeof(out))&&!out[0]);
 assert(garage_fixed_setup("A B",out,sizeof(out))&&!strcmp(out,"known/base"));
 str_copy(g_gal[0].classes,sizeof(g_gal[0].classes),"");assert(garage_fixed_setup("unrelated",out,sizeof(out))&&!strcmp(out,"known/base"));
 {GalEntry *e=gal_add();str_copy(e->track,sizeof(e->track),"TRACK");str_copy(e->classes,sizeof(e->classes),"A B");str_copy(e->file,sizeof(e->file),"known/qual");e->session=5;}
 g_session_kind=3;assert(garage_fixed_setup("A B",out,sizeof(out))&&!strcmp(out,"known/qual"));
 g_session_kind=0;assert(garage_fixed_setup("A B",out,sizeof(out))&&!strcmp(out,"known/base"));
 /* Existing producer/lookup behavior with one declared upgrade class and a controlled score. */
 g_gal_n=0;g_upgrades.class_count=1;g_upgrades.classes[0].name="GT";score_class="GT2";car.classes="A,GT,B";
 assert(!strcmp(gal_classes(),"A B GT2"));assert(!gal_set("known/upgraded","TRACK",1));
 assert(!garage_fixed_setup("A,GT,B",out,sizeof(out))&&!out[0]);
 assert(garage_fixed_setup("A B GT2",out,sizeof(out))&&!strcmp(out,"known/upgraded"));
 free(g_gal);puts("fixed setup class identity: mismatch observed");return 0;}
