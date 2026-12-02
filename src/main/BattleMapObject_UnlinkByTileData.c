#include "battle_context.h"
#include "save_data.h"
extern BattleContext *Battle_GetContext(void);
extern void *BattleMapObject_GetEntryListHead(void *);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *);
extern void *BattleMapObject_GetNextEntry(void *);
extern void BattleMapObject_UnlinkEntry(void *, void *);
void BattleMapObject_UnlinkByTileData(SaveMapObjectTileData *targetTileData)
{
    SaveMapObjectTileData *tileData;
    void *entry = BattleMapObject_GetEntryListHead(Battle_GetContext()->mapObjectManager);
    goto cond;
body:
    tileData = BattleMapObject_GetTileData(entry);
    if (tileData == targetTileData) {
        BattleMapObject_UnlinkEntry(Battle_GetContext()->mapObjectManager, entry);
        return;
    }
    entry = BattleMapObject_GetNextEntry(entry);
cond:
    if (entry != 0) goto body;
}
