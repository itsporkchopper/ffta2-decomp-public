#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*fn)(u32);
} Obj;

typedef struct {
    u8 pad[0x40];
    u8 f40_0 : 1;
} Obj2;

extern struct { u8 pad[4]; u8 n4; } gEfxScenePlaybackGateAndAuxAlphaStorage;
extern struct { u32 p0; u32 p4; u32 p8; Obj2 *pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern void EfxAux_FreePlaybackBuffers(Obj2 *);

void EfxAux_RunPlaybackBufferSuspensionTask(Obj *o)
{
    gEfxScenePlaybackGateAndAuxAlphaStorage.n4 = 0x10;
    goto c;
b:
    o->fn(1);
c:
    gEfxScenePlaybackGateAndAuxAlphaStorage.n4--;
    if (gEfxScenePlaybackGateAndAuxAlphaStorage.n4 != 0) goto b;
    EfxAux_FreePlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.pc);
    gEfxAuxSharedPlaybackHeadAndResource.pc->f40_0 = 1;
    gEfxScenePlaybackGateAndAuxAlphaStorage.n4 = 0x10;
}
