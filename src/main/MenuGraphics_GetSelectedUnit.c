#include "menu_graphics_unit_strip_storage.h"
extern struct { u8 pad[0x14]; s32 subDisplayState; u8 pad2[0x3c]; s32 requestedUnit; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
s32 MenuGraphics_GetSelectedUnit(void) {
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0) {
        s32 cachedOrderUnit;
        Battle_CopyCachedUnitOrder(&cachedOrderUnit, 0, 1);
        return cachedOrderUnit;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState == 2) return gMenuGraphicsSubDisplayTransitionOffsetX.requestedUnit;
    return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[MENU_GRAPHICS_UNIT_STRIP_CENTER_SLOT].unit;
}
