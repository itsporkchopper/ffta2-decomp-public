#include "types.h"
typedef struct { u8 tileX, tileY; } P;
typedef struct { P secondUnitFootprint; u8 pad1[0x10]; P firstUnitFootprint; u8 pad2[0x10]; } L;
extern u32 Unit_GetFootprintTiles(P *, u32, u32, u32);
extern void Dir_SortPositionsByManhattanDistance(P *, u32, P *);
void Unit_GetNearestFootprintTiles(u32 firstUnit, u32 secondUnit, P *firstUnitTile, P *secondUnitTile, P *nearestFirstUnitTile, P *nearestSecondUnitTile)
{
    L l;
    u32 firstFootprintCount = Unit_GetFootprintTiles(&l.firstUnitFootprint, firstUnit, firstUnitTile->tileX, firstUnitTile->tileY);
    u32 secondFootprintCount = Unit_GetFootprintTiles(&l.secondUnitFootprint, secondUnit, secondUnitTile->tileX, secondUnitTile->tileY);
    Dir_SortPositionsByManhattanDistance(&l.firstUnitFootprint, firstFootprintCount, secondUnitTile);
    Dir_SortPositionsByManhattanDistance(&l.secondUnitFootprint, secondFootprintCount, firstUnitTile);
    *nearestFirstUnitTile = l.firstUnitFootprint;
    *nearestSecondUnitTile = l.secondUnitFootprint;
}
