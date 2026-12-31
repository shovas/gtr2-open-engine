/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define LOCAL_CAMS 36
#define TRACK_CAMS 128
#define CAM_PATH 20
typedef struct { int unused; } RvMirror;
#include "camera_types.inc"
static TrackCam g_tcam[TRACK_CAMS];
static int g_tcam_count;
#include "camera_bodies.inc"
static int eq(float a,float b){return fabsf(a-b)<0.00001f;}
static void check(int mixed) {
 VehCams vc;LocalCam *lc;TrackCam *tc;
 memset(&vc,0,sizeof(vc));memset(g_tcam,0,sizeof(g_tcam));g_tcam_count=0;g_parse_vc=&vc;
 parse_cams(mixed ?
  "localcam=COCKPIT\n{\nfOv=(75,65)\nclipplanes=(1,600)\npositionoffset=(1,2,3)\npitchlimits=(-3,4)\n}\n"
  "trackingcam=TV\n{\nposition=(4,5,6)\nFOV=(80,50)\nClIpPlAnEs=(2,900)\nlistenerpos=(7,8,9)\nlistenervol=0.5\ncontrolpoint=(1,2,3)\n}\n" :
  "LocalCam=COCKPIT\n{\nFov=(75,65)\nClipPlanes=(1,600)\nPositionOffset=(1,2,3)\nPitchLimits=(-3,4)\n}\n"
  "TrackingCam=TV\n{\nPosition=(4,5,6)\nFov=(80,50)\nClipPlanes=(2,900)\nListenerPos=(7,8,9)\nListenerVol=0.5\nControlPoint=(1,2,3)\n}\n");
 assert(vc.count==1&&g_tcam_count==1);lc=&vc.cam[0];tc=&g_tcam[0];
 assert(eq(lc->fov[0],75)&&eq(lc->fov[1],65)&&eq(lc->clip[0],1)&&eq(lc->clip[1],600));
 assert(eq(lc->pos[0],1)&&eq(lc->pos[2],3)&&lc->have_pitch_limits&&eq(lc->pitch_limits[0],-3));
 assert(tc->tracking&&eq(tc->pos[0],4)&&eq(tc->pos[2],6)&&eq(tc->fov[1],50)&&eq(tc->clip[1],900));
 assert(tc->lpos_set&&eq(tc->lpos[1],8)&&eq(tc->lvol,.5f)&&tc->path_count==1&&eq(tc->path[0][2],3));
 parse_cockpit(mixed ? "eyepoint=(1,2,3)\ncAmErAtArGeT=(4,5,6)\ntvoffset=(7,8,9)\nmirrorpos=(1,1,1)\ncockpitvibrationmag=2\n" :
 "Eyepoint=(1,2,3)\nCameraTarget=(4,5,6)\nTVOffset=(7,8,9)\nMirrorPos=(1,1,1)\nCockpitVibrationMag=2\n");
 assert(vc.has_eyepoint&&eq(vc.eyepoint[2],3)&&vc.has_target&&eq(vc.target[0],4));
 assert(eq(vc.tv_offset[1],8)&&vc.has_mirror&&eq(vc.mirror_pos[0],1)&&eq(vc.vib_mag,.0002f));
}
int main(void){VehCams vc;float out[2]={7,8};
 check(1);check(0);
 memset(&vc,0,sizeof(vc));g_parse_vc=&vc;g_tcam_count=0;
 parse_cams("LocalCam=OTHER\n{\nfov=bad\n}\nTrackingCam=BAD\n{\nposition=bad\n}\n");
 assert(vc.count==1&&eq(vc.cam[0].fov[0],62.5f)&&g_tcam_count==1&&eq(g_tcam[0].pos[0],0)&&eq(g_tcam[0].clip[1],1500));
 assert(floats_of("=(3,4)","",out,2)==2&&eq(out[0],3)&&eq(out[1],4));
 assert(floats_of("prefixfOv=(5,6)","Fov",out,2)==2&&eq(out[0],5)&&eq(out[1],6));
 assert(floats_of("Fov=(9,bad)","Fov",out,2)==1&&eq(out[0],9)&&eq(out[1],6));
 assert(floats_of("Other=(2,3)","Fov",out,2)==0&&eq(out[0],9)&&eq(out[1],6));
 puts("camera numeric key case: ok");return 0;}
