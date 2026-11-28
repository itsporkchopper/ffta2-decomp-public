#include "types.h"
#pragma opt_propagation off
typedef struct { s32 unit; s16 drawX; s16 drawY; u16 yVelocity; s16 targetX; s16 xStep; u8 pad[2]; u8 statusIconState[0x1c]; u8 affineIndex; u8 alternateSpriteVariant : 1; u8 pad3[2]; } MenuGraphicsUnitStripRefreshSlotView;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
typedef struct { MenuGraphicsUnitStripRefreshSlotView stripSlots[9]; s32 stripState; u8 pad[0x6c0 - 0x1b4]; u8 selectedOrderPosition; u8 pad2[0x864 - 0x6c1]; u32 pad3 : 10; u32 b10 : 1; u32 pad4 : 21; } MenuGraphicsUnitStripCachedOrderRefreshView;
extern MenuGraphicsUnitStripCachedOrderRefreshView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u8 pad[0x10]; s16 firstSlotX; u8 pad2[6]; s16 centerSlotX; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern s16 gMenuGraphicsUnitStripSlotXPositionsAfterFirst[];
extern s32 MenuGraphics_GetSelectedUnit(void);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern void MenuGraphics_RebuildStripStatusIconSelections(void);
extern void MenuGraphics_ClearStatusTextObject(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern s32 Array_ContainsPointer(s32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(s32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern s32 Unit_GetProperty(s32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, s32);
extern void MenuGraphics_BeginUnitStripRecenter(s32);
#pragma opt_strength_reduction off
s32 MenuGraphics_RefreshUnitStripFromCachedOrder(void) {
    s32 replacementUnits[9];
    s32 selectedUnit;
    u32 stripSlotIndex;
    MenuGraphicsUnitStripRefreshSlotView *stripSlot;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState != 1) {
        return 0;
    }
    selectedUnit = MenuGraphics_GetSelectedUnit();
    Battle_CopyCachedUnitOrder(replacementUnits, -4, 9);
    replacementUnits[0] = selectedUnit;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b10 == 1) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b10 = 0;
        MenuGraphics_RebuildStripStatusIconSelections();
        MenuGraphics_ClearStatusTextObject();
        MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
        return 1;
    }
    stripSlotIndex = 0;
    goto c1;
b1:
    if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].unit, replacementUnits, 9) == 0) {
        MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].unit);
    }
    stripSlotIndex++;
c1:
    if (stripSlotIndex < 9) goto b1;
    MenuGraphics_EnsureUnitStripTransfers(replacementUnits);
    stripSlotIndex = 0;
    goto c2;
b2:
    stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex];
    stripSlot->unit = replacementUnits[stripSlotIndex];
    stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex];
    stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & 1) != 0;
    stripSlot->drawX = stripSlotIndex == 0 ? gMenuGraphicsLowerSubDisplayTextObjectId.centerSlotX : gMenuGraphicsUnitStripSlotXPositionsAfterFirst[stripSlotIndex];
    stripSlot->targetX = stripSlotIndex == 0 ? gMenuGraphicsLowerSubDisplayTextObjectId.firstSlotX : gMenuGraphicsUnitStripFirstSlotX[stripSlotIndex];
    stripSlot->xStep = FX_DivS32(stripSlot->targetX - stripSlot->drawX, 10);
    MenuGraphics_RebuildUnitStatusIconSelection(stripSlot->statusIconState, stripSlot->unit);
    stripSlotIndex++;
c2:
    if (stripSlotIndex < 9) goto b2;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = 1;
    MenuGraphics_BeginUnitStripRecenter(0);
    return 1;
}
