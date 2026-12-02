#include "types.h"
extern s32 Unit_GetFootprintTiles(u8 *buf, u32 unit, u32 anchorTileX, u32 anchorTileY);
#pragma opt_strength_reduction off
s32 Unit_FootprintContainsTile(u32 unit, u32 originX, u8 originY, u8 tileX, u8 tileY)
{
    u8 footprintTiles[20];
    u8 *footprintYBytes;
    u8 *footprintXBytes;
    s32 tileCount = Unit_GetFootprintTiles(footprintTiles, unit, originX, originY);
    s32 footprintTileIndex = 0;
    footprintYBytes = footprintTiles + 1;
    footprintXBytes = footprintTiles;
    goto cond;
body:
    if (tileX == footprintXBytes[footprintTileIndex * 2] && tileY == footprintYBytes[footprintTileIndex * 2]) return 1;
    footprintTileIndex++;
cond:
    if (footprintTileIndex < tileCount) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
