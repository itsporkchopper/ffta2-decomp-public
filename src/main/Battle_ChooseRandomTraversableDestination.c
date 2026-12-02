#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, void *unitsOut, s32 max);
extern u8 *Mem_AllocHeap6OrHeap5Tail(u32 n);
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern void *UnitList_FindAtTileExcept(void *units, s32 unitCount, s32 x, s32 y, void *skippedUnit);
extern s32 Unit_IsTileTraversable(void *unit, s32 x, s32 y);
extern void *Unit_FindAtTile(u32 x, u32 y);
extern void MATH_QSort(void *base, s32 n, s32 sz, void *cmp, s32 e);
extern s32 Battle_CompareDestinationOffsetsByDistanceBand(void *leftOffset, void *rightOffset);
extern s32 Rand_NextHalfDifferenceOfModuloPairs(s32 n);
extern s32 abs(s32 x);
extern u16 Rand_NextU16(void);
extern void Mem_Free(void *ptr);

void Battle_ChooseRandomTraversableDestination(void *unit, s32 originTileX, s32 originTileY, u8 *destinationTileXOut, u8 *destinationTileYOut)
{
    u32 collectedUnits[12];
    u8 mapWidthTiles;
#define P ((s8 (*)[2])candidateOffsets)
    s32 candidateCount;
    u32 x;
    u32 y;
    s32 i;
    s32 chosenIndex;
    s8 dy;
    s32 first;
    s8 yy;
    s32 chosenDistance;
    s32 candidateDistance;
    s32 collectedUnitCount;
    u8 mapHeightTiles;
    s32 last;
    u8 *candidateOffsets;

    collectedUnitCount = UnitList_CollectUnits(5, 0, collectedUnits, 0xc);
    candidateOffsets = Mem_AllocHeap6OrHeap5Tail(0x800);
    Map_GetTileDimensions(&mapWidthTiles, &mapHeightTiles);
    candidateCount = 0;
    y = 0;
    goto cy;
by:
    dy = y - originTileY;
    yy = y;
    x = 0;
    goto cx;
bx:
    if (x == originTileX && y == originTileY) goto nx;
    if (UnitList_FindAtTileExcept(collectedUnits, collectedUnitCount, x, y, unit) != 0) goto nx;
    if (Unit_IsTileTraversable(unit, (s8)x, yy) == 0) goto nx;
    {
        void *tileUnit = Unit_FindAtTile(x, y);
        if (tileUnit != 0 && tileUnit != unit) goto nx;
    }
    P[candidateCount][0] = x - originTileX;
    P[candidateCount][1] = dy;
    candidateCount++;
nx:
    x = (u8)(x + 1);
cx:
    if (x < mapWidthTiles) goto bx;
    y = (u8)(y + 1);
cy:
    if (y < mapHeightTiles) goto by;
    if (candidateCount <= 0) {
        *destinationTileXOut = originTileX;
        *destinationTileYOut = originTileY;
    } else {
        MATH_QSort(candidateOffsets, candidateCount, 2, Battle_CompareDestinationOffsetsByDistanceBand, 0);
        chosenIndex = abs(Rand_NextHalfDifferenceOfModuloPairs(candidateCount - 1));
        if (chosenIndex >= candidateCount) chosenIndex = candidateCount - 1;
        chosenDistance = abs(P[chosenIndex][0]) + abs(P[chosenIndex][1]);
        first = -1;
        last = -1;
        i = 0;
        goto c3;
b3:
        candidateDistance = abs(P[i][0]) + abs(P[i][1]);
        if (candidateDistance == chosenDistance) {
            if (first < 0) first = i;
        } else if (first >= 0) {
            last = i;
            goto d3;
        }
        i++;
c3:
        if (i < candidateCount) goto b3;
d3:
        if (last < 0) last = candidateCount;
        chosenIndex = first + Rand_NextU16() % (last - first);
        if (chosenIndex >= candidateCount) chosenIndex = candidateCount - 1;
        *destinationTileXOut = (u32)originTileX + P[chosenIndex][0];
        *destinationTileYOut = (u32)originTileY + P[chosenIndex][1];
    }
    Mem_Free(candidateOffsets);
}
