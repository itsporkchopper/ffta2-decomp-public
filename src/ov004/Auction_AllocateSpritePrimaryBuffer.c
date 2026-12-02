#include "types.h"
extern void *Mem_AllocFromHeap(u32 heapId, s32 byteCount, u32 unusedParameter, s32 fromFront);
u8 *Auction_AllocateSpritePrimaryBuffer(s32 sizeBytes) {
    if (sizeBytes < 0) sizeBytes = -sizeBytes;
    return Mem_AllocFromHeap(6, sizeBytes, 4, 0);
}
