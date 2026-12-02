#include "types.h"

void AuctionSub_Write2x3TilePattern(u16 *tilemap, s32 tileX, s32 tileY, s32 kind)
{
    u32 baseTileIndex;
    u32 paletteBits;
    u16 *entries;
    switch (kind) {
    case 0:
        baseTileIndex = 0x229;
        paletteBits = 0x3000;
        break;
    case 1:
        baseTileIndex = 0x22c;
        paletteBits = 0x3000;
        break;
    default:
        baseTileIndex = 0;
        break;
    }
    entries = tilemap + (tileX + tileY * 32);
    if (baseTileIndex != 0) {
        entries[0] = baseTileIndex | paletteBits;
        entries[1] = (baseTileIndex + 1) | paletteBits;
        entries[2] = (baseTileIndex + 2) | paletteBits;
        entries[32] = (baseTileIndex + 0x20) | paletteBits;
        entries[33] = (baseTileIndex + 0x21) | paletteBits;
        entries[34] = (baseTileIndex + 0x22) | paletteBits;
    } else {
        entries[0] = 0;
        entries[1] = 0;
        entries[2] = 0;
        entries[32] = 0;
        entries[33] = 0;
        entries[34] = 0;
    }
}
