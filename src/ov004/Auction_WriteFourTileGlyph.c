#include "types.h"
void Auction_WriteFourTileGlyph(u16 *tilemap, s32 x, s32 y, s32 tile, s32 paletteIndex)
{
    u16 *tileCells; s32 tileOffset, firstTile, paletteBits;
    tileOffset = x + y * 32;
    firstTile = tile * 4 + 0x300;
    paletteBits = paletteIndex << 12;
    tileCells = tilemap + tileOffset;
    tileCells[0] = firstTile | paletteBits;
    tileCells[1] = (firstTile + 1) | paletteBits;
    tileCells[0x20] = (firstTile + 2) | paletteBits;
    tileCells[0x21] = (firstTile + 3) | paletteBits;
}
