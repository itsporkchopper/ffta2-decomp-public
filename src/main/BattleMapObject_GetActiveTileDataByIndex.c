#include "save_data.h"

extern SaveMapObjectTileData *BattleMapObject_GetTileDataRecordPool(void);

SaveMapObjectTileData *BattleMapObject_GetActiveTileDataByIndex(s32 recordIndex)
{
    SaveMapObjectTileData *tileDataRecordPool;

    tileDataRecordPool = BattleMapObject_GetTileDataRecordPool();
    if (recordIndex < 0) {
        recordIndex = 0;
    } else if (recordIndex > 0x17) {
        recordIndex = 0x17;
    }
    if (tileDataRecordPool[recordIndex].isAllocated == 0) return 0;
    return &tileDataRecordPool[recordIndex];
}
