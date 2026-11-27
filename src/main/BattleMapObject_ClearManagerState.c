#include "types.h"
extern void MI_CpuFill8(void *, u32, u32);
void BattleMapObject_ClearManagerState(void *p)
{
    MI_CpuFill8(p, 0, 0x1e4);
}
