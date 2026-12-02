#include "save_data.h"

typedef struct { u32 f0, f4, f8, fc, f10; } E;
s32 BattleMapObject_CompareGroupEntryIndices(SaveMapObjectTileData **leftSlot, SaveMapObjectTileData **rightSlot)
{
    SaveMapObjectTileData *leftTileData = *leftSlot;
    SaveMapObjectTileData *rightTileData = *rightSlot;
    if (leftTileData->groupIndex < rightTileData->groupIndex) return -1;
    if (leftTileData->groupIndex > rightTileData->groupIndex) return 1;
    return 0;
}
