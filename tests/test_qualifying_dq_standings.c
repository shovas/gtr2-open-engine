/* SPDX-License-Identifier: MPL-2.0 */
/* Actual standings, comparator and grid code plus actual monitor-row body; dependencies are controlled host seams. */
#ifndef RACE_RESULTS_FILE
#define RACE_RESULTS_FILE "../game/race_results.c"
#endif
#include RACE_RESULTS_FILE
#include "apps_time.h"
#include <stdio.h>
#include <string.h>

int g_active=1,g_driving,g_no_player,g_net_mode,g_session_count=1,g_session,g_sim_done;
int g_lap,g_finish_status,g_dnf_why,g_green,g_yel;
float g_best_lap,g_finish_t; double g_clock;
Session g_sessions[SESSIONS];RaceWeekend g_weekend;AiScore g_pl_score;
static int fake_ai_status,fake_ai_laps=1,fake_grid[2];static float fake_ai_best=80.0f;
const Session *session(void){return &g_sessions[g_session];}
int race_session_is_race(void){return g_sessions[g_session].kind==SES_RACE;}
int race_green(void){return g_green;}
int net_spectating(void){return 0;}
float track_lap_length(void){return 1000.0f;}
float phys_speed(void){return 0;}
int player_score(AiScore *o){memset(o,0,sizeof(*o));return 1;}
void apps_driver(char *n,size_t nc,char *t,size_t tc,char *c,size_t cc){str_copy(n,nc,"Player");str_copy(t,tc,"Team");str_copy(c,cc,"GT");}
int ai_count(void){return 1;}
int ai_entries(void){return 1;}
int ai_present(int i){return i==0;}
int ai_slot(int i){return i+1;}
void ai_driver(int i,char *n,size_t nc,char *t,size_t tc,char *c,size_t cc){(void)i;str_copy(n,nc,"AI");str_copy(t,tc,"Team");str_copy(c,cc,"GT");}
void ai_timing(int i,int *laps,float *best,float *progress,float *speed){(void)i;if(laps)*laps=fake_ai_laps;if(best)*best=fake_ai_best;if(progress)*progress=0;if(speed)*speed=0;}
int ai_score(int i,AiScore *o){(void)i;memset(o,0,sizeof(*o));return 1;}
int ai_finish_status(int i){(void)i;return fake_ai_status;}
void ai_result(int i,float *t,int *why){(void)i;if(t)*t=90;if(why)*why=0;}
void ai_set_grid(const int *g,int n){if(n==2)memcpy(fake_grid,g,sizeof(fake_grid));}
int laps_total(void){return 10;}
float settings_value(const char *s,float v){(void)s;return v;}
#include "monitor_row.inc"
static int check(int b,const char *s){if(!b)fprintf(stderr,"FAIL: %s\n",s);return b;}
int main(void){RaceStanding rows[2];char line[512];int ok=1,n;
 g_sessions[0].kind=SES_QUALIFY;g_lap=1;g_best_lap=70;g_clock=10;
 n=race_standings(rows,2);ok &= check(n==2 && rows[0].player && rows[0].status==0,"normal qualifying order");
 g_finish_status=3;g_clock=10.1;n=race_standings(rows,2);
 ok &= check(n==2 && rows[0].player && rows[0].status==3,"DQ visible while rank cache holds");
 monitor_row(rows,0,line,sizeof(line));ok &= check(strstr(line,"\tDQ\t")!=NULL,"monitor displays DQ immediately");
 grid_from_qualifying();ok &= check(fake_grid[0]==1 && fake_grid[1]==0 && g_weekend.grid_slot==1,"grid forces refresh, player DQ placed last");
 g_finish_status=0;g_rank_at=-1;g_clock=10.2;race_standings(rows,2);
 g_finish_status=3;g_clock=10.3;n=race_standings(rows,2);ok &= check(rows[0].player && rows[0].status==3,"rank remains cached before next sort");
 g_clock=10.6;n=race_standings(rows,2);ok &= check(n==2 && !rows[0].player && rows[1].player && rows[1].status==3,"player DQ behind slower qualifier after refresh");
 g_rank_at=-1;g_finish_status=0;fake_ai_best=60;fake_ai_status=0;g_clock=11;race_standings(rows,2);
 fake_ai_status=3;g_clock=11.1;n=race_standings(rows,2);ok &= check(n==2 && !rows[0].player && rows[0].status==3,"AI DQ visible while cached order holds");
 grid_from_qualifying();ok &= check(fake_grid[0]==0 && fake_grid[1]==1 && g_weekend.grid_slot==0,"grid forces refresh, AI DQ placed last");
 g_rank_at=-1;fake_ai_status=1;g_finish_status=1;g_clock=12;n=race_standings(rows,2);ok &= check(n==2 && rows[0].status==0 && rows[1].status==0,"ordinary qualifying finished statuses stay hidden");
 g_sessions[0].kind=SES_P1;g_rank_at=-1;g_finish_status=3;fake_ai_status=0;g_clock=13;n=race_standings(rows,2);ok &= check(n==2 && rows[1].player && rows[1].status==3,"practice DQ propagates");
 g_session=1;g_session_count=2;g_sessions[1].kind=SES_P1;g_finish_status=0;fake_ai_status=2;g_clock=0;n=race_standings(rows,2);ok &= check(n==2 && rows[0].status==0 && rows[1].status==0,"session change with reset clears DQ and nonrace retired status");
 g_session=0;g_sessions[0].kind=SES_RACE;g_green=1;g_rank_at=-1;g_finish_status=2;fake_ai_status=1;g_clock=14;n=race_standings(rows,2);ok &= check(n==2 && ((rows[0].player?rows[0].status:rows[1].status)==2) && ((!rows[0].player?rows[0].status:rows[1].status)==1),"race statuses unchanged");
 if(!ok)return 1;puts("PASS qualifying DQ standings");return 0;
}
