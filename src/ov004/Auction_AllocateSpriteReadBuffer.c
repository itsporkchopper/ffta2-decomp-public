#include "types.h"
extern void Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
void Auction_AllocateSpriteReadBuffer(s32 sizeBytes) {
    if (sizeBytes < 0) sizeBytes = -sizeBytes;
    Mem_AllocFromHeap(5, sizeBytes, 4, 0);
}
