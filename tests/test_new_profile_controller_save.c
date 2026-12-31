/* SPDX-License-Identifier: MPL-2.0
 * Host seam around production new-profile controller fallback and serializer. */
#include "../game/controls.c"
#include <stdio.h>

static char stored[65536];static int exists,fail_write,removes,opens,mkdirs;
const char *plat_own_root(const char *root){return root;}
int port_on(PortChoice c){(void)c;return 0;}
const char *settings_string(const char *key,const char *fallback){(void)key;return fallback;}
int settings_controller_next(int *it,const char **key,float *value){(void)it;(void)key;(void)value;return 0;}
int plat_joy_info(int slot,PlatJoyInfo *out){(void)slot;(void)out;return 0;}
int find_ci(const char *dir,const char *name,char *out,size_t cap){(void)dir;(void)name;(void)out;(void)cap;return 0;}
int read_file(const char *path,uint8_t **data,size_t *size){(void)path;if(!exists)return 0;*size=strlen(stored);*data=malloc(*size+1);memcpy(*data,stored,*size+1);return 1;}
int write_file(const char *path,const void *data,size_t size){(void)path;opens++;if(fail_write || size>=sizeof(stored))return 0;memcpy(stored,data,size);stored[size]=0;exists=1;return 1;}
int plat_remove(const char *path){(void)path;removes++;exists=0;stored[0]=0;return 0;}
void make_dirs(const char *path){(void)path;mkdirs++;}
int dir_list(const char *dir,char **names){(void)dir;*names=NULL;return -1;}
void parent_of(const char *path,char *out,size_t cap){(void)path;if(cap)out[0]=0;}
static int check(int b,const char *s){if(!b)fprintf(stderr,"FAIL: %s\n",s);return b;}
static void seed(void){strcpy(stored,"[Input]\nUnknownLine=preserve\n");exists=1;fail_write=removes=opens=mkdirs=0;}
int main(void){Binding saved[CTL_COUNT];char note[512],longroot[700];int i,r,ok=1;
 for(i=0;i<CTL_COUNT;i++){g_bind[i].device=7;g_bind[i].code=400+i;}g_bind_game=0;memcpy(saved,g_bind,sizeof(saved));
 seed();fail_write=1;r=controls_new_profile("root","test",note,sizeof(note));
 ok &= check(!r&&exists&&!strcmp(stored,"[Input]\nUnknownLine=preserve\n")&&!removes,"failed fallback preserves old bytes");
 ok &= check(!memcmp(saved,g_bind,sizeof(saved))&&!g_bind_game,"failed fallback restores bindings");
 seed();r=controls_new_profile("root","test",note,sizeof(note));
 ok &= check(r&&exists&&!strstr(stored,"UnknownLine")&&strstr(stored,"Control - Accelerate")&&!removes,"successful fallback writes fresh defaults");
 ok &= check(!memcmp(saved,g_bind,sizeof(saved))&&!g_bind_game,"successful fallback restores bindings");
 seed();
#ifdef FIXED_SERIALIZER
 r=write_ctrl_file("existing",1,0,0);
#else
 r=write_ctrl_file("existing",1,0);
#endif
 ok &= check(r&&strstr(stored,"UnknownLine=preserve"),"ordinary save retains unrelated lines");
 memset(longroot,'x',sizeof(longroot)-1);longroot[sizeof(longroot)-1]=0;seed();r=controls_new_profile(longroot,"test",note,sizeof(note));
 ok &= check(!r&&exists&&!removes&&!opens&&!mkdirs,"overlong directory rejected before filesystem operations");
 longroot[484]=0;seed();r=controls_new_profile(longroot,"test",note,sizeof(note));
 ok &= check(!r&&exists&&!removes&&!opens&&!mkdirs,"overlong final file rejected before filesystem operations");
 if(!ok)return 1;puts("PASS: new profile controller save");return 0;
}
