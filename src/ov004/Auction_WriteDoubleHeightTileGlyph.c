#include "types.h"
void Auction_WriteDoubleHeightTileGlyph(u16 *tilemap, s32 x, s32 y, s32 glyphOffset, u16 baseGlyph) {
    s32 tileOffset = x + y * 32;
    u16 *tileCells = tilemap + tileOffset;
    tileCells[0] = (baseGlyph + glyphOffset) | 0x5000;
    tileCells[32] = (baseGlyph + 0x20 + glyphOffset) | 0x5000;
}