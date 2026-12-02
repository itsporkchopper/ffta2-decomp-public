#include "menu_graphics_unit_strip_storage.h"
extern struct { u32 pad[5]; u32 subDisplayState; u32 pad2; u32 unitResourcePreloadComplete; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
void MenuGraphics_ResetUnitStripAndStopTask(void)
{
    MenuGraphics_EnableUnitAnimationAdvance();
    MenuGraphics_SetUnitStripCountAndResetState(MENU_GRAPHICS_UNIT_STRIP_MARKER_COUNT);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit7 = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.orderDigitsEnabled = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.scrollIndicatorsEnabled = 1;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.previewTaskHandle != 0) {
        Task_Kill(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.previewTaskHandle);
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.previewTaskHandle = 0;
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.unitResourcePreloadComplete != 0) {
        gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 6;
    }
}
