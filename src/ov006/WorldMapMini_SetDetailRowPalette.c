#include "types.h"

#pragma opt_strength_reduction off
void WorldMapMini_SetDetailRowPalette(u16 *p, s32 row, u32 pal)
{
    s32 c;
    s32 r = 0;
    p += row * 0x80 + 0xc1;
    goto ocond;
obody:
    c = 0;
    goto icond;
ibody:
    p[c] &= 0xfff;
    p[c] |= pal << 12;
    c++;
icond:
    if (c < 0x1f) goto ibody;
    p += 0x20;
    r++;
ocond:
    if (r < 4) goto obody;
}
#pragma opt_strength_reduction reset
