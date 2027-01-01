/* SPDX-License-Identifier: MPL-2.0 */
/* Host-only adapter: parse byte frames using the extracted production reader. */
#include "common.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "types.inc"
static unsigned char *frame;
static size_t frame_size;
int read_file(const char *path,uint8_t **out,size_t *size){
    (void)path;
    if (!frame_size || frame_size > 80u * 1024u * 1024u) return 0;
    *out=malloc(frame_size+1);if(!*out)return 0;
    memcpy(*out,frame,frame_size);(*out)[frame_size]=0;*size=frame_size;return 1;
}
#include "bodies.inc"
static void one(int cap){
    static Kv kv[768];KvParseObservation o;const Kv *h,*u,*p;
    int n=read_kv_observed("frame",kv,cap,&o);
    h=n>0?kv_find(kv,n,0,"HDVehicle"):NULL;
    u=n>0?kv_find(kv,n,0,"Upgrades"):NULL;
    p=n>0?kv_find(kv,n,0,"HeadPhysics"):NULL;
    printf("%d %d %d %d %d %d %d %d %d %d %d %d %d ",n,o.line_clipped,o.upgrades_value_clipped,o.headphysics_value_clipped,o.hdvehicle_value_clipped,o.unconsumed_tail,o.embedded_nul,h!=NULL,h&&h->str[0]!=0,u!=NULL,u&&u->str[0]!=0,p!=NULL,p&&p->str[0]!=0);
}
int main(void){
    unsigned char b[4];
    while(fread(b,1,4,stdin)==4){
        frame_size=(size_t)b[0]|(size_t)b[1]<<8|(size_t)b[2]<<16|(size_t)b[3]<<24;
        frame=malloc(frame_size?frame_size:1);if(!frame)return 2;
        if(fread(frame,1,frame_size,stdin)!=frame_size){free(frame);return 3;}
        one(768);one(256);putchar('\n');free(frame);
    }
    return ferror(stdin)?4:0;
}
