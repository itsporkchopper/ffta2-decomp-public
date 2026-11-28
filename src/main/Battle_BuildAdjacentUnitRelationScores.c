#include "types.h"
typedef struct { s8 x, y, relationTileFlagValue, relationTally; } AdjacentUnitRelationScoreRecord;
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Unit_GetBattleSlotProperty(u32, u32);
extern s32 Unit_TestFlagSafe(u32, u32);
extern BOOL Unit_PassesObserverHiddenStateFilter(u32, u32);
extern s32 Unit_GetFootprintTiles(u8 *, u32, u32, u32);
extern BOOL Unit_HaveDifferentUnitFlagsBit0(u32, u32);
extern void Dir_GetDelta(u32, s8 *, s8 *);
extern BOOL Unit_FootprintContainsTile(u32, u32, u8, u8, u8);
extern BOOL Unit_IsTileTraversable(u32, s32, s32);
extern BOOL Battle_AreTilesWithinOneStepAndHeightLimit(u32, u32, u32, u32, u8);
extern AdjacentUnitRelationScoreRecord *Array_FindFourByteRecordByBytePair(AdjacentUnitRelationScoreRecord *, s32, u32, u32);
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 Battle_BuildAdjacentUnitRelationScores(AdjacentUnitRelationScoreRecord *relationScoresOut, u32 referenceUnit)
{
    AdjacentUnitRelationScoreRecord fallbackRelationScores[0x30];
    u32 candidateUnits[12];
    u8 unitFootprintTilePairs[0x12];
    s8 directionDeltaX, directionDeltaY;
    u8 *footprintTilePair;
    u8 directionIndex;
    s32 relationScoreCount;
    u32 adjacentTileY, adjacentTileX;
    s8 adjacentTileYSigned, adjacentTileXSigned;
    AdjacentUnitRelationScoreRecord *relationScoreRecord;
    s32 candidateUnitCount, candidateUnitIndex, footprintTileCount, footprintTileIndex;
    u32 unitAnchorTileX;
    u8 unitAnchorTileY;
    u32 movementProfileAddress, candidateUnit, unitFlagComparisonDiffers;
    candidateUnitCount = UnitList_CollectUnits(5, 0, candidateUnits, 0xc);
    relationScoreCount = 0;
    MI_CpuFill8(fallbackRelationScores, relationScoreCount, 0xc0);
    if (relationScoresOut == 0) relationScoresOut = fallbackRelationScores;
    movementProfileAddress = Unit_GetBattleSlotProperty(referenceUnit, 0x45);
    candidateUnitIndex = 0;
    goto icond;
ibody:
    candidateUnit = candidateUnits[candidateUnitIndex];
    if (candidateUnit == referenceUnit) goto inext;
    if (Unit_TestFlagSafe(candidateUnit, 2) != 0) goto inext;
    if (!Unit_PassesObserverHiddenStateFilter(referenceUnit, candidateUnit)) goto inext;
    unitAnchorTileX = (u8)Unit_GetBattleSlotProperty(candidateUnit, 0x2e);
    unitAnchorTileY = (u8)Unit_GetBattleSlotProperty(candidateUnit, 0x2f);
    footprintTileCount = Unit_GetFootprintTiles(unitFootprintTilePairs, candidateUnit, unitAnchorTileX, unitAnchorTileY);
    unitFlagComparisonDiffers = Unit_HaveDifferentUnitFlagsBit0(referenceUnit, candidateUnit);
    footprintTileIndex = 0;
    goto jcond;
jbody:
    {
        footprintTilePair = unitFootprintTilePairs + footprintTileIndex * 2;
        directionIndex = 0;
        goto kcond;
kbody:
        {
            Dir_GetDelta(directionIndex, &directionDeltaX, &directionDeltaY);
            adjacentTileXSigned = footprintTilePair[0] + directionDeltaX;
            adjacentTileYSigned = footprintTilePair[1] + directionDeltaY;
            adjacentTileY = (u8)adjacentTileYSigned;
            adjacentTileX = (u8)adjacentTileXSigned;
            if (Unit_FootprintContainsTile(candidateUnit, unitAnchorTileX, unitAnchorTileY, adjacentTileX, adjacentTileY)) goto knext;
            if (!Unit_IsTileTraversable(referenceUnit, adjacentTileXSigned, adjacentTileYSigned)) goto knext;
            if (!Battle_AreTilesWithinOneStepAndHeightLimit(movementProfileAddress, adjacentTileX, adjacentTileY, footprintTilePair[0], footprintTilePair[1])) goto knext;
            relationScoreRecord = Array_FindFourByteRecordByBytePair(relationScoresOut, relationScoreCount, adjacentTileX, adjacentTileY);
            if (relationScoreRecord == 0) {
                relationScoresOut[relationScoreCount].x = adjacentTileX;
                relationScoreRecord = &relationScoresOut[relationScoreCount];
                relationScoresOut[relationScoreCount].y = adjacentTileY;
                relationScoreRecord->relationTileFlagValue = 0;
                relationScoreRecord->relationTally = 0;
                relationScoreCount++;
            }
            if (unitFlagComparisonDiffers) {
                if (relationScoreRecord->relationTally < 0) relationScoreRecord->relationTally = 0;
                relationScoreRecord->relationTally = relationScoreRecord->relationTally + 1;
            } else {
                if (relationScoreRecord->relationTally <= 0) relationScoreRecord->relationTally = relationScoreRecord->relationTally - 1;
            }
            switch (relationScoreRecord->relationTally + 4) {
            case 8: relationScoreRecord->relationTileFlagValue = 1; break;
            case 7: relationScoreRecord->relationTileFlagValue = 2; break;
            case 6: relationScoreRecord->relationTileFlagValue = 3; break;
            case 5: relationScoreRecord->relationTileFlagValue = 4; break;
            case 0: relationScoreRecord->relationTileFlagValue = 5; break;
            case 1: relationScoreRecord->relationTileFlagValue = 6; break;
            case 2: relationScoreRecord->relationTileFlagValue = 7; break;
            case 3: relationScoreRecord->relationTileFlagValue = 8; break;
            default: relationScoreRecord->relationTileFlagValue = 0; break;
            }
        }
knext:
        directionIndex = directionIndex + 1;
kcond:
        if (directionIndex < 4) goto kbody;
    }
    footprintTileIndex++;
jcond:
    if (footprintTileIndex < footprintTileCount) goto jbody;
inext:
    candidateUnitIndex++;
icond:
    if (candidateUnitIndex < candidateUnitCount) goto ibody;
    return relationScoreCount;
}
