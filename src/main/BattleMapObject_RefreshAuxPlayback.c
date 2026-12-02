#include "save_data.h"
extern void *BattleMapObject_GetEntryListHead(void *);
extern void *BattleMapObject_GetNextEntry(void *);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *);
extern u32 BattleMapObject_IsTileAuxPlaybackAllowed(SaveMapObjectTileData *);
extern void BattleMapObject_SetAuxPlaybackEnabled(void *, u32, u32);
void BattleMapObject_RefreshAuxPlayback(void *mapObjectContext)
{
    void *mapObjectEntry = BattleMapObject_GetEntryListHead(mapObjectContext);
    goto cond;
body:
    BattleMapObject_SetAuxPlaybackEnabled(mapObjectEntry, BattleMapObject_IsTileAuxPlaybackAllowed(BattleMapObject_GetTileData(mapObjectEntry)), 0);
    mapObjectEntry = BattleMapObject_GetNextEntry(mapObjectEntry);
cond:
    if (mapObjectEntry != 0) goto body;
}
