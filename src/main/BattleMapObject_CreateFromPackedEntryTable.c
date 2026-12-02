#include "battle_context.h"
#include "save_data.h"

typedef struct { u8 auxPlaybackSelector, tileX, tileY, d; } PackedMapObjectEntry;
typedef struct { u8 pad[0x24]; PackedMapObjectEntry entries[8]; } PackedMapObjectEntryTable;

extern SaveMapObjectTileData *BattleMapObject_AcquireTileDataRecord(void);
extern BattleContext *Battle_GetContext(void);
extern void BattleMapObject_CreateForTileData(u8 *mapObjectContext, SaveMapObjectTileData *k);

static inline void blk(PackedMapObjectEntry *entry)
{
    SaveMapObjectTileData *tileData = BattleMapObject_AcquireTileDataRecord();
    tileData->auxPlaybackOverride = 0;
    tileData->auxPlaybackOverrideSnapshot = 0;
    tileData->auxPlaybackSelector = entry->auxPlaybackSelector;
    tileData->tileX = entry->tileX;
    tileData->tileY = entry->tileY;
    tileData->unk_bits24 = entry->d;
    tileData->groupId = 0;
    BattleMapObject_CreateForTileData(Battle_GetContext()->mapObjectManager, tileData);
}

void BattleMapObject_CreateFromPackedEntryTable(PackedMapObjectEntryTable *entryDataHeader)
{
    if (entryDataHeader->entries[0].auxPlaybackSelector != 0) blk(&entryDataHeader->entries[0]);
    if (entryDataHeader->entries[1].auxPlaybackSelector != 0) blk(&entryDataHeader->entries[1]);
    if (entryDataHeader->entries[2].auxPlaybackSelector != 0) blk(&entryDataHeader->entries[2]);
    if (entryDataHeader->entries[3].auxPlaybackSelector != 0) blk(&entryDataHeader->entries[3]);
    if (entryDataHeader->entries[4].auxPlaybackSelector != 0) blk(&entryDataHeader->entries[4]);
    if (entryDataHeader->entries[5].auxPlaybackSelector != 0) blk(&entryDataHeader->entries[5]);
    if (entryDataHeader->entries[6].auxPlaybackSelector != 0) blk(&entryDataHeader->entries[6]);
    if (entryDataHeader->entries[7].auxPlaybackSelector != 0) blk(&entryDataHeader->entries[7]);
}
