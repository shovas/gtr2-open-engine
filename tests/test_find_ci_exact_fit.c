/* Actual find_ci body, with cache and physical listing seams. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
typedef struct { char name[32]; } PlatDirEntry;
typedef struct { int count; const char *names; int offs[1]; } FsDir;
static const FsDir listing={1,"Foo",{0}}, missing={-1,"",{0}};
static int cached, emitted, opens, closes, fail_open, fail_read, bad_cache;
static int fs_cached(void){return cached;}
static const FsDir *fs_dir(const char *dir){(void)dir;return bad_cache?&missing:&listing;}
static int fs_entry(const FsDir *d,const char *name,int flags){(void)d;(void)flags;return strcasecmp(name,"Foo")? -1 : 0;}
static int plat_dir_open(const char *dir){(void)dir;opens++;emitted=0;return fail_open?-1:5;}
static int plat_dir_read(int fd,PlatDirEntry *e){assert(fd==5);if(fail_read)return -1;if(emitted++)return 0;strcpy(e->name,"Foo");return 1;}
static int plat_dir_close(int fd){assert(fd==5);closes++;return 0;}
static int name_fs_cmp(const char *a,const char *b){return strcasecmp(a,b);}
#include "find_ci_body.inc"
static void reset(void){emitted=opens=closes=fail_open=fail_read=bad_cache=0;}
int main(void){char out[16];int mode;
 for(mode=0;mode<=1;mode++){
  const char *only=getenv("FIND_CI_MODE");if(only && mode!=atoi(only))continue;
  cached=mode;reset();memset(out,'!',sizeof(out));out[7]=0;
  assert(find_ci("ab","foo",out,7));assert(!strcmp(out,"ab/Foo"));assert(opens==!mode&&closes==!mode);
  reset();memset(out,'!',sizeof(out));assert(!find_ci("ab","foo",out,6));assert(out[0]=='!'&&opens==!mode&&closes==!mode);
  reset();assert(find_ci("ab","FOO",out,sizeof(out))&&!strcmp(out,"ab/Foo"));assert(opens==!mode&&closes==!mode);
  reset();assert(!find_ci("ab","missing",out,sizeof(out)));assert(opens==!mode&&closes==!mode);
  reset();assert(!find_ci("ab","",out,sizeof(out)));assert(opens==!mode&&closes==!mode);
  reset();if(mode){bad_cache=1;assert(!find_ci("ab","foo",out,sizeof(out))&&!opens&&!closes);}else{fail_open=1;assert(!find_ci("ab","foo",out,sizeof(out))&&opens==1&&!closes);reset();fail_read=1;assert(!find_ci("ab","foo",out,sizeof(out))&&opens==1&&closes==1);}
 }
 puts("PASS find_ci exact fit");return 0;
}
