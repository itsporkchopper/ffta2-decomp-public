#include "save_data.h"
extern void *BattleMapObject_GetEntryListHead(void *);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *);
extern void *BattleMapObject_FindNextEntryAtTile(void *, u32, u32);
void *BattleMapObject_FindFirstEntryAtTile(void *mapObjectContext, u32 tileX, u32 tileY)
{
    void *entryListHead = BattleMapObject_GetEntryListHead(mapObjectContext);
    SaveMapObjectTileData *tileData;
    if (entryListHead == 0) return 0;
    tileData = BattleMapObject_GetTileData(entryListHead);
    if (tileX == tileData->tileX && tileY == tileData->tileY) return entryListHead;
    return BattleMapObject_FindNextEntryAtTile(entryListHead, tileX, tileY);
}
