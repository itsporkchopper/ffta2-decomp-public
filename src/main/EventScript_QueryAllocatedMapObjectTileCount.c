#include "types.h"
extern s32 BattleMapObject_CountAllocatedTileDataRecords();
s32 EventScript_QueryAllocatedMapObjectTileCount()
{
    return BattleMapObject_CountAllocatedTileDataRecords();
}
