/* SPDX-License-Identifier: MPL-2.0 */
/* Actual private checked-comparator seam, C-locale oracle and isolated locale switch. */
#include "../game/rfm.c"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void expect(int b,const char *s){if(!b){fprintf(stderr,"FAIL %s\n",s);exit(1);}}
static int sign(int x){return (x>0)-(x<0);}
static unsigned seed=0x716f32ab;
static unsigned rng(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static int checked(const char *f,const char *p){int v=-1;expect(rfm_filter_match_checked(f,p,&v)==RFM_MATCH_OK,"checked matcher status");return v;}
int main(void){
    char a[260],b[260],props[512]="",saved[256];int before[5],after[5],n;
    const char *loc,*candidates[]={"C.UTF-8","C.utf8","en_US.UTF-8","tr_TR.UTF-8",NULL};
    loc=setlocale(LC_CTYPE,NULL);expect(loc!=NULL,"initial locale read");
    n=snprintf(saved,sizeof(saved),"%s",loc);expect(n>=0 && (size_t)n<sizeof(saved),"locale snapshot fits");
    expect(setlocale(LC_CTYPE,"C")!=NULL,"C locale");
    for(int x=1;x<256;x++)for(int y=1;y<256;y++){
        a[0]=(char)x;a[1]=0;b[0]=(char)y;b[1]=0;
        expect(sign(checked_ascii_cmp(a,b,1))==sign(strncasecmp(a,b,1)),"single-byte C comparator");
    }
    for(int k=0;k<25000;k++){
        size_t len=2+(rng()%255),common=rng()%len;
        for(size_t i=0;i<len;i++){a[i]=(char)(1+rng()%255);b[i]=i<common?a[i]:(char)(1+rng()%255);}a[len]=b[len]=0;
        expect(sign(checked_ascii_cmp(a,b,len))==sign(strncasecmp(a,b,len)),"multi-byte C comparator");
    }
    for(int i=0;i<49;i++)strcat(props,"x ");
    strcat(props,"END \300 \340");
    const char *filters[]={"or: end", "and: END", "* not: \300", "* not: \301", "* !\340"};
    for(int i=0;i<5;i++)before[i]=checked(filters[i],props);
    expect(before[0] && before[1] && !before[2] && before[3] && !before[4],"sorted matcher directive and high-byte controls");
    loc=NULL;for(int i=0;candidates[i];i++){const char *got=setlocale(LC_CTYPE,candidates[i]);if(got && strcmp(got,"C") && strcmp(got,"POSIX")){loc=got;break;}}
    if(loc){
        char chosen[256];n=snprintf(chosen,sizeof(chosen),"%s",loc);expect(n>=0&&(size_t)n<sizeof(chosen),"locale name fits");
        for(int i=0;i<5;i++)after[i]=checked(filters[i],props);
        for(int i=0;i<5;i++)expect(before[i]==after[i],"checked result after locale switch");
        printf("PASS non-C locale switch: %s\n",chosen);
    }else puts("SKIP non-C locale unavailable");
    expect(setlocale(LC_CTYPE,saved)!=NULL,"restore initial locale");
    expect(strcmp(setlocale(LC_CTYPE,NULL),saved)==0,"verify restored locale");
    puts("PASS 65025 C-locale byte pairs and 25000 multi-byte comparisons");return 0;
}
