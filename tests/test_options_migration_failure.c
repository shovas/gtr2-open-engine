/* SPDX-License-Identifier: MPL-2.0 */
/* Production settings/profile/shared writer with disposable POSIX I/O seams. */
#define _POSIX_C_SOURCE 200809L
#include "profile.h"
#include "settings.h"
#include "plat.h"
#include "port.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static int fail_profile, profile_failures;
const char *plat_own_root(const char *root) {return root;}
int port_on(PortChoice c) {(void)c;return 0;}
const char *port_key(PortChoice c) {return c==PORT_OCCLUSION_CULLING?"~Occlusion Culling":"";}
void controls_vita_file(const char *r,char *out,size_t cap) {(void)r;if(cap)out[0]=0;}
int __wrap_find_ci(const char *dir,const char *name,char *out,size_t cap) {
 int n=snprintf(out,cap,"%s/%s",dir,name);return n>=0&&(size_t)n<cap&&access(out,F_OK)==0;
}
int __wrap_read_file(const char *path,uint8_t **out,size_t *size) {
 FILE *f=fopen(path,"rb");long n;if(!f)return 0;
 if(fseek(f,0,SEEK_END)||(n=ftell(f))<0||fseek(f,0,SEEK_SET)){fclose(f);return 0;}
 *out=malloc((size_t)n+1);if(!*out){fclose(f);return 0;}
 if(fread(*out,1,(size_t)n,f)!=(size_t)n){free(*out);fclose(f);return 0;}
 (*out)[n]=0;*size=(size_t)n;return fclose(f)==0;
}
int plat_open(const char *p,int flags) {
 int mode=(flags&PLAT_O_WRITE)?O_WRONLY:O_RDONLY,fd;
 if(flags&PLAT_O_CREATE)mode|=O_CREAT;if(flags&PLAT_O_TRUNC)mode|=O_TRUNC;if(flags&PLAT_O_EXCL)mode|=O_EXCL;
 fd=open(p,mode,0600);return fd<0&&errno==EEXIST?PLAT_OPEN_EXISTS:fd;
}
int plat_random(void *out,size_t n) {static unsigned char nonce;memset(out,nonce++,n);return 1;}
int plat_write(int fd,const void *b,size_t n){return (int)write(fd,b,n);}
int plat_close(int fd){return close(fd);}
int plat_remove(const char *p){return unlink(p);}
int plat_rename(const char *a,const char *b){size_t n=strlen(b);if(fail_profile && n>=4 && !strcmp(b+n-4,".plr")){profile_failures++;errno=EACCES;return -1;}return rename(a,b);}
static int file_is(const char *p,const char *expected) {
 char buf[512];FILE *f=fopen(p,"rb");size_t n;if(!f)return 0;n=fread(buf,1,sizeof(buf),f);if(ferror(f)||fclose(f))return 0;return n==strlen(expected)&&!memcmp(buf,expected,n);
}
int main(int argc,char **argv) {
 char plr[1024],opts[1024],value[32]; int has_port;
 const char *oldplr="[ DRIVER ]\nFoo=\"1\"\n";
 const char *oldopts;
 if(argc!=4)return 2;
 has_port=!strcmp(argv[3],"port");
 oldopts=has_port?"Foo=\"2\"\n~Occlusion Culling=\"0\"\n":"Foo=\"2\"\n";
 snprintf(plr,sizeof(plr),"%s/UserData/alice/alice.plr",argv[1]);snprintf(opts,sizeof(opts),"%s/UserData/alice/rfvita_options.ini",argv[1]);
 if(!profile_open(argv[1],"alice"))return 2;
 if(!strcmp(argv[2],"failure-retry")) {
  fail_profile=1;settings_load(argv[1],"alice");
  if(profile_failures<2 || !file_is(plr,oldplr) || !file_is(opts,oldopts) || settings_value("Foo",-1)!=2 || !profile_get("Foo",value,sizeof(value)) || strcmp(value,"2")) {
   fprintf(stderr,"FAIL failed migration lost source/profile or staged value (rename failures=%d)\n",profile_failures);return 1;
  }
  fail_profile=0;settings_save();
  if(!file_is(plr,"[ DRIVER ]\nFoo=\"2\"\n") || (has_port ? !file_is(opts,"~Occlusion Culling=\"0\"\n") : access(opts,F_OK)==0)) {fputs("FAIL migration retry\n",stderr);return 1;}
 } else if(!strcmp(argv[2],"normal")) {
  settings_load(argv[1],"alice");
  if(!file_is(plr,"[ DRIVER ]\nFoo=\"2\"\n") || (has_port ? !file_is(opts,"~Occlusion Culling=\"0\"\n") : access(opts,F_OK)==0)) {fputs("FAIL ordinary migration\n",stderr);return 1;}
 } else if(!strcmp(argv[2],"reopen")) {
  settings_load(argv[1],"alice");
  if(settings_value("Foo",-1)!=2 || (has_port && settings_value("~Occlusion Culling",-1)!=0) || !profile_get("Foo",value,sizeof(value)) || strcmp(value,"2")) {fputs("FAIL fresh reopen\n",stderr);return 1;}
  settings_save();
  if(!file_is(plr,"[ DRIVER ]\nFoo=\"2\"\n") || (has_port ? !file_is(opts,"~Occlusion Culling=\"0\"\n") : access(opts,F_OK)==0)) {fputs("FAIL ordinary save\n",stderr);return 1;}
 } else return 2;
 puts("PASS options migration");return 0;
}
