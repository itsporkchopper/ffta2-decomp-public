#include "types.h"
extern void Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
void Auction_AllocateSpriteReadBuffer(s32 x) {
    if (x < 0) x = -x;
    Mem_AllocFromHeap(5, x, 4, 0);
}
