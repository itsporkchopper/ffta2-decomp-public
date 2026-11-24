#include "types.h"
void Auction_WriteDoubleHeightTileGlyph(u16 *map, s32 x, s32 y, s32 val, u16 base) {
    s32 idx = x + y * 32;
    u16 *p = map + idx;
    p[0] = (base + val) | 0x5000;
    p[32] = (base + 0x20 + val) | 0x5000;
}