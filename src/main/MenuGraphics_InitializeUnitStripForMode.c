#include "types.h"
typedef struct { s32 unit; s16 drawX; s16 drawY; u16 yVelocity; s16 targetX; s16 xStep; u8 pad[2]; u8 statusIconState[0x1c]; u8 affineIndex; u8 alternateSpriteVariant : 1; u8 pad3[2]; } MenuGraphicsUnitStripSetupSlotView;
typedef struct { MenuGraphicsUnitStripSetupSlotView stripSlots[9]; s32 stripState; s32 f1b4; s32 primaryScaleFx12; s32 primaryScaleStepFx12; s32 secondaryScaleFx12; s32 secondaryScaleStepFx12; u8 pad[0x6c0 - 0x1c8]; u8 selectedOrderPosition; u8 lastDigitOrderPosition; u8 pad2[0x14]; u8 stripDisplayMode; u8 pad3[0x95]; u8 collectedUnitCount; } MenuGraphicsUnitStripSetupStateView;
typedef struct { u8 pad[0x2e0]; s32 unitKey; s32 fileHandle; s32 readByteCount; s32 readBuffer; u8 pad2[0x2f4 - 0x2f0]; } MenuGraphicsUnitResourceReadEntryView;
typedef struct { u8 reserved; u8 pad[3]; s32 unitKey; u8 pad2[8]; } MenuGraphicsUnitTransferSlotPrefixView;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 subDisplayState; u8 pad3[4]; s32 f1c; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern MenuGraphicsUnitStripSetupStateView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u8 pad[0x90]; MenuGraphicsUnitResourceReadEntryView unitResourceEntries[0x18]; } *gMenuGraphicsUnitResourceState;
extern s32 gMenuGraphicsCollectedUnitStripUnits[];
extern u8 gMenuGraphicsSharedSubObjResource8LoadPrefix[];
extern struct { u8 pad[0x18]; void *f18; } gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern u8 gMenuGraphicsSharedSubObjPaletteResource7[];
extern struct { u8 pad[0x14]; void *f14; } gMenuGraphicsUnitStripObjPaletteResource;
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern s16 gMenuGraphicsUnitStripSlotXPositionsAfterFirst[];
extern void MenuGraphics_StartSubDisplayMessageTransition(s32);
extern s32 MenuGraphics_GetSubDisplayMessageTransitionState(void);
extern s32 MenuGraphics_GetUpperSubDisplayTextTransitionState(void);
extern void MenuGraphics_InitializeState(void);
extern s32 UnitList_GetSavedSceneFilterMask(void);
extern s32 UnitList_CollectUnits(s32, s32, void *, s32);
extern s32 MenuGraphics_BeginUnitResourceRead(s32, void *, void *, s32);
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void Mem_FreeThunk(void *);
extern void MenuGraphics_ReleaseSubObjPalette(void *, s32);
extern void *Battle_GetUnitTable(void);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern s32 FX_DivS32(s32, s32);
extern s32 Unit_GetProperty(s32, s32);
extern s32 MenuGraphics_IsUnitResourceKeyReserved(s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, s32);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
extern void MenuGraphics_SetUnitStripCountAndResetState(s32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 MenuGraphics_InitializeUnitStripForMode(s32 mode) {
    MenuGraphicsUnitStripSetupSlotView *stripSlot;
    u32 i;
    s32 initialStripOffsetX;
    s32 *list;
    s32 j;
    MenuGraphicsUnitResourceReadEntryView *unitResourceEntry;
    s32 cachedOrderUnits[9];
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0) {
        return 0;
    }
    switch (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState) {
    case 0:
        MenuGraphics_StartSubDisplayMessageTransition(0);
        return 0;
    case 1:
        if (MenuGraphics_GetSubDisplayMessageTransitionState() == 2) {
            gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 5;
            *(s16 *)((u8 *)&gMenuGraphicsSubDisplayTransitionOffsetX + 2) = -30;
        }
        return 0;
    case 2:
    case 3:
        if (MenuGraphics_GetUpperSubDisplayTextTransitionState() == 2) {
            gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 5;
            *(s16 *)((u8 *)&gMenuGraphicsSubDisplayTransitionOffsetX + 2) = -30;
        }
        return 0;
    case 4:
    case 5:
        return 0;
    case 6:
        if (gMenuGraphicsSubDisplayTransitionOffsetX.f1c != 0) {
            MenuGraphics_InitializeState();
            gMenuGraphicsSubDisplayTransitionOffsetX.f1c = 0;
        }
        break;
    case 12:
        MenuGraphics_InitializeState();
        initialStripOffsetX = 0;
        break;
    case 13:
        MenuGraphics_InitializeState();
        break;
    default:
        return 1;
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 7;
    i = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.lastDigitOrderPosition = 0xff;
    goto c0;
b0:
    ((MenuGraphicsUnitTransferSlotPrefixView *)*(u8 **)&gMenuGraphicsUnitResourceState)[i].reserved = 0;
    ((MenuGraphicsUnitTransferSlotPrefixView *)*(u8 **)&gMenuGraphicsUnitResourceState)[i].unitKey = 0;
    i++;
c0:
    if (i < 9) goto b0;
    switch (mode) {
    case 0:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode = 1;
        initialStripOffsetX = 0x100;
        j = UnitList_CollectUnits(UnitList_GetSavedSceneFilterMask(), 0, gMenuGraphicsCollectedUnitStripUnits, 0x18);
        list = (s32 *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
        i = 0;
        ((MenuGraphicsUnitStripSetupStateView *)list)->collectedUnitCount = j;
        goto c1;
    b1:
        unitResourceEntry = &gMenuGraphicsUnitResourceState->unitResourceEntries[i];
        unitResourceEntry->unitKey = gMenuGraphicsCollectedUnitStripUnits[i];
        unitResourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead(unitResourceEntry->unitKey, &unitResourceEntry->fileHandle, &unitResourceEntry->readByteCount, 0);
        i++;
    c1:
        if (i < ((MenuGraphicsUnitStripSetupStateView *)list)->collectedUnitCount) goto b1;
        break;
    case 2:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode = 2;
        initialStripOffsetX = 0x100;
        j = UnitList_CollectUnits(7, 0, gMenuGraphicsCollectedUnitStripUnits, 0x18);
        list = (s32 *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
        i = 0;
        ((MenuGraphicsUnitStripSetupStateView *)list)->collectedUnitCount = j;
        goto c2;
    b2:
        unitResourceEntry = &gMenuGraphicsUnitResourceState->unitResourceEntries[i];
        unitResourceEntry->unitKey = gMenuGraphicsCollectedUnitStripUnits[i];
        unitResourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead(unitResourceEntry->unitKey, &unitResourceEntry->fileHandle, &unitResourceEntry->readByteCount, 0);
        i++;
    c2:
        if (i < ((MenuGraphicsUnitStripSetupStateView *)list)->collectedUnitCount) goto b2;
        break;
    case 1:
        initialStripOffsetX = 0x80;
        MenuGraphics_ReleaseSprites(gMenuGraphicsSharedSubObjResource8LoadPrefix, 0);
        if (gMenuGraphicsSharedSubObjResource5LoadPrefix.f18 != 0) {
            Mem_FreeThunk(gMenuGraphicsSharedSubObjResource5LoadPrefix.f18);
            gMenuGraphicsSharedSubObjResource5LoadPrefix.f18 = 0;
        }
        MenuGraphics_ReleaseSubObjPalette(gMenuGraphicsSharedSubObjPaletteResource7, 0);
        if (gMenuGraphicsUnitStripObjPaletteResource.f14 != 0) {
            Mem_FreeThunk(gMenuGraphicsUnitStripObjPaletteResource.f14);
            gMenuGraphicsUnitStripObjPaletteResource.f14 = 0;
        }
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode = 0;
        list = Battle_GetUnitTable();
        j = 0;
        i = 0;
        stripSlot = 0;
        goto c3;
    b3:
        unitResourceEntry = &gMenuGraphicsUnitResourceState->unitResourceEntries[j];
        { s32 unit = list[i];
        if (unit != 0) {
            unitResourceEntry->unitKey = unit;
            unitResourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead(unit, &unitResourceEntry->fileHandle, &unitResourceEntry->readByteCount, 0);
            if (unitResourceEntry->readBuffer == 0) {
                unitResourceEntry->unitKey = (s32)stripSlot;
            } else {
                j = (j + 1) & 0xff;
            }
        } }
        i++;
    c3:
        if (i < 0x12) goto b3;
        Battle_CopyCachedUnitOrder(cachedOrderUnits, -4, 9);
        break;
    }
    i = 0;
    goto c4;
b4:
    stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSlots[i];
    stripSlot->drawX = initialStripOffsetX + gMenuGraphicsUnitStripSlotXPositionsAfterFirst[i];
    if (stripSlot->drawX > 0x1f0) {
        stripSlot->drawX = 0x1f0;
    }
    stripSlot->drawY = 0xb8;
    stripSlot->targetX = gMenuGraphicsUnitStripFirstSlotX[i];
    stripSlot->xStep = FX_DivS32(0xb8 - 0x1b8, 0x19);
    if (i == 0) goto n4;
    switch (mode) {
    case 0:
    case 2:
        { s32 wrappedUnitIndex = i - 4; u8 collectedUnitCount = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount;
        if (collectedUnitCount > 6) goto wa;
        if (wrappedUnitIndex < 0 || wrappedUnitIndex >= collectedUnitCount) goto n4;
        goto st;
    wa:
        goto wb;
    wc:
        wrappedUnitIndex += collectedUnitCount;
    wb:
        if (wrappedUnitIndex < 0) goto wc;
        goto we;
    wd:
        wrappedUnitIndex -= collectedUnitCount;
    we:
        if (wrappedUnitIndex >= collectedUnitCount) goto wd;
    st:
        stripSlot->unit = gMenuGraphicsCollectedUnitStripUnits[wrappedUnitIndex];
        stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & 1) != 0; }
        break;
    case 1:
        stripSlot->unit = cachedOrderUnits[i];
        stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & 1) != 0;
        break;
    }
    if (MenuGraphics_IsUnitResourceKeyReserved(stripSlot->unit) == 0) {
        MenuGraphicsUnitTransferSlotPrefixView *s;
        MenuGraphicsUnitTransferSlotPrefixView *transferSlot;
        u32 transferSlotIndex;
        transferSlotIndex = 0;

        goto c5;
    b5:
        transferSlot = &((MenuGraphicsUnitTransferSlotPrefixView *)*(u8 **)&gMenuGraphicsUnitResourceState)[transferSlotIndex];
        if (transferSlot->reserved == 0) {
            transferSlot->reserved = 1;
            transferSlot->unitKey = stripSlot->unit;
            goto d5;
        }
        transferSlotIndex++;
    c5:
        if (transferSlotIndex < 9) goto b5;
    d5:
        ;
    }
    MenuGraphics_RebuildUnitStatusIconSelection(stripSlot->statusIconState, stripSlot->unit);
n4:
    i++;
c4:
    if (i < 9) goto b4;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 2;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleFx12 = 0x1000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = 0x500;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleFx12 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12 = 0x200;
    MenuGraphics_EnableUnitAnimationAdvance();
    switch (mode) {
    case 0:
    case 2:
        MenuGraphics_SetUnitStripCountAndResetState(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount);
        break;
    case 1:
        MenuGraphics_SetUnitStripCountAndResetState(0x14);
        break;
    }
    return 1;
}
