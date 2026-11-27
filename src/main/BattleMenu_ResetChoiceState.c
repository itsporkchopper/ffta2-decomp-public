#include "types.h"
extern u8 gBattleMenuFirstRememberedChoiceValue[];
extern u8 gBattleMenuChoiceConfiguration[];
extern u8 gBattleMenuRetainedChoiceState[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void BattleMenu_ResetChoiceState(void)
{
    MI_CpuFill8(gBattleMenuFirstRememberedChoiceValue, 0, 0x34);
    MI_CpuFill8(gBattleMenuChoiceConfiguration, 0, 0x14);
    MI_CpuFill8(gBattleMenuRetainedChoiceState, 0, 8);
}
