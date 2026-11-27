#include "types.h"
extern void MenuGraphics_DrawAndAdvanceSubDisplayTransitions(void);
extern struct { u8 pad[0x864]; u32 pad2 : 6; u32 a : 1; u32 b : 1; u32 c : 1; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u32 pad[5]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;

void MenuGraphics_DrawSharedSubDisplay(void)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.a == 1 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.c == 0) {
        if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 != 9) return;
    }
    if ((u32)(gMenuGraphicsSubDisplayTransitionOffsetX.f14 - 10) <= 1) return;
    MenuGraphics_DrawAndAdvanceSubDisplayTransitions();
}
