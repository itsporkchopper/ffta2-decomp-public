#include "types.h"

void WorldMapMini_Write2x3TilePattern(u16 *map, s32 x, s32 y, s32 kind)
{
    u32 b, t;
    u16 *p;
    switch (kind) {
    case 0:
        b = 0x229;
        t = 0x3000;
        break;
    case 1:
        b = 0x22c;
        t = 0x3000;
        break;
    default:
        b = 0;
    }
    p = map + (x + y * 0x20);
    if (b != 0) {
        p[0] = b | t;
        p[1] = (b + 1) | t;
        p[2] = (b + 2) | t;
        p[0x20] = (b + 0x20) | t;
        p[0x21] = (b + 0x21) | t;
        p[0x22] = (b + 0x22) | t;
    } else {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[0x20] = 0;
        p[0x21] = 0;
        p[0x22] = 0;
    }
}
