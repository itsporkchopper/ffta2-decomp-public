#include "save_data.h"
typedef struct { u32 f0, f4, f8, fc, f10; } E;
extern SaveMapObjectTileData *BattleMapObject_GetTileDataRecordPool(void);
SaveMapObjectTileData *BattleMapObject_FindFirstIndexedTileRecordInGroup(u32 groupId)
{
    SaveMapObjectTileData *tileData = BattleMapObject_GetTileDataRecordPool();
    s32 i = 0;
    goto cond;
body:
    if (tileData->isAllocated != 0 && tileData->groupId == groupId && tileData->groupIndex == 0) return tileData;
    i++;
    tileData++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
