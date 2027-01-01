/* SPDX-License-Identifier: MPL-2.0 */
#define _GNU_SOURCE
#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#ifdef CHECKED_MODEL
/* Test-only conservative policy: reject no digits, suffix, range, underflow,
   nonfinite, subnormal float range or double-to-float overflow. LC_NUMERIC is deliberately retained. */
static int checked_progress_numbers(const char *a,const char *b,int *grade,float *time){
 char *e;long v;double t;
 errno=0;v=strtol(a,&e,10);if(e==a||errno==ERANGE||v<INT_MIN||v>INT_MAX)return 0;
 while(*e&&isspace((unsigned char)*e))e++;
 if(*e)return 0;
 errno=0;t=strtod(b,&e);if(e==b||errno==ERANGE||!isfinite(t)||fabs(t)>FLT_MAX||(t!=0.0&&fabs(t)<FLT_MIN))return 0;
 while(*e&&isspace((unsigned char)*e))e++;
 if(*e)return 0;
 *grade=(int)v;*time=(float)t;return 1;
}
#endif
#define main old_progress_model_main
#include "test_ds_progress_failure_model.c"
#undef main
static void malformed(const char *input,const char *old_expected){
 size_t n=strlen(input);reset(input,1);ds_prog_record("A",2,4);
#ifdef CHECKED_MODEL
 (void)old_expected;assert(g_ds_prog_count==1&&!strcmp(g_ds_prog[0].title,"A"));assert(g_ds_prog_read_error&&!output_opens&&!attempted_renames&&!remove_calls);
 assert(target_size==n&&!memcmp(target,input,n));ds_prog_record("NEW",1,1);
 assert(!output_opens&&!attempted_renames&&!remove_calls&&target_size==n&&!memcmp(target,input,n));
#else
 (void)n;assert(!g_ds_prog_read_error&&output_opens==1&&attempted_renames==1);
 assert(!strcmp(target,old_expected));
#endif
}
static void valid_controls(void){
 reset(" A= +1 , 1.25e1 \nB=0,-0.000\nX=Y=2,3.000\nZ=-3,2.000\n",1);
 ds_prog_load();assert(!g_ds_prog_read_error&&g_ds_prog_count==4);
 assert(!strcmp(g_ds_prog[0].title,"A")&&g_ds_prog[0].grade==1&&g_ds_prog[0].best_time==12.5f);
 assert(g_ds_prog[1].grade==0&&g_ds_prog[1].best_time==0.0f&&signbit(g_ds_prog[1].best_time));
 assert(!strcmp(g_ds_prog[2].title,"X=Y")&&g_ds_prog[2].grade==2&&g_ds_prog[2].best_time==3.0f);
 assert(!strcmp(g_ds_prog[3].title,"Z")&&g_ds_prog[3].grade==-3);
 ds_prog_record("A",2,4);assert(output_opens==1&&attempted_renames==1);
}
static void writer_roundtrip(void){
 reset("",0);ds_prog_record("One",1,1.25f);ds_prog_record("Two",2,-0.0f);ds_prog_record("Round",1,1.23456f);assert(attempted_renames==3);
 assert(strstr(target,"One=1,1.250\n")&&strstr(target,"Two=2,-0.000\n")&&strstr(target,"Round=1,1.235\n"));
 memset(g_ds_prog,0,sizeof(g_ds_prog));g_ds_prog_count=g_ds_prog_loaded=g_ds_prog_read_error=0;ds_prog_load();
 assert(g_ds_prog_count==3&&g_ds_prog[0].best_time==1.25f&&signbit(g_ds_prog[1].best_time));
}
int main(void){
 assert(setlocale(LC_NUMERIC,"C"));
 malformed("A=1,5\nB=2x,3\n", "A=2,4.000\nB=2,3.000\n");
 malformed("B=2,3x\nA=1,5\n", "B=2,3.000\nA=2,4.000\n");
 malformed("A=1,5\nB=,3\n", "A=2,4.000\nB=0,3.000\n");
 malformed("A=1,5\nB=2,\n", "A=2,4.000\nB=2,0.000\n");
 reset("A=2x,5\n",1);ds_prog_record("NEW",1,1);
#ifdef CHECKED_MODEL
 assert(g_ds_prog_read_error&&!output_opens&&!attempted_renames&&!strcmp(target,"A=2x,5\n"));
#else
 assert(!g_ds_prog_read_error&&attempted_renames==1&&!strcmp(target,"A=2,5.000\nNEW=1,1.000\n"));
#endif
 valid_controls();writer_roundtrip();
#ifdef CHECKED_MODEL
 {const char *bad[]={"B=99999999999999999999999999,1\n","B=1,1e9999\n","B=1,1e39\n","B=1,nan\n","B=1,inf\n","B=1,1e-9999\n","B=1,1e-50\n"};size_t i;for(i=0;i<sizeof(bad)/sizeof(bad[0]);i++){
  char input[256];snprintf(input,sizeof(input),"A=1,5\n%s",bad[i]);reset(input,1);ds_prog_record("A",2,4);
  assert(g_ds_prog_read_error&&!output_opens&&!attempted_renames&&target_size==strlen(input)&&!memcmp(target,input,target_size));}}
#endif
 if(setlocale(LC_NUMERIC,"de_DE.utf8")){
  assert(!strcmp(localeconv()->decimal_point,","));reset("A=1,12,500\n",1);ds_prog_load();assert(!g_ds_prog_read_error&&g_ds_prog_count==1&&g_ds_prog[0].best_time==12.5f);
  ds_prog_record("A",2,4.25f);assert(attempted_renames==1&&!strcmp(target,"A=2,4,250\n"));
  memset(g_ds_prog,0,sizeof(g_ds_prog));g_ds_prog_count=g_ds_prog_loaded=g_ds_prog_read_error=0;ds_prog_load();assert(!g_ds_prog_read_error&&g_ds_prog[0].best_time==4.25f);
  puts("LC_NUMERIC=de_DE.utf8 decimal-comma actual writer/load passed");
  assert(setlocale(LC_NUMERIC,"C"));memset(g_ds_prog,0,sizeof(g_ds_prog));g_ds_prog_count=g_ds_prog_loaded=g_ds_prog_read_error=0;ds_prog_load();
#ifdef CHECKED_MODEL
  assert(g_ds_prog_read_error&&g_ds_prog_count==0);puts("comma-written/C-read: checked policy skips and protects");
#else
  assert(!g_ds_prog_read_error&&g_ds_prog_count==1&&g_ds_prog[0].best_time==4.0f);puts("comma-written/C-read: baseline time prefix becomes 4");
#endif
 }else puts("LC_NUMERIC=de_DE.utf8 unavailable");
#ifdef CHECKED_MODEL
 puts("test-only checked policy preserves malformed synthetic bytes");
#else
 puts("actual baseline normalizes malformed synthetic numbers");
#endif
 return 0;
}
