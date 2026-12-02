#include "save_data.h"

typedef struct { u32 f0, f4, f8, fc, f10; } E;
extern void BattleMapObject_RemoveEntriesAtTile(void *, u32, u32);
extern void BattleMapObject_CountActiveEntriesByGroup(u8 *, u8 *, u8 *);
extern SaveMapObjectTileData *BattleMapObject_FindFirstIndexedTileRecordInGroup(u32);
extern E *BattleMapObject_FindEntryByKey(void *, SaveMapObjectTileData *);
extern SaveMapObjectTileData *BattleMapObject_UnlinkEntry(void *, E *);
extern void BattleMapObject_TryClearTileData(SaveMapObjectTileData *);
extern void BattleMapObject_ReindexGroupEntries(u32);
extern SaveMapObjectTileData *BattleMapObject_AcquireTileDataRecord(void);
extern E *BattleMapObject_CreateForTileData(void *, SaveMapObjectTileData *);
E *BattleMapObject_CreateOrReplaceTileEntry(void *mapObjectContext, u32 auxSelector, u32 tileX, u32 tileY, u32 isGroupTwo)
{
    u8 groupOneCount, groupTwoCount, groupOneCountCopy;
    SaveMapObjectTileData *tileData;
    SaveMapObjectTileData *evictedTileData;
    u8 n;
    E *mapObjectEntry;
    BattleMapObject_RemoveEntriesAtTile(mapObjectContext, tileX, tileY);
    BattleMapObject_CountActiveEntriesByGroup(&groupOneCount, &groupTwoCount, &groupOneCountCopy);
    if (isGroupTwo != 0) {
        if (groupTwoCount >= 8) {
            evictedTileData = BattleMapObject_FindFirstIndexedTileRecordInGroup(2);
            BattleMapObject_UnlinkEntry(mapObjectContext, BattleMapObject_FindEntryByKey(mapObjectContext, evictedTileData));
            BattleMapObject_TryClearTileData(evictedTileData);
            BattleMapObject_ReindexGroupEntries(2);
        }
    } else {
        if (groupOneCount >= 8) {
            evictedTileData = BattleMapObject_FindFirstIndexedTileRecordInGroup(1);
            BattleMapObject_UnlinkEntry(mapObjectContext, BattleMapObject_FindEntryByKey(mapObjectContext, evictedTileData));
            BattleMapObject_TryClearTileData(evictedTileData);
            BattleMapObject_ReindexGroupEntries(1);
        }
    }
    BattleMapObject_CountActiveEntriesByGroup(&groupOneCount, &groupTwoCount, &groupOneCountCopy);
    tileData = BattleMapObject_AcquireTileDataRecord();
    if (isGroupTwo != 0) {
        tileData->groupId = 2;
        tileData->groupIndex = groupTwoCount;
    } else {
        tileData->groupId = 1;
        tileData->groupIndex = groupOneCount;
    }
    tileData->tileX = tileX;
    tileData->tileY = tileY;
    tileData->auxPlaybackSelector = (u8)auxSelector;
    tileData->auxPlaybackOverride = 0;
    tileData->auxPlaybackOverrideSnapshot = 0;
    tileData->unk_bits24 = 0;
    mapObjectEntry = BattleMapObject_CreateForTileData(mapObjectContext, tileData);
    if (isGroupTwo != 0) {
        BattleMapObject_ReindexGroupEntries(2);
    } else {
        BattleMapObject_ReindexGroupEntries(1);
    }
    return mapObjectEntry;
}
