#include "types.h"
typedef struct { u8 active; u8 pad[3]; s32 scrollMode; s32 units[9]; u8 shiftStepCount; u8 shiftStepIndex; u8 pad2[2]; } MenuGraphicsQueuedUnitStripShiftRequest;
extern struct { u8 pad[0xc]; s32 sharedSubResourcesEnabled; u8 pad2[4]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern MenuGraphicsQueuedUnitStripShiftRequest gMenuGraphicsFirstQueuedUnitStripShiftActive[];
typedef struct { u8 pad[0x6c0]; u8 selectedOrderPosition; u8 pad2[0x15]; u8 stripDisplayMode; u8 pad3[0x95]; u8 collectedUnitCount; u8 pad4[0xf7]; u32 stripControlFlags; } MenuGraphicsUnitStripSelectionScrollPrefixView;
extern MenuGraphicsUnitStripSelectionScrollPrefixView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s32 gMenuGraphicsCollectedUnitStripUnits[];
extern void MenuGraphics_ClearUnitStripScrollRequests(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern void MenuGraphics_ResetStatusTextCache(s32);
#pragma opt_lifetimes off
s32 MenuGraphics_QueueUnitStripSelectionScroll(s32 scrollMode, u32 requestedStepCount) {
    u8 shiftStepIndex;
    u8 unitEntryIndex;
    s32 unitListIndex;
    MenuGraphicsQueuedUnitStripShiftRequest *shiftRequest;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    MenuGraphics_ClearUnitStripScrollRequests(0);
    shiftStepIndex = 0;
    goto cond;
body:
    if (shiftStepIndex == 0x18) {
        return shiftStepIndex;
    }
    shiftRequest = &gMenuGraphicsFirstQueuedUnitStripShiftActive[shiftStepIndex];
    shiftRequest->active = 1;
    shiftRequest->scrollMode = scrollMode;
    MI_CpuFill8(shiftRequest->units, 0, 0x24);
    if (scrollMode == 6) {
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) {
            unitEntryIndex = 0;
            goto c1;
        b1:
            unitListIndex = shiftStepIndex + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 4 + unitEntryIndex);
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount > 6) goto wa;
            if (unitListIndex < 0 || unitListIndex >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto n1;
            goto st1;
        wa:
            goto wb;
        wc:
            unitListIndex += gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount;
        wb:
            if (unitListIndex < 0) goto wc;
            goto we;
        wd:
            unitListIndex -= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount;
        we:
            if (unitListIndex >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto wd;
        st1:
            shiftRequest->units[unitEntryIndex] = gMenuGraphicsCollectedUnitStripUnits[unitListIndex];
        n1:
            unitEntryIndex++;
        c1:
            if (unitEntryIndex < 9) goto b1;
        } else {
            Battle_CopyCachedUnitOrder(shiftRequest->units, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 4 + shiftStepIndex, 9);
        }
    } else {
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) {
            unitEntryIndex = 0;
            goto c2;
        b2:
            unitListIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 6 + unitEntryIndex;
            unitListIndex = unitListIndex - shiftStepIndex;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount > 6) goto xa;
            if (unitListIndex < 0 || unitListIndex >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto n2;
            goto st2;
        xa:
            goto xb;
        xc:
            unitListIndex += gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount;
        xb:
            if (unitListIndex < 0) goto xc;
            goto xe;
        xd:
            unitListIndex -= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount;
        xe:
            if (unitListIndex >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto xd;
        st2:
            shiftRequest->units[unitEntryIndex] = gMenuGraphicsCollectedUnitStripUnits[unitListIndex];
        n2:
            unitEntryIndex++;
        c2:
            if (unitEntryIndex < 9) goto b2;
        } else {
            Battle_CopyCachedUnitOrder(shiftRequest->units, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 6 - shiftStepIndex, 9);
        }
    }
    shiftRequest->shiftStepCount = requestedStepCount;
    shiftRequest->shiftStepIndex = shiftStepIndex;
    shiftStepIndex++;
cond:
    if (shiftStepIndex < requestedStepCount) goto body;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripControlFlags &= ~8;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripControlFlags &= ~4;
    MenuGraphics_ResetStatusTextCache(0);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripControlFlags &= ~2;
    return requestedStepCount;
}
