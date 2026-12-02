#include "save_data.h"

extern SaveMapObjectTileData *BattleMapObject_GetActiveTileDataByIndex(s32 recordIndex);
extern void BattleMapObject_UnlinkByTileData(SaveMapObjectTileData *tileData);
extern void BattleMapObject_TryClearTileData(void *tileData);

void BattleMapObject_RemoveAndTryClearTileDataByIndex(s32 recordIndex)
{
    SaveMapObjectTileData *tileData = BattleMapObject_GetActiveTileDataByIndex(recordIndex);

    if (tileData == 0) {
        return;
    }
    BattleMapObject_UnlinkByTileData(tileData);
    BattleMapObject_TryClearTileData(tileData);
}
