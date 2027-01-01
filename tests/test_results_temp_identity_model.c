/* SPDX-License-Identifier: MPL-2.0 */
#include "plat.h"
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* In-memory model only: A=1 is exclusive-created, B=2 is replacement, D=3
   is a prior destination. A handle remains bound to A across pathname swaps. */
enum { A=1, B=2, D=3 };
enum { NORMAL, SWAP_MOVE, SWAP_CLEANUP, COLLISION, FAILURE };
static int schedule, temp_id, dest_id, handle_id;
static int wrote_id, closed_id, moved_id, removed_id, open_count, close_count, move_count, remove_count;
static char tmp_path[340];
int plat_random(void *out,size_t n){memset(out,0,n);return 1;}
int plat_open(const char *path,int flags){
 assert(flags==(PLAT_O_WRITE|PLAT_O_CREATE|PLAT_O_EXCL));assert(!temp_id && !handle_id);
 assert(!strncmp(path,"result.xml.tmp.",15));strcpy(tmp_path,path);open_count++;temp_id=handle_id=A;return 42;
}
int plat_write(int fd,const void *data,size_t size){
 assert(fd==42 && handle_id==A && data && size==4);wrote_id=handle_id;
 return schedule==SWAP_CLEANUP||schedule==FAILURE ? (int)size-1 : (int)size;
}
int plat_close(int fd){
 assert(fd==42 && handle_id==A);close_count++;closed_id=handle_id;handle_id=0;
 if(schedule==SWAP_MOVE || schedule==SWAP_CLEANUP){assert(temp_id==A);temp_id=B;}
 return 0;
}
int plat_remove(const char *path){assert(!strcmp(path,tmp_path));remove_count++;removed_id=temp_id;temp_id=0;return 0;}
int plat_rename(const char *from,const char *to){
 assert(!strcmp(from,tmp_path)&&!strcmp(to,"result.xml"));move_count++;moved_id=temp_id;
 assert(moved_id);dest_id=moved_id;temp_id=0;return 0;
}
static int model_move_noreplace(const char *from,const char *to){
 assert(!strcmp(from,tmp_path)&&!strcmp(to,"result.xml"));move_count++;moved_id=temp_id;assert(moved_id);
 if(dest_id)return PLAT_MOVE_COLLISION;dest_id=moved_id;temp_id=0;return PLAT_MOVE_OK;
}
#include "writer.inc"
static void run(int candidate,int which){int ok;
 schedule=which;temp_id=handle_id=0;dest_id=which==COLLISION||which==FAILURE||which==SWAP_CLEANUP?D:0;
 wrote_id=closed_id=moved_id=removed_id=open_count=close_count=move_count=remove_count=0;tmp_path[0]=0;
 ok=candidate?candidate_write("result.xml","DATA",4):write_file("result.xml","DATA",4);
 assert(open_count==1&&close_count==1&&wrote_id==A&&closed_id==A&&handle_id==0);
 switch(which){
 case NORMAL:assert(ok==1&&move_count==1&&moved_id==A&&dest_id==A&&!remove_count);break;
 case SWAP_MOVE:assert(ok==1&&move_count==1&&moved_id==B&&dest_id==B&&!remove_count);break;
 case SWAP_CLEANUP:assert(ok==0&&!move_count&&remove_count==1&&removed_id==B&&dest_id==D);break;
 case COLLISION:
  assert(move_count==1&&moved_id==A);
  if(candidate)assert(ok==0&&dest_id==D&&remove_count==1&&removed_id==A);
  else assert(ok==1&&dest_id==A&&!remove_count);
  break;
 case FAILURE:assert(ok==0&&!move_count&&remove_count==1&&removed_id==A&&dest_id==D);break;
 default:abort();
 }
 printf("%s scenario=%d write=%d close=%d move=%d remove=%d target=%d temp=%d status=%d\n",candidate?"candidate":"production",which,wrote_id,closed_id,moved_id,removed_id,dest_id,temp_id,ok);
}
int main(void){int c,s;for(c=0;c<2;c++)for(s=0;s<5;s++)run(c,s);puts("results temp identity model: ok");return 0;}
