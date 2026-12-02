#include "dir_configured_position_groups.h"
#include "ability_data.h"
#include "item_data.h"

typedef struct {
    u8 x;
    u8 y;
    u8 pad[2];
    s32 shuffleKey;
} DirShuffleRecord;

typedef struct { u8 x, y; } DirPositionPair;

// linker-alias: gDirFirstPositionGroupPrimaryX gDirFirstPositionGroupFlagId 2 .rodata
// linker-alias: gDirFirstPositionGroupPrimaryY gDirFirstPositionGroupFlagId 3 .rodata
// linker-alias: gDirFirstPositionGroupFirstAlternateX gDirFirstPositionGroupFlagId 4 .rodata
// linker-alias: gDirConfiguredPositionGroupRecordTailStorage gDirFirstPositionGroupFlagId 5 .rodata
const DirConfiguredPositionGroup gDirFirstPositionGroupFlagId[7] = {
    { 0x0582, 4, 2, { { 3, 2 }, { 4, 3 }, { 5, 2 }, { 3, 3 }, { 5, 3 }, { 255, 255 } } },
    { 0x0583, 1, 3, { { 0, 3 }, { 1, 2 }, { 1, 4 }, { 2, 3 }, { 0, 4 }, { 2, 2 } } },
    { 0x0584, 0, 6, { { 0, 5 }, { 0, 7 }, { 1, 6 }, { 1, 7 }, { 255, 255 }, { 0, 0 } } },
    { 0x0585, 2, 5, { { 1, 5 }, { 2, 4 }, { 2, 6 }, { 3, 4 }, { 255, 255 }, { 0, 0 } } },
    { 0x0586, 7, 3, { { 6, 3 }, { 7, 2 }, { 8, 3 }, { 6, 2 }, { 8, 2 }, { 8, 4 } } },
    { 0x0587, 11, 1, { { 10, 1 }, { 11, 2 }, { 10, 2 }, { 12, 2 }, { 255, 255 }, { 255, 255 } } },
    { 0x0588, 10, 4, { { 9, 4 }, { 10, 3 }, { 11, 4 }, { 9, 3 }, { 11, 3 }, { 11, 5 } } },
};

extern const u8 gDirFirstPositionGroupPrimaryX[][16];
extern const u8 gDirFirstPositionGroupPrimaryY[][16];
extern const u8 gDirFirstPositionGroupFirstAlternateX[][16];
extern const u8 gDirConfiguredPositionGroupRecordTailStorage[][16];

extern s32 SaveData_GetFlag(u32 flagId);
extern void *__alloca(u32 n);
extern s32 Rand_NextU32(s32 a);
extern void Array_SortRecordsWithWorkspace(void *buf, void *base, s32 size, s32 n, void *cmp);
extern s32 abs(s32 x);
extern BOOL ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(s32 itemId);
extern BOOL Unit_TestFlag(s32 unit, s32 k);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 abilityId);
extern s32 Battle_CollectFilteredDiamondTiles(u8 *out, s32 ptr, s32 range, s32 heightDifferenceLimit, s32 centerTileX, s32 centerTileY, s32 includeFootprintTiles, s32 mapObjectPlacementTargeting);
extern s32 Battle_CollectCrossTiles(u8 *out, s32 ptr, s32 sourceTileX, s32 sourceTileY, s32 maximumRayStep, s32 maximumHeightDifference);
extern s32 Battle_CollectBidirectionalLineTiles(u8 *out, s32 ptr, s32 sourceTileX, s32 sourceTileY, s32 c, s32 d, s32 maximumRayStep, s32 maximumHeightDifference);
extern s32 Battle_CollectRayTilesWithinHeightDifference(u8 *out, s32 ptr, s32 originTileX, s32 originTileY, s32 tileStepX, s32 tileStepY, s32 maximumRayStep, s32 maximumHeightDifference, s32 referenceHeight, s32 footprintOriginTileX, s32 i);
extern s32 Battle_CollectFootprintAdjacentTiles(u8 *out, s32 ptr, s32 centerTileX, s32 centerTileY, s32 heightDifferenceLimit);
extern s32 Battle_CollectFilteredUnitPositions(u8 *out, s32 ptr, s32 sourceTileX, s32 sourceTileY, s32 flag);
extern s32 Battle_CollectAllDirectionalOffsetTiles(u8 *out, s32 ptr, s32 x, s32 y, s32 thr);
extern s32 Battle_CollectDirectionalOffsetTiles(u8 *out, s32 ptr, s32 originTileX, s32 originTileY, s32 directionTileX, s32 directionTileY, s32 heightDifferenceLimit);
extern s32 Battle_CollectCardinalHeightLimitedRayTiles(u8 *out, s32 ptr, s32 sourceTileX, s32 sourceTileY, s32 range, s32 d);
extern s32 Battle_CollectHeightLimitedRayTiles(u8 *out, s32 ptr, s32 sourceTileX, s32 sourceTileY, s32 c, s32 d, s32 range, s32 flag);
extern s32 Battle_CollectFourDirectionalWideRayTiles(u8 *out, s32 ptr, s32 x, s32 y, s32 maximumRayStep, s32 maximumHeightDifference);
extern void Map_GetTileDimensions(u8 *widthOut, u8 *heightOut);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void Dir_GetDelta(s32 direction, s8 *deltaXOut, s8 *deltaYOut);
extern s32 Battle_CollectThreeParallelRayTiles(u8 *out, s32 ptr, s32 x, s32 y, s32 directionTileX, s32 directionTileY, s32 maximumRayStep, s32 maximumHeightDifference, s32 mapWidthTiles, s32 mapHeightTiles);
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, s32 *unitsOut, s32 capacity);
extern s32 Unit_IsNeukhiaWisp(s32 a);
extern s32 EventScript_ResolvePlacementTemplateIndex(s32 templateSelector);
extern s32 Battle_ReadAndValidatePlacementTile(s32 headerFieldIndex, u8 *tileXOut, u8 *tileYOut);
extern s32 _s32_div_f(s32 a, s32 b);

u16 Dir_GetConfiguredPositionGroupFlagId(s32 groupIndex) {
    return gDirFirstPositionGroupFlagId[groupIndex].configuredPositionGroupFlagId;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_common_subs off
s32 Dir_FindConfiguredPositionGroup(u8 *position) {
    u32 k;
    u32 i = 0;
    u8 positionX;
    goto condi;
bodyi:
    positionX = position[0];
    if (positionX == gDirFirstPositionGroupPrimaryX[i][0] && position[1] == gDirFirstPositionGroupPrimaryY[i][0]) return i;
    k = 0;
    goto condk;
bodyk:
    if (gDirFirstPositionGroupFirstAlternateX[i][k * 2] == 0xff) goto nexti;
    if (positionX == gDirFirstPositionGroupFirstAlternateX[i][k * 2] && position[1] == gDirConfiguredPositionGroupRecordTailStorage[i][k * 2]) return i;
    k++;
condk:
    if (k < 6) goto bodyk;
nexti:
    i++;
condi:
    if (i < 7) goto bodyi;
    return -1;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

#pragma opt_propagation off
s32 Dir_ReadPositionAndTestFlag(u8 *positionOut, s32 groupIndex) {
    u8 x = ((const u8 *)gDirFirstPositionGroupPrimaryX)[(u32)groupIndex * 16u];
    u8 y = ((const u8 *)gDirFirstPositionGroupPrimaryY)[(u32)groupIndex * 16u];
    positionOut[0] = x;
    positionOut[1] = y;
    return SaveData_GetFlag(gDirFirstPositionGroupFlagId[(u32)groupIndex].configuredPositionGroupFlagId);
}
#pragma opt_propagation reset

s32 Dir_CompareShuffleKeys(DirShuffleRecord *left, DirShuffleRecord *right) {
    if (left->shuffleKey < right->shuffleKey) return -1;
    if (left->shuffleKey > right->shuffleKey) return 1;
    return 0;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Dir_ShufflePositions(u8 *positions, s32 positionCount) {
    u8 work[104];
    DirShuffleRecord *shuffleRecords;
    s32 i;
    shuffleRecords = (DirShuffleRecord *)__alloca(positionCount * 8);
    i = 0;
    goto c1;
b1:
    shuffleRecords[i].shuffleKey = Rand_NextU32(0);
    *(DirPositionPair *)&shuffleRecords[i] = ((DirPositionPair *)positions)[i];
    i++;
c1:
    if (i < positionCount) goto b1;
    Array_SortRecordsWithWorkspace(work, shuffleRecords, 8, positionCount, Dir_CompareShuffleKeys);
    i = 0;
    goto c2;
b2:
    *(DirPositionPair *)&((DirPositionPair *)positions)[i] = *(DirPositionPair *)&shuffleRecords[i];
    i++;
c2:
    if (i < positionCount) goto b2;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

s32 Dir_CompareManhattanDistances(s8 *left, s8 *right) {
    s32 leftDistance = abs(left[0]) + abs(left[1]);
    s32 rightDistance = abs(right[0]) + abs(right[1]);
    if (leftDistance < rightDistance) return -1;
    if (leftDistance > rightDistance) return 1;
    return 0;
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void Dir_SortPositionsByManhattanDistance(u8 *positions, s32 positionCount, u8 *referencePosition) {
    u8 buf[100];
    s32 i = 0;
    goto c1;
b1:
    positions[i * 2] = positions[i * 2] - referencePosition[0];
    ((u8 *)((u8 *)positions + i * 2))[1] = ((u8 *)((u8 *)positions + i * 2))[1] - referencePosition[1];
    i++;
c1:
    if (i < positionCount) goto b1;
    Array_SortRecordsWithWorkspace(buf, positions, 2, positionCount, Dir_CompareManhattanDistances);
    i = 0;
    goto c2;
b2:
    positions[i * 2] = referencePosition[0] + positions[i * 2];
    ((u8 *)((u8 *)positions + i * 2))[1] = referencePosition[1] + ((u8 *)((u8 *)positions + i * 2))[1];
    i++;
c2:
    if (i < positionCount) goto b2;
}
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
s32 Dir_AppendUniquePosition(u8 *list, s32 x, s32 y, s32 positionCount, s32 max) {
    s32 i = 0;
    if (positionCount > 0) {
        do {
            if (x == list[i * 2] && y == ((u8 *)((u8 *)list + i * 2))[1]) return positionCount;
            i++;
        } while (i < positionCount);
    }
    if (positionCount >= max) return max;
    list[positionCount * 2] = x;
    ((u8 *)((u8 *)list + positionCount * 2))[1] = y;
    return positionCount + 1;
}
#pragma opt_strength_reduction reset

BOOL Battle_ShouldDuplicateWeaponActionCommands(s32 unit, s32 abilityId, s32 itemId) {
    if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(itemId) == 0) return 0;
    if (abilityId == 0x31f) {
        if (Unit_TestFlag(unit, 0x32) != 0) return 1;
    }
    return 0;
}

BOOL Battle_HasWeaponAttackAreaExpansion(s32 unit, s32 abilityId, s32 itemId) {
    if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(itemId) == 0) return 0;
    if (abilityId == 0x31f) {
        if (Unit_TestFlag(unit, 0x33) != 0) return 1;
    }
    return 0;
}

BOOL Ability_UsesAdjacentDiamondTargeting(s32 abilityId) {
    AbilityDataRecord *abilityData = AbilityData_GetRecord(abilityId);
    if (abilityData->areaKind == ABILITY_AREA_00 && abilityData->flags.bits.flag01 == 0 && abilityData->rangeTiles == 1) return 1;
    return 0;
}

BOOL Ability_GetDiamondAreaRadiusAndCenterPolicy(s32 abilityId, s32 *radiusEstimateOut) {
    BOOL r = 1;
    AbilityDataRecord *abilityData = AbilityData_GetRecord(abilityId);
    s32 radius;
    *radiusEstimateOut = 0;
    radius = abilityData->unk_0d;
    if (radius > 5) goto hi;
    if (radius < 1) goto end;
    switch (radius) { case 1: goto L1; }
    switch (radius) { case 4: goto L4; }
    if (radius == 5) *radiusEstimateOut = 1;
    goto end;
hi:
    if (radius > 13) goto end;
    if (radius < 12) goto end;
    switch (radius) { case 12: goto L12; }
    if (radius == 13) *radiusEstimateOut = 2;
    goto end;
L1:
    *radiusEstimateOut = 0;
    goto end;
L4:
    *radiusEstimateOut = 1;
    r = 0;
    goto end;
L12:
    *radiusEstimateOut = 2;
    r = 0;
end:
    return r;
}

s32 Battle_CalculateAiAbilityRangeEstimate(s32 actingUnit, s32 weaponId, s32 abilityId, s32 rangeOffset) {
    AbilityDataRecord *rangeRecord = AbilityData_GetRecord(abilityId);
    ItemDataRecord *weaponRecord;
    s32 diamondRangeEstimate;
    s32 baseRangeTiles;
    if (Ability_UsesAdjacentDiamondTargeting(abilityId) != 0) return rangeOffset + 1;
    switch (rangeRecord->areaKind) {
    case 5: case 11: case 12: case 18:
        return 0xff;
    case 8:
        return rangeOffset + 1;
    case 0:
        Ability_GetDiamondAreaRadiusAndCenterPolicy(abilityId, &diamondRangeEstimate);
        baseRangeTiles = rangeRecord->rangeTiles;
        if (baseRangeTiles == 0) baseRangeTiles = 1;
        diamondRangeEstimate += baseRangeTiles;
        return diamondRangeEstimate + rangeOffset;
    case 1:
        return 0xff;
    case 2:
        return rangeRecord->rangeTiles + rangeOffset;
    case 4:
        return rangeOffset + 1;
    case 6:
        return rangeOffset + 3;
    case 7:
        weaponRecord = ItemData_GetRecord(weaponId);
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(weaponId) != 0) {
            return (weaponRecord->unk_05 + rangeOffset + Battle_HasWeaponAttackAreaExpansion(actingUnit, abilityId, weaponId)) != 0;
        }
        return weaponRecord->unk_05 + rangeOffset;
    case 10: case 16: case 17:
        return rangeRecord->unk_0d + rangeOffset;
    case 9:
        return 0xff;
    case 13: case 14:
        return 4;
    case 15:
        return 5;
    case 19:
        return 0xff;
    default:
        return 0;
    }
}

#define PR(o, k) (((u8 (*)[2])(o))[k])
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, s32 unit, u16 weaponId, u16 abilityId, u32 flags, u8 sourceTileX, s32 sourceTileY, s8 targetTileX, s32 targetTileY)
{
    u8 wideRayMapWidthTiles, wideRayMapHeightTiles, wideRayDeltaX, wideRayDeltaY, limitedRayMapWidthTiles, limitedRayMapHeightTiles, limitedRayDeltaX, limitedRayDeltaY, placementTileX, placementTileY;
    s32 unitCandidates[12];
    s32 diamondRadiusTiles;
    u32 m;
    s32 areaKind, includeFootprintTiles, unitCandidateCount, i, outputTileCount, alternatePositionIndex, dx, dy, t, v;
    AbilityDataRecord *abilityAreaRecord;
    ItemDataRecord *weaponRangeRecord;
    s32 unitCandidateIndex;
    u8 *tileWriteCursor;
    u8 primaryTileX, primaryTileY;
    s32 alternateTileX;
    s32 primaryPositionGroupIndex, primaryTileCount;
    m = flags & 0xf;
    if (m > 1) return 0;
    abilityAreaRecord = AbilityData_GetRecord(abilityId);
    includeFootprintTiles = abilityAreaRecord->flags.bits.flag01;
    areaKind = abilityAreaRecord->areaKind;
    if (flags & 0x20) includeFootprintTiles = 1;
    if (Ability_UsesAdjacentDiamondTargeting(abilityId) != 0) {
        weaponId = 0;
        areaKind = 7;
    }
    switch (areaKind) {
    case 8:
        targetTileX = (s8)sourceTileX;
        targetTileY = (s8)sourceTileY;
        m = 1;
    case 0:
        if (m == 0) {
            t = abilityAreaRecord->rangeTiles;
            if (t == 0) t = 1;
            return Battle_CollectFilteredDiamondTiles(tilePairsOut, unit, t, 0xff0, sourceTileX, sourceTileY, includeFootprintTiles, Ability_UsesMapObjectPlacementTargeting(abilityId));
        } else {
            sourceTileY = Ability_GetDiamondAreaRadiusAndCenterPolicy(abilityId, &diamondRadiusTiles);
            return Battle_CollectFilteredDiamondTiles(tilePairsOut, 0, diamondRadiusTiles, abilityAreaRecord->unk_0e << 4, (u8)targetTileX, (u8)targetTileY, sourceTileY, Ability_UsesMapObjectPlacementTargeting(abilityId));
        }
    case 1:
        if (m == 0) {
            return Battle_CollectCrossTiles(tilePairsOut, unit, sourceTileX, sourceTileY, 0xff, abilityAreaRecord->unk_0e << 4);
        }
        dy = targetTileY - sourceTileY;
        dx = targetTileX - sourceTileX;
        if (dx != 0 && dy != 0) goto z1;
        if (dx == 0 && dy == 0) {
        z1:
            return 0;
        }
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        return Battle_CollectBidirectionalLineTiles(tilePairsOut, unit, sourceTileX, sourceTileY, (s8)(u8)dx, (s8)(u8)dy, 0xff, abilityAreaRecord->unk_0e << 4);
    case 2:
        if (m == 0) {
            return Battle_CollectCrossTiles(tilePairsOut, unit, sourceTileX, sourceTileY, 0xff, abilityAreaRecord->unk_0e << 4);
        }
        dx = targetTileX - sourceTileX;
        dy = targetTileY - sourceTileY;
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        return Battle_CollectRayTilesWithinHeightDifference(tilePairsOut, unit, (s8)sourceTileX, (s8)sourceTileY, (s8)(u8)dx, (s8)(u8)dy, abilityAreaRecord->rangeTiles, abilityAreaRecord->unk_0e << 4, -1, sourceTileX, sourceTileY);
    case 4:
        return Battle_CollectFootprintAdjacentTiles(tilePairsOut, unit, sourceTileX, sourceTileY, abilityAreaRecord->unk_0e << 4);
    case 5:
        if (m == 0) {
            return Battle_CollectFilteredDiamondTiles(tilePairsOut, unit, 0xc8, 0xff0, sourceTileX, sourceTileY, 1, 0);
        }
        return Battle_CollectFilteredUnitPositions(tilePairsOut, unit, sourceTileX, sourceTileY, includeFootprintTiles);
    case 6:
        if (m == 0) {
            return Battle_CollectAllDirectionalOffsetTiles(tilePairsOut, unit, sourceTileX, sourceTileY, abilityAreaRecord->unk_0e << 4);
        }
        return Battle_CollectDirectionalOffsetTiles(tilePairsOut, unit, sourceTileX, sourceTileY, targetTileX, targetTileY, abilityAreaRecord->unk_0e << 4);
    case 7:
        weaponRangeRecord = ItemData_GetRecord(weaponId);
        if (m == 0) {
            if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(weaponId) != 0) {
                if (includeFootprintTiles != 0 || Battle_HasWeaponAttackAreaExpansion(unit, abilityId, weaponId) != 0) v = 1;
                else v = 0;
                return Battle_CollectFilteredDiamondTiles(tilePairsOut, unit, weaponRangeRecord->unk_05, 0xff0, sourceTileX, sourceTileY, v, 0);
            }
            t = (flags & 0x10) ? 1 : 0;
            return Battle_CollectCardinalHeightLimitedRayTiles(tilePairsOut, unit, sourceTileX, sourceTileY, weaponRangeRecord->unk_05, t);
        }
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(weaponId) != 0) {
            if (Battle_HasWeaponAttackAreaExpansion(unit, abilityId, weaponId) != 0) {
                return Battle_CollectFilteredDiamondTiles(tilePairsOut, 0, 1, 0x30, (u8)targetTileX, (u8)targetTileY, 1, 0);
            }
            return Battle_CollectFilteredDiamondTiles(tilePairsOut, 0, 0, 0xff0, (u8)targetTileX, (u8)targetTileY, 1, 0);
        }
        unit = Unit_GetBattleSlotProperty(unit, 0x45);
        dx = targetTileX - sourceTileX;
        dy = targetTileY - sourceTileY;
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        m = (flags & 0x10) ? 1 : 0;
        return Battle_CollectHeightLimitedRayTiles(tilePairsOut, unit, sourceTileX, sourceTileY, (s8)dx, (s8)dy, weaponRangeRecord->unk_05, m);
    case 9:
        if (m == 0) {
            return Battle_CollectFourDirectionalWideRayTiles(tilePairsOut, unit, sourceTileX, sourceTileY, 0xff, abilityAreaRecord->unk_0e << 4);
        }
        Map_GetTileDimensions(&wideRayMapWidthTiles, &wideRayMapHeightTiles);
        v = Unit_GetBattleSlotProperty(unit, 0x30) & 0xff;
        switch (v) {
        case 1: v = 0; break;
        case 3: v = 2; break;
        }
        Dir_GetDelta(v, (s8 *)&wideRayDeltaX, (s8 *)&wideRayDeltaY);
        return Battle_CollectThreeParallelRayTiles(tilePairsOut, unit, (s8)sourceTileX, (s8)sourceTileY, (s8)(sourceTileX + (s8)wideRayDeltaX), (s8)(sourceTileY + (s8)wideRayDeltaY), 0xff, abilityAreaRecord->unk_0e << 4, wideRayMapWidthTiles, wideRayMapHeightTiles);
    case 11:
        i = outputTileCount = 0;
        goto c11;
    b11:
        if (SaveData_GetFlag(*(const u16 *)((const u8 *)gDirFirstPositionGroupFlagId + i * 16)) != 0) {
            alternatePositionIndex = 0;
            goto d11;
        e11:
            alternateTileX = gDirFirstPositionGroupFirstAlternateX[i][alternatePositionIndex * 2];
            if (alternateTileX == 0xff) goto n11;
            if (tilePairsOut != 0) {
                PR(tilePairsOut, outputTileCount)[0] = alternateTileX;
                PR(tilePairsOut, outputTileCount)[1] = gDirConfiguredPositionGroupRecordTailStorage[i][alternatePositionIndex * 2];
            }
            outputTileCount++;
            alternatePositionIndex++;
        d11:
            if ((u32)alternatePositionIndex < 6) goto e11;
        }
    n11:
        i++;
    c11:
        if ((u32)i < 7) goto b11;
        return outputTileCount;
    case 12:
        unitCandidateCount = UnitList_CollectUnits(5, 0, unitCandidates, 12);
        outputTileCount = 0;
        tileWriteCursor = tilePairsOut;
        sourceTileY = (s32)unitCandidates;
        unitCandidateIndex = 0;
        goto c12;
    b12:
        if (Unit_IsNeukhiaWisp(((s32 *)sourceTileY)[unitCandidateIndex]) != 0) {
            if (m == 0) {
                if (tilePairsOut != 0) {
                    tileWriteCursor[0] = Unit_GetBattleSlotProperty(((s32 *)sourceTileY)[unitCandidateIndex], 0x2e);
                    tileWriteCursor[1] = Unit_GetBattleSlotProperty(((s32 *)sourceTileY)[unitCandidateIndex], 0x2f);
                    tileWriteCursor += 2;
                }
                outputTileCount++;
            } else {
                if (targetTileX == (Unit_GetBattleSlotProperty(((s32 *)sourceTileY)[unitCandidateIndex], 0x2e) & 0xff)) {
                    if (targetTileY == (Unit_GetBattleSlotProperty(((s32 *)sourceTileY)[unitCandidateIndex], 0x2f) & 0xff)) {
                        if (tilePairsOut != 0) {
                            tileWriteCursor[0] = targetTileX;
                            tileWriteCursor[1] = targetTileY;
                        }
                        outputTileCount++;
                        goto e12;
                    }
                }
            }
        }
        unitCandidateIndex++;
    c12:
        if (unitCandidateIndex < unitCandidateCount) goto b12;
    e12:
        return outputTileCount;
    case 18:
        primaryTileCount = 0;
        primaryPositionGroupIndex = 0;
        goto c18;
    b18:
        if (SaveData_GetFlag(*(const u16 *)((const u8 *)gDirFirstPositionGroupFlagId + primaryPositionGroupIndex * 16)) == 0) {
            if (tilePairsOut != 0) {
                primaryTileX = gDirFirstPositionGroupPrimaryX[primaryPositionGroupIndex][0];
                primaryTileY = gDirFirstPositionGroupPrimaryY[primaryPositionGroupIndex][0];
                PR(tilePairsOut, primaryTileCount)[0] = primaryTileX;
                PR(tilePairsOut, primaryTileCount)[1] = primaryTileY;
            }
            primaryTileCount++;
        }
        primaryPositionGroupIndex++;
    c18:
        if ((u32)primaryPositionGroupIndex < 7) goto b18;
        return primaryTileCount;
    case 13:
    case 14:
        return Battle_CollectFootprintAdjacentTiles(tilePairsOut, unit, sourceTileX, sourceTileY, abilityAreaRecord->unk_0e << 4);
    case 15:
        return Battle_CollectFilteredDiamondTiles(tilePairsOut, unit, 4, abilityAreaRecord->unk_0e << 4, sourceTileX, sourceTileY, includeFootprintTiles, 0);
    case 10:
    case 16:
    case 17:
        if (m == 0) {
            return Battle_CollectFourDirectionalWideRayTiles(tilePairsOut, unit, sourceTileX, sourceTileY, abilityAreaRecord->unk_0d, abilityAreaRecord->unk_0e << 4);
        }
        Map_GetTileDimensions(&limitedRayMapWidthTiles, &limitedRayMapHeightTiles);
        t = Unit_GetBattleSlotProperty(unit, 0x30) & 0xff;
        if (Unit_GetProperty(unit, 6) == 0x85) t = 2;
        switch (t) {
        case 1: t = 0; break;
        case 3: t = 2; break;
        }
        Dir_GetDelta(t, (s8 *)&limitedRayDeltaX, (s8 *)&limitedRayDeltaY);
        return Battle_CollectThreeParallelRayTiles(tilePairsOut, unit, (s8)sourceTileX, (s8)sourceTileY, (s8)(sourceTileX + (s8)limitedRayDeltaX), (s8)(sourceTileY + (s8)limitedRayDeltaY), abilityAreaRecord->unk_0d, abilityAreaRecord->unk_0e << 4, limitedRayMapWidthTiles, limitedRayMapHeightTiles);
    case 19:
        if (EventScript_ResolvePlacementTemplateIndex(0x7f) == 0xff) return 0;
        outputTileCount = 0;
        i = 4;
        goto c19;
    b19:
        if (Battle_ReadAndValidatePlacementTile(i, &placementTileX, &placementTileY) != 0) {
            if (m == 0) {
                if (tilePairsOut != 0) {
                    PR(tilePairsOut, outputTileCount)[0] = placementTileX;
                    PR(tilePairsOut, outputTileCount)[1] = placementTileY;
                }
                outputTileCount++;
            } else {
                if (sourceTileX == placementTileX && sourceTileY == placementTileY) goto n19;
                if (placementTileX == targetTileX && placementTileY == targetTileY) {
                    if (tilePairsOut != 0) {
                        PR(tilePairsOut, outputTileCount)[0] = targetTileX;
                        PR(tilePairsOut, outputTileCount)[1] = targetTileY;
                    }
                    outputTileCount++;
                    goto e19;
                }
            }
        }
    n19:
        i++;
    c19:
        if (i <= 7) goto b19;
    e19:
        return outputTileCount;
    case 3:
    default:
        return 0;
    }
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
