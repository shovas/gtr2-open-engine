/* SPDX-License-Identifier: MPL-2.0 */
#define _POSIX_C_SOURCE 200809L
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/resource.h>
#include <time.h>
#include "../game/rfm.c"
#define CONTENT_KEYS 27
static char *interned;
static const char *intern_n(const char *s,size_t n){free(interned);interned=malloc(n+1);if(!interned)exit(2);memcpy(interned,s,n);interned[n]=0;return interned;}
#include "corpus_bodies.inc"
static void die(const char *s){fprintf(stderr,"benchmark stop: %s\n",s);exit(2);}
static double now(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))die("clock");return t.tv_sec+t.tv_nsec/1e9;}
static void need(int ok,const char *s){if(!ok)die(s);}
static void *fail_alloc(size_t n){(void)n;return NULL;}
static void fail_free(void *p){free(p);}
static uint32_t read_u32(void){uint32_t v;if(fread(&v,4,1,stdin)!=1)die("short header");return v;}
static char *read_text(uint32_t n){char *s;if(n>256*1024)die("frame size");s=malloc((size_t)n+1);if(!s)die("allocation");if(fread(s,1,n,stdin)!=n)die("short frame");if(memchr(s,0,n))die("embedded NUL");s[n]=0;return s;}
/* Guard the first recognized Classes assignment against an unclosed quoted value. */
static int class_quote_valid(const char *s){
 const char *p=s;while(*p){const char *v=p;while(*v==' '||*v=='\t')v++;
  if(!strncasecmp(v,"Classes",7)){v+=7;while(*v==' '||*v=='\t')v++;if(*v=='='){v++;while(*v==' '||*v=='\t')v++;if(*v=='"'){v++;while(*v&&*v!='"'&&*v!='\n')v++;if(*v!='"')return 0;}return 1;}}
  while(*p&&*p!='\n')p++;if(*p)p++;
 }return 1;
}
static char *parse(const char *data){const char *keys[]={"Classes"},*v[1];char *out;size_t n;
 if(!class_quote_valid(data))die("unclosed Classes quote");read_keys(data,keys,1,v);n=strlen(v[0]);out=malloc(n+1);if(!out)die("allocation");memcpy(out,v[0],n+1);free(interned);interned=NULL;return out;}
static int checked(const char *f,const char *p){int out=-1;RfmMatchStatus s=rfm_filter_match_checked(f,p,&out);if(s!=RFM_MATCH_OK)die("checked matcher error");return out;}
static void selftest(void){
 char *v=parse("Classes=first\nClasses=second\n");need(!strcmp(v,"first"),"first duplicate");free(v);
 v=parse("Other=x\n");need(!*v,"missing class");free(v);v=parse("Classes=\"NO_AI\"\n");need(has_no_ai(v),"NO_AI");free(v);
 need(!class_quote_valid("Classes=\"bad\n"),"malformed quote control");
 char f[512]="",p[512]="";for(int i=0;i<48;i++)strcat(f,"X|");strcat(f,"TARGET");
 need(!rfm_filter_match(f,"TARGET")&&checked(f,"TARGET"),"49th filter term");
 f[0]=0;for(int i=0;i<47;i++)strcat(f,"X|");strcat(f,"TARGET");
 need(rfm_filter_match(f,"TARGET")&&checked(f,"TARGET"),"48th filter term");
 for(int i=0;i<48;i++)strcat(p,"X ");strcat(p,"TARGET");need(!rfm_filter_match("TARGET",p)&&checked("TARGET",p),"49th property term");
 RfmMatchAllocator alloc={fail_alloc,fail_free};int out=917;
 need(rfm_match_checked_impl("TARGET",p,&out,&alloc)==RFM_MATCH_NO_MEMORY&&out==917,"checked error/canary");
 puts("SELFTEST first_missing_duplicate=pass 48_49=pass no_ai=pass malformed=pass checked_error=pass");
}
static size_t terms(const char *s){size_t n=0;while(*s){s+=strspn(s," ,\t");if(!*s)break;s+=strcspn(s," ,\t");n++;}return n;}
static volatile int sink;
int main(void){
 char *filters[2],**classes[2];uint32_t counts[2];double start=now();struct rusage ru;
 selftest();for(int root=0;root<2;root++){uint32_t n=read_u32();filters[root]=read_text(n);counts[root]=read_u32();if(counts[root]>100000)die("count limit");classes[root]=calloc(counts[root]?counts[root]:1,sizeof(char*));if(!classes[root])die("allocation");
  size_t lens[4]={0},tcounts[4]={0},maxlen=0,maxt=0;for(uint32_t i=0;i<counts[root];i++){n=read_u32();if(!n)die("empty file");char *data=read_text(n);classes[root][i]=parse(data);free(data);size_t l=strlen(classes[root][i]),t=terms(classes[root][i]);lens[l==0?0:l<=63?1:l<=255?2:3]++;tcounts[t==0?0:t<=16?1:t<=48?2:3]++;if(l>maxlen)maxlen=l;if(t>maxt)maxt=t;}
  printf("DIST root=%d files=%u len_0=%zu len_1_63=%zu len_64_255=%zu len_256plus=%zu len_max=%zu terms_0=%zu terms_1_16=%zu terms_17_48=%zu terms_49plus=%zu terms_max=%zu\n",root,counts[root],lens[0],lens[1],lens[2],lens[3],maxlen,tcounts[0],tcounts[1],tcounts[2],tcounts[3],maxt);
 }
 printf("PARSE_SECONDS %.6f\n",now()-start);
 for(int root=0;root<2;root++){
  unsigned transitions[2][2]={{0}},excluded=0,errors=0;
  for(uint32_t i=0;i<counts[root];i++){
   if(has_no_ai(classes[root][i])){excluded++;continue;}
   int legacy=rfm_filter_match(filters[root],classes[root][i]), out=-1;RfmMatchStatus s=rfm_filter_match_checked(filters[root],classes[root][i],&out);
   if(s!=RFM_MATCH_OK){errors++;continue;}need((legacy==0||legacy==1)&&(out==0||out==1),"nonboolean verdict");transitions[legacy][out]++;
  }
  printf("VERDICT root=%d excluded_noai=%u legacy0_checked0=%u legacy0_checked1=%u legacy1_checked0=%u legacy1_checked1=%u checked_errors=%u\n",root,excluded,transitions[0][0],transitions[0][1],transitions[1][0],transitions[1][1],errors);
  if(errors)die("checked matcher error");
  need(excluded+transitions[0][0]+transitions[0][1]+transitions[1][0]+transitions[1][1]==counts[root],"incomplete accounting");
  for(uint32_t i=0;i<counts[root];i++)if(!has_no_ai(classes[root][i])){sink+=rfm_filter_match(filters[root],classes[root][i]);sink+=checked(filters[root],classes[root][i]);}
  for(int b=0;b<5;b++){
   for(int step=0;step<2;step++){int use_checked=(b+step)&1;double t=now();
    for(int k=0;k<100;k++)for(uint32_t i=0;i<counts[root];i++){if(has_no_ai(classes[root][i]))continue;sink+=use_checked?checked(filters[root],classes[root][i]):rfm_filter_match(filters[root],classes[root][i]);}
    printf("BATCH root=%d batch=%d mode=%s seconds=%.6f repeats=100\n",root,b,use_checked?"checked":"legacy",now()-t);
   }
  }
 }
 getrusage(RUSAGE_SELF,&ru);printf("MAXRSS_KIB %ld\n",ru.ru_maxrss);
 for(int r=0;r<2;r++){for(uint32_t i=0;i<counts[r];i++)free(classes[r][i]);free(classes[r]);free(filters[r]);}return 0;
}
