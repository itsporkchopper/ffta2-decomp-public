#include "graphics_transfer_queue.h"

#pragma opt_loop_invariants off
BOOL GraphicsTransferQueue_IsWithinByteBudget(u32 additionalByteCount)
{
    GraphicsTransferState *graphicsTransferState = gGraphicsTransferState.state;
    s32 i;
    u32 pendingByteCount;
    s32 entryIndex;
    pendingByteCount = 0;
    if (graphicsTransferState == 0) return 1;
    i = pendingByteCount;
    entryIndex = graphicsTransferState->priorityRing.readIndex;
    goto cond;
body:
    pendingByteCount += graphicsTransferState->priorityRing.entries[entryIndex].byteCount;
    entryIndex = (u8)((entryIndex + 1) % graphicsTransferState->priorityRing.capacity);
    i++;
cond:
    if (i < graphicsTransferState->priorityRing.entryCount) goto body;
    return pendingByteCount + additionalByteCount <= 0xbc98;
}
