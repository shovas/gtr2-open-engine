/* Actual resolve_from and parent_of with synthetic, case-preserving listings. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
static int lookups;
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static int find_ci(const char *dir,const char *name,char *out,size_t cap){int n;lookups++;if(!strcasecmp(name,"missing"))return 0;n=snprintf(out,cap,"%s/%s",dir,!strcasecmp(name,"track")?"Track":name);return n>=0&&(size_t)n<cap;}
#include "resolve_from_bodies.inc"
int main(void){char base[400],seg[120],out[1024],rel[1024];const char *only=getenv("RESOLVE_CASE");
 if(only&&!strcmp(only,"base")){memset(base,'b',320);base[320]=0;lookups=0;assert(!resolve_from(base,"x",out,sizeof(out))&&!lookups);return 0;}
 if(only&&!strcmp(only,"segment")){memset(seg,'s',96);seg[96]=0;lookups=0;assert(!resolve_from("root",seg,out,sizeof(out))&&!lookups);return 0;}
 if(only&&!strcmp(only,"intermediate")){memset(base,'b',318);base[318]=0;lookups=0;assert(!resolve_from(base,"x/y",out,sizeof(out))&&lookups==1);return 0;}
 memset(base,'b',320);base[320]=0;lookups=0;strcpy(out,"unchanged");assert(!resolve_from(base,"x",out,sizeof(out))&&!lookups&&!strcmp(out,"unchanged"));
 memset(base,'b',319);base[319]=0;lookups=0;assert(resolve_from(base,"x",out,sizeof(out))&&strlen(out)==321&&lookups==1);
 memset(base,'b',319);base[319]=0;memset(seg,'s',95);seg[95]=0;lookups=0;assert(resolve_from(base,seg,out,416)&&strlen(out)==415&&lookups==1);strcpy(out,"unchanged");assert(!resolve_from(base,seg,out,415)&&!strcmp(out,"unchanged"));
 memset(base,'b',318);base[318]=0;lookups=0;strcpy(out,"unchanged");assert(!resolve_from(base,"x/y",out,sizeof(out))&&lookups==1&&!strcmp(out,"unchanged"));
 memset(base,'b',317);base[317]=0;lookups=0;assert(resolve_from(base,"x/y",out,sizeof(out))&&strlen(out)==321&&lookups==2);
 memset(seg,'s',95);seg[95]=0;lookups=0;assert(resolve_from("root",seg,out,sizeof(out))&&lookups==1&&strlen(out)==100);
 memset(seg,'s',96);seg[96]=0;lookups=0;assert(!resolve_from("root",seg,out,sizeof(out))&&!lookups);
 lookups=0;assert(resolve_from("root","track/child",out,sizeof(out))&&!strcmp(out,"root/Track/child")&&lookups==2);
 assert(resolve_from("root/dir","./track/../file",out,sizeof(out))&&!strcmp(out,"root/dir/file"));
 strcpy(out,"unchanged");assert(!resolve_from("root","missing",out,sizeof(out))&&!strcmp(out,"unchanged"));
 strcpy(out,"unchanged");assert(!resolve_from("root","..",out,sizeof(out))&&!strcmp(out,"unchanged"));
 assert(!resolve_from("root","x",NULL,0));strcpy(out,"unchanged");assert(!resolve_from("root","x",out,0)&&!strcmp(out,"unchanged"));
 assert(resolve_from("root","",NULL,0));strcpy(out,"unchanged");assert(resolve_from("root","",out,sizeof(out))&&!strcmp(out,"unchanged"));assert(resolve_from("root","///\\",out,sizeof(out))&&!strcmp(out,"unchanged"));
 strcpy(out,"root");assert(resolve_from(out,"track/child",out,sizeof(out))&&!strcmp(out,"root/Track/child"));
 strcpy(rel,"track/child");assert(resolve_from("root",rel,rel,sizeof(rel))&&!strcmp(rel,"root/Track/child"));
 strcpy(out,"unchanged");assert(!resolve_from("root",".",out,4)&&!strcmp(out,"unchanged"));
 puts("PASS resolve_from truncation and aliasing");return 0;}
