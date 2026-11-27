#include "types.h"
extern void MI_CpuFill8(void *, s32, s32);
extern s32 BattleVisual_RunUnitHideAndDropEffects(s32, s32, void *, s32);
s32 BattleVisual_RunActionListUnitEffects(s32 a, s32 b, s32 c)
{
    u32 buf;
    MI_CpuFill8(&buf, 0, 4);
    return BattleVisual_RunUnitHideAndDropEffects(a, b, &buf, c);
}
