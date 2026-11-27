#include "types.h"

typedef struct {
    u32 pad : 16;
    u32 f : 1;
} W;

extern W *func_020bcacc(void);

W *BattleMapObject_GetActiveTileDataByIndex(s32 i)
{
    W *p;

    p = func_020bcacc();
    if (i < 0) {
        i = 0;
    } else if (i > 0x17) {
        i = 0x17;
    }
    if (p[i].f == 0) return 0;
    return &p[i];
}
