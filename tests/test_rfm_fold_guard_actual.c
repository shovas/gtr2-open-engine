/* SPDX-License-Identifier: MPL-2.0 */
#define _GNU_SOURCE
#include "../game/rfm.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
static void need(int ok,const char *why){if(!ok){fprintf(stderr,"FAIL %s\n",why);exit(1);}}
int main(void){
 const size_t lens[]={0,1,7,8,9,16,64,256};long page=sysconf(_SC_PAGESIZE);
 need(page>256,"page size");size_t size=(size_t)page*2;
 char *a=mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 char *b=mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 need(a!=MAP_FAILED&&b!=MAP_FAILED,"mmap");
 need(!mprotect(a+page,(size_t)page,PROT_NONE)&&!mprotect(b+page,(size_t)page,PROT_NONE),"mprotect");
 for(size_t i=0;i<sizeof(lens)/sizeof(lens[0]);i++){
  size_t n=lens[i];char *aa=a+page-n,*bb=b+page-n;
  memset(aa,'A',n);memset(bb,'a',n);need(!checked_ascii_cmp(aa,bb,n),"guard case equality");
  if(n){bb[0]='b';need(checked_ascii_cmp(aa,bb,n)<0,"guard first mismatch");bb[0]='a';bb[n-1]='b';need(checked_ascii_cmp(aa,bb,n)<0,"guard last mismatch");}
 }
 munmap(a,size);munmap(b,size);puts("PASS actual comparator guard-page boundaries");return 0;
}
