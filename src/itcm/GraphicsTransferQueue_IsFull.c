#include "graphics_transfer_queue.h"

BOOL GraphicsTransferQueue_IsFull(GraphicsTransferRing *ring) {
    return ring->entryCount == ring->capacity;
}
