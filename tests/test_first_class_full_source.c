/* SPDX-License-Identifier: MPL-2.0 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef FIELD_SOURCE
#define FIELD_SOURCE "../game/apps_field.c"
#endif
#include FIELD_SOURCE
Catalog *g_cat;
char g_player_name[64];
static CatalogItem selected;
const CatalogItem *content_selected_vehicle(const Catalog *cat) { (void)cat; return &selected; }
static void check(const char *input, size_t cap, const char *expected, const char *label) {
    char out[300]; memset(out, 0x5a, sizeof(out));
    first_class(input,out,cap);
    if ((cap && strcmp(out,expected)) || (!cap && out[0]!=0x5a)) {fprintf(stderr,"FAIL %s\n",label);exit(1);}
}
int main(void) {
    char input[1000], out[300]; Catalog cat = {0};
    if (getenv("FIRST_CROSS")) {
        input[0]=0; for(int i=0;i<125;i++)strcat(input,"*|"); strcat(input,"ABCDEFGHIJKLMNOPQRST");
        check(input,16,"ABCDEFGHIJKLMNO","cross-boundary token with cap 16");
        return 0;
    }
    input[0]=0; for(int i=0;i<40;i++)strcat(input,"aI_OnLy|NO_ai,*|"); strcat(input,"GT3");
    check(input,sizeof(out),"GT3","ignored flags beyond 255");
    input[0]=0; for(int i=0;i<125;i++)strcat(input,"*|"); strcat(input,"ABCDEFGHIJKLMNOPQRST");
    check(input,16,"ABCDEFGHIJKLMNO","cross-boundary token with cap 16");
    check(input,15,"ABCDEFGHIJKLMN","cross-boundary token with cap 15");
    input[0]=0; for(int i=0;i<126;i++)strcat(input,"*|"); strcat(input,"NO_AI|GT");
    check(input,sizeof(out),"GT","cross-boundary flag is not a clipped class");
    check("AI_ONLY,NO_ai|*\tTouring next",sizeof(out),"Touring","normal mixed-case flags");
    check("AI_ONLY NO_AI *",sizeof(out),"","all flags");
    check(NULL,sizeof(out),"","null input"); check("",sizeof(out),"","empty input");
    check("*|&GT|other",sizeof(out),"&GT","ampersand literal");
    check("*|!GT|other",sizeof(out),"!GT","exclamation literal");
    check("NO_AI_EXTRA|GT",sizeof(out),"NO_AI_EXTRA","flag prefix is not flag");
    check("NO_AIX|GT",sizeof(out),"NO_AIX","NO_AI suffix is literal");
    check("**|GT",sizeof(out),"**","multiple wildcards are literal");
    check("&NO_AI|GT",sizeof(out),"&NO_AI","ampersand flag prefix is literal");
    check("!NO_AI|GT",sizeof(out),"!NO_AI","exclamation flag prefix is literal");
    check("NO_AI\nGT|next",sizeof(out),"NO_AI\nGT","newline is literal");
    memset(input,'q',600); input[600]=0; check(input,16,"qqqqqqqqqqqqqqq","long word");
    check("GT",1,"","single-byte output"); check("GT",0,"","zero capacity");
    first_class("GT",NULL,4);
    input[0]=0; for(int i=0;i<40;i++)strcat(input,"NO_AI|"); strcat(input,"Touring");
    selected.classes=input; selected.team="team"; g_cat=&cat; strcpy(g_player_name,"driver");
    apps_driver(NULL,0,NULL,0,out,sizeof(out));
    if(strcmp(out,"Touring")){fprintf(stderr,"FAIL actual apps_driver class path\n");return 1;}
    puts("PASS first class full source and player caller"); return 0;
}
