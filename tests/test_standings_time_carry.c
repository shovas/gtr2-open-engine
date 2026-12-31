/* SPDX-License-Identifier: MPL-2.0 */
/* Production row/formatter bodies with small host-only race and results seams. */
#include "target.c"
#include <math.h>
#include <stdio.h>
#include <string.h>
#ifdef TEST_CAREER
int main(void) {
    char out[32], short_out[4] = {'X','Y','Z','Q'};
    lap_time_text(59.9999f, out, sizeof(out));
    if (strcmp(out, "1:00.000")) { fprintf(stderr,"FAIL career rollover: %s\n",out); return 1; }
    lap_time_text(119.9999f, out, sizeof(out));
    if (strcmp(out, "2:00.000")) return 1;
    lap_time_text(75.125f, out, sizeof(out)); if(strcmp(out,"1:15.125"))return 1;
    lap_time_text(1.0625f, out, sizeof(out)); if(strcmp(out,"0:01.062"))return 1;
    lap_time_text(1.1875f, out, sizeof(out)); if(strcmp(out,"0:01.188"))return 1;
    lap_time_text(-1.0f, out, sizeof(out)); if(strcmp(out,"-:--.---"))return 1;
    lap_time_text(0.0001f, out, sizeof(out)); if(strcmp(out,"0:00.000"))return 1;
    lap_time_text(1e30f, out, sizeof(out)); if(strcmp(out,"-:--.---"))return 1;
    lap_time_text(0, out, sizeof(out));
    if (strcmp(out, "-:--.---")) return 1;
    lap_time_text(NAN, out, sizeof(out));
    if (strcmp(out, "-:--.---")) return 1;
    lap_time_text(INFINITY, out, sizeof(out));
    if (strcmp(out, "-:--.---")) return 1;
    lap_time_text(59.9999f, short_out, 0); if(short_out[0]!='X') return 1;
    lap_time_text(59.9999f, short_out, sizeof(short_out)); if(strcmp(short_out,"1:0"))return 1;
    lap_time_text(59.9999f,short_out,1);if(short_out[0])return 1;
    puts("PASS career timing"); return 0;
}
#else
static int fake_race, fake_kind;
static ResultsLap fixture_lap;
int race_session_is_race(void){return fake_race;}
int race_session_kind(void){return fake_kind;}
int race_laps_total(void){return 0;}
int race_lap_limit(void){return 0;}
int race_green(void){return 1;}
float settings_value(const char *key,float fallback){(void)key;return fallback;}
int ai_slot(int index){return index+1;}
int results_laps(int slot,const ResultsLap **laps){(void)slot;*laps=&fixture_lap;return 1;}
static int expect_has(const char *row,const char *text){if(!strstr(row,text)){fprintf(stderr,"FAIL expected [%s] in [%s]\n",text,row);return 0;}return 1;}
int main(void) {
    RaceStanding st[2];char out[512],short_out[4]={'X','Y','Z','Q'};int best;
    memset(st,0,sizeof(st));strcpy(st[0].name,"Player");strcpy(st[0].cls,"GT");st[0].ai=-1;st[0].laps=1;
    lap_text(59.9999f,out,sizeof(out)); if(strcmp(out,"1:00.000")){fprintf(stderr,"FAIL lap rollover: %s\n",out);return 1;}
    lap_text(119.9999f,out,sizeof(out));if(strcmp(out,"2:00.000"))return 1;
    lap_text(75.125f,out,sizeof(out));if(strcmp(out,"1:15.125"))return 1;
    lap_text(1.0625f,out,sizeof(out));if(strcmp(out,"0:01.062"))return 1;
    lap_text(1.1875f,out,sizeof(out));if(strcmp(out,"0:01.188"))return 1;
    lap_text(-1.0f,out,sizeof(out));if(strcmp(out,"--:--.---"))return 1;
    lap_text(0.0001f,out,sizeof(out));if(strcmp(out,"0:00.000"))return 1;
    lap_text(0,out,sizeof(out));if(strcmp(out,"--:--.---"))return 1;
    lap_text(NAN,out,sizeof(out));if(strcmp(out,"--:--.---"))return 1;
    lap_text(36000.0f,out,sizeof(out));if(strcmp(out,"--:--.---"))return 1;
    lap_text(59.9999f,short_out,0);if(short_out[0]!='X')return 1;
    lap_text(59.9999f,short_out,sizeof(short_out));if(strcmp(short_out,"1:0"))return 1;
    fixture_lap.place=1;fixture_lap.time=119.9999f;st[0].best=60.0f;
    if(!lap_row(st,1,0,0,out,sizeof(out),&best) || !expect_has(out,"\t2:00.000\t+1:00.000"))return 1;
    st[0].best=INFINITY; if(!lap_row(st,1,0,0,out,sizeof(out),&best) || !expect_has(out,"\t--:--.---") || best) return 1;
    fake_race=0;fake_kind=1;st[0].best=59.9999f;monitor_row(st,0,out,sizeof(out));if(!expect_has(out,"\t1:00.000\t"))return 1;
    st[1]=st[0];st[0].best=60.0f;st[1].best=119.9999f;monitor_row(st,1,out,sizeof(out));if(!expect_has(out,"\t+01:00.000"))return 1;
    fake_race=1;fake_kind=7;st[0].status=1;st[0].finish_t=3599.999755859375f;st[0].gap=0;monitor_row(st,0,out,sizeof(out));if(!expect_has(out,"\t1:00:00.000\t"))return 1;
    st[0].finish_t=60;st[0].gap=59.9999f;monitor_row(st,0,out,sizeof(out));if(!expect_has(out,"\t+01:00.000"))return 1;
    st[0].finish_t=75.125f;st[0].gap=0;monitor_row(st,0,out,sizeof(out));if(!expect_has(out,"\t0:01:15.125\t 00:00.000"))return 1;
    st[0].finish_t=INFINITY;st[0].gap=INFINITY;monitor_row(st,0,out,sizeof(out));if(!expect_has(out,"\t--:--.---\t--:--.---"))return 1;
    st[0].finish_t=75.125f;st[0].gap=-1.0f;monitor_row(st,0,out,sizeof(out));if(!expect_has(out,"\t--:--.---"))return 1;
    monitor_row(st,0,short_out,0);if(short_out[0]!='1')return 1; /* last short_out from lap_text */
    monitor_row(st,0,short_out,1);if(short_out[0])return 1;
    puts("PASS standings timing");return 0;
}
#endif
