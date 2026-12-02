#include "graphics_transfer_queue.h"

s32 TransferQueue_PushPriority(u32 transferKind, u32 destination, u32 sourceBuffer, u32 byteCount)
{
    GraphicsTransferState *graphicsTransferState = gGraphicsTransferState.state;
    if (graphicsTransferState == 0) return 0;
    return GraphicsTransferQueue_Submit(&graphicsTransferState->priorityRing, transferKind, destination, sourceBuffer, byteCount, 0);
}
