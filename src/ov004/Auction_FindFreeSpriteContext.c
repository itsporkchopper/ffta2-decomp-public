#include "types.h"
#pragma opt_strength_reduction off
u8 *Auction_FindFreeSpriteContext(u8 *a) {
    u32 i = 0;
    goto cond;
body:
    if (*(u32 *)(a + 0xa000 + i * 0x9c) == 0) return a + 0x9ff8 + i * 0x9c;
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}
