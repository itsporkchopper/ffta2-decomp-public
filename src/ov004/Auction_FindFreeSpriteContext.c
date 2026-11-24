#include "types.h"
#pragma opt_strength_reduction off
u8 *Auction_FindFreeSpriteContext(u8 *spriteSystem) {
    u32 contextIndex = 0;
    goto cond;
body:
    if (*(u32 *)(spriteSystem + 0xa000 + contextIndex * 0x9c) == 0) return spriteSystem + 0x9ff8 + contextIndex * 0x9c;
    contextIndex++;
cond:
    if (contextIndex < 8) goto body;
    return 0;
}
