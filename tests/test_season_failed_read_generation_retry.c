/* SPDX-License-Identifier: MPL-2.0 */
/* Actual season tree and public lookups, with fake reads and modfs generation. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

static const char *rtext, *gtext;
static unsigned generation;
static int rreads, greads, rfail, gfail, bump_r, bump_g;
unsigned modfs_generation(void) { return generation; }
int read_file(const char *path, uint8_t **out, size_t *size) {
    const char *src;
    int fail, bump;
    if (!strncmp(path,"rfm",3)) { rreads++; src=rtext; fail=rfail; bump=bump_r; }
    else if (!strncmp(path,"gdb",3)) { greads++; src=gtext; fail=gfail; bump=bump_g; }
    else { *out=0; *size=0; return 0; }
    if (bump) generation++;
    if (fail || !src) { *out=0; *size=0; return 0; }
    *size=strlen(src); *out=malloc(*size+1); assert(*out);
    memcpy(*out,src,*size+1); return 1;
}
#include "season_under_test.c"
static const char *RA="Season=Alpha{\nShared=R\nROnly=RA\nRSection{RNode=RV}\n}\nSeason=Beta{\nROnly=RBeta\n}\n";
static const char *GA="Event{\nShared=G\nGOnly=GA\nGSection{GNode=GV}\n}\n";
static void reset(void) {
    season_lookup_set("","","");
    generation=1; rreads=greads=rfail=gfail=bump_r=bump_g=0; rtext=RA; gtext=GA;
}
static void equal(const char *a,const char *b) { assert(a && !strcmp(a,b)); }
int main(void) {
#ifdef FAILED_RETRY_BASELINE
    reset(); gfail=1; season_lookup_set("rfm1","gdb1","Alpha");
    assert(greads==1 && !season_gdb_key("GOnly"));
    gfail=0; generation++; season_lookup_set("rfm1","gdb1","Alpha");
    assert(greads==1 && !season_gdb_key("GOnly"));
    puts("baseline: failed GDB remains cached after generation changes");
#else
    const char *rptr,*gptr; int rsection,gsection;
    reset(); gfail=1; season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==1 && greads==1 && !season_gdb_key("GOnly"));
    rptr=season_key("ROnly"); equal(rptr,"RA"); rsection=season_section("RSection");
    assert(rsection>=0); equal(season_child_value(rsection,0),"RV"); equal(season_key("Shared"),"R");
    for(int i=0;i<1000;i++) season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==1 && greads==1);
    generation=2; season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==1 && greads==2 && season_key("ROnly")==rptr);
    equal(season_child_value(rsection,0),"RV");
    season_lookup_set("rfm1","gdb1","Alpha"); assert(rreads==1 && greads==2);
    gfail=0; generation=3; season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==1 && greads==3 && season_key("ROnly")==rptr);
    equal(season_gdb_key("GOnly"),"GA"); equal(season_key("Shared"),"G");
    equal(season_child_value(rsection,0),"RV");
    rtext="Season=Alpha{\nROnly=changed\n}\n"; gtext="Event{\nGOnly=changed\n}\n";
    generation=4; season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==1 && greads==3 && season_key("ROnly")==rptr);
    equal(season_gdb_key("GOnly"),"GA"); /* successful trees are not refreshed */
    season_lookup_set("rfm1","gdb1","Beta");
    equal(season_key("ROnly"),"RBeta"); assert(rreads==1 && greads==3);
    season_lookup_set("rfm2","gdb1","Alpha");
    assert(rreads==2 && greads==3); equal(season_key("ROnly"),"changed");
    equal(season_gdb_key("GOnly"),"GA");

    reset(); rfail=1; season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==1 && greads==1 && !season_key("ROnly"));
    gptr=season_gdb_key("GOnly"); equal(gptr,"GA"); gsection=season_gdb_section("GSection");
    assert(gsection>=0); equal(season_child_value(gsection,0),"GV");
    generation=2; season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==2 && greads==1 && season_gdb_key("GOnly")==gptr);
    equal(season_child_value(gsection,0),"GV");
    rfail=0; generation=3; season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==3 && greads==1 && season_gdb_key("GOnly")==gptr);
    equal(season_key("ROnly"),"RA"); equal(season_key("Shared"),"G");
    equal(season_child_value(gsection,0),"GV");

    reset(); rfail=gfail=1; bump_r=1;
    season_lookup_set("rfm1","gdb1","Alpha");
    assert(generation==2 && rreads==1 && greads==1);
    bump_r=0; season_lookup_set("rfm1","gdb1","Alpha");
    /* rFm failed at generation 1, but the later GDB attempt failed at 2. */
    assert(rreads==2 && greads==1);
    season_lookup_set("rfm1","gdb1","Alpha"); assert(rreads==2 && greads==1);
    generation=3; season_lookup_set("rfm1","gdb1","Alpha"); assert(rreads==3 && greads==2);

    reset(); gfail=1; bump_g=1;
    season_lookup_set("rfm1","gdb1","Alpha");
    assert(generation==2 && rreads==1 && greads==1);
    bump_g=0; season_lookup_set("rfm1","gdb1","Alpha");
    assert(rreads==1 && greads==2); /* changed during failed GDB read */

    reset(); season_lookup_set("","",""); generation=100;
    season_lookup_set("","","Alpha"); assert(!rreads && !greads);
    rtext="// nonempty comment-only source\n";
    season_lookup_set("rfm1","",""); assert(rreads==1 && g_rfm.count==0 && !g_rfm.read_failed);
    generation=101; season_lookup_set("rfm1","","");
    assert(rreads==1 && !greads && g_rfm.count==0 && !g_rfm.read_failed);
    season_lookup_set("","","");
    puts("PASS independent failed-tree generation retry, ownership, path/season and per-read sampling controls");
#endif
    return 0;
}
