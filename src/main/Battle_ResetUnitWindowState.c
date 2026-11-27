#include "types.h"
extern u8 gBattlePendingUnitWindowSelectionStorage;
extern u8 gBattleFirstUnitWindowSelectionDescriptor[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void Battle_ResetUnitWindowState(void)
{
    gBattlePendingUnitWindowSelectionStorage = 0;
    MI_CpuFill8(gBattleFirstUnitWindowSelectionDescriptor, 0, 0x20);
}
