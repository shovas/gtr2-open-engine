/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PATH_CAP 512
typedef struct {int unused;} Rfm;
typedef struct {char text[64];} WeatherBlock;
static struct {char *m4_text;int m4_ok;char m4_path[PATH_CAP],m4_root[PATH_CAP],m4_gdb[PATH_CAP];const Rfm *m4_rfm;unsigned m4_seed;} g_fx;
static int config_trunc,resolve_ok,mkdirs,writes,reads,write_ok,read_ok,generation_fail;static char resolved[PATH_CAP],last_write[PATH_CAP],last_dir[PATH_CAP];
static void str_copy(char *out,size_t cap,const char *in){if(cap)snprintf(out,cap,"%s",in);}
static double session_abs_start(int i,const Rfm *r){(void)r;return i;}
static double track_gdb_value(const char *k,double v){(void)k;return v;}
static size_t weather_random_text(double a,double b,const double *s,unsigned seed,char *out,size_t cap){(void)a;(void)b;(void)s;if(generation_fail)return 0;return (size_t)snprintf(out,cap,"seed=%u",seed);}
static const char *plat_own_root(const char *r){return r;}
static int rfm_config_value_diagnostic(const char *r,const char *key,const char *fallback,char *out,size_t cap,int *truncated){(void)r;(void)key;str_copy(out,cap,fallback);*truncated=config_trunc;return 0;}
static int rfm_config_value(const char *r,const char *key,const char *fallback,char *out,size_t cap){int ignored;return rfm_config_value_diagnostic(r,key,fallback,out,cap,&ignored);}
static int resolve_from(const char *base,const char *rel,char *out,size_t cap){(void)base;(void)rel;if(!resolve_ok)return 0;str_copy(out,cap,resolved);return 1;}
static void make_dirs(const char *p){mkdirs++;str_copy(last_dir,sizeof(last_dir),p);}
static int write_file(const char *path,const void *text,size_t size){(void)text;(void)size;writes++;str_copy(last_write,sizeof(last_write),path);return write_ok;}
static int read_file(const char *path,uint8_t **out,size_t *size){const char *text="READBACK";(void)path;reads++;if(!read_ok)return 0;*size=strlen(text);*out=malloc(*size+1);memcpy(*out,text,*size+1);return 1;}
static int weather_text_block(const char *text,int session,WeatherBlock *out){(void)session;str_copy(out->text,sizeof(out->text),text);return 1;}
#include "weather_bodies.inc"
static void reset(void){config_trunc=resolve_ok=mkdirs=writes=reads=generation_fail=0;write_ok=read_ok=1;resolved[0]=last_write[0]=last_dir[0]=0;}
static void make_dirlen(size_t len){memset(resolved,'d',len);resolved[len]=0;resolve_ok=1;}
int main(void){Rfm r;WeatherBlock b;char root[600],gdb[600];
 reset();config_trunc=1;write_ok=0;assert(mode4_make("root","track",&r,1)&&wfx_mode4_seed()==1&&wfx_mode4_block(0,&b)&&!strcmp(b.text,"seed=1"));assert(!mkdirs&&!writes&&!reads&&!g_fx.m4_path[0]);
 reset();make_dirlen(499);assert(mode4_make("root","track",&r,2)&&mkdirs==1&&writes==1&&reads==1&&strlen(last_write)==511&&!strcmp(g_fx.m4_text,"READBACK"));
 reset();make_dirlen(500);assert(mode4_make("root","track",&r,3)&&!mkdirs&&!writes&&!reads&&!g_fx.m4_path[0]&&!strcmp(g_fx.m4_text,"seed=3"));
 reset();memset(root,'r',499-strlen("/UserData/Log"));root[499-strlen("/UserData/Log")]=0;assert(mode4_make(root,"track",&r,30)&&mkdirs==1&&writes==1&&strlen(last_write)==511);
 reset();memset(root,'r',500-strlen("/UserData/Log"));root[500-strlen("/UserData/Log")]=0;assert(mode4_make(root,"track",&r,31)&&!mkdirs&&!writes&&!reads&&!g_fx.m4_path[0]);
 reset();memset(root,'r',498);root[498]=0;assert(mode4_make(root,"track",&r,4)&&!mkdirs&&!writes&&!reads&&!g_fx.m4_path[0]);
 reset();assert(mode4_make("root","track",&r,5)&&mkdirs==1&&writes==1&&reads==1&&!strcmp(last_dir,"root/UserData/Log")&&!strcmp(last_write,"root/UserData/Log/weather.txt"));
 reset();write_ok=0;assert(mode4_make("root","track",&r,6)&&writes==1&&!reads&&!strcmp(g_fx.m4_text,"seed=6"));reset();read_ok=0;assert(mode4_make("root","track",&r,7)&&writes==1&&reads==1&&!strcmp(g_fx.m4_text,"seed=7"));
 reset();memset(root,'r',512);root[512]=0;config_trunc=1;assert(mode4_make(root,"track",&r,8)&&!wfx_mode4_again(9)&&wfx_mode4_seed()==8&&!strcmp(g_fx.m4_text,"seed=8"));
 reset();memset(gdb,'g',512);gdb[512]=0;config_trunc=1;assert(mode4_make("root",gdb,&r,10)&&!wfx_mode4_again(11)&&wfx_mode4_seed()==10&&!strcmp(g_fx.m4_text,"seed=10"));
 reset();assert(mode4_make("root","track",&r,12)&&wfx_mode4_again(13)&&wfx_mode4_seed()==13);
 reset();assert(mode4_make("root","track",&r,14));assert(!mode4_make("root",NULL,&r,15));assert(!wfx_mode4_again(16)&&!g_fx.m4_gdb[0]&&!g_fx.m4_root[0]&&!g_fx.m4_rfm);
 reset();generation_fail=1;assert(!mode4_make("root","track",&r,17));generation_fail=0;assert(wfx_mode4_again(18)&&wfx_mode4_seed()==18);
 free(g_fx.m4_text);puts("weather publication bounds: ok");return 0;}
