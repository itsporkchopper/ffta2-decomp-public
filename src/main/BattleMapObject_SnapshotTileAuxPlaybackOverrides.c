#include "types.h"

typedef struct {
    u32 pad : 17;
    u32 b17 : 1;
    u32 b18 : 1;
} W;

extern W *BattleMapObject_GetActiveTileDataByIndex(s32 i);

void BattleMapObject_SnapshotTileAuxPlaybackOverrides(void)
{
    s32 i;
    W *w;

    i = 0;
    goto cond;
body:
    w = BattleMapObject_GetActiveTileDataByIndex(i);
    if (w != 0) {
        w->b18 = w->b17;
    }
    i++;
cond:
    if (i < 0x18) goto body;
}
