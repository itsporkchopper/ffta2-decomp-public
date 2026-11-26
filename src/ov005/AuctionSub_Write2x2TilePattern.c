#include "types.h"
#pragma opt_common_subs off

void AuctionSub_Write2x2TilePattern(u16 *buf, s32 a, s32 b, s32 n, s32 pal)
{
    s32 i = a + b * 32; s32 base = n * 4 + 0x300; u16 *p;
    p = (u16 *)((u8 *)buf + i * 2);
    *p = base | (pal << 12);
    p[1] = (base + 1) | (pal << 12); p[32] = (base + 2) | (pal << 12); p[33] = (base + 3) | (pal << 12);
}

#pragma opt_common_subs reset
