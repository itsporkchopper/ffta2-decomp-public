#include "types.h"
extern void Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
void Auction_AllocateSpritePrimaryBuffer(s32 sizeBytes) {
    if (sizeBytes < 0) sizeBytes = -sizeBytes;
    Mem_AllocFromHeap(6, sizeBytes, 4, 0);
}
