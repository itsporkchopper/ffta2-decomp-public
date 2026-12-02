#include "save_data.h"
extern void *BattleMapObject_GetNextEntry(void *);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *);
void *BattleMapObject_FindNextEntryAtTile(void *mapObjectEntry, u32 tileX, u32 tileY)
{
    void *candidateEntry = BattleMapObject_GetNextEntry(mapObjectEntry);
    goto cond;
body:
    {
        SaveMapObjectTileData *tileData = BattleMapObject_GetTileData(candidateEntry);
        if (tileX == tileData->tileX && tileY == tileData->tileY) return candidateEntry;
    }
    candidateEntry = BattleMapObject_GetNextEntry(candidateEntry);
cond:
    if (candidateEntry != 0) goto body;
    return 0;
}
