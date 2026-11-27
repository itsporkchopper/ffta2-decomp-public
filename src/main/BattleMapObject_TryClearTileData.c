#include "types.h"

typedef struct {
    u32 pad : 9;
    s32 f : 1;
} W;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern W *SaveData_GetSecondaryBlockThunk(void);

void BattleMapObject_TryClearTileData(void *p)
{
    if (SaveData_GetSecondaryBlockThunk()->f) return;
    if (p == 0) return;
    MI_CpuFill8(p, 0, 4);
}
