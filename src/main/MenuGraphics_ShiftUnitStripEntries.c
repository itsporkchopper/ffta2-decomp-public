#include "types.h"
typedef struct { s32 unit; s16 drawX; s16 drawY; u16 yVelocity; s16 targetX; s16 xStep; u8 pad[2]; u8 statusIconState[0x1c]; u8 affineIndex; u8 alternateSpriteVariant : 1; u8 pad3[2]; } MenuGraphicsUnitStripShiftSlotView;
typedef struct { MenuGraphicsUnitStripShiftSlotView stripSlots[9]; s32 stripState; s32 stripScrollMode; s32 primaryScaleFx12; s32 primaryScaleStepFx12; s32 secondaryScaleFx12; s32 secondaryScaleStepFx12; u8 pad[0x6c0 - 0x1c8]; u8 selectedOrderPosition; u8 pad2[0x15]; u8 stripDisplayMode; u8 pad3[0x95]; u8 collectedUnitCount; } MenuGraphicsUnitStripShiftStateView;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern MenuGraphicsUnitStripShiftStateView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern s32 Array_ContainsPointer(s32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(s32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern s32 Unit_GetProperty(s32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, s32);
extern void MenuGraphics_ClearStatusTextObject(void);
#pragma opt_lifetimes off
s32 MenuGraphics_ShiftUnitStripEntries(s32 scrollMode, s32 *replacementUnits, s32 shiftWeightFx12) {
    u8 stripSlotIndex;
    MenuGraphicsUnitStripShiftSlotView *stripSlot;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState != 1) {
        return 0;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripScrollMode = scrollMode;
    switch (scrollMode) {
    case 6:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition > gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount;
                return 0;
            }
        } else {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition > 0x14) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = 0x14;
                return 0;
            }
        }
        break;
    case 5:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 1;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition == 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = 1;
            return 0;
        }
        break;
    }
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    switch (scrollMode) {
    case 6:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[0].unit, replacementUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[0].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(replacementUnits);
        stripSlotIndex = 0;
        goto c6;
    b6:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex];
        stripSlot->unit = replacementUnits[stripSlotIndex];
        stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & 1) != 0;
        stripSlot->drawX = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (stripSlotIndex + 1) * 2);
        stripSlot->targetX = gMenuGraphicsUnitStripFirstSlotX[stripSlotIndex];
        stripSlot->xStep = (shiftWeightFx12 * FX_DivS32(stripSlot->targetX - stripSlot->drawX, 5)) >> 12;
        MenuGraphics_RebuildUnitStatusIconSelection(stripSlot->statusIconState, stripSlot->unit);
        stripSlotIndex++;
    c6:
        if (stripSlotIndex < 9) goto b6;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12 = 0;
        break;
    case 5:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[8].unit, replacementUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[8].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(replacementUnits);
        stripSlotIndex = 0;
        goto c5;
    b5:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex];
        stripSlot->unit = replacementUnits[stripSlotIndex];
        stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & 1) != 0;
        if (stripSlotIndex == 0) goto sk;
        stripSlot->drawX = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (stripSlotIndex - 1) * 2);
    sk:
        stripSlot->targetX = gMenuGraphicsUnitStripFirstSlotX[stripSlotIndex];
        stripSlot->xStep = (shiftWeightFx12 * FX_DivS32(stripSlot->targetX - stripSlot->drawX, 5)) >> 12;
        MenuGraphics_RebuildUnitStatusIconSelection(stripSlot->statusIconState, stripSlot->unit);
        stripSlotIndex++;
    c5:
        if (stripSlotIndex < 9) goto b5;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12 = 0;
        break;
    }
    MenuGraphics_ClearStatusTextObject();
    return 1;
}
