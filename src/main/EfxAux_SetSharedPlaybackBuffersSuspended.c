#include "types.h"

typedef struct {
    u8 pad[0x40];
    u8 f40_0 : 1;
} Obj2;

extern struct { u32 p0; Obj2 *p4; } gEfxAuxSharedPlaybackHeadAndResource;
extern void EfxAux_RunSharedPlaybackBufferSuspensionTask(void *);
extern void Task_Create(u32, void (*)(void *), u32, u32);
extern void EfxAux_AllocPlaybackBuffers(Obj2 *);

void EfxAux_SetSharedPlaybackBuffersSuspended(s32 flag)
{
    if (gEfxAuxSharedPlaybackHeadAndResource.p4 == 0) return;
    if (flag != 0) {
        Task_Create(5, EfxAux_RunSharedPlaybackBufferSuspensionTask, 0x400, 0xad);
        return;
    }
    gEfxAuxSharedPlaybackHeadAndResource.p4->f40_0 = 0;
    if (gEfxAuxSharedPlaybackHeadAndResource.p0 == 0) return;
    EfxAux_AllocPlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.p4);
}
