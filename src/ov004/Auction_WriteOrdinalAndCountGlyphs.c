#include "auction_state.h"
extern AuctionControl gAuction;
extern void Auction_WriteDoubleHeightTileGlyph(u16 *map, s32 x, s32 y, u16 val, u16 base);
void Auction_WriteOrdinalAndCountGlyphs(s32 ordinalIndex, s32 glyphOffset) {
    u16 *tilemap = gAuction.mainGraphics->bg0Tilemap.tilemapData;
    Auction_WriteDoubleHeightTileGlyph(tilemap, 8, 1, ordinalIndex + 1, 0x290);
    Auction_WriteDoubleHeightTileGlyph(tilemap, 0xa, 1, glyphOffset, 0x290);
}
