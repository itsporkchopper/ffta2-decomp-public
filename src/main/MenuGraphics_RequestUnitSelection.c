#include "types.h"
#pragma opt_loop_invariants off
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; u8 pad3[0x3c]; s32 f54; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad[0x50]; s32 f50; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern struct { u8 pad[0x6c0]; u8 f6c0; u8 pad2[0x15]; u8 f6d6; u8 pad3[0x95]; u8 f76c; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s32 gMenuGraphicsCollectedUnitStripUnits[];
extern s32 MenuGraphics_GetSelectedUnit(void);
extern void MenuGraphics_ClearStatusTextObject(void);
extern s32 Battle_FindCachedUnitOrderIndex(s32, s32);
extern s32 MenuGraphics_QueueUnitStripSelectionScroll(s32, s32);
s32 MenuGraphics_RequestUnitSelection(s32 a) {
    s32 i;
    s32 d;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) {
        return 0;
    }
    if (gMenuGraphicsLowerSubDisplayTextObjectId.f50 != 0) {
        if (a == MenuGraphics_GetSelectedUnit()) {
            return 0;
        }
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.f54 = a;
    MenuGraphics_ClearStatusTextObject();
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d6 == 0) {
        i = Battle_FindCachedUnitOrderIndex(a, 0) + 1;
        if (i > 0x14 || i == 0) {
            i = 1;
        }
    } else {
        s32 w;
        i = 0;
        goto cond;
    body:
        w = gMenuGraphicsCollectedUnitStripUnits[i]; if (w == a) goto out;
        i++;
    cond:
        if (i < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76c) goto body;
    out:
        if (i >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76c) {
            return 0;
        }
        i++;
    }
    d = (s8)(i - gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0);
    if (d == 0) {
        return 1;
    }
    if (d > 0) {
        if (MenuGraphics_QueueUnitStripSelectionScroll(6, d & 0xff) != 0) {
            return 1;
        }
    } else {
        if (MenuGraphics_QueueUnitStripSelectionScroll(5, -d & 0xff) != 0) {
            return 1;
        }
    }
    return 0;
}
