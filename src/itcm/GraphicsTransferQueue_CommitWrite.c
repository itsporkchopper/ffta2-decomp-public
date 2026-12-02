#include "graphics_transfer_queue.h"

u32 GraphicsTransferQueue_CommitWrite(GraphicsTransferRing *ring)
{
    if (GraphicsTransferQueue_IsFull(ring) != 0) {
        return 0;
    }
    ring->writeIndex = (ring->writeIndex + 1) % ring->capacity;
    ring->entryCount++;
    return 1;
}
