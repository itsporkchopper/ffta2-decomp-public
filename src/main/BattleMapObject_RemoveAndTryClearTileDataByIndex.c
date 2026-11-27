#include "types.h"

extern s32 func_020ba37c();
extern void BattleMapObject_UnlinkByTileData(void);
extern void BattleMapObject_TryClearTileData(s32 a);

void BattleMapObject_RemoveAndTryClearTileDataByIndex(void)
{
    s32 r = func_020ba37c();

    if (r == 0) {
        return;
    }
    BattleMapObject_UnlinkByTileData();
    BattleMapObject_TryClearTileData(r);
}
