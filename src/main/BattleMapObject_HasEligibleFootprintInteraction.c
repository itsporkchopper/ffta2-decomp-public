#include "types.h"
typedef struct { u8 p[0x12]; u8 f12; } Q;
extern s32 BattleMapObject_PassesUnitInteractionFilter(void *);
extern s32 Unit_GetFootprintTiles(u8 *, void *, void *, void *);
extern Q *BattleMapObject_FindFirstEntryAtTile(void *, u32, u32);
extern Q *BattleMapObject_FindNextEntryAtTile(void *, u32, u32);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 BattleMapObject_HasEligibleFootprintInteraction(void *mapObjectContext, void *anchorTileX, void *anchorTileY, void *unit)
{
    u8 footprintTiles[20];
    u8 *footprintTileYs;
    u8 *footprintTileXs;
    s32 footprintTileCount;
    s32 i;
    Q *mapObjectEntry;
    if (BattleMapObject_PassesUnitInteractionFilter(unit) == 0) return 0;
    footprintTileCount = Unit_GetFootprintTiles(footprintTiles, unit, anchorTileX, anchorTileY);
    i = 0;
    footprintTileXs = footprintTiles;
    footprintTileYs = footprintTiles + 1;
    goto cond;
body:
    mapObjectEntry = BattleMapObject_FindFirstEntryAtTile(mapObjectContext, footprintTileXs[i * 2], footprintTileYs[i * 2]);
    goto test;
inner:
    if (mapObjectEntry->f12 == 0) return 1;
    mapObjectEntry = BattleMapObject_FindNextEntryAtTile(mapObjectEntry, footprintTileXs[i * 2], footprintTileYs[i * 2]);
test:
    if (mapObjectEntry != 0) goto inner;
    i++;
cond:
    if (i < footprintTileCount) goto body;
    return 0;
}
