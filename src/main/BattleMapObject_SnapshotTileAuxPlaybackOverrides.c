#include "save_data.h"

extern SaveMapObjectTileData *BattleMapObject_GetActiveTileDataByIndex(s32 i);

void BattleMapObject_SnapshotTileAuxPlaybackOverrides(void)
{
    s32 i;
    SaveMapObjectTileData *tileData;

    i = 0;
    goto cond;
body:
    tileData = BattleMapObject_GetActiveTileDataByIndex(i);
    if (tileData != 0) {
        tileData->auxPlaybackOverrideSnapshot = tileData->auxPlaybackOverride;
    }
    i++;
cond:
    if (i < 0x18) goto body;
}
