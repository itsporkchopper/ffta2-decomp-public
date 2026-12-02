#include "types.h"

typedef struct {
    u8 pad[0x40];
    u8 playbackBuffersSuspended : 1;
} EfxAuxPlaybackBufferGateView;

extern struct { u32 p0; u32 p4; u32 p8; EfxAuxPlaybackBufferGateView *pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern void EfxAux_RunPlaybackBufferSuspensionTask(void *);
extern void Task_Create(u32, void (*)(void *), u32, u32);
extern void EfxAux_AllocPlaybackBuffers(EfxAuxPlaybackBufferGateView *);

void EfxAux_SetPlaybackBuffersSuspended(s32 suspend)
{
    if (gEfxAuxSharedPlaybackHeadAndResource.pc == 0) return;
    if (suspend != 0) {
        Task_Create(5, EfxAux_RunPlaybackBufferSuspensionTask, 0x400, 0xad);
        return;
    }
    gEfxAuxSharedPlaybackHeadAndResource.pc->playbackBuffersSuspended = 0;
    if (gEfxAuxSharedPlaybackHeadAndResource.p8 == 0) return;
    EfxAux_AllocPlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.pc);
}
