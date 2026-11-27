#include "types.h"
extern struct { u8 pad[0x14]; s32 f14; u8 pad2[0x3c]; s32 f54; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad0[0xc0]; s32 fc0; u8 pad1[0x1b0 - 0xc4]; s32 f1b0; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
s32 MenuGraphics_GetSelectedUnit(void) {
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0) {
        s32 v;
        Battle_CopyCachedUnitOrder(&v, 0, 1);
        return v;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 == 2) return gMenuGraphicsSubDisplayTransitionOffsetX.f54;
    return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fc0;
}
