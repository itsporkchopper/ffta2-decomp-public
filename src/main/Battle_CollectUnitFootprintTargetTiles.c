#include "types.h"
extern s32 abs(s32 x);
extern s32 UnitList_CollectUnits(s32 listMode, s32 selectionArgument, s32 *unitsOut, s32 capacity);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Unit_TestFlagSafe(s32 unit, s32 flagIndex);
extern s32 Unit_AreOnOpposingSides(s32 firstUnit, s32 secondUnit);
extern s32 Unit_GetFootprintTiles(u8 *tilePairsOut, s32 unit, s32 originTileX, s32 originTileY);
extern s32 Battle_AreTilesWithinOneStepAndHeightLimit(s32 movementSurfaceContext, s32 sourceTileX, s32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern s32 Dir_CompareDeltaDirections(s8 *firstDeltaPair, s8 *secondDeltaPair);
extern void MATH_QSort(u8 *base, s32 elementCount, s32 size, void *comparator, s32 workBuffer);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_CollectUnitFootprintTargetTiles(u8 *tilePairsOut, s32 sourceUnit, s32 sourceTileX, s32 sourceTileY, u16 footprintTargetMode)
{
    s32 candidateUnits[12];
    u8 footprintTilePairs[18];
    volatile u8 tmp1, tmp0;
    u8 *outputYByteBase;
    u8 swapDeltaXByte, swapDeltaYByte, firstDeltaXByte, firstDeltaYByte;
    s32 candidateTileX, candidateTileY;
    s32 candidateUnitCount, targetTileCount, sourceTileIncluded, candidateUnitIndex, matchingFootprintTileFound, r8, candidateUnit, footprintTileCount, footprintTileIndex, i, k;
    u8 *tilePairCursor;
    candidateUnitCount = UnitList_CollectUnits(5, 0, candidateUnits, 12);
    sourceTileIncluded = targetTileCount = 0;
    switch (footprintTargetMode) {
    case 5: case 6: case 7: case 8: case 9: case 10:
        if (tilePairsOut != 0) {
            tilePairsOut[0] = sourceTileX;
            tilePairsOut[1] = sourceTileY;
        }
        targetTileCount++;
        sourceTileIncluded = 1;
    case 1: case 2: case 3: case 4:
        r8 = Unit_GetBattleSlotProperty(sourceUnit, 0x45);
        candidateUnitIndex = 0;
        goto c1;
    b1:
        candidateUnit = candidateUnits[candidateUnitIndex];
        if (Unit_TestFlagSafe(candidateUnit, 2) != 0) goto n1;
        if (sourceTileIncluded != 0) {
            if (Unit_AreOnOpposingSides(sourceUnit, candidateUnit) != 0) goto n1;
        } else {
            if (Unit_AreOnOpposingSides(sourceUnit, candidateUnit) == 0) goto n1;
        }
        candidateTileX = Unit_GetBattleSlotProperty(candidateUnit, 0x2e) & 0xff;
        candidateTileY = Unit_GetBattleSlotProperty(candidateUnit, 0x2f) & 0xff;
        matchingFootprintTileFound = 0;
        footprintTileCount = Unit_GetFootprintTiles(footprintTilePairs, candidateUnit, candidateTileX, candidateTileY);
        footprintTileIndex = 0;
        goto c2;
    b2:
        tilePairCursor = &footprintTilePairs[footprintTileIndex * 2];
        if (Battle_AreTilesWithinOneStepAndHeightLimit(r8, sourceTileX, sourceTileY, tilePairCursor[0], tilePairCursor[1]) != 0) {
            matchingFootprintTileFound = 1;
            goto e2;
        }
        footprintTileIndex++;
    c2:
        if (footprintTileIndex < footprintTileCount) goto b2;
    e2:
        if (matchingFootprintTileFound == 0) goto n1;
        if (tilePairsOut != 0) {
            tilePairsOut[targetTileCount * 2] = tilePairCursor[0];
            tilePairsOut[targetTileCount * 2 + 1] = tilePairCursor[1];
        }
        targetTileCount++;
    n1:
        candidateUnitIndex++;
    c1:
        if (candidateUnitIndex < candidateUnitCount) goto b1;
    }
    if (tilePairsOut != 0 && targetTileCount != 0) {
        r8 = 0;
        goto c3;
    b3:
        outputYByteBase = tilePairsOut + 1;
        tilePairsOut[r8 * 2] -= sourceTileX;
        outputYByteBase[r8 * 2] -= sourceTileY;
        r8++;
    c3:
        if (r8 < targetTileCount) goto b3;
        if (footprintTargetMode == 2) {
            r8 = 1;
            goto c4;
        b4:
            if (abs(((s8 *)tilePairsOut)[0] + ((s8 *)tilePairsOut)[r8 * 2]) + abs(((s8 *)tilePairsOut)[1] + ((s8 *)(tilePairsOut + r8 * 2))[1]) == 0) {
                r8 = (r8 == 1) ? 2 : 1;
                tilePairCursor = &tilePairsOut[r8 * 2];
                swapDeltaXByte = tilePairCursor[0];
                swapDeltaYByte = tilePairCursor[1];
                firstDeltaXByte = tilePairsOut[0];
                firstDeltaYByte = tilePairsOut[1];
                tmp0 = swapDeltaXByte;
                tmp1 = swapDeltaYByte;
                tilePairsOut[r8 * 2] = firstDeltaXByte;
                tilePairCursor[1] = firstDeltaYByte;
                tilePairsOut[0] = swapDeltaXByte;
                tilePairsOut[1] = swapDeltaYByte;
                goto e4;
            }
            r8++;
        c4:
            if (r8 < targetTileCount) goto b4;
            r8 = r8;
        e4:;
        } else {
            MATH_QSort(tilePairsOut, targetTileCount, 2, Dir_CompareDeltaDirections, 0);
        }
        r8 = 0;
        goto c5;
    b5:
        outputYByteBase = tilePairsOut + 1;
        tilePairsOut[r8 * 2] += sourceTileX;
        outputYByteBase[r8 * 2] += sourceTileY;
        r8++;
    c5:
        if (r8 < targetTileCount) goto b5;
    }
    return targetTileCount;
}
