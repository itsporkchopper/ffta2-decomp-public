#include "save_data.h"
typedef struct { u32 f0, f4, f8, fc, f10; } E;
extern SaveMapObjectTileData *BattleMapObject_GetTileDataRecordPool(void);
void BattleMapObject_CountActiveEntriesByGroup(u8 *groupOneCountOut, u8 *groupTwoCountOut, u8 *groupOneCountCopyOut)
{
    SaveMapObjectTileData *tileData = BattleMapObject_GetTileDataRecordPool();
    u8 groupOneCount;
    u8 groupTwoCount;
    s32 i;
    i = groupOneCount = groupTwoCount = 0;
    goto cond;
body:
    if (tileData->isAllocated != 0) {
        if (tileData->groupId != 1) {
            if (tileData->groupId == 2) groupTwoCount++;
        } else {
            groupOneCount++;
        }
    }
    i++;
    tileData++;
cond:
    if (i < 0x18) goto body;
    *groupOneCountOut = groupOneCount;
    *groupTwoCountOut = groupTwoCount;
    *groupOneCountCopyOut = groupOneCount;
}
