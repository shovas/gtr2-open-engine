/* Production met_save body with synthetic records, no network or real file writes. */
#include <assert.h>
#include <stdarg.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PATH_CAP 512
#define MET_MAX 16
#define MET_NAME 23
typedef struct {char text[64];} PlatAddr;
static struct {unsigned char key[32];char name[MET_NAME+1];long long t;int host;PlatAddr a[4];int an;} g_met[MET_MAX];
static int g_met_n,g_met_dirty,failed,writes,pad_header;
static char stored[7000];
static void *xmalloc(size_t n){void *p=malloc(n);assert(p);return p;}
static void str_copy(char *o,size_t cap,const char *s){if(cap)snprintf(o,cap,"%s",s);}
static void na_text(const PlatAddr *a,char *out,size_t cap){str_copy(out,cap,a->text);}
static void port_dir_path(char *out,size_t cap,const char *name){snprintf(out,cap,"test/%s",name);}
static int write_file(const char *p,const void *data,size_t n){assert(!strcmp(p,"test/players_met.txt"));writes++;if(failed)return 0;assert(n<sizeof(stored));memcpy(stored,data,n);stored[n]=0;return 1;}
static int fake_snprintf(char *out,size_t cap,const char *fmt,...){int r;va_list ap;if(pad_header&&!strncmp(fmt,"# Open-rFactor",14)){size_t n=cap-400;memset(out,'x',n);out[n]=0;return (int)n;}va_start(ap,fmt);r=vsnprintf(out,cap,fmt,ap);va_end(ap);return r;}
#define snprintf fake_snprintf
#include "met_save_body.inc"
#undef snprintf
static void reset(void){memset(g_met,0,sizeof(g_met));g_met_n=1;g_met_dirty=1;failed=writes=pad_header=0;strcpy(stored,"OLD");g_met[0].key[0]=1;strcpy(g_met[0].name,"Alice Test");g_met[0].t=42;g_met[0].host=1;strcpy(g_met[0].a[0].text,"192.0.2.1:1234");g_met[0].an=1;}
int main(void){int k;char expected[512];
 reset();failed=1;met_save();assert(g_met_dirty==1&&writes==1&&!strcmp(stored,"OLD"));failed=0;met_save();assert(!g_met_dirty&&writes==2);snprintf(expected,sizeof(expected),"# Open-rFactor: the players this machine met (their keys, last addresses), tried first.\nplayer %02x%062d 42 1 Alice_Test\nat 192.0.2.1:1234\n",1,0);assert(!strcmp(stored,expected));met_save();assert(writes==2);
 reset();pad_header=1;met_save();assert(g_met_dirty==1&&!writes&&!strcmp(stored,"OLD"));pad_header=0;met_save();assert(!g_met_dirty&&writes==1);
 reset();g_met_n=MET_MAX;for(k=0;k<MET_MAX;k++){g_met[k].key[0]=(unsigned char)(k+1);snprintf(g_met[k].name,sizeof(g_met[k].name),"P%d",k);}met_save();assert(!g_met_dirty&&writes==1&&strstr(stored," P15\n"));
 reset();g_met_n=MET_MAX;for(k=0;k<MET_MAX;k++){int j;g_met[k].key[0]=(unsigned char)(k+1);memset(g_met[k].name,'n',MET_NAME);g_met[k].name[MET_NAME]=0;g_met[k].t=LLONG_MIN;g_met[k].host=1;g_met[k].an=4;for(j=0;j<4;j++){memset(g_met[k].a[j].text,'a',63);g_met[k].a[j].text[63]=0;}}met_save();assert(!g_met_dirty&&writes==1);{int count=0;const char *p=stored;while((p=strstr(p,"player "))){count++;p+=7;}assert(count==MET_MAX);}
 puts("PASS remembered-player save failure");return 0;}
