/* SPDX-License-Identifier: MPL-2.0 */
#define _POSIX_C_SOURCE 200809L
#include "rfm.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>
int prototype_match(const char *,const char *);
static unsigned rnd=0x592178abU;
static unsigned next(void){rnd^=rnd<<13;rnd^=rnd>>17;rnd^=rnd<<5;return rnd;}
static const char *const words[]={"A","b","XX","NO_AI","*","OR:","AND:","NOT:","prefix_common_abcdefghijklmnopq1","prefix_common_abcdefghijklmnopq2","\303\211","x:y"};
static void gen(char *out, int terms, int filter){
    static const char *const fd[]={"|"," & ","!",",","\t","  ","|!"};
    static const char *const pd[]={" ",",","\t"};
    *out=0; for(int i=0;i<terms;i++){if(i)strcat(out,filter?fd[next()%7]:pd[next()%3]);strcat(out,words[next()%12]);}
}
static void must(int b,const char *m){if(!b){fprintf(stderr,"FAIL %s\n",m);exit(1);}}
static void cases(void){
    char f[8192],p[8192];
    for(int i=0;i<12000;i++){
        gen(f,(int)(next()%49),1); gen(p,(int)(next()%49),0);
        const char *ff=i%97?f:NULL, *pp=i%89?p:NULL;
        int a=rfm_filter_match(ff,pp),b=prototype_match(ff,pp);
        if(a!=b){fprintf(stderr,"mismatch case=%d filter=%s properties=%s baseline=%d prototype=%d\n",i,ff?ff:"(null)",pp?pp:"(null)",a,b);exit(1);}
    }
    int count[]={48,49,256};
    for(int j=0;j<3;j++){
        int n=count[j]; f[0]=0; for(int i=1;i<n;i++)strcat(f,"X|"); strcat(f,"TARGET");
        must(prototype_match(f,"TARGET")==1,"late OR"); must(rfm_filter_match(f,"TARGET")== (n<=48),"baseline late OR");
        strcpy(f,"&X");for(int i=1;i<n-1;i++)strcat(f," &X");strcat(f," &TARGET");
        must(prototype_match(f,"X")==0,"late AND"); must(rfm_filter_match(f,"X")== (n>48),"baseline late AND");
        strcpy(f,"*");for(int i=1;i<n-1;i++)strcat(f,"|X");strcat(f," !NO_AI");
        must(prototype_match(f,"NO_AI")==0,"late NOT"); must(rfm_filter_match(f,"NO_AI")== (n>48),"baseline late NOT");
        p[0]=0;for(int i=1;i<n;i++)strcat(p,"X,");strcat(p,"TARGET");
        must(prototype_match("TARGET",p)==1,"late property"); must(rfm_filter_match("TARGET",p)== (n<=48),"baseline late property");
        p[0]=0;for(int i=1;i<n;i++)strcat(p,"X,");strcat(p,"NO_AI");
        must(prototype_match("* !NO_AI",p)==0,"late NO_AI"); must(rfm_filter_match("* !NO_AI",p)== (n>48),"baseline late NO_AI");
    }
    p[0]=0;
    for (int i=255;i>=0;i--) { char word[24]; snprintf(word,sizeof(word),"token%03d,",i); strcat(p,word); }
    must(prototype_match("token000",p)==1,"descending properties last token");
    must(prototype_match("token127",p)==1,"descending properties midpoint");
    must(prototype_match("token256",p)==0,"descending properties absent token");
    must(prototype_match("* !token000",p)==0,"descending properties late veto");
    puts("DIFFERENTIAL 12000 cases passed; boundaries 48/49/256 passed");
}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static volatile int sink;
static void make_terms(char *s,size_t cap,int n,int distinct){
    size_t pos=0; for(int i=0;i<n;i++) { int w=snprintf(s+pos,cap-pos,"%scommonprefix_abcdefghijklmnopqrstuvwxyz_abcdefghijklmnopqrs%05d",i?",":"",distinct?i:1); must(w>=0&&(size_t)w<cap-pos,"bench buffer");pos+=(size_t)w; }
}
static void bench(void){
    char *f=malloc(40000),*p=malloc(270000); struct rusage ru; must(f&&p,"bench alloc");
    for(int batch=0;batch<3;batch++){
        make_terms(f,40000,4,1); make_terms(p,270000,8,1);
        for(int which=0;which<2;which++){
            double t=now(); for(int i=0;i<100000;i++) sink+=which?prototype_match(f,p):rfm_filter_match(f,p);
            printf("SMALL batch=%d mode=%s seconds=%.6f calls=100000\n",batch,which?"prototype":"baseline",now()-t);
        }
    }
    int fs[]={48,256,512},ps[]={48,256,4096};
    for(int distinct=0;distinct<2;distinct++)for(int i=0;i<3;i++)for(int j=0;j<3;j++){
        make_terms(f,40000,fs[i],distinct);make_terms(p,270000,ps[j],distinct);
        double t=now();for(int k=0;k<64;k++) { int result=prototype_match(f,p);must(result>=0,"prototype failure");sink+=result; }
        printf("SCALE type=%s f=%d p=%d bytes=%zu seconds=%.6f calls=64\n",distinct?"distinct":"repeated",fs[i],ps[j],strlen(p),now()-t);
    }
    getrusage(RUSAGE_SELF,&ru);printf("MAXRSS_KIB %ld\n",ru.ru_maxrss); free(f);free(p);
}
int main(void){cases();bench();return 0;}
