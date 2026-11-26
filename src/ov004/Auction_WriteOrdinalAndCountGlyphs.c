#include "types.h"
extern u8 *gAuction;
extern void Auction_WriteDoubleHeightTileGlyph(u16 *map, s32 x, s32 y, u16 val, u16 base);
void Auction_WriteOrdinalAndCountGlyphs(s32 a, s32 b) {
    u16 *m = *(u16 **)(gAuction + 0x60);
    Auction_WriteDoubleHeightTileGlyph(m, 8, 1, a + 1, 0x290);
    Auction_WriteDoubleHeightTileGlyph(m, 0xa, 1, b, 0x290);
}
