#include "types.h"

extern s32 BattleMapObject_GetActiveTileDataByIndex();
extern void BattleMapObject_UnlinkByTileData(void);
extern void BattleMapObject_TryClearTileData(s32 a);

void BattleMapObject_RemoveAndTryClearTileDataByIndex(void)
{
    s32 r = BattleMapObject_GetActiveTileDataByIndex();

    if (r == 0) {
        return;
    }
    BattleMapObject_UnlinkByTileData();
    BattleMapObject_TryClearTileData(r);
}
