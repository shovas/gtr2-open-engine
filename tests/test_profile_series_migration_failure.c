/* Production profile-series migration with non-mutating file and profile seams. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
static char g_game_root[701]="root",g_player_name[64]="Alice",active[64]="Alice",plr[96]="Current";
static const char *legacy;
static size_t legacy_size;
static int reads,removes,saves,fail_save,ignore_set;
static const char *plat_own_root(const char *r){return r;}
static void str_copy(char *o,size_t cap,const char *s){if(cap)snprintf(o,cap,"%s",s);}
static const char *profile_current(void){return active;}
static int profile_get(const char *key,char *out,size_t cap){(void)key;if(!active[0]){if(cap)out[0]=0;return 0;}str_copy(out,cap,plr);return 1;}
static int profile_set_text(const char *sec,const char *key,const char *v){(void)sec;(void)key;if(!active[0]||ignore_set||!strcmp(plr,v))return 0;str_copy(plr,sizeof(plr),v);return 1;}
static int profile_save(void){saves++;return !fail_save;}
static int read_file(const char *path,uint8_t **out,size_t *size){(void)path;reads++;if(!legacy)return 0;*size=legacy_size?legacy_size:strlen(legacy);*out=malloc(*size+1);assert(*out);memcpy(*out,legacy,*size);(*out)[*size]=0;return 1;}
static int plat_remove(const char *path){(void)path;removes++;return 0;}
#include "profile_series_bodies.inc"
static void reset(void){strcpy(g_game_root,"root");strcpy(g_player_name,"Alice");strcpy(active,"Alice");strcpy(plr,"Current");legacy="Game Description=\"Championship\"\n";legacy_size=0;reads=removes=saves=fail_save=ignore_set=0;}
int main(void){char game[96],longval[140],big[701];
 reset();fail_save=1;profile_series(game,sizeof(game));assert(!strcmp(game,"Championship")&&!strcmp(plr,"Championship")&&saves==1&&!removes);fail_save=0;profile_series(game,sizeof(game));assert(saves==2&&removes==1&&!strcmp(game,"Championship"));
 reset();strcpy(plr,"Championship");profile_series(game,sizeof(game));assert(saves==1&&removes==1&&!strcmp(game,"Championship"));
 reset();active[0]=0;profile_series(game,sizeof(game));assert(!reads&&!saves&&!removes&&!game[0]);
 reset();strcpy(active,"Bob");profile_series(game,sizeof(game));assert(!reads&&!saves&&!removes&&!strcmp(game,"Current"));
 reset();ignore_set=1;profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(plr,"Current"));
 reset();legacy=NULL;profile_series(game,sizeof(game));assert(reads==1&&!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="Other=\"value\"\n";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="Not Game Description=\"bad\"\n";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="// Game Description=\"bad\"\n";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="Game Description=\"broken\n";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="Game Description=\"A\"\nGame Description=\"B\"\n";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="Game Description=\"A\"\nOther=\"B\"\n";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="Game Description=A // comment\n";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();legacy="Game Description=\"A\" // comment\n";profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));
 reset();{static const char data[]="Game Description=\"A\"\0extra";legacy=data;legacy_size=sizeof(data)-1;profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));}
 reset();memset(longval,'x',sizeof(longval)-1);longval[sizeof(longval)-1]=0;{static char line[200];snprintf(line,sizeof(line),"Game Description=\"%s\"\n",longval);legacy=line;profile_series(game,sizeof(game));assert(!saves&&!removes&&!strcmp(game,"Current"));}
 reset();memset(big,'x',sizeof(big)-1);big[sizeof(big)-1]=0;strcpy(g_game_root,big);profile_series(game,sizeof(game));assert(!reads&&!saves&&!removes&&!strcmp(game,"Current"));
 reset();memset(g_game_root,'x',PATH_CAP-1-strlen("/UserData/Alice/rfvita.ini"));g_game_root[PATH_CAP-1-strlen("/UserData/Alice/rfvita.ini")]=0;profile_series(game,sizeof(game));assert(reads==1&&removes==1);
 reset();memset(g_game_root,'x',PATH_CAP-strlen("/UserData/Alice/rfvita.ini"));g_game_root[PATH_CAP-strlen("/UserData/Alice/rfvita.ini")]=0;profile_series(game,sizeof(game));assert(!reads&&!saves&&!removes&&!strcmp(game,"Current"));
 reset();{static char value[96],line[150];memset(value,'x',95);value[95]=0;snprintf(line,sizeof(line),"Game Description=\"%s\"\n",value);legacy=line;profile_series(game,sizeof(game));assert(saves==1&&removes==1&&!strcmp(game,value));}
 reset();legacy="  Game Description = \"A\"  \n";profile_series(game,sizeof(game));assert(saves==1&&removes==1&&!strcmp(game,"A"));
 puts("PASS profile series migration failure");return 0;}
