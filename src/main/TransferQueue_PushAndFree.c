#include "graphics_transfer_queue.h"

s32 TransferQueue_PushAndFree(u32 transferKind, u32 destination, u32 sourceBuffer, u32 byteCount)
{
    if (gGraphicsTransferState.state == 0) return 0;
    return GraphicsTransferQueue_Submit(&gGraphicsTransferState.state->normalRing, transferKind, destination, sourceBuffer, byteCount, 1);
}
