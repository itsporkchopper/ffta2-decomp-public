#include "types.h"
void Auction_WriteTwoDigitTileNumber(u16 *map, s32 x, s32 y, s32 val, u16 base) {
    s32 idx = x + y * 32;
    u16 *p = map + idx;
    p[0] = (base + val / 10) | 0x5000;
    p[1] = (base + val % 10) | 0x5000;
    p[32] = (base + 0x20 + val / 10) | 0x5000;
    p[33] = (base + 0x20 + val % 10) | 0x5000;
}
