#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*fn)(u32);
} Obj;

typedef struct {
    u8 pad[0x40];
    u8 playbackBuffersSuspended : 1;
} EfxAuxPlaybackBufferGateView;

extern struct { u8 pad[4]; u8 n4; } gEfxScenePlaybackGateAndAuxAlphaStorage;
extern struct { u32 p0; u32 p4; u32 p8; EfxAuxPlaybackBufferGateView *pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern void EfxAux_FreePlaybackBuffers(EfxAuxPlaybackBufferGateView *);

void EfxAux_RunPlaybackBufferSuspensionTask(Obj *task)
{
    gEfxScenePlaybackGateAndAuxAlphaStorage.n4 = 0x10;
    goto c;
b:
    task->fn(1);
c:
    gEfxScenePlaybackGateAndAuxAlphaStorage.n4--;
    if (gEfxScenePlaybackGateAndAuxAlphaStorage.n4 != 0) goto b;
    EfxAux_FreePlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.pc);
    gEfxAuxSharedPlaybackHeadAndResource.pc->playbackBuffersSuspended = 1;
    gEfxScenePlaybackGateAndAuxAlphaStorage.n4 = 0x10;
}
