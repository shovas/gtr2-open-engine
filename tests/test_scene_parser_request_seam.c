/* SPDX-License-Identifier: MPL-2.0 */
/* Real whole-track scene parser; external facilities are filefuzz stubs. */
#include "../tools/filefuzz/whole_track.c"
#include <assert.h>
#include <stdio.h>
static void one(const char *scene,int expected){
 int n=0;
 track_unload();
 assert(!g_reqs && !g_sinst && !g_req_cap && !g_sinst_n && !g_sinst_cap);
 scene_defaults();
 assert(scene_tables_alloc());
 parse_scn(scene,"GameData/Locations/Fuzz",&g_reqs,&n);
 assert(n==expected);
 if(expected){assert(g_reqs);assert(!strcmp(g_reqs[0].name,"Road"));assert(!strcmp(g_reqs[0].file,"road.gmt"));}
 printf("requests=%d name=%s file=%s\n",n,n?g_reqs[0].name:"-",n?g_reqs[0].file:"-");
 track_unload();
 assert(!g_reqs && !g_sinst && !g_req_cap && !g_sinst_n && !g_sinst_cap);
}
static void bounds(void){
 char scene[300],name[40],file[80];int n=0;
 memset(name,'N',32);name[32]=0;memset(file,'f',64);file[64]=0;
 snprintf(scene,sizeof(scene),"Instance=%s\n{\n MeshFile=%s\n}\n",name,file);
 track_unload();scene_defaults();assert(scene_tables_alloc());
 parse_scn(scene,"GameData/Locations/Fuzz",&g_reqs,&n);
 assert(n==1&&strlen(g_reqs[0].name)==31&&strlen(g_reqs[0].file)==63);
 assert(!strncmp(g_reqs[0].name,name,31)&&!strncmp(g_reqs[0].file,file,63));
 track_unload();assert(!g_reqs&&!g_sinst&&!g_req_cap&&!g_sinst_n&&!g_sinst_cap);
 puts("bounds=name31/file63");
}
int main(void){
 const char *normal="Instance=Road\n{\n MeshFile=road.gmt CollTarget=True\n}\n";
 const char *indented=" \tInstance=Road\n{\n MeshFile=road.gmt CollTarget=True\n}\n";
 one(normal,1);one(indented,1);one("SearchPath=.\n",0);one(indented,1);bounds();return 0;
}
