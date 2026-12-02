#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#include "graphics_transfer_queue.h"

static inline BOOL eq(u32 x, u32 y) { return x == y; }
BOOL GraphicsTransferQueue_ContainsTransfer(u32 sourceBuffer, u32 destination)
{
    s32 i;
    s32 entryIndex;
    GraphicsTransferRing *ring = (GraphicsTransferRing *)gGraphicsTransferState.state;
    if (ring == 0) return 1;
    if (sourceBuffer == 0) return 0;
    entryIndex = ring->readIndex;
    i = 0;
    goto c1;
b1:
    if (eq(ring->entries[entryIndex].sourceAddress, sourceBuffer) && destination == ring->entries[entryIndex].destination) return 1;
    entryIndex = (u8)((entryIndex + 1) % ring->capacity);
    i++;
c1:
    if (i < ring->entryCount) goto b1;
    ring = &((GraphicsTransferState *)ring)->priorityRing;
    entryIndex = ring->readIndex;
    i = 0;
    goto c2;
b2:
    if (eq(ring->entries[entryIndex].sourceAddress, sourceBuffer) && destination == ring->entries[entryIndex].destination) return 1;
    entryIndex = (u8)((entryIndex + 1) % ring->capacity);
    i++;
c2:
    if (i < ring->entryCount) goto b2;
    return 0;
}
