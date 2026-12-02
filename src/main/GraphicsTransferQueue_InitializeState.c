#include "graphics_transfer_queue.h"

GraphicsTransferControl gGraphicsTransferState;

extern s32 Mem_AllocSigned(s32 heapId, s32 signedSize);
extern void MI_CpuFill8(void *, u32, u32);
void GraphicsTransferQueue_InitializeState(void)
{
    gGraphicsTransferState.state = (GraphicsTransferState *)Mem_AllocSigned(3, sizeof(GraphicsTransferState));
    MI_CpuFill8(gGraphicsTransferState.state, 0, sizeof(GraphicsTransferState));
    gGraphicsTransferState.state->normalRing.capacity = 0x80;
    GraphicsTransferQueue_Reset(&gGraphicsTransferState.state->normalRing);
    gGraphicsTransferState.state->priorityRing.capacity = 0x80;
    GraphicsTransferQueue_Reset(&gGraphicsTransferState.state->priorityRing);
    gGraphicsTransferState.state->deferredFreeCount = 0;
}
