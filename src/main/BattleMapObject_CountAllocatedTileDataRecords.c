#include "types.h"

typedef struct {
    u32 pad : 16;
    u32 f : 1;
} W;

extern W *func_020bcacc(void);

s32 BattleMapObject_CountAllocatedTileDataRecords(void)
{
    W *p;
    s32 i;
    s32 n;

    p = func_020bcacc();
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
