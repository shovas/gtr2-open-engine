/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
static const char *vehicle_text;
static char selected[128];
static struct {int kind;} g_race;
static int read_file(const char *path,uint8_t **out,size_t *size) {
    (void)path;if(!vehicle_text) return 0;*size=strlen(vehicle_text);*out=malloc(*size+1);assert(*out);memcpy(*out,vehicle_text,*size+1);return 1;
}
static void *xrealloc(void *p,size_t n){void *q=realloc(p,n);assert(q);return q;}
static float settings_value(const char *key,float fallback){(void)key;(void)fallback;return 1;}
static int garage_fixed_setup(const char *cls,char *out,size_t cap){snprintf(selected,sizeof(selected),"%s",cls);snprintf(out,cap,"fixed.svm");return 1;}
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static int track_gdb_text(const char *k,char *out,size_t cap){(void)k;(void)out;(void)cap;return 0;}
static const char *phys_track_gdb(void){return "track.gdb";}
static void parent_of(const char *a,char *b,size_t c){(void)a;str_copy(b,c,"root");}
static const char *vref_vehicles_dir(void){return "root";}
static int veh_ref_find(const char *a,const char *b,const char *c,const char *d,char *e,size_t f){(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;return 0;}
static const char *apps_root(void){return "root";}
static const char *plat_own_root(const char *s){return s;}
static int find_ci(const char *a,const char *b,char *c,size_t d){(void)a;(void)b;(void)c;(void)d;return 0;}
#include "class_bodies.inc"
static void check(const char *text,const char *expected){char out[128];vehicle_text=text;ai_veh_classes("fake.veh",out,sizeof(out));assert(!strcmp(out,expected));}
int main(void){char out[128],why[128];
 check("ClassesExtra=Decoy\nClasses=Actual\n","Actual");
 check("  cLaSsEs \t = \"GT_A,GT_B\"\n","GT_A,GT_B");
 check("ClassesX=bad\nClasses Extra=bad\nClasses#=bad\nClasses = Good\n","Good");
 check("Classes\nOther=bad\nClasses = Correct\n","Correct");
 check("Classes = First\nClasses=Second\n","First");
 check("Classes   \nOther=bad\n","");check("NotClasses=bad\n","");check(NULL,"");
 vehicle_text="ClassesExtra=Decoy\nClasses = Actual\n";ai_setup_file("fake.veh",out,sizeof(out),why,sizeof(why));
 assert(!strcmp(selected,"Actual")&&!strcmp(out,"fixed.svm")&&!strcmp(why,"fixed"));
 puts("fixed setup exact class key: ok");return 0;}
