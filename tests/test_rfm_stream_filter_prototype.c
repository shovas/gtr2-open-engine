/* SPDX-License-Identifier: MPL-2.0 */
#define _POSIX_C_SOURCE 200809L
#include "rfm.h"
#include <assert.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>
int stream_filter_prototype(const char *, const char *);
static unsigned rnd = 0x592178abU;
static unsigned next(void) { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return rnd; }
static const char *const words[] = {"A","b","XX","NO_AI","*","OR:","AND:","NOT:","prefix_abcdefghijklmnop1","prefix_abcdefghijklmnop2","\303\211","x:y"};
static void gen(char *out, int terms, int filter) {
    static const char *const fd[] = {"|", " & ", "!", ",", "\t", "  ", "|!"};
    static const char *const pd[] = {" ", ",", "\t"};
    *out = 0;
    for (int i = 0; i < terms; i++) { if (i) strcat(out, filter ? fd[next()%7] : pd[next()%3]); strcat(out, words[next()%12]); }
}
static void differential(const char *locale) {
    char f[8192], p[8192];
    rnd = 0x592178abU;
    for (int i = 0; i < 12000; i++) {
        gen(f, (int)(next()%49), 1); gen(p, (int)(next()%49), 0);
        const char *ff = i%97 ? f : NULL, *pp = i%89 ? p : NULL;
        if (rfm_filter_match(ff, pp) != stream_filter_prototype(ff, pp)) {
            fprintf(stderr, "synthetic differential failed locale=%s case=%d\n", locale, i); exit(2);
        }
    }
    printf("DIFFERENTIAL locale=%s cases=12000 PASS\n", locale);
}
static int checked(const char *f, const char *p) {
    int result = -1; assert(rfm_filter_match_checked(f, p, &result) == RFM_MATCH_OK); return result;
}
static void boundaries(void) {
    char f[4096], p[4096]; int count[] = {48,49,256};
    for (int j = 0; j < 3; j++) {
        int n = count[j];
        f[0] = 0; for (int i=1; i<n; i++) strcat(f, "X|"); strcat(f, "TARGET");
        assert(stream_filter_prototype(f,"TARGET") == 1 && checked(f,"TARGET") == 1);
        assert(rfm_filter_match(f,"TARGET") == (n<=48));
        strcpy(f,"&X"); for (int i=1; i<n-1; i++) strcat(f," &X"); strcat(f," &TARGET");
        assert(!stream_filter_prototype(f,"X") && !checked(f,"X"));
        assert(rfm_filter_match(f,"X") == (n>48));
        strcpy(f,"*"); for (int i=1; i<n-1; i++) strcat(f,"|X"); strcat(f," !TARGET");
        assert(!stream_filter_prototype(f,"TARGET") && !checked(f,"TARGET"));
        assert(rfm_filter_match(f,"TARGET") == (n>48));
    }
    p[0]=0; for(int i=0;i<47;i++) strcat(p,"X "); strcat(p,"TARGET");
    assert(stream_filter_prototype("TARGET",p) && rfm_filter_match("TARGET",p));
    p[0]=0; for(int i=0;i<48;i++) strcat(p,"X "); strcat(p,"TARGET");
    assert(!stream_filter_prototype("TARGET",p) && !rfm_filter_match("TARGET",p) && checked("TARGET",p));
    assert(stream_filter_prototype("A & MISSING", "A")); /* OR wins over AND */
    assert(!stream_filter_prototype("*", "") && !stream_filter_prototype(NULL,"x"));
    assert(!stream_filter_prototype("NOT: A", "A") && !stream_filter_prototype("AND:","A"));
    assert(stream_filter_prototype("||!| OR: A AND: MISSING", "A"));
    assert(!stream_filter_prototype("NO_AI", "X|NO_AI")); /* property '|' is literal */
    assert(stream_filter_prototype("OR:x", "OR:x")); /* non-exact directive is a term */
    f[0]=0; for(int i=0;i<64;i++) strcat(f,"OR: "); strcat(f,"TARGET");
    assert(rfm_filter_match(f,"TARGET") && stream_filter_prototype(f,"TARGET")); /* directives do not use term slots */
    puts("BOUNDARIES filter=48/49/256 properties=48/49 late=OR/AND/NOT wildcard/precedence/directives PASS");
}
static double now(void) { struct timespec t; assert(!clock_gettime(CLOCK_MONOTONIC,&t)); return t.tv_sec + t.tv_nsec/1e9; }
static volatile int sink;
static void benchmark(void) {
    char filter[1024], props[1024]; struct rusage ru;
    for (int j=0;j<511;j++) { filter[2*j]='X';filter[2*j+1]='|'; }
    filter[1022]='Z'; filter[1023]=0;
    props[0]=0; for(int i=0;i<48;i++) strcat(props,"Y ");
    for(int scenario=0;scenario<2;scenario++) for(int b=0;b<5;b++) for(int k=0;k<2;k++) {
        int candidate=(b+k)&1, calls=scenario?256:30000;
        const char *f=scenario?filter:"GT | Cup ! NO_AI", *p=scenario?props:"GT Cup Road";
        double start=now();
        for(int i=0;i<calls;i++) sink += candidate ? stream_filter_prototype(f,p) : rfm_filter_match(f,p);
        printf("BATCH scenario=%s batch=%d mode=%s seconds=%.6f calls=%d\n",scenario?"adversarial":"short",b,candidate?"candidate":"legacy",now()-start,calls);
    }
    getrusage(RUSAGE_SELF,&ru);printf("MAXRSS_KIB %ld\n",ru.ru_maxrss);
}
int main(void) {
    static const char *const locales[]={"C","C.UTF-8","en_US.UTF-8"};
    for (size_t i=0;i<sizeof(locales)/sizeof(locales[0]);i++) {
        if (setlocale(LC_CTYPE,locales[i])) differential(locales[i]);
        else printf("LOCALE %s UNAVAILABLE\n",locales[i]);
    }
    assert(setlocale(LC_CTYPE,"C")); boundaries(); benchmark(); return 0;
}
