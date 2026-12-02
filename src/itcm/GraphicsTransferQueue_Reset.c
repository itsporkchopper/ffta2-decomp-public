#include "graphics_transfer_queue.h"

void GraphicsTransferQueue_Reset(GraphicsTransferRing *ring)
{
    ring->writeIndex = 0;
    ring->readIndex = 0;
    ring->entryCount = 0;
    ring->pendingByteCount = 0;
}
