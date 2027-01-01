/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include "fsutil.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
typedef double preal;
#define PR(x) (x)
#define PL_FD(f,d) (f)
#define PL_DEG (0.017453292519943295)
#define PCOPY(d,s,n) do { int cp_;for(cp_=0;cp_<(n);cp_++)(d)[cp_]=(s)[cp_]; } while(0)
#define PDOT3(a,b) ((a)[0]*(b)[0]+(a)[1]*(b)[1]+(a)[2]*(b)[2])
#define KV_PR3(dst,e) do { int j_;for(j_=0;j_<3;j_++)(dst)[j_]=kv_entry_pr(e,j_); } while(0)
#include "types.inc"
typedef struct {preal pl_rot[9];} Car;
static Head g_head;
static Car g_car;
static const char *vehicle_text;
static size_t vehicle_size = SIZE_MAX;
static int lookups, head_reads;
static char last_name[PATH_CAP];
static const char *head_text="HeadMass=8\nSpring=Sliding\nSpringDir=(0,1,0)\nSpringParams=(4,2)\n";
int read_file(const char *p,uint8_t **out,size_t *size){const char *s;size_t n;
 if(!strcmp(p,"vehicle")){s=vehicle_text;if(!s)return 0;n=vehicle_size==SIZE_MAX?strlen(s):vehicle_size;}
 else {head_reads++;s=head_text;n=strlen(s);}
 *out=malloc(n+1);assert(*out);memcpy(*out,s,n);(*out)[n]=0;*size=n;return 1;}
void parent_of(const char *p,char *out,size_t cap){(void)p;str_copy(out,cap,"cars/team");}
static const char *vref_vehicles_dir(void){return "cars";}
int veh_ref_find(const char *d,const char *r,const char *name,const char *e,char *out,size_t cap){(void)d;(void)r;(void)e;lookups++;str_copy(last_name,sizeof(last_name),name);str_copy(out,cap,"head.ini");return 1;}
static preal kv_entry_pr(const Kv *e,int i){return e->v[i];}
static void head_place(Car *c){(void)c;}
static void head_step(Car *c,preal h){(void)c;(void)h;}
static void head_offset(Car *c,preal p[3],preal r[3],int k){(void)c;(void)k;memset(p,0,3*sizeof(*p));memset(r,0,3*sizeof(*r));}
static void rot_matrix(const preal v[3],preal m[9]){(void)v;memset(m,0,9*sizeof(*m));m[0]=m[4]=m[8]=1;}
static void mat_mul_vec(const preal m[9],const preal v[3],preal out[3]){(void)m;memcpy(out,v,3*sizeof(*out));}
static void pl_take(Car *c){(void)c;}
#include "bodies.inc"
static void run(const char *text,size_t size,int expected,const char *name){
 vehicle_text=text;vehicle_size=size;lookups=head_reads=0;phys_head_setup("vehicle",NULL);
 assert(lookups==expected && head_reads==expected);
 if(expected){assert(g_head.on && g_head.springs==1 && g_head.mass==8);if(name)assert(!strcmp(last_name,name));}
 else {Head zero;memset(&zero,0,sizeof(zero));assert(!memcmp(&g_head,&zero,sizeof(zero)));}
}
static void ordinary(const char *text,int expected,const char *name){run(text,SIZE_MAX,expected,name);}
int main(void){char text[8000],name[120],longline[310];int i;static Kv kv[256],legacy[256];KvParseObservation o;int a,b;
 ordinary("HeadPhysics=good\n",1,"good");lookups=head_reads=0;phys_head_setup(NULL,NULL);assert(!lookups&&!head_reads&&!g_head.on);ordinary(NULL,0,NULL);ordinary("HeadPhysics=good\n",1,"good");
 ordinary("Other=1\n",0,NULL);ordinary("HeadPhysics=old\nHeadPhysics=new\n",1,"new");
 for(i=62;i<=64;i++){memset(name,'x',(size_t)i);name[i]=0;snprintf(text,sizeof(text),"HeadPhysics=%s\n",name);ordinary(text,i<=63,name);}
 memset(longline,'x',sizeof(longline));longline[255]=0;snprintf(text,sizeof(text),"//%s\nHeadPhysics=good\n",longline+2);ordinary(text,1,"good");
 longline[255]='x';longline[256]=0;snprintf(text,sizeof(text),"//%s\nHeadPhysics=good\n",longline+2);ordinary(text,0,NULL);
 memset(longline,' ',sizeof(longline)-1);longline[sizeof(longline)-1]=0;
 snprintf(text,sizeof(text),"HeadPhysics=good\n%sHeadPhysics=other\n",longline);ordinary(text,0,NULL);
 snprintf(text,sizeof(text),"HeadPhysics=good\nOther=%s\n",longline);ordinary(text,0,NULL);
 strcpy(text,"HeadPhysics=good\n");for(i=0;i<255;i++)strcat(text,"Other=1\n");ordinary(text,1,"good");strcat(text,"HeadPhysics=other\n");ordinary(text,0,NULL);
 {static const char nul[]="HeadPhysics=good\n\0HeadPhysics=other\n";run(nul,sizeof(nul)-1,0,NULL);}
 memset(name,'x',64);name[64]=0;snprintf(text,sizeof(text),"[A]\nHeadPhysics=%s\n[B]\nHeadPhysics=good\n",name);ordinary(text,0,NULL);
 a=parse_kv_observed("[A]\nHeadPhysics=good\nValue=1\nValue+=2\n",kv,256,0,&o);b=parse_kv("[A]\nHeadPhysics=good\nValue=1\nValue+=2\n",legacy,256,0);assert(a==b&&!memcmp(kv,legacy,(size_t)a*sizeof(Kv)));
 puts("headphysics reference bounds: ok");return 0;}
