/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512

typedef struct { char track[96], classes[160]; int session; char file[PATH_CAP]; } GalEntry;
typedef struct { int is_dir; } PlatStat;
enum { REGULAR, DIRECTORY, MISSING, TRANSIENT };
static int scenario, status_calls, writes, removed, remove_result, scans;
static GalEntry entries[4], *g_gal = entries;
static int g_gal_n, g_folder_pick, g_file_pick;
static char g_fav[PATH_CAP], g_userdir[] = "user", g_header[] = "synthetic header";
static char g_folders[1][96] = {"folder"}, g_garage_files[1][96] = {"car.svm"};
static struct { char key[96]; } g_trk;
static char sink[4096];
static int plat_stat(const char *p, PlatStat *st) {
    assert(!strcmp(p,"folder/car.svm")); status_calls++;
    st->is_dir = scenario == DIRECTORY;
    return scenario == REGULAR || scenario == DIRECTORY ? 0 : -1;
}
static void str_copy(char *d,size_t n,const char *s) { if(n) snprintf(d,n,"%s",s); }
static void *xmalloc(size_t n) { void *p=malloc(n); assert(p); return p; }
static void gal_load(void) {} /* controlled already-loaded state */
static void trk_sync(void) {} /* fixed synthetic current track */
static int gal_type(void) { return 0; }
static const char *gal_classes(void) { return "A"; }
static void gal_path(char *p,size_t n) { str_copy(p,n,"fake.gal"); }
static void gal_port_path(const char *p,char *d,size_t n) { str_copy(d,n,p); }
static void write_text(const char *p,const char *s) { assert(!strcmp(p,"fake.gal")); str_copy(sink,sizeof(sink),s); writes++; }
static int picked_path(char *p,size_t n) { str_copy(p,n,"synthetic-delete"); return 1; }
static int fake_remove(const char *p) { assert(!strcmp(p,"synthetic-delete")); removed++; return remove_result; }
static void gal_file(const char *folder,const char *name,char *out,size_t n) { snprintf(out,n,"%s/%s",folder,name); }
static void files_scan(void) { scans++; }
#include "gal_bodies.inc"

static void reset_state(int which) {
    memset(entries,0,sizeof(entries)); g_gal_n=3; scenario=which; status_calls=writes=removed=scans=0;
    sink[0]=0; g_folder_pick=g_file_pick=0; remove_result=0;
    str_copy(g_trk.key,sizeof(g_trk.key),"TRACK");
    str_copy(g_fav,sizeof(g_fav),"folder/car.svm");
    str_copy(entries[0].track,sizeof(entries[0].track),"TRACK");
    str_copy(entries[0].classes,sizeof(entries[0].classes),"A");
    str_copy(entries[0].file,sizeof(entries[0].file),"folder/car.svm");
    str_copy(entries[1].track,sizeof(entries[1].track),"OTHER");
    str_copy(entries[1].file,sizeof(entries[1].file),"FOLDER/CAR.SVM");
    str_copy(entries[2].track,sizeof(entries[2].track),"OTHER");
    str_copy(entries[2].file,sizeof(entries[2].file),"folder/other.svm");
}
static int lookup(int which,int candidate,char *out) {
    return which ? (candidate ? candidate_fixed("A",out,PATH_CAP) : garage_fixed_setup("A",out,PATH_CAP))
                 : (candidate ? candidate_find(out,PATH_CAP) : gal_find(out,PATH_CAP));
}
static void check_sink(int kept) {
    garage_gal_save(); assert(writes==1); assert(strstr(sink,"synthetic header\r\n"));
    assert(strstr(sink,"folder/other.svm"));
    assert(!!strstr(sink,"folder/car.svm")==kept);
    assert(!!strstr(sink,"FOLDER/CAR.SVM")==kept);
}
int main(void) {
    char out[PATH_CAP]; int kind, route, candidate;
    for(route=0;route<2;route++) for(candidate=0;candidate<2;candidate++)
      for(kind=REGULAR;kind<=TRANSIENT;kind++) {
        int keep = kind==REGULAR || (candidate && kind==TRANSIENT);
        reset_state(kind); assert(lookup(route,candidate,out)==(kind==REGULAR)); assert(status_calls==1);
        assert((kind==REGULAR) ? !strcmp(out,"folder/car.svm") : !out[0]);
        assert(g_gal_n==(keep?3:1)); assert(!!g_fav[0]==keep);
        if(kind==TRANSIENT) {
            scenario=REGULAR;
            assert(lookup(route,candidate,out)==candidate);
            assert(status_calls==(candidate?2:1));
        }
        check_sink(keep);
      }
    reset_state(REGULAR); remove_result=-1; assert(!garage_drop_delete());
    assert(removed==1 && !scans && g_gal_n==3 && g_fav[0]); check_sink(1);
    reset_state(REGULAR); assert(garage_drop_delete());
    assert(removed==1 && scans==1 && g_file_pick==-1 && g_gal_n==1 && !g_fav[0]); check_sink(0);
    puts("GAL synthetic status matrix and delete controls passed"); return 0;
}
