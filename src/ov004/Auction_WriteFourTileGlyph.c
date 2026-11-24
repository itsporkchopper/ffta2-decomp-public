#include "types.h"
void Auction_WriteFourTileGlyph(u16 *base, s32 x, s32 y, s32 tile, s32 pal)
{
    u16 *p; s32 idx, t, pl;
    idx = x + y * 32;
    t = tile * 4 + 0x300;
    pl = pal << 12;
    p = base + idx;
    p[0] = t | pl;
    p[1] = (t + 1) | pl;
    p[0x20] = (t + 2) | pl;
    p[0x21] = (t + 3) | pl;
}
