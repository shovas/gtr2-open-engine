/* Production track ordering and tree bodies using the production string pool. */
#include "content.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
void *xmalloc(size_t n){void *p=malloc(n);assert(p);return p;}
void *xrealloc(void *p,size_t n){void *q=realloc(p,n);assert(q);return q;}
void str_copy(char *o,size_t cap,const char *s){if(cap)snprintf(o,cap,"%s",s);}
const char *content_field(const CatalogItem *item,const char *key){if(!strcmp(key,"VenueName"))return item->category;if(!strcmp(key,"EventName"))return item->vals[0]?item->vals[0]:"";return "";}
static Catalog g_catalog;
#include "track_sort_bodies.inc"
static int compare(CatalogItem *items){int a=0,b=1;g_catalog.tracks=items;return cmp_catalog_track(&a,&b);}
int main(void){CatalogItem t[3];char venue[321],a[321],b[321],upper[2]={(char)0x80,0},lower[2]={(char)0x7f,0};int n;const char *only=getenv("TRACK_SORT_CASE");
 memset(t,0,sizeof(t));t[0].category=t[1].category=venue;t[0].label="A";t[1].label="B";
 if(only&&!strcmp(only,"long")){memset(venue,'x',319);venue[319]=0;assert(compare(t)<0);return 0;}
 for(n=318;n<=320;n++){memset(venue,'x',(size_t)n);venue[n]=0;assert(compare(t)<0);t[0].label="B";t[1].label="A";assert(compare(t)>0);t[0].label="A";t[1].label="B";}
 memset(a,'v',319);a[319]='A';a[320]=0;memcpy(b,a,321);b[319]='B';t[0].category=a;t[1].category=b;t[0].label=t[1].label="event";assert(compare(t)<0);
 t[0].category="ab";t[0].label="c";t[1].category="a";t[1].label="bc";assert(compare(t)==0);
 t[0].category="";t[0].label="abc";assert(compare(t)==0);
 t[0].category="a";t[0].label="";t[1].category="a";t[1].label="b";assert(compare(t)<0);
 t[0].category="A";t[1].category="a";t[0].label=t[1].label="";assert(compare(t)<0);
 t[0].category=upper;t[1].category=lower;assert(compare(t)>0);
 /* EventName overrides fallback label, as in the production track_event body. */
 t[0].category=t[1].category="Venue";t[0].label="Z";t[1].label="A";t[0].vals[0]="Alpha";t[1].vals[0]="Beta";assert(compare(t)<0);
 {const char *parts[]={"","a","ab","B","\177","\200"};size_t i,j,k,l;char left[16],right[16];memset(t,0,sizeof(t));for(i=0;i<6;i++)for(j=0;j<6;j++)for(k=0;k<6;k++)for(l=0;l<6;l++){int got,want;t[0].category=parts[i];t[0].label=parts[j];t[1].category=parts[k];t[1].label=parts[l];snprintf(left,sizeof(left),"%s%s",parts[i],parts[j]);snprintf(right,sizeof(right),"%s%s",parts[k],parts[l]);got=compare(t);want=strcmp(left,right);assert((got>0)==(want>0)&&(got<0)==(want<0));}}
 {int visible[]={0,1,2};memset(t,0,sizeof(t));t[0].category="VenueB";t[0].label="Second";t[1].category="VenueA";t[1].label="First";t[2].category="VenueA";t[2].label="Later";memset(&g_catalog,0,sizeof(g_catalog));g_catalog.tracks=t;g_catalog.visible_tracks=visible;g_catalog.visible_track_count=3;qsort(visible,3,sizeof(visible[0]),cmp_catalog_track);assert(visible[0]==1&&visible[1]==2&&visible[2]==0);build_track_rows(&g_catalog);assert(g_catalog.track_row_count==5&&!strcmp(g_catalog.track_rows[0].text,"VenueA")&&g_catalog.track_rows[1].team_first==0&&g_catalog.track_rows[2].team_first==1&&!strcmp(g_catalog.track_rows[3].text,"VenueB")&&g_catalog.track_rows[4].team_first==2);free(g_catalog.track_rows);pool_free();}
 puts("PASS complete track sort keys");return 0;}
