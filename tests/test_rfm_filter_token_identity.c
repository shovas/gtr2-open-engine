/* Production rFm filter matcher: full class identity and legacy grammar. */
#include "rfm.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){char short47[48],a[160],b[160],lower[160],filter[400],props[400],many[512];int i;const char *only=getenv("FILTER_CASE");
 memset(short47,'a',47);short47[47]=0;strcpy(a,short47);strcat(a,"X");strcpy(b,short47);strcat(b,"Y");
 if(only&&!strcmp(only,"long")){assert(!rfm_filter_match(a,b));return 0;}
 if(only&&!strcmp(only,"short")){assert(!rfm_filter_match(short47,a));return 0;}
 if(only&&!strcmp(only,"not")){snprintf(filter,sizeof(filter),"*,!%s",a);assert(rfm_filter_match(filter,b));return 0;}
 assert(rfm_filter_match(short47,short47));assert(rfm_filter_match(a,a));assert(!rfm_filter_match(a,b));assert(!rfm_filter_match(short47,a));assert(!rfm_filter_match(a,short47));
 memset(a,'a',95);a[95]='X';a[96]=0;memset(b,'a',95);b[95]='Y';b[96]=0;memset(lower,'A',95);lower[95]='x';lower[96]=0;
 assert(rfm_filter_match(a,lower));assert(!rfm_filter_match(a,b));
 snprintf(filter,sizeof(filter),"*,!%s",a);assert(rfm_filter_match(filter,b));assert(!rfm_filter_match(filter,a));
 snprintf(filter,sizeof(filter),"&%s &Other",a);snprintf(props,sizeof(props),"%s,Other",b);assert(!rfm_filter_match(filter,props));snprintf(props,sizeof(props),"%s Other",a);assert(rfm_filter_match(filter,props));
 assert(rfm_filter_match("Alpha | Beta", "beta"));assert(!rfm_filter_match("Alpha | Beta", "Gamma"));
 assert(rfm_filter_match("& Alpha & Beta", "alpha, BETA"));assert(!rfm_filter_match("& Alpha & Beta", "alpha"));
 /* Preserve existing grouping: a matching OR term short-circuits unmet AND terms. */
 assert(rfm_filter_match("Alpha & Beta", "Alpha"));assert(!rfm_filter_match("Alpha ! Beta", "Alpha,Beta"));
 assert(rfm_filter_match("OR: Alpha NOT: Beta", "Alpha"));assert(!rfm_filter_match("OR: Alpha NOT: Beta", "Alpha,Beta"));
 assert(rfm_filter_match("AND: Alpha Beta", "Alpha Beta"));assert(!rfm_filter_match("AND: Alpha Beta", "Alpha"));
 assert(rfm_filter_match("*", "Any"));assert(!rfm_filter_match("*", ""));assert(!rfm_filter_match(NULL,"Any"));assert(!rfm_filter_match("Any",NULL));
 many[0]=0;for(i=0;i<48;i++)strcat(many,"x,");strcat(many,"target");assert(!rfm_filter_match("target",many));
 many[0]=0;for(i=0;i<47;i++)strcat(many,"x,");strcat(many,"target");assert(rfm_filter_match("target",many));
 many[0]=0;for(i=0;i<48;i++)strcat(many,"x,");strcat(many,"target");assert(!rfm_filter_match(many,"target"));
 puts("PASS rFm filter full token identity");return 0;}
