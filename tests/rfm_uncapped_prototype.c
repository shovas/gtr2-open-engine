/* SPDX-License-Identifier: MPL-2.0 */
/* Test-only prototype; -1 is an error and must be checked before boolean use. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

typedef struct { const char *s; size_t n; } Span;
static int cmp(Span a, Span b) {
    if (a.n != b.n) return a.n < b.n ? -1 : 1;
    return strncasecmp(a.s,b.s,a.n);
}
static int match(const Span *a, size_t n, Span s, int sorted) {
    size_t lo=0, hi=n;
    if (s.n==1 && s.s[0]=='*') return n!=0;
    if (!sorted) { for (size_t i=0;i<n;i++) if (!cmp(a[i],s)) return 1; return 0; }
    while (lo<hi) { size_t mid=lo+(hi-lo)/2; int c=cmp(a[mid],s); if (c<0) lo=mid+1; else hi=mid; }
    return lo<n && !cmp(a[lo],s);
}
int prototype_match(const char *filter, const char *properties) {
    Span local[48], *a=local, *tmp=NULL; size_t n=0, cap=48;
    const char *p=properties?properties:"";
    int or_match=0, and_seen=0, and_fail=0, veto=0, sorted=0;
    while (*p) {
        Span x; p+=strspn(p," ,\t"); if (!*p) break; x.s=p; x.n=strcspn(p," ,\t"); p+=x.n;
        if (n==cap) {
            size_t next; Span *b;
            if (cap>SIZE_MAX/2 || cap*2>SIZE_MAX/sizeof(*a)) goto error;
            next=cap*2; b=malloc(next*sizeof(*a)); if (!b) goto error;
            memcpy(b,a,n*sizeof(*a)); if (a!=local) free(a); a=b; cap=next;
        }
        a[n++]=x;
    }
    if (n>48) {
        if (n>SIZE_MAX/sizeof(*tmp) || !(tmp=malloc(n*sizeof(*tmp)))) goto error;
        for (size_t width=1;width<n;) {
            for (size_t lo=0;lo<n;) {
                size_t mid=lo+(width<n-lo?width:n-lo), hi=mid+(width<n-mid?width:n-mid), i=lo,j=mid,k=lo;
                while(i<mid && j<hi) tmp[k++]=cmp(a[i],a[j])<=0?a[i++]:a[j++];
                while(i<mid) tmp[k++]=a[i++];
                while(j<hi) tmp[k++]=a[j++];
                lo=hi;
            }
            memcpy(a,tmp,n*sizeof(*a)); if (width>n/2) break; width*=2;
        }
        sorted=1;
    }
    p=filter?filter:""; char mode='|';
    while (*p) {
        Span x; while (*p && strchr(" ,\t|&!",*p)) { if (*p=='|'||*p=='&'||*p=='!') mode=*p; p++; }
        if (!*p) break;
        x.s=p; x.n=strcspn(p," ,\t|&!"); p+=x.n;
        if (x.n==3 && !strncasecmp(x.s,"OR:",3)) mode='|';
        else if (x.n==4 && !strncasecmp(x.s,"AND:",4)) mode='&';
        else if (x.n==4 && !strncasecmp(x.s,"NOT:",4)) mode='!';
        else { int found=match(a,n,x,sorted); if(mode=='|' && found) or_match=1; if(mode=='&') { and_seen=1; if(!found) and_fail=1; } if(mode=='!' && found) veto=1; }
    }
    if (a!=local) free(a);
    free(tmp);
    return !veto && (or_match || (and_seen && !and_fail));
error:
    if (a!=local) free(a);
    free(tmp);
    return -1;
}
