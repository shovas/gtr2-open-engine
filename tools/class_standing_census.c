/* SPDX-License-Identifier: MPL-2.0 */
/* Private framed-input adapter for extracted production parsing/selection bodies. */
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define CONTENT_KEYS 27
static char *interned;
static const char *intern_n(const char *s,size_t n) {
    free(interned); interned=malloc(n+1); if(!interned)exit(2);
    memcpy(interned,s,n); interned[n]=0; return interned;
}
#include "class_census_bodies.inc"
int main(void) {
    uint32_t len;
    while (fread(&len,sizeof(len),1,stdin)==1) {
        char *data=malloc((size_t)len+1), *out=malloc((size_t)len+1);
        const char *keys[]={"Classes"},*vals[1]; uint32_t selected;
        if(!data||!out || fread(data,1,len,stdin)!=len) return 2;
        data[len]=0; read_keys(data,keys,1,vals); first_class(vals[0],out,(size_t)len+1);
        selected=(uint32_t)strlen(out);
        if(fwrite(&selected,sizeof(selected),1,stdout)!=1 || fwrite(out,1,selected,stdout)!=selected) return 2;
        free(data);free(out);
    }
    free(interned);return ferror(stdin)||ferror(stdout)?2:0;
}
