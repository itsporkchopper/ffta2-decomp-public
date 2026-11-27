#include "types.h"
extern struct { u8 pad[0x14]; s32 subDisplayState; u8 pad2[0x3c]; s32 requestedUnit; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad0[0xc0]; s32 selectedUnit; u8 pad1[0x1b0 - 0xc4]; s32 stripState; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
s32 MenuGraphics_GetSelectedUnit(void) {
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0) {
        s32 cachedOrderUnit;
        Battle_CopyCachedUnitOrder(&cachedOrderUnit, 0, 1);
        return cachedOrderUnit;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState == 2) return gMenuGraphicsSubDisplayTransitionOffsetX.requestedUnit;
    return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedUnit;
}
