#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Unit_FootprintContainsTile(u32 unit, u32 originX, u32 originY, u32 tileX, u32 tileY);
#pragma opt_strength_reduction off
s32 Unit_FootprintIntersectsTileList(u8 *tilePairs, s32 n, u32 unit)
{
    s32 tilePairIndex;
    u32 originX = Unit_GetBattleSlotProperty(unit, 0x2e) & 0xff;
    u32 b = Unit_GetBattleSlotProperty(unit, 0x2f) & 0xff;
    tilePairIndex = 0;
    goto cond;
body:
    if (Unit_FootprintContainsTile(unit, originX, b, tilePairs[tilePairIndex * 2], tilePairs[tilePairIndex * 2 + 1]) != 0) return 1;
    tilePairIndex++;
cond:
    if (tilePairIndex < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
