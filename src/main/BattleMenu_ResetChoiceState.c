#include "types.h"
extern u8 data_02131130[];
extern u8 data_0213111c[];
extern u8 gBattleMenuRetainedChoiceState[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void BattleMenu_ResetChoiceState(void)
{
    MI_CpuFill8(data_02131130, 0, 0x34);
    MI_CpuFill8(data_0213111c, 0, 0x14);
    MI_CpuFill8(gBattleMenuRetainedChoiceState, 0, 8);
}
