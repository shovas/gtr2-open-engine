/* Production AI learning serializer with synthetic values and fake storage. */
#include <assert.h>
#include <float.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PATH_CAP 512
typedef struct {char veh_file[PATH_CAP];} Bot;
static float lat[2],spd[2],*g_lrn_lat=lat,*g_lrn_spd=spd;
static int g_lrn_n,vehicles=2,dirs,writes,bad_length,fail_write,fail_format,allocations;
static size_t allocated;
static char g_lrn_written[PATH_CAP],stored[512];
static int field_vehicles(void){return vehicles;}
static void parent_of(const char *p,char *out,size_t cap){(void)p;snprintf(out,cap,"car");}
static int lrn_mirror(const char *p,char *out,size_t cap){(void)p;snprintf(out,cap,"mirror");return 1;}
static void lrn_file_name(char *out,size_t cap){snprintf(out,cap,"track.ini");}
static void make_dirs(const char *p){(void)p;dirs++;}
static void *xmalloc(size_t n){void *p=malloc(n);assert(p);allocated=n;allocations++;return p;}
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static int write_file(const char *p,const void *data,size_t len){assert(!strcmp(p,"mirror/track.ini"));writes++;if(len>allocated){bad_length=1;return 0;}if(fail_write)return 0;assert(len<sizeof(stored));memcpy(stored,data,len);stored[len]=0;return 1;}
static int fake_snprintf(char *out,size_t cap,const char *fmt,...){int n;va_list ap;if(fail_format&&!strncmp(fmt,"lat=",4))return -1;va_start(ap,fmt);n=vsnprintf(out,cap,fmt,ap);va_end(ap);return n;}
#define snprintf fake_snprintf
#include "ai_learn_write.inc"
#undef snprintf
static void reset(void){memset(lat,0,sizeof(lat));memset(spd,0,sizeof(spd));g_lrn_lat=lat;g_lrn_spd=spd;g_lrn_n=1;vehicles=2;dirs=writes=bad_length=fail_write=fail_format=allocations=0;allocated=0;strcpy(g_lrn_written,"previous-path");strcpy(stored,"previous-file");}
int main(void){Bot b={{0}};strcpy(b.veh_file,"car/vehicle.veh");
 reset();lat[0]=FLT_MAX;spd[0]=FLT_MAX;lrn_write(&b);assert(!writes&&!dirs&&!bad_length&&!strcmp(stored,"previous-file")&&!strcmp(g_lrn_written,"previous-path"));
 reset();g_lrn_n=0;lrn_write(&b);assert(writes==1&&!strcmp(stored,"size=0\r\n\r\n")&&!strcmp(g_lrn_written,"mirror/track.ini"));
 reset();g_lrn_n=2;lat[0]=1.25f;spd[0]=-2.5f;lat[1]=0.5f;spd[1]=3;lrn_write(&b);assert(writes==1&&!strcmp(stored,"size=2\r\nlat=(0,1.250,-2.500)\r\nlat=(1,0.500,3.000)\r\n\r\n"));
 reset();fail_write=1;lrn_write(&b);assert(writes==1&&!strcmp(stored,"previous-file")&&!strcmp(g_lrn_written,"previous-path"));
 reset();fail_format=1;lrn_write(&b);assert(!writes&&!dirs&&!strcmp(stored,"previous-file")&&!strcmp(g_lrn_written,"previous-path"));
 reset();g_lrn_n=-1;lrn_write(&b);assert(!writes&&!dirs&&!allocations);
 reset();g_lrn_spd=NULL;lrn_write(&b);assert(!writes&&!dirs&&!allocations);
 reset();vehicles=1;lrn_write(&b);assert(!writes&&!dirs&&!allocations);
 puts("PASS AI learning serialization bounds");return 0;}
