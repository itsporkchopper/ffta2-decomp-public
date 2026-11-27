#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#include "types.h"

typedef struct {
    u8 cachedCalendarDayIndex;
    u8 pad1[3];
    s32 layoutResetPending;
    s32 bg2ScrollYFx12;
    s32 taskReady;
    s32 updatesSuspended;
    s32 resourcesLoaded;
} MenuGraphicsSubScreenMenuControlView;

typedef struct {
    s16 textX;
    s16 textY;
    u8 pad4[4];
    void *encodedText;
    u8 padc[4];
    s32 fontPaletteEntryIndex;
    u8 pad14[4];
    s32 subBgIndex;
    u16 messageId;
    u8 pad1e[10];
} MenuGraphicsSubScreenTileTextParameters;

typedef struct {
    s32 formatType;
    u8 outputMode;
    u8 pad5[3];
    s32 *valueAddress;
    s32 fieldWidth;
    u8 pad10[8];
} MenuGraphicsSubScreenNumberFormatParameters;

typedef struct {
    u8 pad[0xc];
    u8 *spriteGroups;
} MenuGraphicsSubScreenSpriteResourcePrefixView;

typedef struct {
    u8 pad[0xc];
    void (*yieldFrames)(s32);
} MenuGraphicsSubScreenTaskContextPrefixView;

typedef struct {
    u8 pad[0x1c];
    u8 *screenByteOffset;
} MenuGraphicsSubScreenTilemapOffsetView;

extern MenuGraphicsSubScreenMenuControlView gMenuGraphicsSubScreenMenuControl;
extern u8 gMenuGraphicsSubScreenCounterValues[];
/* Declared sizes matter: mwccarm treats accesses in the upper half of a
   sized object as possibly aliased, which sets the ROM's load/store order. */
extern s32 gMenuGraphicsSubScreenHeadingTextObjectId[2];
extern u8 gMenuGraphicsEntryResultCounterChangeBytes[];
extern u8 gMenuGraphicsSubScreenMessageTextStorage[];
extern s16 gMenuGraphicsSubScreenPositionAndSpacingPrefix[54];
extern MenuGraphicsSubScreenSpriteResourcePrefixView gMenuGraphicsSubScreenMenuSpriteResource;
extern MenuGraphicsSubScreenTilemapOffsetView gMenuGraphicsSubScreenMenuBg0TilemapResource;
extern u8 gMenuGraphicsSubScreenVariableMessageTextObjectId[];
extern u8 gMenuGraphicsSubScreenCombinedMessageTextObjectId[];
extern u8 gMenuGraphicsSubScreenEncodedValueTextObjectId[];

extern u8 *SaveData_GetUnitRosterBase(void);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void Bg_ConfigureSubLayout(s32 a);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_LoadSubScreenBgAndObjResources(void *o);
extern s32 EventScript_GetSavedEventState(void);
extern s32 Text_ResolveSubstitution(s32 a, s32 b);
extern void Text_Copy(void *a, s32 b);
extern s32 Msg_GetString(s32 a, s32 b, s32 c);
extern s32 Obj_CreateTileText(void *q);
extern s32 Scene_GetCurrentId(void);
extern s32 SystemData_GetTable(s32 a);
extern void SubOam_ClearRange(s32 a, s32 b);
extern void MenuGraphics_DrawSubSprites(s32 a, void *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void MenuGraphics_DrawSubDecimalDigits(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern s32 UnitRoster_CountUnits(void);
extern s32 MenuWidget_GetStateFilteredAssignedUnitCount(void);
extern s32 Auction_GetEffectiveAssignmentCode(s32 a);
extern s32 MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(void);
extern s32 SaveData_GetFlaggedEntryCount(void);
extern s32 MsgGroup_GetLoadState(s32 a);
extern void Obj_DestroyById(void *p);
extern s32 SaveData_GetCalendarDayIndex(void);
extern s32 SaveData_GetCalendarMonth(void);
extern s32 SaveData_GetCalendarDayOfMonth(void);
extern void Text_Concat(void *a, void *b, s32 c);
extern s32 SaveData_GetByteVariable(s32 a);
extern u8 *SaveData_GetMainBlock(void);
extern s32 SaveData_GetNextCalendarMonth(s32 a);
extern s32 SaveData_GetDaysUntilCalendarDate(s32 a, s32 b);
extern void Text_FormatEncodedValue(void *a, void *b);
extern s32 G2S_GetBG0ScrPtr(void);
extern void MenuGraphics_ApplySubBgTilemapVariant(void *o, s32 f);
extern void Bg_SetSubScroll(s32 a, s32 b, s32 c);
extern void MenuGraphics_QueueSubOam(void);

#define SV() (SaveData_GetUnitRosterBase() + 0x2000)
#define P gMenuGraphicsSubScreenPositionAndSpacingPrefix

void MenuGraphics_RunSubScreenMenuTask(MenuGraphicsSubScreenTaskContextPrefixView *taskContext)
{
    MenuGraphicsSubScreenTileTextParameters textParameters;
    u8 calendarTextBuffer[0x40];
    MenuGraphicsSubScreenNumberFormatParameters numberFormat;
    struct { s32 x14; s8 signedCounterValues[4]; } w;
    u32 cachedVariableMessageSelector;
    s32 i;
    u32 rosterUnitCount;
    s32 rosterIconOffsetX;
    s32 rosterIconOffsetY;
    s32 counterPaletteOverride;
    s32 n;
    s32 v;
    s32 m;
    s32 k;
    u16 savedChargeAmount;
    u32 savedBoundedIntCounter;

    cachedVariableMessageSelector = (u8)(SV()[0x5e8] + 1);
    gMenuGraphicsSubScreenMenuControl.taskReady = gMenuGraphicsSubScreenMenuControl.updatesSuspended = i = 0;
    goto c1;
b1:
    gMenuGraphicsSubScreenCounterValues[i] = 0x64;
    i++;
c1:
    if ((u32)i < 4) goto b1;
    gMenuGraphicsSubScreenHeadingTextObjectId[0] = -1;
    gMenuGraphicsSubScreenHeadingTextObjectId[3] = -1;
    gMenuGraphicsSubScreenHeadingTextObjectId[2] = -1;
    gMenuGraphicsSubScreenHeadingTextObjectId[1] = -1;
    gMenuGraphicsSubScreenMenuControl.cachedCalendarDayIndex = 0xf1;
    MI_CpuFill8(gMenuGraphicsEntryResultCounterChangeBytes, 0, 5);
    if (gMenuGraphicsSubScreenMenuControl.layoutResetPending != 0) {
        gMenuGraphicsSubScreenMenuControl.layoutResetPending = 0;
        Bg_ConfigureSubLayout(2);
        MenuGraphics_ResetSubDisplay();
    }
    if (gMenuGraphicsSubScreenMenuControl.resourcesLoaded == 0) {
        MenuGraphics_LoadSubScreenBgAndObjResources(taskContext);
        gMenuGraphicsSubScreenMenuControl.resourcesLoaded = 1;
    }
    MI_CpuFill8(gMenuGraphicsSubScreenMessageTextStorage, 0, 0x3e);
    MI_CpuFill8(&textParameters, 0, 0x28);
    textParameters.subBgIndex = 1;
    textParameters.fontPaletteEntryIndex = 0;
    textParameters.textX = P[0x54 / 2];
    textParameters.textY = P[0x56 / 2];
    textParameters.encodedText = gMenuGraphicsSubScreenMessageTextStorage;
    if ((u32)EventScript_GetSavedEventState() >= 0x46) {
        Text_Copy(textParameters.encodedText, Text_ResolveSubstitution(1, 0));
    } else {
        Text_Copy(textParameters.encodedText, Msg_GetString(0x23c2, 0, 0));
    }
    gMenuGraphicsSubScreenHeadingTextObjectId[0] = Obj_CreateTileText(&textParameters);
    if (Scene_GetCurrentId() == 4) {
        goto wc;
    wb:
        taskContext->yieldFrames(1);
    wc:
        if (SystemData_GetTable(0xb) == 0) goto wb;
    }
    gMenuGraphicsSubScreenMenuControl.taskReady = 1;
    for (;;) {
        if (gMenuGraphicsSubScreenMenuControl.updatesSuspended == 0) {
            SubOam_ClearRange(0, -1);
            w.signedCounterValues[0] = SV()[0x5e4];
            w.signedCounterValues[1] = SV()[0x5e5];
            w.signedCounterValues[2] = SV()[0x5e6];
            w.signedCounterValues[3] = SV()[0x5e7];
            i = 0;
            goto c2;
        b2:
            {
                s8 counterSnapshotValue = ((s8 *)w.signedCounterValues)[i];
                if (gMenuGraphicsSubScreenCounterValues[i] != counterSnapshotValue) gMenuGraphicsSubScreenCounterValues[i] = counterSnapshotValue;
            }
            i++;
        c2:
            if ((u32)i < 4) goto b2;

            if (w.signedCounterValues[0] >= 0x63) {
                w.signedCounterValues[0] = 0x63;
                counterPaletteOverride = 3;
            } else {
                counterPaletteOverride = -1;
            }
            v = w.signedCounterValues[0];
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + (v / 10 + 2) * 8, P[4], P[8], 0, 0, counterPaletteOverride, 0);
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + (v % 10 + 2) * 8, (s16)(P[4] + P[12]), P[8], 0, 0, counterPaletteOverride, 0);

            if (w.signedCounterValues[1] >= 0x63) {
                w.signedCounterValues[1] = 0x63;
                counterPaletteOverride = 3;
            } else {
                counterPaletteOverride = -1;
            }
            v = w.signedCounterValues[1];
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + (v / 10 + 2) * 8, P[5], P[9], 0, 0, counterPaletteOverride, 0);
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + (v % 10 + 2) * 8, (s16)(P[5] + P[12]), P[9], 0, 0, counterPaletteOverride, 0);

            if (w.signedCounterValues[2] >= 0x63) {
                w.signedCounterValues[2] = 0x63;
                counterPaletteOverride = 3;
            } else {
                counterPaletteOverride = -1;
            }
            v = w.signedCounterValues[2];
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + (v / 10 + 2) * 8, P[6], P[10], 0, 0, counterPaletteOverride, 0);
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + (v % 10 + 2) * 8, (s16)(P[6] + P[12]), P[10], 0, 0, counterPaletteOverride, 0);

            if (w.signedCounterValues[3] >= 0x63) {
                w.signedCounterValues[3] = 0x63;
                counterPaletteOverride = 3;
            } else {
                counterPaletteOverride = -1;
            }
            v = w.signedCounterValues[3];
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + (v / 10 + 2) * 8, P[7], P[11], 0, 0, counterPaletteOverride, 0);
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + (v % 10 + 2) * 8, (s16)(P[7] + P[12]), P[11], 0, 0, counterPaletteOverride, 0);

            if (w.signedCounterValues[0] != 0) {
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + 96, (s16)(P[13] - 0x60 + (w.signedCounterValues[0] * 0x44) / 0x63), P[17], 3, 0, -1, 0);
            }

            if ((k = w.signedCounterValues[1]) != 0) {
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + 104, (s16)(P[14] - 0x60 + (k * 0x44) / 0x63), P[18], 3, 0, -1, 0);
            }

            if ((k = w.signedCounterValues[2]) > 0) {
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + 112, (s16)(P[15] - 0x60 + (k * 0x44) / 0x63), P[19], 3, 0, -1, 0);
            }

            if (v > 0) {
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + 120, (s16)(P[16] - 0x60 + (v * 0x44) / 0x63), P[20], 3, 0, -1, 0);
            }

            savedChargeAmount = *(u16 *)(SaveData_GetUnitRosterBase() + 0x25e0);
            MenuGraphics_DrawSubDecimalDigits(savedChargeAmount, P[0x2a / 2], P[0x2c / 2], P[0x2e / 2], 4, 0, 5);
            savedBoundedIntCounter = *(u32 *)(SV() + 0x5dc);
            MenuGraphics_DrawSubDecimalDigits(savedBoundedIntCounter, P[0x30 / 2], P[0x32 / 2], P[0x34 / 2], 8, 0, 6);
            rosterUnitCount = UnitRoster_CountUnits();
            m = MenuWidget_GetStateFilteredAssignedUnitCount();
            rosterIconOffsetX = 0;
            rosterIconOffsetY = 0;
            MenuGraphics_DrawSubDecimalDigits(rosterUnitCount, P[0x36 / 2], P[0x38 / 2], P[0x3a / 2], 2, 0, -1);
            MenuGraphics_DrawSubDecimalDigits(m, P[0x3c / 2], P[0x3e / 2], P[0x40 / 2], 2, 0, 7);
            i = 0;
            goto c3;
        b3:
            k = 0;
            if ((u32)i >= rosterUnitCount - m) k = 1;
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + k * 8, (s16)(P[0] + rosterIconOffsetX), (s16)(P[1] + rosterIconOffsetY), 0, 0, -1, 0);
            if (i == 11) {
                rosterIconOffsetX = 0;
                rosterIconOffsetY = P[3];
            } else {
                rosterIconOffsetX = (s16)(rosterIconOffsetX + P[2]);
            }
            i++;
        c3:
            if ((u32)i < rosterUnitCount) goto b3;
            m = 0;
            i = 1;
            goto c4;
        b4:
            if (Auction_GetEffectiveAssignmentCode(i) == 0x20) m++;
            i++;
        c4:
            if ((u32)i < 0x14) goto b4;
            MenuGraphics_DrawSubDecimalDigits(m, P[0x42 / 2], P[0x44 / 2], P[0x46 / 2], 2, 0, -1);
            MenuGraphics_DrawSubDecimalDigits(MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(), P[0x48 / 2], P[0x4a / 2], P[0x4c / 2], 3, 0, -1);
            n = SaveData_GetFlaggedEntryCount();
            if ((u32)n >= 0x12c) {
                n = 0x12c;
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteGroups + 0xd0, 0x8a, 0x60, 0, 0, -1, 0);
            }
            MenuGraphics_DrawSubDecimalDigits(n, P[0x4e / 2], P[0x50 / 2], P[0x52 / 2], 3, 0, -1);
            n = SV()[0x5e8];
            if (n != 0 && cachedVariableMessageSelector != n) {
                MI_CpuFill8(&textParameters, 0, 0x28);
                textParameters.subBgIndex = 1;
                textParameters.fontPaletteEntryIndex = 0;
                textParameters.textX = P[0x58 / 2];
                textParameters.textY = P[0x5a / 2];
                textParameters.encodedText = gMenuGraphicsSubScreenMessageTextStorage;
                goto wc2;
            wb2:
                taskContext->yieldFrames(1);
            wc2:
                if (MsgGroup_GetLoadState(7) != 2) goto wb2;
                Text_Copy(textParameters.encodedText, Msg_GetString((u16)(n + 0x358 + 0x1800), 0, 0));
                if (gMenuGraphicsSubScreenHeadingTextObjectId[3] != -1) Obj_DestroyById(gMenuGraphicsSubScreenVariableMessageTextObjectId);
                gMenuGraphicsSubScreenHeadingTextObjectId[3] = Obj_CreateTileText(&textParameters);
                cachedVariableMessageSelector = n;
            } else if (n == 0) {
                if (gMenuGraphicsSubScreenHeadingTextObjectId[3] != -1) Obj_DestroyById(gMenuGraphicsSubScreenVariableMessageTextObjectId);
            }
            if (gMenuGraphicsSubScreenMenuControl.cachedCalendarDayIndex != SaveData_GetCalendarDayIndex()) {
                n = SaveData_GetCalendarMonth();
                w.x14 = SaveData_GetCalendarDayOfMonth();
                gMenuGraphicsSubScreenMenuControl.cachedCalendarDayIndex = SaveData_GetCalendarDayIndex();
                MI_CpuFill8(&textParameters, 0, 0x28);
                textParameters.subBgIndex = 1;
                textParameters.fontPaletteEntryIndex = 0;
                textParameters.textX = P[0x5c / 2];
                textParameters.textY = P[0x5e / 2];
                Text_Copy(calendarTextBuffer, Msg_GetString((u16)(w.x14 + 0x3e0 + 0x2000), 0, 0));
                Text_Concat(calendarTextBuffer, calendarTextBuffer, Msg_GetString(0x2328, 0, 0));
                Text_Concat(calendarTextBuffer, calendarTextBuffer, Msg_GetString((u16)(n + 0x328 + 0x2000), 0, 0));
                textParameters.messageId = n + 0x328 + 0x2000;
                textParameters.encodedText = calendarTextBuffer;
                if (gMenuGraphicsSubScreenHeadingTextObjectId[2] != -1) Obj_DestroyById(gMenuGraphicsSubScreenCombinedMessageTextObjectId);
                gMenuGraphicsSubScreenHeadingTextObjectId[2] = Obj_CreateTileText(&textParameters);
                k = SaveData_GetByteVariable(0xc3);
                if (k != 0) {
                    MI_CpuFill8(&textParameters, 0, 0x28);
                    textParameters.subBgIndex = 1;
                    textParameters.fontPaletteEntryIndex = 0;
                    if ((((u32)(SaveData_GetMainBlock() + 0x2000)[0xa8d] << 28) >> 31) == 1) {
                        textParameters.textX = P[0x64 / 2];
                        textParameters.textY = P[0x66 / 2];
                        w.x14 = SaveData_GetDaysUntilCalendarDate(SaveData_GetNextCalendarMonth(k), 1);
                        v = 0;
                        if (w.x14 == 0) {
                            textParameters.textX = P[0x60 / 2];
                            textParameters.textY = P[0x62 / 2];
                            w.x14 = SaveData_GetDaysUntilCalendarDate(k, 1);
                            v = 1;
                        }
                    } else {
                        textParameters.textX = P[0x60 / 2];
                        textParameters.textY = P[0x62 / 2];
                        w.x14 = SaveData_GetDaysUntilCalendarDate(k, 1);
                        v = 1;
                        if (w.x14 == 0) {
                            textParameters.textX = P[0x64 / 2];
                            textParameters.textY = P[0x66 / 2];
                            w.x14 = SaveData_GetDaysUntilCalendarDate(SaveData_GetNextCalendarMonth(k), v);
                            v = 0;
                        }
                    }
                    MI_CpuFill8(&numberFormat, 0, 0x18);
                    numberFormat.formatType = 0;
                    numberFormat.outputMode = 0;
                    numberFormat.valueAddress = &w.x14;
                    numberFormat.fieldWidth = 3;
                    Text_FormatEncodedValue(calendarTextBuffer, &numberFormat);
                    {
                        u8 *formattedTextAddress = calendarTextBuffer;
                        s32 previousNumberTextObjectId = gMenuGraphicsSubScreenHeadingTextObjectId[1];
                        textParameters.encodedText = formattedTextAddress;
                        if (previousNumberTextObjectId != -1) Obj_DestroyById(gMenuGraphicsSubScreenEncodedValueTextObjectId);
                    }
                    gMenuGraphicsSubScreenHeadingTextObjectId[1] = Obj_CreateTileText(&textParameters);
                    MenuGraphics_ApplySubBgTilemapVariant(gMenuGraphicsSubScreenMenuBg0TilemapResource.screenByteOffset + G2S_GetBG0ScrPtr(), v);
                } else {
                    if (gMenuGraphicsSubScreenHeadingTextObjectId[1] != -1) Obj_DestroyById(gMenuGraphicsSubScreenEncodedValueTextObjectId);
                }
            }
            gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 = (s32)((u32)gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 + 0x424u);
            if (gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 >= 0x100000) gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 = 0;
            Bg_SetSubScroll(2, 0, gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 >> 12);
        }
        MenuGraphics_QueueSubOam();
        taskContext->yieldFrames(1);
    }
}
