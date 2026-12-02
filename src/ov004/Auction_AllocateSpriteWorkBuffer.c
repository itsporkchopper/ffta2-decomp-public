#include "types.h"
extern void Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
void Auction_AllocateSpriteWorkBuffer(s32 signedSizeBytes) {
    s32 sizeBytes, fromFront;
    sizeBytes = signedSizeBytes; fromFront = signedSizeBytes < 0 ? 0 : (sizeBytes = signedSizeBytes, 1); if (sizeBytes < 0) sizeBytes = -sizeBytes;
    Mem_AllocFromHeap(5, sizeBytes, 4, fromFront);
}
