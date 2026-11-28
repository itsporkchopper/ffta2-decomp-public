#include "types.h"
typedef struct { s32 unit; s16 drawX; s16 drawY; u16 yVelocity; s16 targetX; s16 xStep; u8 pad[2]; u8 sub[0x1c]; u8 affineIndex; u8 alternateSpriteVariant : 1; u8 pad3[2]; } MenuGraphicsUnitStripEntryView;
typedef struct { MenuGraphicsUnitStripEntryView stripEntries[9]; s32 stripState; s32 stripScrollMode; s32 primarySpriteScaleFx12; s32 primaryScaleStepFx12; s32 secondarySpriteScaleFx12; s32 secondaryScaleStepFx12; u8 pad[0x6c0 - 0x1c8]; u8 selectedOrderPosition; u8 pad2[0x14]; u8 displayRestoreDelayCount; u8 stripDisplayMode; u8 pad3[0x1d]; s32 firstCollectedUnit; u8 pad4[0x76c - 0x6f8]; u8 availableUnitCount; u8 pad5[0x864 - 0x76d]; u32 stripControlFlags; } MenuGraphicsUnitStripScrollStateView;
extern struct { u8 pad[0xc]; s32 sharedSubResourcesEnabled; u8 pad2[4]; s32 subDisplayState; u8 pad3[0x3c]; s32 requestedUnit; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern MenuGraphicsUnitStripScrollStateView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s32 gMenuGraphicsCollectedUnitStripUnits[];
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern s16 gMenuGraphicsFirstStripSlotXStep[];
extern void MI_CpuFill8(void *, s32, s32);
extern s32 MenuGraphics_RequestUnitSelection(s32);
extern void Sound_PlayMenuEffect(s32);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern s32 Array_ContainsPointer(s32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(s32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern s32 Unit_GetProperty(s32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, s32);
extern float _fflt(s32);
extern float _fmul(float, float);
extern s32 _ffix(float);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 MenuGraphics_RequestUnitStripScroll(s32 scrollMode) {
    s32 retainedUnitIndex;
    s32 unitListWindowStartIndex;
    u8 unitListCount;
    u8 y;
    MenuGraphicsUnitStripEntryView *stripEntry;
    u8 entryIndex;
    s32 requestedStripUnits[9];
    s32 retainedStripUnitsScratch[4];
    MI_CpuFill8(requestedStripUnits, 0, 0x24);
    MI_CpuFill8(retainedStripUnitsScratch, 0, 0x10);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState != 1) {
        return 0;
    }
    if (((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripControlFlags << 27) >> 31) == 0) {
        return 0;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripScrollMode = scrollMode;
    switch (scrollMode) {
    case 0:
        break;
    case 2:
    case 4:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) {
            unitListCount = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.availableUnitCount;
            if (unitListCount <= 6 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition == unitListCount) {
                MenuGraphics_RequestUnitSelection(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.firstCollectedUnit);
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.availableUnitCount == 1) {
                    Sound_PlayMenuEffect(8);
                }
                return 1;
            }
            entryIndex = 0;
            unitListWindowStartIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 4;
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
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.availableUnitCount + 1) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = 1;
            }
        } else {
            entryIndex = 1;
            goto c2;
        b2:
            retainedUnitIndex = entryIndex - 1;
            retainedStripUnitsScratch[retainedUnitIndex] = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[entryIndex].unit;
            entryIndex++;
        c2:
            if (entryIndex <= 4) goto b2;
            Battle_CopyCachedUnitOrder(requestedStripUnits, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 4, 9);
            entryIndex = 0;
            goto c3;
        b3:
            requestedStripUnits[entryIndex] = retainedStripUnitsScratch[entryIndex];
            entryIndex++;
        c3:
            if (entryIndex < 4) goto b3;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition > 0x14) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = 0x14;
                return 0;
            }
        }
        break;
    case 1:
    case 3:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) {
            unitListCount = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.availableUnitCount;
            if (unitListCount <= 6 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition == 1) {
                MenuGraphics_RequestUnitSelection(gMenuGraphicsCollectedUnitStripUnits[unitListCount - 1]);
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.availableUnitCount == 1) {
                    Sound_PlayMenuEffect(8);
                }
                return 1;
            }
            entryIndex = 0;
            unitListWindowStartIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 6;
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
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 1;
            if ((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition & 0xff) == 0) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.availableUnitCount;
            }
        } else {
            entryIndex = 0;
            retainedStripUnitsScratch[0] = 0;
            goto c5;
        b5:
            retainedUnitIndex = entryIndex + 1;
            retainedStripUnitsScratch[retainedUnitIndex] = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[entryIndex].unit;
            entryIndex++;
        c5:
            if (entryIndex < 4) goto b5;
            Battle_CopyCachedUnitOrder(requestedStripUnits, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 6, 9);
            entryIndex = 0;
            goto c6;
        b6:
            if (retainedStripUnitsScratch[entryIndex] != 0) {
                requestedStripUnits[entryIndex] = retainedStripUnitsScratch[entryIndex];
            }
            entryIndex++;
        c6:
            if (entryIndex < 4) goto b6;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 1;
            if ((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition & 0xff) == 0) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition = 1;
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
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[0].unit, requestedStripUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[0].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(requestedStripUnits);
        entryIndex = 0;
        goto c7;
    b7:
        stripEntry = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[entryIndex];
        stripEntry->unit = requestedStripUnits[entryIndex];
        stripEntry->alternateSpriteVariant = (Unit_GetProperty(stripEntry->unit, 8) & 1) != 0;
        stripEntry->drawX = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (entryIndex + 1) * 2);
        stripEntry->targetX = gMenuGraphicsUnitStripFirstSlotX[entryIndex];
        if ((u8)(entryIndex + 253) <= 1) {
            stripEntry->xStep = FX_DivS32((stripEntry->targetX - stripEntry->drawX) << 1, 10);
        } else {
            stripEntry->xStep = FX_DivS32(stripEntry->targetX - stripEntry->drawX, 10);
        }
        MenuGraphics_RebuildUnitStatusIconSelection(stripEntry->sub, stripEntry->unit);
        entryIndex++;
    c7:
        if (entryIndex < 9) goto b7;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primarySpriteScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondarySpriteScaleFx12 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12 = 0x200;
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
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = _ffix(_fmul(_fflt(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12), 2.0f));
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12 = _ffix(_fmul(_fflt(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12), 2.0f));
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.displayRestoreDelayCount = 10;
        }
        break;
    case 1:
    case 3:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[8].unit, requestedStripUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[8].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(requestedStripUnits);
        entryIndex = 0;
        goto c9;
    b9:
        stripEntry = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[entryIndex];
        stripEntry->unit = requestedStripUnits[entryIndex];
        stripEntry->alternateSpriteVariant = (Unit_GetProperty(stripEntry->unit, 8) & 1) != 0;
        if (entryIndex == 0) goto sk;
        stripEntry->drawX = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (entryIndex - 1) * 2);
    sk:
        stripEntry->targetX = gMenuGraphicsUnitStripFirstSlotX[entryIndex];
        if ((u8)(entryIndex + 252) <= 1) {
            stripEntry->xStep = FX_DivS32((stripEntry->targetX - stripEntry->drawX) << 1, 10);
        } else {
            stripEntry->xStep = FX_DivS32(stripEntry->targetX - stripEntry->drawX, 10);
        }
        MenuGraphics_RebuildUnitStatusIconSelection(stripEntry->sub, stripEntry->unit);
        entryIndex++;
    c9:
        if (entryIndex < 9) goto b9;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primarySpriteScaleFx12 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondarySpriteScaleFx12 = 0x2000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12 = 0x200;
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
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12 = _ffix(_fmul(_fflt(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primaryScaleStepFx12), 2.0f));
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12 = _ffix(_fmul(_fflt(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12), 2.0f));
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.displayRestoreDelayCount = 10;
        }
        break;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripControlFlags |= 6;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripControlFlags &= ~1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripControlFlags |= 9;
    return 1;
}
