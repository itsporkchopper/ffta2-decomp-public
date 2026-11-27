#include "types.h"
extern u8 *Battle_GetContext(void);
extern void BattleVisual_ReleaseArrowFrame(u8 *);
extern void MI_CpuFill8(u8 *, u32, u32);
void Battle_ClearArrowFrameAndInstances(void)
{
    if (*(u16 *)(Battle_GetContext() + 0xc5e0) == 0) return;
    BattleVisual_ReleaseArrowFrame(Battle_GetContext() + 0xc5e0);
    MI_CpuFill8(Battle_GetContext() + 0xc5e0, 0, 0x148);
}
