#include "types.h"
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, void *out, s32 max);
extern u32 Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern void *UnitList_FindAtTileExcept(void *units, s32 n, s32 x, s32 y, void *skip);
extern s32 Unit_IsTileTraversable(void *unit, s32 x, s32 y);
extern void *Unit_FindAtTile(u32 x, u32 y);
extern s32 abs(s32 x);
typedef struct { s8 tileDeltaX, tileDeltaY; } NearbyTileOffset;

const NearbyTileOffset gBattleNearbyDestinationTileOffsets[12] = {
    {-2, 1},
    {-2, 0},
    {-2, -1},
    {1, -2},
    {0, -2},
    {-1, -2},
    {-3, 1},
    {-3, 0},
    {-3, -1},
    {1, -3},
    {0, -3},
    {-1, -3},
};

void Battle_FindNearbyTraversableUnitDestination(void *actingUnit, void *relocatedUnit, u32 originTileX, u32 originTileY, u8 *destinationXOut, u8 *destinationYOut)
{
    u32 nonKoUnits[12];
    s32 nonKoUnitCount;
    s8 actingUnitTileX, actingUnitTileY;
    s32 bestDistance;
    s32 j;
    u32 k;
    const NearbyTileOffset *tileOffset;
    s8 candidateTileX, candidateTileY;
    s32 distance;

    *destinationXOut = originTileX;
    *destinationYOut = originTileY;
    nonKoUnitCount = UnitList_CollectUnits(5, 0, nonKoUnits, 0xc);
    actingUnitTileX = (u8)Unit_GetBattleSlotProperty(actingUnit, 0x2e);
    actingUnitTileY = (u8)Unit_GetBattleSlotProperty(actingUnit, 0x2f);
    bestDistance = 0xffff;
    tileOffset = gBattleNearbyDestinationTileOffsets;
    j = 0;
    goto cj;
bj:
    k = 0;
    goto ck;
bk:
    candidateTileX = (u8)(tileOffset->tileDeltaX + actingUnitTileX);
    candidateTileY = (u8)(tileOffset->tileDeltaY + actingUnitTileY);
    if (Unit_IsTileTraversable(relocatedUnit, candidateTileX, candidateTileY) == 0) goto nk;
    if (UnitList_FindAtTileExcept(nonKoUnits, nonKoUnitCount, (u8)candidateTileX, (u8)candidateTileY, relocatedUnit) != 0) goto nk;
    {
        void *originTileUnit = Unit_FindAtTile(originTileX, originTileY);
        if (originTileUnit != 0 && originTileUnit != relocatedUnit) goto nk;
    }
    distance = abs(candidateTileX - originTileX);
    distance += abs(candidateTileY - originTileY);
    if (bestDistance > distance) {
        bestDistance = distance;
        *destinationXOut = candidateTileX;
        *destinationYOut = candidateTileY;
    }
nk:
    k++;
    tileOffset++;
ck:
    if (k < 6) goto bk;
    if (*destinationXOut != originTileX || *destinationYOut != originTileY) return;
    j++;
cj:
    if (j < 2) goto bj;
}
