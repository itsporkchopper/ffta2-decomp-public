#include "types.h"
typedef struct { u8 p0[0xb]; u8 areaKind; u8 rangeTiles; u8 b0d; u8 heightDifferenceLimit; u8 p1[0x11]; u32 f0:1; u32 f1:1; u32 f2:30; } AbilityTileAreaView;
typedef struct { u8 p0[5]; u8 attackRangeTiles; } WeaponAttackRangeView;
extern AbilityTileAreaView *AbilityData_GetRecord(s32 b);
extern WeaponAttackRangeView *ItemData_GetRecord(s32 a);
extern s32 Ability_UsesAdjacentDiamondTargeting(s32 b);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 b);
extern s32 Ability_GetDiamondAreaRadiusAndCenterPolicy(s32 abilityId, s32 *radiusOut);
extern s32 Battle_CollectFilteredDiamondTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 Battle_CollectCrossTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d);
extern s32 Battle_CollectBidirectionalLineTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 Battle_CollectRayTilesWithinHeightDifference(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern s32 Battle_CollectFootprintAdjacentTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c);
extern s32 Battle_CollectFilteredUnitPositions(u8 *out, s32 ptr, s32 a, s32 b, s32 c);
extern s32 Battle_CollectAllDirectionalOffsetTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c);
extern s32 Battle_CollectDirectionalOffsetTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(s32 a);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32 ptr, s32 b, s32 a);
extern s32 Battle_CollectCardinalHeightLimitedRayTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d);
extern s32 Battle_CollectHeightLimitedRayTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 Battle_CollectFourDirectionalWideRayTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d);
extern void Map_GetTileDimensions(u8 *widthOut, u8 *heightOut);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern void Dir_GetDelta(s32 direction, s8 *deltaXOut, s8 *deltaYOut);
extern s32 Battle_CollectThreeParallelRayTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern s32 UnitList_CollectUnits(s32 a, s32 b, s32 *unitsOut, s32 capacity);
extern s32 Unit_IsType8A(s32 a);
extern s32 SaveData_GetFlag(s32 a);
extern s32 EventScript_ResolvePlacementTemplateIndex(s32 a);
extern s32 Battle_ReadAndValidatePlacementTile(s32 headerFieldIndex, u8 *tileXOut, u8 *tileYOut);
extern s32 abs(s32 a);
extern s32 _s32_div_f(s32 a, s32 b);
extern u8 gDirFirstPositionGroupFlagId[];
extern u8 gDirFirstPositionGroupPrimaryX[][16];
extern u8 gDirFirstPositionGroupPrimaryY[][16];
extern u8 gDirFirstPositionGroupFirstAlternateX[][16];
extern const u8 gDirConfiguredPositionGroupRecordTailStorage[][16];
#define PR(o, k) (((u8 (*)[2])(o))[k])
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, s32 ptr, u16 weaponId, u16 abilityId, u32 flags, u8 sourceTileX, s32 a6, s8 targetTileX, s32 targetTileY)
{
    u8 wideRayMapWidthTiles, wideRayMapHeightTiles, wideRayDeltaX, wideRayDeltaY, limitedRayMapWidthTiles, limitedRayMapHeightTiles, limitedRayDeltaX, limitedRayDeltaY, placementTileX, placementTileY;
    s32 unitCandidates[12];
    s32 diamondRadiusTiles;
    u32 m;
    s32 areaKind, fl, unitCandidateCount, i, outputTileCount, alternatePositionIndex, dx, dy, t, v;
    AbilityTileAreaView *abilityAreaRecord;
    WeaponAttackRangeView *weaponRangeRecord;
    s32 unitCandidateIndex;
    u8 *tileWriteCursor;
    u8 primaryTileX, primaryTileY;
    s32 alternateTileX;
    s32 primaryPositionGroupIndex, primaryTileCount;
    m = flags & 0xf;
    if (m > 1) return 0;
    abilityAreaRecord = AbilityData_GetRecord(abilityId);
    fl = abilityAreaRecord->f1;
    areaKind = abilityAreaRecord->areaKind;
    if (flags & 0x20) fl = 1;
    if (Ability_UsesAdjacentDiamondTargeting(abilityId) != 0) {
        weaponId = 0;
        areaKind = 7;
    }
    switch (areaKind) {
    case 8:
        targetTileX = (s8)sourceTileX;
        targetTileY = (s8)a6;
        m = 1;
    case 0:
        if (m == 0) {
            t = abilityAreaRecord->rangeTiles;
            if (t == 0) t = 1;
            return Battle_CollectFilteredDiamondTiles(tilePairsOut, ptr, t, 0xff0, sourceTileX, a6, fl, Ability_UsesMapObjectPlacementTargeting(abilityId));
        } else {
            a6 = Ability_GetDiamondAreaRadiusAndCenterPolicy(abilityId, &diamondRadiusTiles);
            return Battle_CollectFilteredDiamondTiles(tilePairsOut, 0, diamondRadiusTiles, abilityAreaRecord->heightDifferenceLimit << 4, (u8)targetTileX, (u8)targetTileY, a6, Ability_UsesMapObjectPlacementTargeting(abilityId));
        }
    case 1:
        if (m == 0) {
            return Battle_CollectCrossTiles(tilePairsOut, ptr, sourceTileX, a6, 0xff, abilityAreaRecord->heightDifferenceLimit << 4);
        }
        dy = targetTileY - a6;
        dx = targetTileX - sourceTileX;
        if (dx != 0 && dy != 0) goto z1;
        if (dx == 0 && dy == 0) {
        z1:
            return 0;
        }
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        return Battle_CollectBidirectionalLineTiles(tilePairsOut, ptr, sourceTileX, a6, (s8)(u8)dx, (s8)(u8)dy, 0xff, abilityAreaRecord->heightDifferenceLimit << 4);
    case 2:
        if (m == 0) {
            return Battle_CollectCrossTiles(tilePairsOut, ptr, sourceTileX, a6, 0xff, abilityAreaRecord->heightDifferenceLimit << 4);
        }
        dx = targetTileX - sourceTileX;
        dy = targetTileY - a6;
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        return Battle_CollectRayTilesWithinHeightDifference(tilePairsOut, ptr, (s8)sourceTileX, (s8)a6, (s8)(u8)dx, (s8)(u8)dy, abilityAreaRecord->rangeTiles, abilityAreaRecord->heightDifferenceLimit << 4, -1, sourceTileX, a6);
    case 4:
        return Battle_CollectFootprintAdjacentTiles(tilePairsOut, ptr, sourceTileX, a6, abilityAreaRecord->heightDifferenceLimit << 4);
    case 5:
        if (m == 0) {
            return Battle_CollectFilteredDiamondTiles(tilePairsOut, ptr, 0xc8, 0xff0, sourceTileX, a6, 1, 0);
        }
        return Battle_CollectFilteredUnitPositions(tilePairsOut, ptr, sourceTileX, a6, fl);
    case 6:
        if (m == 0) {
            return Battle_CollectAllDirectionalOffsetTiles(tilePairsOut, ptr, sourceTileX, a6, abilityAreaRecord->heightDifferenceLimit << 4);
        }
        return Battle_CollectDirectionalOffsetTiles(tilePairsOut, ptr, sourceTileX, a6, targetTileX, targetTileY, abilityAreaRecord->heightDifferenceLimit << 4);
    case 7:
        weaponRangeRecord = ItemData_GetRecord(weaponId);
        if (m == 0) {
            if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(weaponId) != 0) {
                if (fl != 0 || Battle_HasWeaponAttackAreaExpansion(ptr, abilityId, weaponId) != 0) v = 1;
                else v = 0;
                return Battle_CollectFilteredDiamondTiles(tilePairsOut, ptr, weaponRangeRecord->attackRangeTiles, 0xff0, sourceTileX, a6, v, 0);
            }
            t = (flags & 0x10) ? 1 : 0;
            return Battle_CollectCardinalHeightLimitedRayTiles(tilePairsOut, ptr, sourceTileX, a6, weaponRangeRecord->attackRangeTiles, t);
        }
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(weaponId) != 0) {
            if (Battle_HasWeaponAttackAreaExpansion(ptr, abilityId, weaponId) != 0) {
                return Battle_CollectFilteredDiamondTiles(tilePairsOut, 0, 1, 0x30, (u8)targetTileX, (u8)targetTileY, 1, 0);
            }
            return Battle_CollectFilteredDiamondTiles(tilePairsOut, 0, 0, 0xff0, (u8)targetTileX, (u8)targetTileY, 1, 0);
        }
        ptr = Unit_GetBattleSlotProperty(ptr, 0x45);
        dx = targetTileX - sourceTileX;
        dy = targetTileY - a6;
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        m = (flags & 0x10) ? 1 : 0;
        return Battle_CollectHeightLimitedRayTiles(tilePairsOut, ptr, sourceTileX, a6, (s8)dx, (s8)dy, weaponRangeRecord->attackRangeTiles, m);
    case 9:
        if (m == 0) {
            return Battle_CollectFourDirectionalWideRayTiles(tilePairsOut, ptr, sourceTileX, a6, 0xff, abilityAreaRecord->heightDifferenceLimit << 4);
        }
        Map_GetTileDimensions(&wideRayMapWidthTiles, &wideRayMapHeightTiles);
        v = Unit_GetBattleSlotProperty(ptr, 0x30) & 0xff;
        switch (v) {
        case 1: v = 0; break;
        case 3: v = 2; break;
        }
        Dir_GetDelta(v, (s8 *)&wideRayDeltaX, (s8 *)&wideRayDeltaY);
        return Battle_CollectThreeParallelRayTiles(tilePairsOut, ptr, (s8)sourceTileX, (s8)a6, (s8)(sourceTileX + (s8)wideRayDeltaX), (s8)(a6 + (s8)wideRayDeltaY), 0xff, abilityAreaRecord->heightDifferenceLimit << 4, wideRayMapWidthTiles, wideRayMapHeightTiles);
    case 11:
        i = outputTileCount = 0;
        goto c11;
    b11:
        if (SaveData_GetFlag(*(u16 *)(gDirFirstPositionGroupFlagId + i * 16)) != 0) {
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
        a6 = (s32)unitCandidates;
        unitCandidateIndex = 0;
        goto c12;
    b12:
        if (Unit_IsType8A(((s32 *)a6)[unitCandidateIndex]) != 0) {
            if (m == 0) {
                if (tilePairsOut != 0) {
                    tileWriteCursor[0] = Unit_GetBattleSlotProperty(((s32 *)a6)[unitCandidateIndex], 0x2e);
                    tileWriteCursor[1] = Unit_GetBattleSlotProperty(((s32 *)a6)[unitCandidateIndex], 0x2f);
                    tileWriteCursor += 2;
                }
                outputTileCount++;
            } else {
                if (targetTileX == (Unit_GetBattleSlotProperty(((s32 *)a6)[unitCandidateIndex], 0x2e) & 0xff)) {
                    if (targetTileY == (Unit_GetBattleSlotProperty(((s32 *)a6)[unitCandidateIndex], 0x2f) & 0xff)) {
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
        if (SaveData_GetFlag(*(u16 *)(gDirFirstPositionGroupFlagId + primaryPositionGroupIndex * 16)) == 0) {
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
        return Battle_CollectFootprintAdjacentTiles(tilePairsOut, ptr, sourceTileX, a6, abilityAreaRecord->heightDifferenceLimit << 4);
    case 15:
        return Battle_CollectFilteredDiamondTiles(tilePairsOut, ptr, 4, abilityAreaRecord->heightDifferenceLimit << 4, sourceTileX, a6, fl, 0);
    case 10:
    case 16:
    case 17:
        if (m == 0) {
            return Battle_CollectFourDirectionalWideRayTiles(tilePairsOut, ptr, sourceTileX, a6, abilityAreaRecord->b0d, abilityAreaRecord->heightDifferenceLimit << 4);
        }
        Map_GetTileDimensions(&limitedRayMapWidthTiles, &limitedRayMapHeightTiles);
        t = Unit_GetBattleSlotProperty(ptr, 0x30) & 0xff;
        if (Unit_GetProperty(ptr, 6) == 0x85) t = 2;
        switch (t) {
        case 1: t = 0; break;
        case 3: t = 2; break;
        }
        Dir_GetDelta(t, (s8 *)&limitedRayDeltaX, (s8 *)&limitedRayDeltaY);
        return Battle_CollectThreeParallelRayTiles(tilePairsOut, ptr, (s8)sourceTileX, (s8)a6, (s8)(sourceTileX + (s8)limitedRayDeltaX), (s8)(a6 + (s8)limitedRayDeltaY), abilityAreaRecord->b0d, abilityAreaRecord->heightDifferenceLimit << 4, limitedRayMapWidthTiles, limitedRayMapHeightTiles);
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
                if (sourceTileX == placementTileX && a6 == placementTileY) goto n19;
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
