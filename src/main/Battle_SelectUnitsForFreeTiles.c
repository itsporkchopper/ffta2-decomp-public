#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
extern s32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern u32 Map_GetMaskedTileFlags(u32 tileX, u32 tileY);
extern u32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern void MATH_QSort(u32 *list, s32 elementCount, s32 elementSize, void *cmp, s32 workBuffer);
extern s32 Unit_IsTileTraversable(u32 unit, s32 tileX, s32 tileY);
extern void MI_CpuCopy8(void *src, void *dst, s32 byteCount);
extern s32 Battle_CompareUnitsByMovementModeThreeThenFour(u32 *left, u32 *right);
extern s32 Battle_CompareUnitsByMovementModeTwoThenThreeThenFour(u32 *left, u32 *right);
extern s32 Battle_CompareUnitsForDefaultFreeTilePlacement(u32 *left, u32 *right);
s32 Battle_SelectUnitsForFreeTiles(u32 *placementUnits, s32 placementUnitCount, u8 *targetTiles, s32 targetTileCount)
{
    u32 selectedUnits[12];
    u8 *targetTile;
    s32 i;
    s32 j;
    u32 unit;
    s32 selectedUnitCount;
    u32 tileFlags;
    if (targetTileCount == 0) return 0;
    if (placementUnitCount == 0) return 0;
    selectedUnitCount = 0;
    i = 0;
    goto cond;
body:
    targetTile = targetTiles + i * 2;
    if (Unit_FindAtTile(targetTile[0], targetTile[1]) != 0) goto next;
    tileFlags = Map_GetMaskedTileFlags(targetTile[0], targetTile[1]);
    if (tileFlags & 0x200) {
        j = 0;
        goto c2;
b2:
        unit = placementUnits[j];
        if (unit != 0) {
            if (((u8 *)Unit_GetBattleSlotProperty(unit, 0x45))[1] == 4) {
                selectedUnits[selectedUnitCount++] = unit;
                placementUnits[j] = 0;
                goto next;
            }
        }
        j++;
c2:
        if (j < placementUnitCount) goto b2;
        i = i;
        goto next;
    }
    if (tileFlags & 0x10) {
        MATH_QSort(placementUnits, placementUnitCount, 4, Battle_CompareUnitsByMovementModeThreeThenFour, 0);
        unit = placementUnits[0];
        if (unit == 0) goto end;
        if (Unit_IsTileTraversable(unit, (s8)targetTile[0], (s8)targetTile[1]) == 0) goto next;
        selectedUnits[selectedUnitCount++] = unit;
        placementUnits[0] = 0;
    } else if (tileFlags & 0x2) {
        MATH_QSort(placementUnits, placementUnitCount, 4, Battle_CompareUnitsByMovementModeTwoThenThreeThenFour, 0);
        unit = placementUnits[0];
        if (unit == 0) goto end;
        if (Unit_IsTileTraversable(unit, (s8)targetTile[0], (s8)targetTile[1]) == 0) goto next;
        selectedUnits[selectedUnitCount++] = unit;
        placementUnits[0] = 0;
    } else {
        MATH_QSort(placementUnits, placementUnitCount, 4, Battle_CompareUnitsForDefaultFreeTilePlacement, 0);
        unit = placementUnits[0];
        if (unit == 0) goto end;
        if (Unit_IsTileTraversable(unit, (s8)targetTile[0], (s8)targetTile[1]) == 0) goto next;
        selectedUnits[selectedUnitCount++] = unit;
        placementUnits[0] = 0;
    }
next:
    i++;
cond:
    if (i < targetTileCount) goto body;
end:
    if (selectedUnitCount != 0) MI_CpuCopy8(selectedUnits, placementUnits, selectedUnitCount * 4);
    return selectedUnitCount;
}
