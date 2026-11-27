#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*fn)(u32);
} Obj;

typedef struct {
    u8 pad[0x40];
    u8 f40_0 : 1;
} Obj2;

extern struct { u8 pad[5]; u8 n5; } gEfxScenePlaybackGateAndAuxAlphaStorage;
extern struct { u32 p0; Obj2 *p4; } gEfxAuxSharedPlaybackHeadAndResource;
extern void EfxAux_FreePlaybackBuffers(Obj2 *);

void EfxAux_RunSharedPlaybackBufferSuspensionTask(Obj *o)
{
    gEfxScenePlaybackGateAndAuxAlphaStorage.n5 = 0x10;
    goto c;
b:
    o->fn(1);
c:
    gEfxScenePlaybackGateAndAuxAlphaStorage.n5--;
    if (gEfxScenePlaybackGateAndAuxAlphaStorage.n5 != 0) goto b;
    EfxAux_FreePlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.p4);
    gEfxAuxSharedPlaybackHeadAndResource.p4->f40_0 = 1;
    gEfxScenePlaybackGateAndAuxAlphaStorage.n5 = 0x10;
}
