/* SPDX-License-Identifier: MPL-2.0 */
#define _GNU_SOURCE
#include <locale.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <time.h>
#include <unistd.h>
int base_ascii_cmp(const char *,const char *,size_t), candidate_ascii_cmp(const char *,const char *,size_t);
int base_match(const char *,const char *), candidate_match(const char *,const char *);
static void need(int c,const char *m){if(!c){fprintf(stderr,"FAIL %s\n",m);exit(1);}}
static int sign(int x){return (x>0)-(x<0);}
static unsigned seed=0x9a8135f7U;
static unsigned rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static volatile int sink;
static void verify(void){
 char a[300],b[300],f[8192],p[8192];int lens[]={0,1,7,8,9,16,64,256};
 need(setlocale(LC_CTYPE,"C")!=NULL,"C locale");
 for(int x=1;x<256;x++)for(int y=1;y<256;y++){a[0]=(char)x;a[1]=0;b[0]=(char)y;b[1]=0;need(sign(candidate_ascii_cmp(a,b,1))==sign(strncasecmp(a,b,1)),"byte oracle");}
 for(int k=0;k<25000;k++){size_t n=2+rnd()%255,common=rnd()%n;for(size_t i=0;i<n;i++){a[i]=(char)(1+rnd()%255);b[i]=i<common?a[i]:(char)(1+rnd()%255);}a[n]=b[n]=0;need(sign(base_ascii_cmp(a,b,n))==sign(candidate_ascii_cmp(a,b,n)),"random comparator");}
 for(int j=0;j<8;j++)for(int off=0;off<8;off++){
  int n=lens[j];memset(a,'A',sizeof(a));memset(b,'A',sizeof(b));
  need(candidate_ascii_cmp(a+off,b+off,n)==0,"equal unaligned");
  if(n){b[off+n-1]='b';need(sign(base_ascii_cmp(a+off,b+off,n))==sign(candidate_ascii_cmp(a+off,b+off,n)),"unaligned final mismatch");}
 }
 long ps=sysconf(_SC_PAGESIZE);need(ps>256,"page size");
 char *ma=mmap(NULL,(size_t)ps*2,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0),*mb=mmap(NULL,(size_t)ps*2,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 need(ma!=MAP_FAILED&&mb!=MAP_FAILED,"mmap");need(!mprotect(ma+ps,(size_t)ps,PROT_NONE)&&!mprotect(mb+ps,(size_t)ps,PROT_NONE),"mprotect");
 for(int j=0;j<8;j++){int n=lens[j];char *aa=ma+ps-n,*bb=mb+ps-n;memset(aa,'A',n);memset(bb,'A',n);need(!candidate_ascii_cmp(aa,bb,n),"guard equal");if(n){bb[0]='b';need(candidate_ascii_cmp(aa,bb,n)<0,"guard first mismatch");bb[0]='A';bb[n-1]='b';need(candidate_ascii_cmp(aa,bb,n)<0,"guard last mismatch");}}
 munmap(ma,(size_t)ps*2);munmap(mb,(size_t)ps*2);
 const char *w[]={"A","b","NO_AI","*","OR:","AND:","NOT:","x:y","\300","\340"};
 for(int k=0;k<12000;k++){f[0]=p[0]=0;int nf=rnd()%55,np=rnd()%55;for(int i=0;i<nf;i++){if(i)strcat(f,(rnd()&1)?"|":" & ");strcat(f,w[rnd()%10]);}for(int i=0;i<np;i++){if(i)strcat(p,(rnd()&1)?" ":",");strcat(p,w[rnd()%10]);}need(base_match(f,p)==candidate_match(f,p),"full matcher differential");}
 p[0]=0;for(int i=0;i<49;i++)strcat(p,"x ");strcat(p,"END \300 \340");
 need(base_match("or: END !\300",p)==candidate_match("or: END !\300",p),"directives sorted");
 for(int n=48;n<=49;n++){p[0]=0;for(int i=1;i<n;i++)strcat(p,"x ");strcat(p,"END");need(base_match("END",p)==candidate_match("END",p),"48/49 boundary");}
 puts("CORRECTNESS byte_pairs=65025 random=25000 matcher=12000 guard_pages=pass");
}
static void terms(char *s,size_t cap,int n,int distinct){size_t pos=0;for(int i=0;i<n;i++){int w=snprintf(s+pos,cap-pos,"%scommonprefix_abcdefghijklmnopqrstuvwxyz_abcdefghijklmnopqrs%05d",i?",":"",distinct?i:1);need(w>=0&&(size_t)w<cap-pos,"bench buffer");pos+=(size_t)w;}}
static void bench(void){
 char *f=malloc(40000),*p=malloc(270000);struct rusage ru;need(f&&p,"bench allocation");
 for(int batch=0;batch<5;batch++)for(int scenario=0;scenario<8;scenario++){
  int reps=scenario==0?100000:scenario>=5?50000:64;
  if(scenario==0){terms(f,40000,4,1);terms(p,270000,8,1);}
  else if(scenario<=4){terms(f,40000,512,scenario==1||scenario==3);terms(p,270000,scenario<=2?48:4096,scenario==1||scenario==3);}
  else if(scenario==5){strcpy(f,"ZZZZZZZZ");strcpy(p,"aaaaaaaa,bbbbbbbb,cccccccc");}
  else if(scenario==6){strcpy(f,"or: MIXEDCASE");strcpy(p,"mixedcase,ordinary");}
  else {strcpy(f,"\300HIGH");strcpy(p,"\340high,\300high");}
  for(int step=0;step<2;step++){int cand=(batch+step)&1;double t=now();for(int i=0;i<reps;i++)sink+=cand?candidate_match(f,p):base_match(f,p);printf("SAMPLE batch=%d scenario=%d mode=%s seconds=%.6f calls=%d\n",batch,scenario,cand?"candidate":"baseline",now()-t,reps);}
 }
 getrusage(RUSAGE_SELF,&ru);printf("MAXRSS_KIB %ld\n",ru.ru_maxrss);free(f);free(p);
}
int main(void){verify();bench();return 0;}
