/* SPDX-License-Identifier: MPL-2.0 */
/* Exact production formatter bodies, compiled with minimal host dependencies. */
#include "common.h"
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "hud_time_bodies.inc"
static int check(float t,const char *a,const char *b,const char *c) {
 char x[64],y[64],z[64];fmt_time(x,sizeof(x),t," ");fmt_gap(y,sizeof(y),t);gtr2_time(z,sizeof(z),t);
 if(strcmp(x,a)||strcmp(y,b)||strcmp(z,c)){fprintf(stderr,"FAIL t=%.6f fmt=%s gap=%s gtr2=%s\n",t,x,y,z);return 0;}return 1;
}
int main(void) {
 char a[4]={'X','Y','Z','Q'};
 if(!check(59.9999f," 01:00.000","+01:00.000","1:00.000") ||
    !check(119.9999f," 02:00.000","+02:00.000","2:00.000") ||
    !check(60.0f," 01:00.000","+01:00.000","1:00.000") ||
    !check(59.999f," 00:59.999","+00:59.999","0:59.999") ||
    !check(75.125f," 01:15.125","+01:15.125","1:15.125") ||
    !check(1.0625f," 00:01.062","+00:01.062","0:01.062") ||
    !check(1.1875f," 00:01.188","+00:01.188","0:01.188") ||
    !check(0.0f," --:--.---","+00:00.000","--:--.---") ||
    !check(0.0001f," 00:00.000","+00:00.000","0:00.000"))return 1;
 fmt_gap(a,sizeof(a),-59.9999f);if(strcmp(a,"-01"))return 1;
 {char gap[64];fmt_gap(gap,sizeof(gap),-59.9999f);if(strcmp(gap,"-01:00.000"))return 1;
  fmt_gap(gap,sizeof(gap),-0.0f);if(strcmp(gap,"+00:00.000"))return 1;
  fmt_gap(gap,sizeof(gap),-75.125f);if(strcmp(gap,"-01:15.125"))return 1;}
 {char x[64],y[64],z[64];float vals[]={NAN,INFINITY,-INFINITY,1e30f};int i;
  for(i=0;i<4;i++){fmt_time(x,sizeof(x),vals[i]," ");fmt_gap(y,sizeof(y),vals[i]);gtr2_time(z,sizeof(z),vals[i]);
   if(strcmp(x," --:--.---")||strcmp(y," --:--.---")||strcmp(z,"--:--.---"))return 1;}}
 a[0]='X';fmt_time(a,0,60," ");fmt_gap(a,0,60);gtr2_time(a,0,60);if(a[0]!='X')return 1;
 a[0]='X';fmt_time(a,1,60," ");if(a[0])return 1;
 a[0]='X';fmt_gap(a,1,60);if(a[0])return 1;
 a[0]='X';gtr2_time(a,1,60);if(a[0])return 1;
 puts("PASS HUD time carry");return 0;
}
