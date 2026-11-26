#include "types.h"
#pragma opt_common_subs off

void WorldMapMini_Write2x2TilePattern(u16 *map, s32 x, s32 y, s32 n, u32 pal)
{
    s32 b;
    u16 *p;
    b = n * 4 + 0x300;
    p = map + (x + y * 0x20);
    map[x + y * 0x20] = b | (pal << 12);
    p[1] = (b + 1) | (pal << 12);
    p[0x20] = (b + 2) | (pal << 12);
    p[0x21] = (b + 3) | (pal << 12);
}
