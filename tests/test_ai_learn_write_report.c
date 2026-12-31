/* Production AI learning serializer, completion and user-report hook; fake storage. */
#include <assert.h>
#include <float.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PATH_CAP 512
typedef struct {char veh_file[PATH_CAP];int slot;float lr_err,lr_tol;} Bot;
static float lat[1],spd[1],*g_lrn_lat=lat,*g_lrn_spd=spd;
static int g_lrn_n,g_learning,vehicles=2,mirror_ok=1,fail_write,writes,event_n,events[16];
static unsigned g_lrn_steps;static uint64_t g_lrn_us;
static char g_lrn_written[PATH_CAP+136],stored[512],chat[160],g_msg_notes[1024];static int g_msg_notes_len;static float g_clock;
static int field_vehicles(void){return vehicles;}
static void parent_of(const char *p,char *out,size_t cap){(void)p;snprintf(out,cap,"car");}
static int lrn_mirror(const char *p,char *out,size_t cap){(void)p;if(!mirror_ok)return 0;snprintf(out,cap,"mirror");return 1;}
static void lrn_file_name(char *out,size_t cap){snprintf(out,cap,"track.ini");}
static void make_dirs(const char *p){(void)p;}
static void *xmalloc(size_t n){void *p=malloc(n);assert(p);return p;}
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static int write_file(const char *p,const void *data,size_t len){assert(!strcmp(p,"mirror/track.ini"));writes++;if(fail_write)return 0;assert(len<sizeof(stored));memcpy(stored,data,len);stored[len]=0;return 1;}
#include "learn_write.inc"
static const char *lang_tr(const char *s){return s;}
static void say(const char *s){(void)s;}
static void chat_line(const char *s){snprintf(chat,sizeof(chat),"%s",s);}
static void ai_learn_stats(unsigned *steps,double *us,float *tol,float *err){*steps=0;*us=0;*tol=0;*err=0;}
#include "learn_event.inc"
static void lrn_say(int what,float value){assert(event_n<16);events[event_n++]=what;learn_event(what,value);}
#include "learn_lap.inc"
static void reset(Bot *b){memset(b,0,sizeof(*b));strcpy(b->veh_file,"car/vehicle.veh");b->slot=1;b->lr_err=0.25f;b->lr_tol=1.0f;lat[0]=1;spd[0]=2;g_lrn_lat=lat;g_lrn_spd=spd;g_lrn_n=1;g_learning=1;vehicles=2;mirror_ok=1;fail_write=writes=event_n=0;g_lrn_steps=9;g_lrn_us=10;strcpy(g_lrn_written,"previous-path");strcpy(stored,"previous-file");chat[0]=g_msg_notes[0]=0;g_msg_notes_len=0;}
static void failed(Bot *b){lrn_lap(b);assert(!g_learning&&event_n==3&&events[0]==8&&events[1]==3&&events[2]==9);assert(!strcmp(chat,"Track learning could not save its results.")&&!strstr(g_msg_notes,"learn: wrote")&&!strcmp(g_lrn_written,"previous-path")&&!strcmp(stored,"previous-file"));}
int main(void){Bot b;
 reset(&b);fail_write=1;failed(&b);assert(writes==1);
 reset(&b);mirror_ok=0;failed(&b);assert(!writes);
 reset(&b);lat[0]=FLT_MAX;spd[0]=FLT_MAX;failed(&b);assert(!writes);
 reset(&b);g_lrn_lat=NULL;failed(&b);assert(!writes);
 reset(&b);b.veh_file[0]=0;failed(&b);assert(!writes);
 reset(&b);lrn_lap(&b);assert(!g_learning&&event_n==4&&events[0]==8&&events[1]==3&&events[2]==7&&events[3]==4&&writes==1&&!strcmp(g_lrn_written,"mirror/track.ini")&&strstr(g_msg_notes,"learn: wrote mirror/track.ini")&&strstr(chat,"Track Learning successful"));
 reset(&b);b.lr_err=2;b.lr_tol=1;lrn_lap(&b);assert(g_learning&&event_n==2&&events[0]==8&&events[1]==2&&!writes&&b.lr_err==0&&b.lr_tol>1);
 reset(&b);b.slot=0;lrn_lap(&b);assert(g_learning&&!event_n&&!writes);
 puts("PASS AI learning write reporting");return 0;}
