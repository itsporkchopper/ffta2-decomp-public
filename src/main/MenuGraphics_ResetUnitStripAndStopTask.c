#include "types.h"
extern struct { u8 pad[0x860]; u32 f860; u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u32 pad[5]; u32 f14; u32 pad2; u32 f1c; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
extern void MenuGraphics_SetUnitStripCountAndResetState(u32);
extern void Task_Kill(u32);
void MenuGraphics_ResetUnitStripAndStopTask(void)
{
    MenuGraphics_EnableUnitAnimationAdvance();
    MenuGraphics_SetUnitStripCountAndResetState(0x14);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f7 = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f0 = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f3 = 1;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f860 != 0) {
        Task_Kill(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f860);
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f860 = 0;
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f1c != 0) {
        gMenuGraphicsSubDisplayTransitionOffsetX.f14 = 6;
    }
}
