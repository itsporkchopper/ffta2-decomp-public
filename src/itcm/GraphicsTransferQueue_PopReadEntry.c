#include "graphics_transfer_queue.h"

u32 GraphicsTransferQueue_PopReadEntry(GraphicsTransferRing *ring)
{
    if (ring->entryCount == 0) {
        return 0;
    }
    ring->readIndex = (ring->readIndex + 1) % ring->capacity;
    ring->entryCount--;
    return 1;
}
