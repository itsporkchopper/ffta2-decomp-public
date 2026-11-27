#include "types.h"

typedef struct {
    u32 pad : 16;
    u32 f : 1;
} W;

extern W *BattleMapObject_GetTileDataRecordPool(void);

s32 BattleMapObject_CountAllocatedTileDataRecords(void)
{
    W *p;
    s32 i;
    s32 n;

    p = BattleMapObject_GetTileDataRecordPool();
    n = 0;
    i = 0;
    goto cond;
body:
    i++;
    if (p->f) n++;
    p++;
cond:
    if (i < 0x18) goto body;
    return n;
}
