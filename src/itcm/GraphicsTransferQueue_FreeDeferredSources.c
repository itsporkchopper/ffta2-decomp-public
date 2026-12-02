#include "graphics_transfer_queue.h"

extern void Mem_FreeAny(u32 ptr);
void GraphicsTransferQueue_FreeDeferredSources(void)
{
    s32 freeIndex;
    GraphicsTransferState *transferState;
    if (gGraphicsTransferState.state == 0) {
        return;
    }
    freeIndex = 0;
    goto cond;
body:
    Mem_FreeAny(transferState->deferredFreeAddresses[freeIndex]);
    freeIndex++;
cond:
    transferState = gGraphicsTransferState.state;
    if (freeIndex < transferState->deferredFreeCount) goto body;
    transferState->deferredFreeCount = 0;
}
