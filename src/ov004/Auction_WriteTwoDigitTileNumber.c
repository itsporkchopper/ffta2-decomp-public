#include "types.h"
void Auction_WriteTwoDigitTileNumber(u16 *tilemap, s32 x, s32 y, s32 value, u16 baseGlyph) {
    s32 tileOffset = x + y * 32;
    u16 *tileCells = tilemap + tileOffset;
    tileCells[0] = (baseGlyph + value / 10) | 0x5000;
    tileCells[1] = (baseGlyph + value % 10) | 0x5000;
    tileCells[32] = (baseGlyph + 0x20 + value / 10) | 0x5000;
    tileCells[33] = (baseGlyph + 0x20 + value % 10) | 0x5000;
}
