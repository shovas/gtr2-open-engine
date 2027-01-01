/* SPDX-License-Identifier: MPL-2.0 */
#define _GNU_SOURCE
#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#define DS_MAX_ENTRIES 256
#define CAP 4096
static char target[CAP], temporary[CAP];
static size_t target_size, temp_size, read_pos, read_fail_after;
static int target_exists, temp_exists, open_failure, read_failure;
static int write_mode, close_failure, rename_failure, attempted_renames, observed_read_fault, observed_write_fault;
static int remove_calls, write_closes, write_reports_failure, last_flush, temp_open_failure, output_opens;
static FILE *write_stream;
static char write_buffer[CAP];
static const char *plat_port_dir(void){return "synthetic";}
static void str_copy(char *dst,size_t cap,const char *s){if(cap)snprintf(dst,cap,"%s",s);}
static ssize_t fake_read(void *cookie,char *buf,size_t n){size_t left;(void)cookie;
 if(read_failure && read_pos>=read_fail_after){observed_read_fault=1;errno=EIO;return -1;}
 left=target_size-read_pos;if(read_failure && left>read_fail_after-read_pos)left=read_fail_after-read_pos;
 if(n>left)n=left;memcpy(buf,target+read_pos,n);read_pos+=n;return (ssize_t)n;}
static ssize_t fake_write(void *cookie,const char *buf,size_t n){(void)cookie;
 if(write_mode){observed_write_fault=1;errno=EIO;return -1;}
 if(n>CAP-1-temp_size){errno=ENOSPC;return -1;}
 memcpy(temporary+temp_size,buf,n);temp_size+=n;temporary[temp_size]=0;return (ssize_t)n;}
static int close_read(void *cookie){(void)cookie;return 0;}
static int close_write(void *cookie){(void)cookie;if(close_failure){errno=EIO;return -1;}return 0;}
static FILE *fake_fopen(const char *path,const char *mode){FILE *f;cookie_io_functions_t io={0};
 if(mode[0]=='r'){
  assert(!strcmp(path,"synthetic/drivingschool.ini"));
  if(open_failure || !target_exists){errno=open_failure?EACCES:ENOENT;return NULL;}
  read_pos=0;io.read=fake_read;io.close=close_read;f=fopencookie(NULL,"r",io);assert(f);assert(!setvbuf(f,NULL,_IONBF,0));return f;
 }
 assert(mode[0]=='w'&&!strcmp(path,"synthetic/drivingschool.ini.tmp"));output_opens++;if(temp_open_failure){errno=EACCES;return NULL;}temp_size=0;temporary[0]=0;temp_exists=1;io.write=fake_write;io.close=close_write;f=fopencookie(NULL,"w",io);assert(f);write_stream=f;
 /* Mode 1 exposes fprintf errors immediately; mode 2 buffers until fflush. */
 if(write_mode==1)assert(!setvbuf(f,NULL,_IONBF,0));else assert(!setvbuf(f,write_buffer,_IOFBF,sizeof(write_buffer)));
 return f;
}
static int plat_remove(const char *path){assert(!strcmp(path,"synthetic/drivingschool.ini.tmp"));remove_calls++;temp_exists=0;return 0;}
static int plat_rename(const char *from,const char *to){assert(!strcmp(from,"synthetic/drivingschool.ini.tmp")&&!strcmp(to,"synthetic/drivingschool.ini"));attempted_renames++;
 if(rename_failure)return -1;assert(temp_exists);memcpy(target,temporary,temp_size+1);target_size=temp_size;target_exists=1;temp_exists=0;return 0;}
static int fake_fprintf(FILE *f,const char *fmt,...){int result;va_list args;va_start(args,fmt);result=vfprintf(f,fmt,args);va_end(args);if(result<0 || ferror(f))write_reports_failure=1;return result;}
static int fake_fflush(FILE *f){int result=fflush(f);if(f==write_stream)last_flush=result;return result;}
static int fake_fclose(FILE *f){if(f==write_stream){write_closes++;write_stream=NULL;}return fclose(f);}
#define fopen fake_fopen
#define fprintf fake_fprintf
#define fflush fake_fflush
#define fclose fake_fclose
#include "bodies.inc"
#undef fopen
#undef fprintf
#undef fflush
#undef fclose
static void reset(const char *bytes,int exists){
 memset(g_ds_prog,0,sizeof(g_ds_prog));g_ds_prog_count=0;g_ds_prog_loaded=0;g_ds_prog_read_error=0;
 target_exists=exists;target_size=strlen(bytes);memcpy(target,bytes,target_size+1);temp_size=0;temp_exists=0;
 open_failure=read_failure=write_mode=close_failure=rename_failure=attempted_renames=observed_read_fault=observed_write_fault=0;read_fail_after=0;
 remove_calls=write_closes=write_reports_failure=temp_open_failure=output_opens=0;last_flush=99;write_stream=NULL;
}
static void fresh_check(const char *title,int grade,float time){pid_t p=fork();int status;assert(p>=0);
 if(!p){int i,found=0;memset(g_ds_prog,0,sizeof(g_ds_prog));g_ds_prog_count=0;g_ds_prog_loaded=0;g_ds_prog_read_error=0;ds_prog_load();
  for(i=0;i<g_ds_prog_count;i++)if(!strcmp(g_ds_prog[i].title,title)){found=1;assert(g_ds_prog[i].grade==grade && g_ds_prog[i].best_time==time);}
  assert(found);_exit(0);}
 assert(waitpid(p,&status,0)==p && WIFEXITED(status) && WEXITSTATUS(status)==0);
}
/* Fork inherits statics, so explicitly reset them to model a fresh process. */
static void fresh_cache_retry_check(void){pid_t p=fork();int status;assert(p>=0);
 if(!p){memset(g_ds_prog,0,sizeof(g_ds_prog));g_ds_prog_count=0;g_ds_prog_loaded=0;g_ds_prog_read_error=0;read_failure=0;
  ds_prog_record("E",1,3);assert(!g_ds_prog_read_error && output_opens==1 && attempted_renames==1 && strstr(target,"C=") && strstr(target,"E="));_exit(0);}
 assert(waitpid(p,&status,0)==p && WIFEXITED(status) && WEXITSTATUS(status)==0);
}
static void print_target(void){size_t i;printf(" target_hex=");for(i=0;i<target_size;i++)printf("%02x",(unsigned char)target[i]);putchar('\n');}
static void read_ferror_control(void){FILE *f;char line[128];
 reset("A=2,10.000\nC=2,9.000\n",1);read_failure=1;read_fail_after=strlen("A=2,10.000\n");
 f=fake_fopen("synthetic/drivingschool.ini","r");assert(f&&fgets(line,sizeof(line),f));assert(!fgets(line,sizeof(line),f)&&ferror(f)&&observed_read_fault);assert(!fclose(f));}
static void write_ferror_control(void){FILE *f;
 reset("A=2,10.000\n",1);write_mode=2;f=fake_fopen("synthetic/drivingschool.ini.tmp","w");assert(f);
 assert(fprintf(f,"B=1,20.000\n")>0);assert(fflush(f)==EOF && ferror(f) && observed_write_fault);assert(fclose(f)==0);}
int main(void){const char *gold="A=2,10.000\n";int before;
 read_ferror_control();write_ferror_control();
 reset(gold,1);open_failure=1;ds_prog_record("B",1,20);assert(attempted_renames==1 && !strcmp(target,"B=1,20.000\n"));assert(g_ds_prog_count==1);
 printf("read_open_error: published=%d old_A_preserved=%d memory_count=%d",attempted_renames,!!strstr(target,"A="),g_ds_prog_count);print_target();
 reset("A=2,10.000\nC=2,9.000\n",1);read_failure=1;read_fail_after=strlen(gold);ds_prog_record("B",1,20);
 assert(observed_read_fault && g_ds_prog_read_error && !output_opens && !attempted_renames && !remove_calls && !strcmp(target,"A=2,10.000\nC=2,9.000\n") && g_ds_prog_count==2);
 read_failure=0;ds_prog_record("B",1,19);ds_prog_record("D",2,8);
 assert(g_ds_prog_read_error && !output_opens && !attempted_renames && !remove_calls && !strcmp(target,"A=2,10.000\nC=2,9.000\n"));
 printf("read_midstream_ferror: output_opens=%d published=%d old_A_preserved=%d old_C_preserved=%d memory_count=%d",output_opens,attempted_renames,!!strstr(target,"A="),!!strstr(target,"C="),g_ds_prog_count);print_target();fresh_cache_retry_check();
 reset("",0);ds_prog_record("B",1,20);assert(target_exists&&attempted_renames==1&&strstr(target,"B="));fresh_check("B",1,20);
 printf("absent_control: published=%d created=%d\n",attempted_renames,target_exists);
 reset(gold,1);temp_open_failure=1;ds_prog_record("B",1,20);assert(!attempted_renames&&!remove_calls&&!write_closes&&!strcmp(target,gold));
 for(int mode=1;mode<=6;mode++){
  reset(gold,1);if(mode==1||mode==5)write_mode=1;else if(mode==2||mode==6)write_mode=2;
  if(mode==3||mode==5||mode==6)close_failure=1;else if(mode==4)rename_failure=1;
  ds_prog_record("B",1,20);
  assert(write_closes==1 && !strcmp(target,gold) && g_ds_prog_count==2);
  if(mode==1||mode==5){assert(observed_write_fault && write_reports_failure && last_flush==0);}
  if(mode==2||mode==6){assert(observed_write_fault && last_flush==EOF);}
  if(mode==3){assert(attempted_renames==0 && remove_calls==1 && !temp_exists);}
  else if(mode==4){assert(attempted_renames==1 && remove_calls==1 && !temp_exists);}
  else {assert(attempted_renames==0 && remove_calls==0 && temp_exists);}
  before=attempted_renames;printf("write_mode_%d: rename=%d remove=%d closes=%d old_preserved=%d\n",mode,before,remove_calls,write_closes,!strcmp(target,gold));
  write_mode=close_failure=rename_failure=0;ds_prog_record("B",1,20);assert(attempted_renames==before && write_closes==1);
  ds_prog_record("B",1,19);assert(attempted_renames==before+1 && write_closes==2 && strstr(target,"B=1,19.000"));fresh_check("B",1,19);
 }
 reset(gold,1);ds_prog_record("A",1,12);assert(g_ds_prog[0].grade==2 && g_ds_prog[0].best_time==10 && attempted_renames==0);
 ds_prog_record("A",1,9);assert(g_ds_prog[0].grade==2 && g_ds_prog[0].best_time==9 && attempted_renames==1);fresh_check("A",2,9);
 before=attempted_renames;ds_prog_record("B",0,1);assert(attempted_renames==before && g_ds_prog_count==1);
 puts("grade_time_and_no_grade_controls: ok");return 0;
}
