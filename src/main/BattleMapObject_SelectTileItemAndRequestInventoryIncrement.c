#include "types.h"
extern void *BattleMapObject_FindFirstEntryAtTile(void *, u32, u32);
extern u32 BattleMapObject_SelectItemAndRequestInventoryIncrement(void *, void *, void *);
u32 BattleMapObject_SelectTileItemAndRequestInventoryIncrement(void *mapObjectContext, u32 tileX, u32 tileY, void *unit)
{
    void *mapObjectEntry = BattleMapObject_FindFirstEntryAtTile(mapObjectContext, tileX, tileY);
    if (mapObjectContext == 0) return 0;
    return BattleMapObject_SelectItemAndRequestInventoryIncrement(mapObjectContext, mapObjectEntry, unit);
}
