#include "types.h"
extern s32 Unit_GetFootprintTiles(u8 *buf, u32 a, u32 b, u32 c);
#pragma opt_strength_reduction off
s32 Unit_FootprintContainsTile(u32 unit, u32 originX, u8 originY, u8 tileX, u8 tileY)
{
    u8 footprintTiles[20];
    u8 *footprintYBytes;
    u8 *footprintXBytes;
    s32 tileCount = Unit_GetFootprintTiles(footprintTiles, unit, originX, originY);
    s32 i = 0;
    footprintYBytes = footprintTiles + 1;
    footprintXBytes = footprintTiles;
    goto cond;
body:
    if (tileX == footprintXBytes[i * 2] && tileY == footprintYBytes[i * 2]) return 1;
    i++;
cond:
    if (i < tileCount) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
