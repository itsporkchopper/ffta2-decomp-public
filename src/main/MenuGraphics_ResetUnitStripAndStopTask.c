#include "types.h"
extern struct { u8 pad[0x860]; u32 f860; u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1; } data_02130510;
extern struct { u32 pad[5]; u32 f14; u32 pad2; u32 f1c; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
extern void MenuGraphics_SetUnitStripCountAndResetState(u32);
extern void Task_Kill(u32);
void MenuGraphics_ResetUnitStripAndStopTask(void)
{
    MenuGraphics_EnableUnitAnimationAdvance();
    MenuGraphics_SetUnitStripCountAndResetState(0x14);
    data_02130510.f7 = 0;
    data_02130510.f0 = 1;
    data_02130510.f3 = 1;
    if (data_02130510.f860 != 0) {
        Task_Kill(data_02130510.f860);
        data_02130510.f860 = 0;
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f1c != 0) {
        gMenuGraphicsSubDisplayTransitionOffsetX.f14 = 6;
    }
}
