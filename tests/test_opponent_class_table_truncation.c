/* Production opponent class table and first-class helper with fake catalogue. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define OPP_CLASSES 256
typedef struct {const char *classes;int accepted;} CatalogItem;
typedef struct {CatalogItem *vehicles;int vehicle_count;} Catalog;
static CatalogItem items[2];static Catalog cat={items,0},*g_cat=&cat;
static char (*g_opp_name)[48];static unsigned char g_opp_on[OPP_CLASSES];
static int g_opp_count,g_opp_filter_pick,g_opp_list_pick,g_pool_valid;
static char g_sp_filter[1024];
static void *xmalloc(size_t n){void *p=malloc(n);assert(p);return p;}
static void str_copy(char *o,size_t cap,const char *s){if(cap)snprintf(o,cap,"%s",s?s:"");}
static int content_vehicle_accepted(const CatalogItem *item){return item->accepted;}
#include "opponent_table_body.inc"
static void reset(void){memset(items,0,sizeof(items));items[0].accepted=1;cat.vehicle_count=1;g_sp_filter[0]=0;g_pool_valid=1;}
static int index_of(const char *s){int i;for(i=0;i<g_opp_count;i++)if(!strcasecmp(g_opp_name[i],s))return i;return -1;}
int main(void){char classes[400],name47[48],name48[49],list[512],many[2048],first[300];int i,a,b;const char *only=getenv("TABLE_CASE");
 reset();memset(classes,'x',247);strcpy(classes+247," BoundaryLongActual LateGood");items[0].classes=classes;classes_build();assert(g_opp_count==2&&(a=index_of("BoundaryLongActual"))>=0&&(b=index_of("LateGood"))>=0&&index_of("Boundar")<0);if(only)return 0;
 strcpy(g_sp_filter,"LateGood");classes_ticks();assert(!g_opp_on[a]&&g_opp_on[b]);first_class(classes,first,sizeof(first));assert(strlen(first)==247&&!strncmp(first,classes,247));
 reset();memset(name47,'a',47);name47[47]=0;memset(name48,'b',48);name48[48]=0;snprintf(list,sizeof(list),"%s %s ALPHA,alpha | AI_ONLY,NO_AI,* ,beta",name47,name48);items[0].classes=list;classes_build();assert(g_opp_count==3&&index_of(name47)>=0&&index_of(name48)<0&&index_of("alpha")>=0&&index_of("beta")>=0&&index_of("AI_ONLY")<0&&index_of("NO_AI")<0&&index_of("*")<0);
 reset();items[0].classes="Ordinary";items[1].classes="Rejected";items[1].accepted=0;cat.vehicle_count=2;classes_build();assert(g_opp_count==1&&index_of("Ordinary")>=0&&index_of("Rejected")<0);
 reset();many[0]=0;for(i=0;i<260;i++){char one[12];snprintf(one,sizeof(one),"C%03d,",i);strcat(many,one);}items[0].classes=many;classes_build();assert(g_opp_count==OPP_CLASSES&&index_of("C000")>=0&&index_of("C255")>=0&&index_of("C256")<0);
 reset();items[0].classes="  ,|\t";classes_build();assert(!g_opp_count);free(g_opp_name);puts("PASS opponent class table full tokens");return 0;}
