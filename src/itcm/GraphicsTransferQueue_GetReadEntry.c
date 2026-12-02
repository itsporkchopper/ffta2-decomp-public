#include "graphics_transfer_queue.h"

GraphicsTransferEntry *GraphicsTransferQueue_GetReadEntry(GraphicsTransferRing *ring)
{
    return &ring->entries[ring->readIndex];
}
