#include "types.h"
#include "unit.h"
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, u32 *out, s32 max);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
static inline BOOL bit(u32 unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}
#pragma opt_lifetimes off
#pragma opt_propagation off
BOOL Battle_GetFilteredUnitTileCentroid(s32 wantUnitFlagsBit0Set, u8 *centroidTileXOut, u8 *centroidTileYOut)
{
    u32 unitList[12];
    u8 mapDimensions[2];
    u32 unit;
    s32 unitCount;
    s32 i;
    s32 tileXSum;
    s32 tileYSum;
    s32 countedUnitCount;
    s32 meanTileY, meanTileX;
    unitCount = UnitList_CollectUnits(5, 0, unitList, 12);
    tileYSum = 0;
    countedUnitCount = i = tileXSum = tileYSum;
    goto cond;
body:
    unit = unitList[i];
    if (wantUnitFlagsBit0Set != 0) {
        if (!bit(unit)) goto next;
    } else {
        if (bit(unit)) goto next;
    }
    tileXSum += Unit_GetBattleSlotProperty(unit, 0x2e);
    tileYSum += Unit_GetBattleSlotProperty(unit, 0x2f);
    countedUnitCount++;
next:
    i++;
cond:
    if (i < unitCount) goto body;
    if (countedUnitCount == 0) {
        Map_GetTileDimensions(&mapDimensions[1], &mapDimensions[0]);
        *centroidTileXOut = mapDimensions[1] >> 1;
        *centroidTileYOut = mapDimensions[0] >> 1;
        return 1;
    }
    meanTileX = tileXSum / countedUnitCount;
    meanTileY = tileYSum / countedUnitCount;
    *centroidTileXOut = meanTileX;
    *centroidTileYOut = meanTileY;
    return 1;
}
