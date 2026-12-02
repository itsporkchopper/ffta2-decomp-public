#include "types.h"
#pragma opt_common_subs off

void AuctionSub_Write2x2TilePattern(u16 *tilemap, s32 tileX, s32 tileY, s32 patternIndex, s32 paletteBank)
{
    s32 entryIndex = tileX + tileY * 32; s32 baseTileIndex = patternIndex * 4 + 0x300; u16 *entries;
    entries = (u16 *)((u8 *)tilemap + entryIndex * 2);
    *entries = baseTileIndex | (paletteBank << 12);
    entries[1] = (baseTileIndex + 1) | (paletteBank << 12); entries[32] = (baseTileIndex + 2) | (paletteBank << 12); entries[33] = (baseTileIndex + 3) | (paletteBank << 12);
}

#pragma opt_common_subs reset
