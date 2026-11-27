#include "types.h"

typedef struct {
    u32 pad : 16;
    u32 f : 1;
} W;

extern W *BattleMapObject_GetTileDataRecordPool(void);

W *BattleMapObject_AcquireTileDataRecord(void)
{
    W *p;
    s32 i;

    p = BattleMapObject_GetTileDataRecordPool();
    i = 0;
    goto cond;
body:
    if (p->f == 0) {
        p->f = 1;
        return p;
    }
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
