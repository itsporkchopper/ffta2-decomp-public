#include "graphics_transfer_queue.h"

BOOL GraphicsTransferQueue_HasNoPendingTransfersOrFrees(void)
{
    GraphicsTransferState *transferState = gGraphicsTransferState.state;
    if (transferState == 0) return 1;
    if (transferState->normalRing.entryCount == 0 && transferState->priorityRing.entryCount == 0 && transferState->deferredFreeCount == 0) return 1;
    return 0;
}
