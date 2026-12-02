#include "graphics_transfer_queue.h"

GraphicsTransferEntry *GraphicsTransferQueue_GetWriteEntry(GraphicsTransferRing *ring)
{
    return &ring->entries[ring->writeIndex];
}
