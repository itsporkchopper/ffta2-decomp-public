#include "types.h"
typedef struct { u32 unit; s16 drawX; u8 p6[4]; s16 targetX; s16 xStep; u8 pe[2]; u8 f10[0x1d]; u8 alternateSpriteVariant : 1; u8 pad[2]; } MenuGraphicsUnitStripRecenterSlotView;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { MenuGraphicsUnitStripRecenterSlotView stripSlots[9]; s32 stripState; u8 pad[0x6c0 - 0x1b4]; u8 selectedOrderPosition; u8 pad2[0x15]; u8 stripDisplayMode; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Battle_FindCachedUnitOrderIndex(s32, s32);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern s32 Array_ContainsPointer(u32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(u32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern u32 Unit_GetProperty(u32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, u32);
extern void MenuGraphics_BeginUnitStripRecenter(s32);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
s32 MenuGraphics_RecenterUnitOrderStrip(s32 unitToCenter) {
    s32 replacementUnits[9];
    s32 cachedOrderIndex;
    s32 stripSlotIndex;
    MI_CpuFill8(replacementUnits, 0, 0x24);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState != 1) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) {
        return 0;
    }
    cachedOrderIndex = 0;
    if (unitToCenter != 0) {
        cachedOrderIndex = Battle_FindCachedUnitOrderIndex(unitToCenter, 0);
        if (cachedOrderIndex == -1) cachedOrderIndex = 0;
    }
    Battle_CopyCachedUnitOrder(replacementUnits, cachedOrderIndex - 4, 9);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = cachedOrderIndex + 1;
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
    {
        MenuGraphicsUnitStripRecenterSlotView *stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex];
        stripSlot->unit = replacementUnits[stripSlotIndex];
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].alternateSpriteVariant = (Unit_GetProperty(replacementUnits[stripSlotIndex], 8) & 1) != 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].targetX = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].drawX = gMenuGraphicsUnitStripFirstSlotX[stripSlotIndex];
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].xStep = FX_DivS32(gMenuGraphicsUnitStripFirstSlotX[stripSlotIndex] - gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].drawX, 10);
    MenuGraphics_RebuildUnitStatusIconSelection(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].f10, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[stripSlotIndex].unit);
    stripSlotIndex++;
c2:
    if (stripSlotIndex < 9) goto b2;
    MenuGraphics_BeginUnitStripRecenter(1);
    return 1;
}
