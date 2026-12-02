#include "save_data.h"
extern SaveMapObjectTileData *BattleMapObject_GetTileDataRecordPool(void);
extern s32 BattleMapObject_CompareGroupEntryIndices(SaveMapObjectTileData **, SaveMapObjectTileData **);
extern void MATH_QSort(void *, u32, u32, void *, u32);
#pragma opt_lifetimes off
void BattleMapObject_ReindexGroupEntries(u32 groupId)
{
    SaveMapObjectTileData *groupTileData[8];
    SaveMapObjectTileData *tileData = BattleMapObject_GetTileDataRecordPool();
    s32 i, groupRecordCount;
    groupRecordCount = i = 0;
    goto c1;
b1:
    if (tileData->isAllocated != 0 && tileData->groupId == groupId) {
        groupTileData[groupRecordCount++] = tileData;
    }
    i++;
    tileData++;
c1:
    if (i < 0x18) goto b1;
    MATH_QSort(groupTileData, groupRecordCount, 4, BattleMapObject_CompareGroupEntryIndices, 0);
    i = 0;
    goto c2;
b2:
    groupTileData[i]->groupIndex = (u8)i;
    i++;
c2:
    if (i < groupRecordCount) goto b2;
}
