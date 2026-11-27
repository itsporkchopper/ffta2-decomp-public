#include "types.h"
extern u8 data_021298ac;
extern u8 gBattleFirstUnitWindowSelectionDescriptor[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void Battle_ResetUnitWindowState(void)
{
    data_021298ac = 0;
    MI_CpuFill8(gBattleFirstUnitWindowSelectionDescriptor, 0, 0x20);
}
