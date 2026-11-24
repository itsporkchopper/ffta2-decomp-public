#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);

void BattleSlot_ClearRecord(void *battleSlot)
{
    if (battleSlot == 0) return;
    MI_CpuFill8(battleSlot, 0, 0x48);
}
