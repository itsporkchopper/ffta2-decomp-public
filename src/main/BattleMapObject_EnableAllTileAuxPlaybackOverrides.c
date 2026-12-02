#include "save_data.h"
extern void *BattleMapObject_GetEntryListHead(void *);
extern void *BattleMapObject_GetNextEntry(void *);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *);
void BattleMapObject_EnableAllTileAuxPlaybackOverrides(void *mapObjectContext)
{
    void *mapObjectEntry = BattleMapObject_GetEntryListHead(mapObjectContext);
    goto cond;
body:
    BattleMapObject_GetTileData(mapObjectEntry)->auxPlaybackOverride = 1;
    mapObjectEntry = BattleMapObject_GetNextEntry(mapObjectEntry);
cond:
    if (mapObjectEntry != 0) goto body;
}
