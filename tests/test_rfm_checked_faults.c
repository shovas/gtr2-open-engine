/* SPDX-License-Identifier: MPL-2.0 */
/* Include actual source to test its private, per-call allocator seam. */
#include "../game/rfm.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fail_at, calls, live;
static void *fake_alloc(size_t n) { void *p; if (calls++==fail_at) return NULL; p=malloc(n); if(p) live++; return p; }
static void fake_free(void *p) { if(p){live--;free(p);} }
static void expect(int b,const char *s) {if(!b){fprintf(stderr,"FAIL %s\n",s);exit(1);}}
int main(void) {
    RfmMatchAllocator fake={fake_alloc,fake_free}; char props[1024]=""; size_t next=42,bytes=43; int out=739;
    expect(rfm_filter_match_checked("*","X",NULL)==RFM_MATCH_INVALID_ARGUMENT,"null output");
    fail_at=99;calls=live=0;
    expect(rfm_match_checked_impl("*","X",NULL,&fake)==RFM_MATCH_INVALID_ARGUMENT && calls==0 && live==0,
           "null output rejected before allocation");
    expect(rfm_filter_match_checked(NULL,NULL,&out)==RFM_MATCH_OK && out==0,"null inputs");
    expect(rfm_filter_match_checked("*","X",&out)==RFM_MATCH_OK && out==1,"normal call after null");
    for(int i=0;i<100;i++)strcat(props,"X ");
    for(int fault=0;fault<3;fault++){
        fail_at=fault;calls=live=0;out=739;
        expect(rfm_match_checked_impl("X",props,&out,&fake)==RFM_MATCH_NO_MEMORY,"allocation failure status");
        expect(out==739 && live==0 && calls==fault+1,"error preserves output and frees allocations");
    }
    fail_at=99;calls=live=0;out=739;
    expect(rfm_match_checked_impl("X",props,&out,&fake)==RFM_MATCH_OK && out==1 && live==0,"success after failures");
    expect(!checked_term_growth(SIZE_MAX,&next,&bytes),"growth multiplication overflow");
    expect(!checked_term_growth(SIZE_MAX / sizeof(FilterTerm) / 2 + 1,&next,&bytes),"growth byte-size overflow");
    expect(!checked_term_bytes(SIZE_MAX,&bytes),"span allocation overflow");
    expect(checked_term_growth(48,&next,&bytes) && next==96 && bytes==96*sizeof(FilterTerm),"normal growth");
    out=739;expect(rfm_filter_match_checked("*",NULL,&out)==RFM_MATCH_OK && out==0,"wildcard empty");
    puts("PASS checked matcher allocator failure, output and size guards");return 0;
}
