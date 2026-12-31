/* Production seeded-weather generation with fake storage and parsing seams. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PATH_CAP 512
typedef struct {int unused;} Rfm;
typedef struct {char text[64];} WeatherBlock;
static struct {char *m4_text;int m4_ok;char m4_path[PATH_CAP],m4_root[PATH_CAP],m4_gdb[PATH_CAP];const Rfm *m4_rfm;unsigned m4_seed;} g_fx;
static int write_ok,read_mode,reads,writes,empty_freed;
static void *empty_data;
static void tracked_free(void *p){if(p&&p==empty_data){empty_freed++;empty_data=NULL;}free(p);}
#define free tracked_free
static void str_copy(char *out,size_t cap,const char *in){snprintf(out,cap,"%s",in);}
static double session_abs_start(int i,const Rfm *r){(void)r;return i;}
static double track_gdb_value(const char *k,double v){(void)k;return v;}
static size_t weather_random_text(double a,double b,const double *s,unsigned seed,char *out,size_t cap){(void)a;(void)b;(void)s;return (size_t)snprintf(out,cap,"seed=%u",seed);}
static const char *plat_own_root(const char *r){return r;}
static int rfm_config_value_diagnostic(const char *r,const char *key,const char *fallback,char *out,size_t cap,int *truncated){(void)r;(void)key;str_copy(out,cap,fallback);*truncated=0;return 0;}
static int resolve_from(const char *root,const char *rel,char *out,size_t cap){(void)root;(void)rel;(void)out;(void)cap;return 0;}
static void make_dirs(const char *p){(void)p;}
static int write_file(const char *path,const void *text,size_t size){(void)path;(void)text;(void)size;writes++;return write_ok;}
/* Modes: 0 stale/successful readback; 1 read failure; 2 success with allocated empty buffer. */
static int read_file(const char *path,uint8_t **out,size_t *size){const char *text="STALE";(void)path;reads++;if(read_mode==1)return 0;if(read_mode==2){empty_data=malloc(1);*out=empty_data;*size=0;return 1;}*size=strlen(text);*out=malloc(*size+1);memcpy(*out,text,*size+1);return 1;}
static int weather_text_block(const char *text,int session,WeatherBlock *out){(void)session;str_copy(out->text,sizeof(out->text),text);return 1;}
#include "weather_generation_bodies.inc"
int main(void){WeatherBlock block;Rfm rfm;
 write_ok=0;read_mode=0;assert(mode4_make("root","track",&rfm,123));assert(wfx_mode4_seed()==123&&wfx_mode4_block(0,&block)&&!strcmp(block.text,"seed=123")&&writes==1&&reads==0);
 write_ok=1;assert(wfx_mode4_again(456));assert(wfx_mode4_seed()==456&&wfx_mode4_block(0,&block)&&!strcmp(block.text,"STALE")&&reads==1);
 read_mode=1;assert(wfx_mode4_again(789));assert(wfx_mode4_seed()==789&&wfx_mode4_block(0,&block)&&!strcmp(block.text,"seed=789")&&reads==2);
 read_mode=2;assert(wfx_mode4_again(111));assert(wfx_mode4_seed()==111&&wfx_mode4_block(0,&block)&&!strcmp(block.text,"seed=111")&&reads==3&&empty_freed==1);
 tracked_free(g_fx.m4_text);g_fx.m4_text=NULL;puts("PASS weather generation write failure");return 0;
}
