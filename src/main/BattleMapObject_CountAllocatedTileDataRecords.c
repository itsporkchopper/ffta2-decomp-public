#include "save_data.h"

extern SaveMapObjectTileData *BattleMapObject_GetTileDataRecordPool(void);

s32 BattleMapObject_CountAllocatedTileDataRecords(void)
{
    SaveMapObjectTileData *tileData;
    s32 i;
    s32 allocatedCount;

    tileData = BattleMapObject_GetTileDataRecordPool();
    allocatedCount = 0;
    i = 0;
    goto cond;
body:
    i++;
    if (tileData->isAllocated) allocatedCount++;
    tileData++;
cond:
    if (i < 0x18) goto body;
    return allocatedCount;
}
