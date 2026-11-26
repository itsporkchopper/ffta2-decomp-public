#include "types.h"
typedef struct {
    u8 pad[0x1010];
    u32 deferredFreeValues[0x80];
    u16 deferredFreeCount;
} GraphicsTransferDeferredFreeView;
extern GraphicsTransferDeferredFreeView *gGraphicsTransferState;
extern void Mem_FreeAny(u32 a);
void GraphicsTransferQueue_FreeDeferredSources(void)
{
    s32 freeIndex;
    GraphicsTransferDeferredFreeView *transferState;
    if (gGraphicsTransferState == 0) {
        return;
    }
    freeIndex = 0;
    goto cond;
body:
    Mem_FreeAny(transferState->deferredFreeValues[freeIndex]);
    freeIndex++;
cond:
    transferState = gGraphicsTransferState;
    if (freeIndex < transferState->deferredFreeCount) goto body;
    transferState->deferredFreeCount = 0;
}
