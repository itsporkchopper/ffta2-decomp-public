#include "types.h"
extern void Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
void Auction_AllocateSpriteReadBuffer(s32 sizeBytes) {
    if (sizeBytes < 0) sizeBytes = -sizeBytes;
    Mem_AllocFromHeap(5, sizeBytes, 4, 0);
}
