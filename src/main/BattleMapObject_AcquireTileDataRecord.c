#include "save_data.h"

extern SaveMapObjectTileData *BattleMapObject_GetTileDataRecordPool(void);

SaveMapObjectTileData *BattleMapObject_AcquireTileDataRecord(void)
{
    SaveMapObjectTileData *tileData;
    s32 i;

    tileData = BattleMapObject_GetTileDataRecordPool();
    i = 0;
    goto cond;
body:
    if (tileData->isAllocated == 0) {
        tileData->isAllocated = 1;
        return tileData;
    }
    i++;
    tileData++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
