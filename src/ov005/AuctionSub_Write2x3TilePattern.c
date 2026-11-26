#include "types.h"

void AuctionSub_Write2x3TilePattern(u16 *buf, s32 a, s32 b, s32 kind)
{
    u32 base;
    u32 pal;
    u16 *p;
    switch (kind) {
    case 0:
        base = 0x229;
        pal = 0x3000;
        break;
    case 1:
        base = 0x22c;
        pal = 0x3000;
        break;
    default:
        base = 0;
        break;
    }
    p = buf + (a + b * 32);
    if (base != 0) {
        p[0] = base | pal;
        p[1] = (base + 1) | pal;
        p[2] = (base + 2) | pal;
        p[32] = (base + 0x20) | pal;
        p[33] = (base + 0x21) | pal;
        p[34] = (base + 0x22) | pal;
    } else {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[32] = 0;
        p[33] = 0;
        p[34] = 0;
    }
}
