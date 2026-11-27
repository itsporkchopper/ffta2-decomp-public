#include "types.h"
typedef struct { s32 unit; s16 drawX; s16 f6; u16 f8; s16 targetX; s16 xStep; u8 pad[2]; u8 sub[0x1c]; u8 f2c; u8 b2d : 1; u8 pad3[2]; } MenuGraphicsUnitStripEntryView;
typedef struct { MenuGraphicsUnitStripEntryView stripEntries[9]; s32 stripState; s32 stripScrollMode; s32 primarySpriteScaleFx12; s32 primaryScaleStepFx12; s32 secondarySpriteScaleFx12; s32 secondaryScaleStepFx12; u8 pad[0x6c0 - 0x1c8]; u8 selectedOrderPosition; u8 pad2[0x14]; u8 f6d5; u8 stripDisplayMode; u8 pad3[0x1d]; s32 f6f4; u8 pad4[0x76c - 0x6f8]; u8 availableUnitCount; u8 pad5[0x864 - 0x76d]; u32 f864; } MenuGraphicsUnitStripScrollStateView;
extern struct { u8 pad[0xc]; s32 sharedSubResourcesEnabled; u8 pad2[4]; s32 subDisplayState; u8 pad3[0x3c]; s32 f54; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern MenuGraphicsUnitStripScrollStateView data_02130510;
extern s32 data_02130c04[];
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
s32 MenuGraphics_RequestUnitStripScroll(s32 mode) {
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
    if (data_02130510.stripState != 1) {
        return 0;
    }
    if (((data_02130510.f864 << 27) >> 31) == 0) {
        return 0;
    }
    data_02130510.stripScrollMode = mode;
    switch (mode) {
    case 0:
        break;
    case 2:
    case 4:
        if (data_02130510.stripDisplayMode != 0) {
            unitListCount = data_02130510.availableUnitCount;
            if (unitListCount <= 6 && data_02130510.selectedOrderPosition == unitListCount) {
                MenuGraphics_RequestUnitSelection(data_02130510.f6f4);
                if (data_02130510.availableUnitCount == 1) {
                    Sound_PlayMenuEffect(8);
                }
                return 1;
            }
            entryIndex = 0;
            unitListWindowStartIndex = data_02130510.selectedOrderPosition - 4;
            goto c1;
        b1:
            { s32 xx = unitListWindowStartIndex + entryIndex;
            if (unitListCount > 6) goto wa;
            if (xx < 0 || xx >= unitListCount) goto n1;
            goto st1;
        wa:
            goto wb;
        wc:
            xx += unitListCount;
        wb:
            if (xx < 0) goto wc;
            goto we;
        wd:
            xx -= unitListCount;
        we:
            if (xx >= unitListCount) goto wd;
        st1:
            requestedStripUnits[entryIndex] = data_02130c04[xx]; }
        n1:
            entryIndex++;
        c1:
            if (entryIndex < 9) goto b1;
            data_02130510.selectedOrderPosition = data_02130510.selectedOrderPosition + 1;
            if (data_02130510.selectedOrderPosition == data_02130510.availableUnitCount + 1) {
                data_02130510.selectedOrderPosition = 1;
            }
        } else {
            entryIndex = 1;
            goto c2;
        b2:
            retainedUnitIndex = entryIndex - 1;
            retainedStripUnitsScratch[retainedUnitIndex] = data_02130510.stripEntries[entryIndex].unit;
            entryIndex++;
        c2:
            if (entryIndex <= 4) goto b2;
            Battle_CopyCachedUnitOrder(requestedStripUnits, data_02130510.selectedOrderPosition - 4, 9);
            entryIndex = 0;
            goto c3;
        b3:
            requestedStripUnits[entryIndex] = retainedStripUnitsScratch[entryIndex];
            entryIndex++;
        c3:
            if (entryIndex < 4) goto b3;
            data_02130510.selectedOrderPosition = data_02130510.selectedOrderPosition + 1;
            if (data_02130510.selectedOrderPosition > 0x14) {
                data_02130510.selectedOrderPosition = 0x14;
                return 0;
            }
        }
        break;
    case 1:
    case 3:
        if (data_02130510.stripDisplayMode != 0) {
            unitListCount = data_02130510.availableUnitCount;
            if (unitListCount <= 6 && data_02130510.selectedOrderPosition == 1) {
                MenuGraphics_RequestUnitSelection(data_02130c04[unitListCount - 1]);
                if (data_02130510.availableUnitCount == 1) {
                    Sound_PlayMenuEffect(8);
                }
                return 1;
            }
            entryIndex = 0;
            unitListWindowStartIndex = data_02130510.selectedOrderPosition - 6;
            goto c4;
        b4:
            { s32 xx = unitListWindowStartIndex + entryIndex;
            if (unitListCount > 6) goto xa;
            if (xx < 0 || xx >= unitListCount) goto n4;
            goto st4;
        xa:
            goto xb;
        xc:
            xx += unitListCount;
        xb:
            if (xx < 0) goto xc;
            goto xe;
        xd:
            xx -= unitListCount;
        xe:
            if (xx >= unitListCount) goto xd;
        st4:
            requestedStripUnits[entryIndex] = data_02130c04[xx]; }
        n4:
            entryIndex++;
        c4:
            if (entryIndex < 9) goto b4;
            data_02130510.selectedOrderPosition = data_02130510.selectedOrderPosition - 1;
            if ((data_02130510.selectedOrderPosition & 0xff) == 0) {
                data_02130510.selectedOrderPosition = data_02130510.availableUnitCount;
            }
        } else {
            entryIndex = 0;
            retainedStripUnitsScratch[0] = 0;
            goto c5;
        b5:
            retainedUnitIndex = entryIndex + 1;
            retainedStripUnitsScratch[retainedUnitIndex] = data_02130510.stripEntries[entryIndex].unit;
            entryIndex++;
        c5:
            if (entryIndex < 4) goto b5;
            Battle_CopyCachedUnitOrder(requestedStripUnits, data_02130510.selectedOrderPosition - 6, 9);
            entryIndex = 0;
            goto c6;
        b6:
            if (retainedStripUnitsScratch[entryIndex] != 0) {
                requestedStripUnits[entryIndex] = retainedStripUnitsScratch[entryIndex];
            }
            entryIndex++;
        c6:
            if (entryIndex < 4) goto b6;
            data_02130510.selectedOrderPosition = data_02130510.selectedOrderPosition - 1;
            if ((data_02130510.selectedOrderPosition & 0xff) == 0) {
                data_02130510.selectedOrderPosition = 1;
                return 0;
            }
        }
        break;
    }
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    gMenuGraphicsSubDisplayTransitionOffsetX.f54 = requestedStripUnits[4];
    switch (mode) {
    case 0:
        break;
    case 2:
    case 4:
        if (Array_ContainsPointer(data_02130510.stripEntries[0].unit, requestedStripUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(data_02130510.stripEntries[0].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(requestedStripUnits);
        entryIndex = 0;
        goto c7;
    b7:
        stripEntry = &data_02130510.stripEntries[entryIndex];
        stripEntry->unit = requestedStripUnits[entryIndex];
        stripEntry->b2d = (Unit_GetProperty(stripEntry->unit, 8) & 1) != 0;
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
        data_02130510.stripState = 2;
        data_02130510.primarySpriteScaleFx12 = 0x1000;
        data_02130510.primaryScaleStepFx12 = 0x500;
        data_02130510.secondarySpriteScaleFx12 = 0x2000;
        data_02130510.secondaryScaleStepFx12 = 0x200;
        if (mode == 4) {
            entryIndex = 0;
            goto c8;
        b8:
            { s32 xx = entryIndex * 0x30;
            u8 *q = (u8 *)gMenuGraphicsFirstStripSlotXStep;
            *(s16 *)(q + xx) = _ffix(_fmul(_fflt(*(s16 *)(q + xx)), 2.0f)); }
            entryIndex++;
        c8:
            if (entryIndex < 9) goto b8;
            data_02130510.primaryScaleStepFx12 = _ffix(_fmul(_fflt(data_02130510.primaryScaleStepFx12), 2.0f));
            data_02130510.secondaryScaleStepFx12 = _ffix(_fmul(_fflt(data_02130510.secondaryScaleStepFx12), 2.0f));
            data_02130510.f6d5 = 10;
        }
        break;
    case 1:
    case 3:
        if (Array_ContainsPointer(data_02130510.stripEntries[8].unit, requestedStripUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(data_02130510.stripEntries[8].unit);
        }
        MenuGraphics_EnsureUnitStripTransfers(requestedStripUnits);
        entryIndex = 0;
        goto c9;
    b9:
        stripEntry = &data_02130510.stripEntries[entryIndex];
        stripEntry->unit = requestedStripUnits[entryIndex];
        stripEntry->b2d = (Unit_GetProperty(stripEntry->unit, 8) & 1) != 0;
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
        data_02130510.stripState = 2;
        data_02130510.primarySpriteScaleFx12 = 0x1000;
        data_02130510.primaryScaleStepFx12 = 0x500;
        data_02130510.secondarySpriteScaleFx12 = 0x2000;
        data_02130510.secondaryScaleStepFx12 = 0x200;
        if (mode == 3) {
            entryIndex = 0;
            goto c10;
        b10:
            { s32 xx = entryIndex * 0x30;
            u8 *q = (u8 *)gMenuGraphicsFirstStripSlotXStep;
            *(s16 *)(q + xx) = _ffix(_fmul(_fflt(*(s16 *)(q + xx)), 2.0f)); }
            entryIndex++;
        c10:
            if (entryIndex < 9) goto b10;
            data_02130510.primaryScaleStepFx12 = _ffix(_fmul(_fflt(data_02130510.primaryScaleStepFx12), 2.0f));
            data_02130510.secondaryScaleStepFx12 = _ffix(_fmul(_fflt(data_02130510.secondaryScaleStepFx12), 2.0f));
            data_02130510.f6d5 = 10;
        }
        break;
    }
    data_02130510.f864 |= 6;
    data_02130510.f864 &= ~1;
    data_02130510.f864 |= 9;
    return 1;
}
