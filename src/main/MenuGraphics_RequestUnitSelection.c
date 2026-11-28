#include "types.h"
#pragma opt_loop_invariants off
extern struct { u8 pad[0xc]; s32 sharedSubResourcesEnabled; u8 pad2[4]; s32 subDisplayState; u8 pad3[0x3c]; s32 requestedUnit; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad[0x50]; s32 sameUnitRequestSuppressionEnabled; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern struct { u8 pad[0x6c0]; u8 selectedOrderPosition; u8 pad2[0x15]; u8 stripDisplayMode; u8 pad3[0x95]; u8 collectedUnitCount; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s32 gMenuGraphicsCollectedUnitStripUnits[];
extern s32 MenuGraphics_GetSelectedUnit(void);
extern void MenuGraphics_ClearStatusTextObject(void);
extern s32 Battle_FindCachedUnitOrderIndex(s32, s32);
extern s32 MenuGraphics_QueueUnitStripSelectionScroll(s32, s32);
s32 MenuGraphics_RequestUnitSelection(s32 requestedUnit) {
    s32 i;
    s32 selectionDelta;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsLowerSubDisplayTextObjectId.sameUnitRequestSuppressionEnabled != 0) {
        if (requestedUnit == MenuGraphics_GetSelectedUnit()) {
            return 0;
        }
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.requestedUnit = requestedUnit;
    MenuGraphics_ClearStatusTextObject();
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 0) {
        i = Battle_FindCachedUnitOrderIndex(requestedUnit, 0) + 1;
        if (i > 0x14 || i == 0) {
            i = 1;
        }
    } else {
        s32 collectedUnit;
        i = 0;
        goto cond;
    body:
        collectedUnit = gMenuGraphicsCollectedUnitStripUnits[i]; if (collectedUnit == requestedUnit) goto out;
        i++;
    cond:
        if (i < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto body;
    out:
        if (i >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) {
            return 0;
        }
        i++;
    }
    selectionDelta = (s8)(i - gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition);
    if (selectionDelta == 0) {
        return 1;
    }
    if (selectionDelta > 0) {
        if (MenuGraphics_QueueUnitStripSelectionScroll(6, selectionDelta & 0xff) != 0) {
            return 1;
        }
    } else {
        if (MenuGraphics_QueueUnitStripSelectionScroll(5, -selectionDelta & 0xff) != 0) {
            return 1;
        }
    }
    return 0;
}
