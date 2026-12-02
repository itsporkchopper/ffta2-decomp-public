#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_resource.h"

#include "menu_graphics_shared_sub_resources.h"
#include "unit.h"

extern MenuGraphicsUnitStripSlot gMenuGraphicsUnitStripSlotsAfterFirstStorage[];
extern MenuGraphicsQueuedUnitStripShift gMenuGraphicsFirstQueuedUnitStripShiftActive[MENU_GRAPHICS_QUEUED_UNIT_STRIP_SHIFT_COUNT];
extern struct {
    u8 pad00[0xc];
    s32 sharedSubResourcesEnabled;
    u8 pad10[4];
    s32 subDisplayState;
    u8 pad18[4];
    s32 field1c;
    u8 pad20[0x54 - 0x20];
    s32 requestedUnit;
} gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct {
    u8 pad00[0x10];
    s16 firstSlotX;
    u8 pad12[6];
    s16 centerSlotX;
    u8 pad1a[0x50 - 0x1a];
    s32 sameUnitRequestSuppressionEnabled;
} gMenuGraphicsLowerSubDisplayTextObjectId;

s32 MenuGraphics_RequestUnitSelection(s32 unit);
s32 MenuGraphics_QueueUnitStripSelectionScroll(s32 scrollMode, u32 requestedStepCount);
s32 MenuGraphics_ClearUnitStripScrollRequests(u32 *unitsOut);


extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern s16 gMenuGraphicsUnitStripSlotXPositionsAfterFirst[];
extern void MenuGraphics_StartSubDisplayMessageTransition(s32);
extern s32 MenuGraphics_GetSubDisplayMessageTransitionState(void);
extern s32 MenuGraphics_GetUpperSubDisplayTextTransitionState(void);
extern void MenuGraphics_InitializeState(void);
extern s32 UnitList_GetSavedSceneFilterMask(void);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, s32);
extern void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *, s32);
extern void Mem_FreeThunk(void *);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *, s32);
extern void *Battle_GetUnitTable(void);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern s32 FX_DivS32(s32, s32);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 MenuGraphics_IsUnitResourceKeyReserved(s32);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern s32 Array_ContainsPointer(s32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(s32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern void MenuGraphics_ClearStatusTextObject(void);
extern s32 MenuGraphics_GetSelectedUnit(void);
extern void MenuGraphics_RebuildStripStatusIconSelections(void);
extern s16 gMenuGraphicsFirstStripSlotXStep[];
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void Sound_PlayMenuEffect(s32);
extern float _fflt(s32);
extern float _fmul(float, float);
extern s32 _ffix(float);
extern s32 Battle_FindCachedUnitOrderIndex(s32, s32);
extern void Battle_CopyCachedUnitOrderFromStart(s32 *, s32);
extern void MenuGraphics_ResetStatusTextCache(u16 messageId);
extern void MenuGraphics_ResumeUnitStripUpdates(void);
extern s32 Unit_TestFlagSafe(u32, s32);
extern void MenuGraphics_QueueSubBg1TilePairUpdate(void);
extern void MenuGraphics_BeginUnitStripMarkerDrop(void);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 MenuGraphics_InitializeUnitStripForMode(s32 mode) {
    MenuGraphicsUnitStripSlot *stripSlot;
    u32 i;
    s32 initialStripOffsetX;
    s32 *list;
    s32 j;
    MenuGraphicsUnitResourceEntry *unitResourceEntry;
    s32 cachedOrderUnits[9];
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0) {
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
        if (gMenuGraphicsSubDisplayTransitionOffsetX.field1c != 0) {
            MenuGraphics_InitializeState();
            gMenuGraphicsSubDisplayTransitionOffsetX.field1c = 0;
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
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.lastDigitOrderPosition = 0xff;
    goto c0;
b0:
    gMenuGraphicsUnitResourceState->resources.transferSlots[i].reserved = 0;
    gMenuGraphicsUnitResourceState->resources.transferSlots[i].unitKey = 0;
    i++;
c0:
    if (i < 9) goto b0;
    switch (mode) {
    case 0:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode = 1;
        initialStripOffsetX = 0x100;
        j = UnitList_CollectUnits(UnitList_GetSavedSceneFilterMask(), 0,
            (u32 *)gMenuGraphicsCollectedUnitStripUnits, MENU_GRAPHICS_UNIT_STRIP_COLLECTED_CAPACITY);
        list = (s32 *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
        i = 0;
        ((MenuGraphicsUnitStripStorage *)list)->collected.counts.collectedUnitCount = j;
        goto c1;
    b1:
        unitResourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        unitResourceEntry->unitKey = (void *)gMenuGraphicsCollectedUnitStripUnits[i];
        unitResourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead(unitResourceEntry->unitKey, &unitResourceEntry->fileEntry, &unitResourceEntry->readByteCount, 0);
        i++;
    c1:
        if (i < ((MenuGraphicsUnitStripStorage *)list)->collected.counts.collectedUnitCount) goto b1;
        break;
    case 2:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode = 2;
        initialStripOffsetX = 0x100;
        j = UnitList_CollectUnits(7, 0,
            (u32 *)gMenuGraphicsCollectedUnitStripUnits, MENU_GRAPHICS_UNIT_STRIP_COLLECTED_CAPACITY);
        list = (s32 *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
        i = 0;
        ((MenuGraphicsUnitStripStorage *)list)->collected.counts.collectedUnitCount = j;
        goto c2;
    b2:
        unitResourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        unitResourceEntry->unitKey = (void *)gMenuGraphicsCollectedUnitStripUnits[i];
        unitResourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead(unitResourceEntry->unitKey, &unitResourceEntry->fileEntry, &unitResourceEntry->readByteCount, 0);
        i++;
    c2:
        if (i < ((MenuGraphicsUnitStripStorage *)list)->collected.counts.collectedUnitCount) goto b2;
        break;
    case 1:
        initialStripOffsetX = 0x80;
        MenuGraphics_ReleaseSprites(&gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load, 0);
        if (gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData != 0) {
            Mem_FreeThunk(gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData);
            gMenuGraphicsSharedSubObjResource5LoadPrefix.textureData = 0;
        }
        MenuGraphics_ReleaseSubObjPalette(&gMenuGraphicsSharedSubObjPaletteResource7, 0);
        if (gMenuGraphicsUnitStripObjPaletteResource.paletteData != 0) {
            Mem_FreeThunk(gMenuGraphicsUnitStripObjPaletteResource.paletteData);
            gMenuGraphicsUnitStripObjPaletteResource.paletteData = 0;
        }
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode = 0;
        list = Battle_GetUnitTable();
        j = 0;
        i = 0;
        stripSlot = 0;
        goto c3;
    b3:
        unitResourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[j];
        { s32 unit = list[i];
        if (unit != 0) {
            unitResourceEntry->unitKey = (void *)unit;
            unitResourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead((void *)unit, &unitResourceEntry->fileEntry, &unitResourceEntry->readByteCount, 0);
            if (unitResourceEntry->readBuffer == 0) {
                unitResourceEntry->unitKey = (void *)stripSlot;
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
    stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[i];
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
        { s32 wrappedUnitIndex = i - 4; u8 collectedUnitCount = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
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
        stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
        break;
    case 1:
        stripSlot->unit = cachedOrderUnits[i];
        stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
        break;
    }
    if (MenuGraphics_IsUnitResourceKeyReserved(stripSlot->unit) == 0) {
        MenuGraphicsUnitTransferSlot *s;
        MenuGraphicsUnitTransferSlot *transferSlot;
        u32 transferSlotIndex;
        transferSlotIndex = 0;

        goto c5;
    b5:
        transferSlot = &gMenuGraphicsUnitResourceState->resources.transferSlots[transferSlotIndex];
        if (transferSlot->reserved == 0) {
            transferSlot->reserved = 1;
            transferSlot->unitKey = (void *)stripSlot->unit;
            goto d5;
        }
        transferSlotIndex++;
    c5:
        if (transferSlotIndex < 9) goto b5;
    d5:
        ;
    }
    MenuGraphics_RebuildUnitStatusIconSelection(&stripSlot->statusIcons, stripSlot->unit);
n4:
    i++;
c4:
    if (i < 9) goto b4;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 2;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x1000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0x500;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0x200;
    MenuGraphics_EnableUnitAnimationAdvance();
    switch (mode) {
    case 0:
    case 2:
        MenuGraphics_SetUnitStripCountAndResetState(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount);
        break;
    case 1:
        MenuGraphics_SetUnitStripCountAndResetState(MENU_GRAPHICS_UNIT_STRIP_MARKER_COUNT);
        break;
    }
    return 1;
}
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

s32 MenuGraphics_InitializeCollectedUnitStrip(void) {
    return MenuGraphics_InitializeUnitStripForMode(0);
}

s32 MenuGraphics_InitializeBattleOrderUnitStrip(void) {
    return MenuGraphics_InitializeUnitStripForMode(1);
}

s32 MenuGraphics_InitializeClanPubUnitStrip(void) {
    return MenuGraphics_InitializeUnitStripForMode(2);
}

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 MenuGraphics_AppendUnitResourceLoad(s32 unit) {
    u32 i;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitResourceEntry *unitResourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        if (unitResourceEntry->unitKey == 0) {
            unitResourceEntry->unitKey = (void *)unit;
            unitResourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead((void *)unit, &unitResourceEntry->fileEntry, &unitResourceEntry->readByteCount, 0);
            unitResourceEntry->unitKey = (void *)unit;
            goto done;
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
done:
    if (i == 0x18) {
        return 0;
    }
    return 1;
}
#pragma opt_strength_reduction reset
#pragma opt_loop_invariants reset

#pragma opt_lifetimes off
s32 MenuGraphics_ShiftUnitStripEntries(s32 scrollMode, s32 *replacementUnits, s32 shiftWeightFx12) {
    u8 stripSlotIndex;
    MenuGraphicsUnitStripSlot *stripSlot;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState != 1) {
        return 0;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripScrollMode = scrollMode;
    switch (scrollMode) {
    case 6:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition > gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
                return 0;
            }
        } else {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition > 0x14) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = 0x14;
                return 0;
            }
        }
        break;
    case 5:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 1;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition == 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = 1;
            return 0;
        }
        break;
    }
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    switch (scrollMode) {
    case 6:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[0].unit, replacementUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[0].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(replacementUnits);
        stripSlotIndex = 0;
        goto c6;
    b6:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[stripSlotIndex];
        stripSlot->unit = replacementUnits[stripSlotIndex];
        stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
        stripSlot->drawX = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (stripSlotIndex + 1) * 2);
        stripSlot->targetX = gMenuGraphicsUnitStripFirstSlotX[stripSlotIndex];
        stripSlot->xStep = (shiftWeightFx12 * FX_DivS32(stripSlot->targetX - stripSlot->drawX, 5)) >> 12;
        MenuGraphics_RebuildUnitStatusIconSelection(&stripSlot->statusIcons, stripSlot->unit);
        stripSlotIndex++;
    c6:
        if (stripSlotIndex < 9) goto b6;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0;
        break;
    case 5:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[8].unit, replacementUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[8].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(replacementUnits);
        stripSlotIndex = 0;
        goto c5;
    b5:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[stripSlotIndex];
        stripSlot->unit = replacementUnits[stripSlotIndex];
        stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
        if (stripSlotIndex == 0) goto sk;
        stripSlot->drawX = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (stripSlotIndex - 1) * 2);
    sk:
        stripSlot->targetX = gMenuGraphicsUnitStripFirstSlotX[stripSlotIndex];
        stripSlot->xStep = (shiftWeightFx12 * FX_DivS32(stripSlot->targetX - stripSlot->drawX, 5)) >> 12;
        MenuGraphics_RebuildUnitStatusIconSelection(&stripSlot->statusIcons, stripSlot->unit);
        stripSlotIndex++;
    c5:
        if (stripSlotIndex < 9) goto b5;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0;
        break;
    }
    MenuGraphics_ClearStatusTextObject();
    return 1;
}
#pragma opt_lifetimes reset

void MenuGraphics_BeginUnitStripRecenter(s32 recenterMode) {
    switch (recenterMode) {
    case 0:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0x200;
        break;
    case 1:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0;
        break;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 2;
    MenuGraphics_ClearStatusTextObject();
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripScrollMode = 0;
}

#pragma opt_propagation off
#pragma opt_strength_reduction off
s32 MenuGraphics_RefreshUnitStripFromCachedOrder(void) {
    s32 replacementUnits[9];
    s32 selectedUnit;
    u32 stripSlotIndex;
    MenuGraphicsUnitStripSlot *stripSlot;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState != 1) {
        return 0;
    }
    selectedUnit = MenuGraphics_GetSelectedUnit();
    Battle_CopyCachedUnitOrder(replacementUnits, -4, 9);
    replacementUnits[0] = selectedUnit;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit10 == 1) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit10 = 0;
        MenuGraphics_RebuildStripStatusIconSelections();
        MenuGraphics_ClearStatusTextObject();
        MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
        return 1;
    }
    stripSlotIndex = 0;
    goto c1;
b1:
    if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[stripSlotIndex].unit, replacementUnits, 9) == 0) {
        MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[stripSlotIndex].unit);
    }
    stripSlotIndex++;
c1:
    if (stripSlotIndex < 9) goto b1;
    MenuGraphics_EnsureUnitStripTransfers(replacementUnits);
    stripSlotIndex = 0;
    goto c2;
b2:
    stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[stripSlotIndex];
    stripSlot->unit = replacementUnits[stripSlotIndex];
    stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[stripSlotIndex];
    stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
    stripSlot->drawX = stripSlotIndex == 0 ? gMenuGraphicsLowerSubDisplayTextObjectId.centerSlotX : gMenuGraphicsUnitStripSlotXPositionsAfterFirst[stripSlotIndex];
    stripSlot->targetX = stripSlotIndex == 0 ? gMenuGraphicsLowerSubDisplayTextObjectId.firstSlotX : gMenuGraphicsUnitStripFirstSlotX[stripSlotIndex];
    stripSlot->xStep = FX_DivS32(stripSlot->targetX - stripSlot->drawX, 10);
    MenuGraphics_RebuildUnitStatusIconSelection(&stripSlot->statusIcons, stripSlot->unit);
    stripSlotIndex++;
c2:
    if (stripSlotIndex < 9) goto b2;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = 1;
    MenuGraphics_BeginUnitStripRecenter(0);
    return 1;
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 MenuGraphics_RequestUnitStripScroll(s32 scrollMode) {
    s32 retainedUnitIndex;
    s32 unitListWindowStartIndex;
    u8 unitListCount;
    u8 y;
    MenuGraphicsUnitStripSlot *stripEntry;
    u8 entryIndex;
    s32 requestedStripUnits[9];
    s32 retainedStripUnitsScratch[4];
    MI_CpuFill8(requestedStripUnits, 0, 0x24);
    MI_CpuFill8(retainedStripUnitsScratch, 0, 0x10);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState != 1) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripScrollingEnabled == 0) {
        return 0;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripScrollMode = scrollMode;
    switch (scrollMode) {
    case 0:
        break;
    case 2:
    case 4:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) {
            unitListCount = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
            if (unitListCount <= 6 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition == unitListCount) {
                MenuGraphics_RequestUnitSelection(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.units[0]);
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount == 1) {
                    Sound_PlayMenuEffect(8);
                }
                return 1;
            }
            entryIndex = 0;
            unitListWindowStartIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 4;
            goto c1;
        b1:
            { s32 collectedUnitIndex = unitListWindowStartIndex + entryIndex;
            if (unitListCount > 6) goto wa;
            if (collectedUnitIndex < 0 || collectedUnitIndex >= unitListCount) goto n1;
            goto st1;
        wa:
            goto wb;
        wc:
            collectedUnitIndex += unitListCount;
        wb:
            if (collectedUnitIndex < 0) goto wc;
            goto we;
        wd:
            collectedUnitIndex -= unitListCount;
        we:
            if (collectedUnitIndex >= unitListCount) goto wd;
        st1:
            requestedStripUnits[entryIndex] = gMenuGraphicsCollectedUnitStripUnits[collectedUnitIndex]; }
        n1:
            entryIndex++;
        c1:
            if (entryIndex < 9) goto b1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount + 1) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = 1;
            }
        } else {
            entryIndex = 1;
            goto c2;
        b2:
            retainedUnitIndex = entryIndex - 1;
            retainedStripUnitsScratch[retainedUnitIndex] = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[entryIndex].unit;
            entryIndex++;
        c2:
            if (entryIndex <= 4) goto b2;
            Battle_CopyCachedUnitOrder(requestedStripUnits, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 4, 9);
            entryIndex = 0;
            goto c3;
        b3:
            requestedStripUnits[entryIndex] = retainedStripUnitsScratch[entryIndex];
            entryIndex++;
        c3:
            if (entryIndex < 4) goto b3;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition > 0x14) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = 0x14;
                return 0;
            }
        }
        break;
    case 1:
    case 3:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) {
            unitListCount = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
            if (unitListCount <= 6 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition == 1) {
                MenuGraphics_RequestUnitSelection(gMenuGraphicsCollectedUnitStripUnits[unitListCount - 1]);
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount == 1) {
                    Sound_PlayMenuEffect(8);
                }
                return 1;
            }
            entryIndex = 0;
            unitListWindowStartIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 6;
            goto c4;
        b4:
            { s32 collectedUnitIndex = unitListWindowStartIndex + entryIndex;
            if (unitListCount > 6) goto xa;
            if (collectedUnitIndex < 0 || collectedUnitIndex >= unitListCount) goto n4;
            goto st4;
        xa:
            goto xb;
        xc:
            collectedUnitIndex += unitListCount;
        xb:
            if (collectedUnitIndex < 0) goto xc;
            goto xe;
        xd:
            collectedUnitIndex -= unitListCount;
        xe:
            if (collectedUnitIndex >= unitListCount) goto xd;
        st4:
            requestedStripUnits[entryIndex] = gMenuGraphicsCollectedUnitStripUnits[collectedUnitIndex]; }
        n4:
            entryIndex++;
        c4:
            if (entryIndex < 9) goto b4;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 1;
            if ((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition & 0xff) == 0) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
            }
        } else {
            entryIndex = 0;
            retainedStripUnitsScratch[0] = 0;
            goto c5;
        b5:
            retainedUnitIndex = entryIndex + 1;
            retainedStripUnitsScratch[retainedUnitIndex] = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[entryIndex].unit;
            entryIndex++;
        c5:
            if (entryIndex < 4) goto b5;
            Battle_CopyCachedUnitOrder(requestedStripUnits, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 6, 9);
            entryIndex = 0;
            goto c6;
        b6:
            if (retainedStripUnitsScratch[entryIndex] != 0) {
                requestedStripUnits[entryIndex] = retainedStripUnitsScratch[entryIndex];
            }
            entryIndex++;
        c6:
            if (entryIndex < 4) goto b6;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 1;
            if ((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition & 0xff) == 0) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = 1;
                return 0;
            }
        }
        break;
    }
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    gMenuGraphicsSubDisplayTransitionOffsetX.requestedUnit = requestedStripUnits[4];
    switch (scrollMode) {
    case 0:
        break;
    case 2:
    case 4:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[0].unit, requestedStripUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[0].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(requestedStripUnits);
        entryIndex = 0;
        goto c7;
    b7:
        stripEntry = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[entryIndex];
        stripEntry->unit = requestedStripUnits[entryIndex];
        stripEntry->alternateSpriteVariant = (Unit_GetProperty(stripEntry->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
        stripEntry->drawX = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (entryIndex + 1) * 2);
        stripEntry->targetX = gMenuGraphicsUnitStripFirstSlotX[entryIndex];
        if ((u8)(entryIndex + 253) <= 1) {
            stripEntry->xStep = FX_DivS32((stripEntry->targetX - stripEntry->drawX) << 1, 10);
        } else {
            stripEntry->xStep = FX_DivS32(stripEntry->targetX - stripEntry->drawX, 10);
        }
        MenuGraphics_RebuildUnitStatusIconSelection(&stripEntry->statusIcons, stripEntry->unit);
        entryIndex++;
    c7:
        if (entryIndex < 9) goto b7;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0x200;
        if (scrollMode == 4) {
            entryIndex = 0;
            goto c8;
        b8:
            { s32 stripEntryByteOffset = entryIndex * 0x30;
            u8 *stripXStepBase = (u8 *)gMenuGraphicsFirstStripSlotXStep;
            *(s16 *)(stripXStepBase + stripEntryByteOffset) = _ffix(_fmul(_fflt(*(s16 *)(stripXStepBase + stripEntryByteOffset)), 2.0f)); }
            entryIndex++;
        c8:
            if (entryIndex < 9) goto b8;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = _ffix(_fmul(_fflt(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12), 2.0f));
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = _ffix(_fmul(_fflt(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12), 2.0f));
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.displayRestoreDelayCount = 10;
        }
        break;
    case 1:
    case 3:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[8].unit, requestedStripUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[8].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(requestedStripUnits);
        entryIndex = 0;
        goto c9;
    b9:
        stripEntry = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[entryIndex];
        stripEntry->unit = requestedStripUnits[entryIndex];
        stripEntry->alternateSpriteVariant = (Unit_GetProperty(stripEntry->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
        if (entryIndex == 0) goto sk;
        stripEntry->drawX = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (entryIndex - 1) * 2);
    sk:
        stripEntry->targetX = gMenuGraphicsUnitStripFirstSlotX[entryIndex];
        if ((u8)(entryIndex + 252) <= 1) {
            stripEntry->xStep = FX_DivS32((stripEntry->targetX - stripEntry->drawX) << 1, 10);
        } else {
            stripEntry->xStep = FX_DivS32(stripEntry->targetX - stripEntry->drawX, 10);
        }
        MenuGraphics_RebuildUnitStatusIconSelection(&stripEntry->statusIcons, stripEntry->unit);
        entryIndex++;
    c9:
        if (entryIndex < 9) goto b9;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0x200;
        if (scrollMode == 3) {
            entryIndex = 0;
            goto c10;
        b10:
            { s32 stripEntryByteOffset = entryIndex * 0x30;
            u8 *stripXStepBase = (u8 *)gMenuGraphicsFirstStripSlotXStep;
            *(s16 *)(stripXStepBase + stripEntryByteOffset) = _ffix(_fmul(_fflt(*(s16 *)(stripXStepBase + stripEntryByteOffset)), 2.0f)); }
            entryIndex++;
        c10:
            if (entryIndex < 9) goto b10;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = _ffix(_fmul(_fflt(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12), 2.0f));
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = _ffix(_fmul(_fflt(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12), 2.0f));
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.displayRestoreDelayCount = 10;
        }
        break;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.packed |= 6;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.orderDigitsEnabled = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.packed |= 9;
    return 1;
}
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset

#pragma opt_loop_invariants off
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
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 0) {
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
        if (i < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto body;
    out:
        if (i >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) {
            return 0;
        }
        i++;
    }
    selectionDelta = (s8)(i - gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition);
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
#pragma opt_loop_invariants reset

#pragma opt_propagation off
s32 MenuGraphics_RequestFirstCachedOrderUnit(void) {
    s32 firstCachedUnit; s32 requestResult; s32 requestedUnit;
    Battle_CopyCachedUnitOrderFromStart(&firstCachedUnit, 1);
    requestedUnit = firstCachedUnit;
    gMenuGraphicsLowerSubDisplayTextObjectId.sameUnitRequestSuppressionEnabled = 0;
    requestResult = MenuGraphics_RequestUnitSelection(requestedUnit);
    gMenuGraphicsLowerSubDisplayTextObjectId.sameUnitRequestSuppressionEnabled = 1;
    return requestResult;
}
#pragma opt_propagation reset

#pragma opt_lifetimes off
s32 MenuGraphics_QueueUnitStripSelectionScroll(s32 scrollMode, u32 requestedStepCount) {
    u8 shiftStepIndex;
    u8 unitEntryIndex;
    s32 unitListIndex;
    MenuGraphicsQueuedUnitStripShift *shiftRequest;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    MenuGraphics_ClearUnitStripScrollRequests(0);
    shiftStepIndex = 0;
    goto cond;
body:
    if (shiftStepIndex == MENU_GRAPHICS_QUEUED_UNIT_STRIP_SHIFT_COUNT) {
        return shiftStepIndex;
    }
    shiftRequest = &gMenuGraphicsFirstQueuedUnitStripShiftActive[shiftStepIndex];
    shiftRequest->active = 1;
    shiftRequest->scrollMode = scrollMode;
    MI_CpuFill8(shiftRequest->units, 0, 0x24);
    if (scrollMode == 6) {
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) {
            unitEntryIndex = 0;
            goto c1;
        b1:
            unitListIndex = shiftStepIndex + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 4 + unitEntryIndex);
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount > 6) goto wa;
            if (unitListIndex < 0 || unitListIndex >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto n1;
            goto st1;
        wa:
            goto wb;
        wc:
            unitListIndex += gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
        wb:
            if (unitListIndex < 0) goto wc;
            goto we;
        wd:
            unitListIndex -= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
        we:
            if (unitListIndex >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto wd;
        st1:
            shiftRequest->units[unitEntryIndex] = gMenuGraphicsCollectedUnitStripUnits[unitListIndex];
        n1:
            unitEntryIndex++;
        c1:
            if (unitEntryIndex < 9) goto b1;
        } else {
            Battle_CopyCachedUnitOrder(shiftRequest->units, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 4 + shiftStepIndex, 9);
        }
    } else {
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) {
            unitEntryIndex = 0;
            goto c2;
        b2:
            unitListIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 6 + unitEntryIndex;
            unitListIndex = unitListIndex - shiftStepIndex;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount > 6) goto xa;
            if (unitListIndex < 0 || unitListIndex >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto n2;
            goto st2;
        xa:
            goto xb;
        xc:
            unitListIndex += gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
        xb:
            if (unitListIndex < 0) goto xc;
            goto xe;
        xd:
            unitListIndex -= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount;
        xe:
            if (unitListIndex >= gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto xd;
        st2:
            shiftRequest->units[unitEntryIndex] = gMenuGraphicsCollectedUnitStripUnits[unitListIndex];
        n2:
            unitEntryIndex++;
        c2:
            if (unitEntryIndex < 9) goto b2;
        } else {
            Battle_CopyCachedUnitOrder(shiftRequest->units, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 6 - shiftStepIndex, 9);
        }
    }
    shiftRequest->shiftStepCount = requestedStepCount;
    shiftRequest->shiftStepIndex = shiftStepIndex;
    shiftStepIndex++;
cond:
    if (shiftStepIndex < requestedStepCount) goto body;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.scrollIndicatorsEnabled = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitDetailsEnabled = 0;
    MenuGraphics_ResetStatusTextCache(0);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.statusDisplayEnabled = 0;
    return requestedStepCount;
}
#pragma opt_lifetimes reset

#pragma opt_propagation off
#pragma opt_lifetimes off
s32 MenuGraphics_ClearUnitStripScrollRequests(u32 *unitsOut) {
    u8 i;
    s32 hadActiveRequest = 0;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    i = 0;
    goto c1;
b1:
    if (gMenuGraphicsFirstQueuedUnitStripShiftActive[i].active == 1) hadActiveRequest = 1;
    gMenuGraphicsFirstQueuedUnitStripShiftActive[i].active = 0;
    i++;
c1:
    if (i < MENU_GRAPHICS_QUEUED_UNIT_STRIP_SHIFT_COUNT) goto b1;
    if (unitsOut != 0) {
        i = 0;
        goto c2;
    b2:
        unitsOut[i] = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[i].unit;
        i++;
    c2:
        if (i < 9) goto b2;
    }
    return hadActiveRequest;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset

static inline BOOL IsTransitionUnitEnemySide(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
static inline BOOL IsTransitionUnitGuest(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void MenuGraphics_StartUnitStripUnitListTransition(u32 *unitList, s32 unitCount, u8 allowPreview) {
    MenuGraphicsUnitListTransition *transition = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitListTransition;
    u32 centerUnit;
    s32 i;
    MenuGraphicsTransitionUnitFlags *unitFlagSlot;
    centerUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[4].unit;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) return;
    MenuGraphics_ResumeUnitStripUpdates();
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    transition->transitionPending = 1;
    transition->transitionUnitCount = unitCount;
    i = 0;
    goto cond;
body:
    if (unitList[i] == 0) {
        transition->transitionPending = 0;
        return;
    }
    transition->transitionUnits[i] = unitList[i];
    if (IsTransitionUnitEnemySide(unitList[i])) {
        transition->unitFlags[i].enemySide = 1;
        unitFlagSlot = &transition->unitFlags[i];
    } else {
        transition->unitFlags[i].enemySide = 0;
        unitFlagSlot = &transition->unitFlags[i];
    }
    if (IsTransitionUnitGuest(unitList[i])) {
        unitFlagSlot->guest = 1;
    } else {
        unitFlagSlot->guest = 0;
    }
    if (Unit_TestFlagSafe(unitList[i], 1) != 0) {
        transition->unitFlags[i].knockedOut = 1;
        transition->unitFlags[i].unitFlag9 = 0;
    } else if (Unit_TestFlagSafe(unitList[i], 9) != 0) {
        transition->unitFlags[i].knockedOut = 0;
        transition->unitFlags[i].unitFlag9 = 1;
    } else {
        transition->unitFlags[i].knockedOut = 0;
        transition->unitFlags[i].unitFlag9 = 0;
    }
    unitFlagSlot->previewEnabled = allowPreview;
    { u32 listUnit = unitList[i]; if (listUnit == centerUnit) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit10 = 1;
    }}
    i++;
cond:
    if (i < unitCount) goto body;
    Battle_CopyCachedUnitOrder(transition->replacementUnits, -4, MENU_GRAPHICS_UNIT_STRIP_SLOT_COUNT);
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 MenuGraphics_BeginUnitStripExit(void) {
    u32 i;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState != 1) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitStripSlot *stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[i];
        if (i == 8) {
            stripSlot->unit = 0;
        } else {
            stripSlot->unit = gMenuGraphicsUnitStripSlotsAfterFirstStorage[i].unit;
            stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
        }
        stripSlot->drawX = gMenuGraphicsUnitStripSlotXPositionsAfterFirst[i];
        stripSlot->targetX = -0x32;
        stripSlot->xStep = FX_DivS32(-0x100, 0x19);
    }
    i++;
cond:
    if (i < 9) goto body;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 4;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x1000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0x500;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0x200;
    MenuGraphics_QueueSubBg1TilePairUpdate();
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.orderDigitsEnabled = 0;
    MenuGraphics_ResetStatusTextCache(0);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitDetailsEnabled = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.statusDisplayEnabled = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.scrollIndicatorsEnabled = 0;
    MenuGraphics_BeginUnitStripMarkerDrop();
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    return 1;
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
