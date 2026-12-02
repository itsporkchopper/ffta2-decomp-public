#include "menu_graphics_scene_task.h"
#include "obj_tile_text.h"
#include "system_data.h"
#include "menu_graphics_sub_screen_menu_control.h"
#include "save_data.h"
typedef struct { u8 a, b, c, d; } MenuGraphicsEntryResultCounterChangeSet;

typedef struct {
    MenuGraphicsEntryResultCounterChangeSet changes;
    u8 changesPending;
} MenuGraphicsEntryResultCounterChangeState;

typedef struct {
    s32 formatType;
    u8 outputMode;
    u8 pad5[3];
    s32 *valueAddress;
    s32 fieldWidth;
    u8 pad10[8];
} MenuGraphicsSubScreenNumberFormatParameters;

extern MenuGraphicsPaletteResource gMenuGraphicsSubScreenMenuBgPaletteResource;
extern MenuGraphicsCharacterResource gMenuGraphicsSubScreenMenuBg0CharacterResource;
extern MenuGraphicsTilemapResource gMenuGraphicsSubScreenMenuBg0TilemapResource;
extern MenuGraphicsTilemapResource gMenuGraphicsSubScreenMenuBg2TilemapResource;
extern MenuGraphicsPaletteResource gMenuGraphicsSubScreenMenuObjPaletteResource;
extern MenuGraphicsEntryResultCounterChangeState gMenuGraphicsEntryResultCounterChangeBytes;
/* two 22-entry rows each, 0x2c bytes apart */
extern u16 gMenuGraphicsSubScreenVariant1TilemapRow0[];
extern u16 gMenuGraphicsSubScreenVariant1TilemapRow1[];
extern u16 gMenuGraphicsSubScreenVariant0TilemapRow0[];
extern u16 gMenuGraphicsSubScreenVariant0TilemapRow1[];
/* Declared sizes matter: mwccarm treats accesses in the upper half of a
   sized object as possibly aliased, which sets the ROM's load/store order. */
extern s32 gMenuGraphicsSubScreenHeadingTextObjectId[2];
extern u8 gMenuGraphicsSubScreenVariableMessageTextObjectId[];
extern u8 gMenuGraphicsSubScreenCombinedMessageTextObjectId[];
extern u8 gMenuGraphicsSubScreenEncodedValueTextObjectId[];
extern u8 gMenuGraphicsSubScreenCounterValues[];
extern u8 gMenuGraphicsSubScreenMessageTextStorage[];
extern s16 gMenuGraphicsSubScreenPositionAndSpacingPrefix[54];
extern u8 *SaveData_GetUnitRosterBase(void);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void Bg_ConfigureSubLayout(s32 mode);
extern void MenuGraphics_ResetSubDisplay(void);
extern s32 EventScript_GetSavedEventState(void);
extern s32 Text_ResolveSubstitution(s32 substitutionId, s32 arg);
extern void Text_Copy(void *destination, s32 source);
extern s32 Msg_GetString(s32 messageId, s32 textAddressOut, s32 out2);
extern s32 Scene_GetCurrentId(void);
extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern void MenuGraphics_DrawSubSprites(s32 startOamIndex, void *spriteList, s32 c, s32 d, s32 priority, s32 colorMode, s32 paletteOverride, s32 objMode);
extern s32 UnitRoster_CountUnits(void);
extern s32 MenuWidget_GetStateFilteredAssignedUnitCount(void);
extern s32 Auction_GetEffectiveAssignmentCode(s32 areaId);
extern s32 MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(void);
extern s32 SaveData_GetFlaggedEntryCount(void);
extern s32 MsgGroup_GetLoadState(s32 groupNumber);
extern void Obj_DestroyById(void *objectIdInOut);
extern s32 SaveData_GetCalendarDayIndex(void);
extern s32 SaveData_GetCalendarMonth(void);
extern s32 SaveData_GetCalendarDayOfMonth(void);
extern void Text_Concat(void *destination, void *firstSource, s32 secondSource);
extern s32 SaveData_GetByteVariable(s32 variableIndex);
extern SaveMainBlock *SaveData_GetMainBlock(void);
extern s32 SaveData_GetNextCalendarMonth(s32 a);
extern s32 SaveData_GetDaysUntilCalendarDate(s32 a, s32 b);
extern void Text_FormatEncodedValue(void *dst, void *formatArguments);
extern s32 G2S_GetBG0ScrPtr(void);
extern void Bg_SetSubScroll(s32 i, s32 scrollX, s32 scrollY);
extern void MenuGraphics_QueueSubOam(void);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *handle, s32 entryIndex, s32 allocationCategory);
extern s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *palette);
extern s32 MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *characters);
extern s32 MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *tilemap);
extern s32 MenuGraphics_FinishSpriteLoad(MenuGraphicsSpriteResource *spriteResource);
extern void MenuGraphics_UploadSubBgPalette(MenuGraphicsPaletteResource *palette);
extern void MenuGraphics_UploadSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex);
extern void MenuGraphics_UploadSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex);
extern void MenuGraphics_UploadSubObjPalette(MenuGraphicsPaletteResource *palette);
extern void MenuGraphics_UploadSubObjTextures(MenuGraphicsSpriteResource *spriteResource);
extern void MenuGraphics_LoadSubResourcePositions(void *task, s32 sectionIndex, void *destination);
extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *, u32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *, u32, s32);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *, s32);
extern void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *, s32);

void MenuGraphics_DrawSubDecimalDigits(u32 value, s16 lowestDigitX, s16 digitY, s16 digitSpacingX, u8 digitCount, u8 drawLeadingZeros, s32 paletteOverride)
{
    u8 i;
    u8 j;
    u32 digitModulus;
    s32 q = -1;

    i = 0;
    goto ocond;
obody:
    digitModulus = 10;
    j = 0;
    goto icond;
ibody:
    digitModulus = digitModulus * 10;
    j++;
icond:
    if (j < i) goto ibody;
    if (value >= digitModulus / 10 || drawLeadingZeros != 0 || (i == 0 && value == 0)) {
        MenuGraphics_DrawSubSprites(q, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + ((value % digitModulus) * 10 / digitModulus + 0x10), (s16)(lowestDigitX - digitSpacingX * i), digitY, 0, 0, paletteOverride, 0);
    }
    i++;
ocond:
    if (i < digitCount) goto obody;
}

void MenuGraphics_ApplySubBgTilemapVariant(u8 *tilemapBuffer, s32 flag)
{
    u16 *tilemapRow0;
    u16 *tilemapRow1;
    if (flag != 0) {
        tilemapRow0 = gMenuGraphicsSubScreenVariant1TilemapRow0;
        tilemapRow1 = gMenuGraphicsSubScreenVariant1TilemapRow1;
    } else {
        tilemapRow0 = gMenuGraphicsSubScreenVariant0TilemapRow0;
        tilemapRow1 = gMenuGraphicsSubScreenVariant0TilemapRow1;
    }
    MI_CpuCopy8(tilemapRow0, tilemapBuffer + 0x188 + 0x400, 0x2c);
    MI_CpuCopy8(tilemapRow1, tilemapBuffer + 0x1c8 + 0x400, 0x2c);
}

void MenuGraphics_LoadSubScreenBgAndObjResources(MenuGraphicsTaskYieldContextPrefix *taskContext)
{
    s32 m1;
    s32 i;

    MI_CpuFill8(&gMenuGraphicsSubScreenMenuBgPaletteResource, 0, sizeof(gMenuGraphicsSubScreenMenuBgPaletteResource));
    gMenuGraphicsSubScreenMenuBgPaletteResource.paletteOffset = -1;
    gMenuGraphicsSubScreenMenuBgPaletteResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubScreenMenuBg0CharacterResource, 0, sizeof(gMenuGraphicsSubScreenMenuBg0CharacterResource));
    m1 = -1;
    gMenuGraphicsSubScreenMenuBg0CharacterResource.characterOffset = m1;
    MI_CpuFill8(&gMenuGraphicsSubScreenMenuBg0TilemapResource, 0, sizeof(gMenuGraphicsSubScreenMenuBg0TilemapResource));
    gMenuGraphicsSubScreenMenuBg0TilemapResource.screenOffset = m1;
    gMenuGraphicsSubScreenMenuBg0TilemapResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubScreenMenuBg2TilemapResource, 0, sizeof(gMenuGraphicsSubScreenMenuBg2TilemapResource));
    gMenuGraphicsSubScreenMenuBg2TilemapResource.screenOffset = m1;
    gMenuGraphicsSubScreenMenuBg2TilemapResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubScreenMenuObjPaletteResource, 0, sizeof(gMenuGraphicsSubScreenMenuObjPaletteResource));
    gMenuGraphicsSubScreenMenuObjPaletteResource.paletteOffset = m1;
    gMenuGraphicsSubScreenMenuObjPaletteResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad, 0, sizeof(gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad));
    gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.textureOffset = m1;
    gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.heapId = 5;

    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubScreenMenuBgPaletteResource, 0xb, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubScreenMenuBg0CharacterResource, 0xc, 0);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubScreenMenuBg0TilemapResource, 0xd, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubScreenMenuBg2TilemapResource, 0xe, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubScreenMenuObjPaletteResource, 0xf, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad, 0x10, 0);

    for (;;) {
        taskContext->yieldToScheduler(1);
        if (MenuGraphics_FinishResourceLoad(&gMenuGraphicsSubScreenMenuBgPaletteResource) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(&gMenuGraphicsSubScreenMenuBg0CharacterResource) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSubScreenMenuBg0TilemapResource) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSubScreenMenuBg2TilemapResource) == 0) continue;
        if (MenuGraphics_FinishResourceLoad(&gMenuGraphicsSubScreenMenuObjPaletteResource) == 0) continue;
        if (MenuGraphics_FinishSpriteLoad(&gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad) == 0) continue;
        break;
    }

    MI_CpuCopy8(gMenuGraphicsSubScreenMenuBg0TilemapResource.tilemapData + 0x188 + 0x400, gMenuGraphicsSubScreenVariant1TilemapRow0, 0x2c);
    MI_CpuCopy8(gMenuGraphicsSubScreenMenuBg0TilemapResource.tilemapData + 0x1c8 + 0x400, gMenuGraphicsSubScreenVariant1TilemapRow0 + 22, 0x2c);
    MI_CpuCopy8(gMenuGraphicsSubScreenMenuBg0TilemapResource.tilemapData + 0x188 + 0x400, gMenuGraphicsSubScreenVariant0TilemapRow0, 0x2c);
    MI_CpuCopy8(gMenuGraphicsSubScreenMenuBg0TilemapResource.tilemapData + 0x1c8 + 0x400, gMenuGraphicsSubScreenVariant0TilemapRow0 + 22, 0x2c);

    {
        i = 0;
        goto lcond;
    lbody:
        gMenuGraphicsSubScreenVariant0TilemapRow0[i] = (gMenuGraphicsSubScreenVariant0TilemapRow0[i] & 0xfff) + 0x3f | 0x2000;
        ((u16 *)((u8 *)gMenuGraphicsSubScreenVariant0TilemapRow0 + 0x2c))[i] = (((u16 *)((u8 *)gMenuGraphicsSubScreenVariant0TilemapRow0 + 0x2c))[i] & 0xfff) + 0x3f | 0x2000;
        gMenuGraphicsSubScreenVariant1TilemapRow0[i] = (gMenuGraphicsSubScreenVariant1TilemapRow0[i] & 0xfff) + 0x7f | 0x2000;
        ((u16 *)((u8 *)gMenuGraphicsSubScreenVariant1TilemapRow0 + 0x2c))[i] = (((u16 *)((u8 *)gMenuGraphicsSubScreenVariant1TilemapRow0 + 0x2c))[i] & 0xfff) + 0x7f | 0x2000;
        i++;
    lcond:
        if (i < 0x16) goto lbody;
    }

    if (SaveData_GetByteVariable(0xc3) != 0) {
        s32 useVariantOneTilemap;
        if ((((u32)SaveData_GetMainBlock()->auction.flagBytes[5] << 28) >> 31) != 1) {
            useVariantOneTilemap = 1;
        } else {
            useVariantOneTilemap = 0;
        }
        MenuGraphics_ApplySubBgTilemapVariant(gMenuGraphicsSubScreenMenuBg0TilemapResource.tilemapData, useVariantOneTilemap);
    }

    MenuGraphics_UploadSubBgPalette(&gMenuGraphicsSubScreenMenuBgPaletteResource);
    MenuGraphics_UploadSubBgCharacters(&gMenuGraphicsSubScreenMenuBg0CharacterResource, 0);
    MenuGraphics_UploadSubBgTilemap(&gMenuGraphicsSubScreenMenuBg0TilemapResource, 0);
    MenuGraphics_UploadSubBgTilemap(&gMenuGraphicsSubScreenMenuBg2TilemapResource, 2);
    MenuGraphics_UploadSubObjPalette(&gMenuGraphicsSubScreenMenuObjPaletteResource);
    MenuGraphics_UploadSubObjTextures(&gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad);
    MenuGraphics_LoadSubResourcePositions(taskContext, 0, gMenuGraphicsSubScreenPositionAndSpacingPrefix);
}

#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#define MAIN_SAVE_BLOCK() SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())
#define SUB_SCREEN_POSITIONS gMenuGraphicsSubScreenPositionAndSpacingPrefix

void MenuGraphics_RunSubScreenMenuTask(MenuGraphicsTaskYieldContextPrefix *taskContext)
{
    ObjTileTextCreateInfo textParameters;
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

    cachedVariableMessageSelector = (u8)(MAIN_SAVE_BLOCK()->counterAdjustmentRecordId + 1);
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
    MI_CpuFill8(&gMenuGraphicsEntryResultCounterChangeBytes, 0, 5);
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
    MI_CpuFill8(&textParameters, 0, sizeof(textParameters));
    textParameters.bgIndex = 1;
    textParameters.fontPaletteEntryIndex = 0;
    textParameters.positionX = SUB_SCREEN_POSITIONS[0x54 / 2];
    textParameters.positionY = SUB_SCREEN_POSITIONS[0x56 / 2];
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
        taskContext->yieldToScheduler(1);
    wc:
        if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) goto wb;
    }
    gMenuGraphicsSubScreenMenuControl.taskReady = 1;
    for (;;) {
        if (gMenuGraphicsSubScreenMenuControl.updatesSuspended == 0) {
            SubOam_ClearRange(0, -1);
            w.signedCounterValues[0] = MAIN_SAVE_BLOCK()->byteCounters[0];
            w.signedCounterValues[1] = MAIN_SAVE_BLOCK()->byteCounters[1];
            w.signedCounterValues[2] = MAIN_SAVE_BLOCK()->byteCounters[2];
            w.signedCounterValues[3] = MAIN_SAVE_BLOCK()->byteCounters[3];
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
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + (v / 10 + 2), SUB_SCREEN_POSITIONS[4], SUB_SCREEN_POSITIONS[8], 0, 0, counterPaletteOverride, 0);
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + (v % 10 + 2), (s16)(SUB_SCREEN_POSITIONS[4] + SUB_SCREEN_POSITIONS[12]), SUB_SCREEN_POSITIONS[8], 0, 0, counterPaletteOverride, 0);

            if (w.signedCounterValues[1] >= 0x63) {
                w.signedCounterValues[1] = 0x63;
                counterPaletteOverride = 3;
            } else {
                counterPaletteOverride = -1;
            }
            v = w.signedCounterValues[1];
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + (v / 10 + 2), SUB_SCREEN_POSITIONS[5], SUB_SCREEN_POSITIONS[9], 0, 0, counterPaletteOverride, 0);
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + (v % 10 + 2), (s16)(SUB_SCREEN_POSITIONS[5] + SUB_SCREEN_POSITIONS[12]), SUB_SCREEN_POSITIONS[9], 0, 0, counterPaletteOverride, 0);

            if (w.signedCounterValues[2] >= 0x63) {
                w.signedCounterValues[2] = 0x63;
                counterPaletteOverride = 3;
            } else {
                counterPaletteOverride = -1;
            }
            v = w.signedCounterValues[2];
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + (v / 10 + 2), SUB_SCREEN_POSITIONS[6], SUB_SCREEN_POSITIONS[10], 0, 0, counterPaletteOverride, 0);
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + (v % 10 + 2), (s16)(SUB_SCREEN_POSITIONS[6] + SUB_SCREEN_POSITIONS[12]), SUB_SCREEN_POSITIONS[10], 0, 0, counterPaletteOverride, 0);

            if (w.signedCounterValues[3] >= 0x63) {
                w.signedCounterValues[3] = 0x63;
                counterPaletteOverride = 3;
            } else {
                counterPaletteOverride = -1;
            }
            v = w.signedCounterValues[3];
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + (v / 10 + 2), SUB_SCREEN_POSITIONS[7], SUB_SCREEN_POSITIONS[11], 0, 0, counterPaletteOverride, 0);
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + (v % 10 + 2), (s16)(SUB_SCREEN_POSITIONS[7] + SUB_SCREEN_POSITIONS[12]), SUB_SCREEN_POSITIONS[11], 0, 0, counterPaletteOverride, 0);

            if (w.signedCounterValues[0] != 0) {
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + 12, (s16)(SUB_SCREEN_POSITIONS[13] - 0x60 + (w.signedCounterValues[0] * 0x44) / 0x63), SUB_SCREEN_POSITIONS[17], 3, 0, -1, 0);
            }

            if ((k = w.signedCounterValues[1]) != 0) {
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + 13, (s16)(SUB_SCREEN_POSITIONS[14] - 0x60 + (k * 0x44) / 0x63), SUB_SCREEN_POSITIONS[18], 3, 0, -1, 0);
            }

            if ((k = w.signedCounterValues[2]) > 0) {
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + 14, (s16)(SUB_SCREEN_POSITIONS[15] - 0x60 + (k * 0x44) / 0x63), SUB_SCREEN_POSITIONS[19], 3, 0, -1, 0);
            }

            if (v > 0) {
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + 15, (s16)(SUB_SCREEN_POSITIONS[16] - 0x60 + (v * 0x44) / 0x63), SUB_SCREEN_POSITIONS[20], 3, 0, -1, 0);
            }

            savedChargeAmount = MAIN_SAVE_BLOCK()->chargeAmount;
            MenuGraphics_DrawSubDecimalDigits(savedChargeAmount, SUB_SCREEN_POSITIONS[0x2a / 2], SUB_SCREEN_POSITIONS[0x2c / 2], SUB_SCREEN_POSITIONS[0x2e / 2], 4, 0, 5);
            savedBoundedIntCounter = MAIN_SAVE_BLOCK()->gil;
            MenuGraphics_DrawSubDecimalDigits(savedBoundedIntCounter, SUB_SCREEN_POSITIONS[0x30 / 2], SUB_SCREEN_POSITIONS[0x32 / 2], SUB_SCREEN_POSITIONS[0x34 / 2], 8, 0, 6);
            rosterUnitCount = UnitRoster_CountUnits();
            m = MenuWidget_GetStateFilteredAssignedUnitCount();
            rosterIconOffsetX = 0;
            rosterIconOffsetY = 0;
            MenuGraphics_DrawSubDecimalDigits(rosterUnitCount, SUB_SCREEN_POSITIONS[0x36 / 2], SUB_SCREEN_POSITIONS[0x38 / 2], SUB_SCREEN_POSITIONS[0x3a / 2], 2, 0, -1);
            MenuGraphics_DrawSubDecimalDigits(m, SUB_SCREEN_POSITIONS[0x3c / 2], SUB_SCREEN_POSITIONS[0x3e / 2], SUB_SCREEN_POSITIONS[0x40 / 2], 2, 0, 7);
            i = 0;
            goto c3;
        b3:
            k = 0;
            if ((u32)i >= rosterUnitCount - m) k = 1;
            MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + k, (s16)(SUB_SCREEN_POSITIONS[0] + rosterIconOffsetX), (s16)(SUB_SCREEN_POSITIONS[1] + rosterIconOffsetY), 0, 0, -1, 0);
            if (i == 11) {
                rosterIconOffsetX = 0;
                rosterIconOffsetY = SUB_SCREEN_POSITIONS[3];
            } else {
                rosterIconOffsetX = (s16)(rosterIconOffsetX + SUB_SCREEN_POSITIONS[2]);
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
            MenuGraphics_DrawSubDecimalDigits(m, SUB_SCREEN_POSITIONS[0x42 / 2], SUB_SCREEN_POSITIONS[0x44 / 2], SUB_SCREEN_POSITIONS[0x46 / 2], 2, 0, -1);
            MenuGraphics_DrawSubDecimalDigits(MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(), SUB_SCREEN_POSITIONS[0x48 / 2], SUB_SCREEN_POSITIONS[0x4a / 2], SUB_SCREEN_POSITIONS[0x4c / 2], 3, 0, -1);
            n = SaveData_GetFlaggedEntryCount();
            if ((u32)n >= 0x12c) {
                n = 0x12c;
                MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad.lists + 26, 0x8a, 0x60, 0, 0, -1, 0);
            }
            MenuGraphics_DrawSubDecimalDigits(n, SUB_SCREEN_POSITIONS[0x4e / 2], SUB_SCREEN_POSITIONS[0x50 / 2], SUB_SCREEN_POSITIONS[0x52 / 2], 3, 0, -1);
            n = MAIN_SAVE_BLOCK()->counterAdjustmentRecordId;
            if (n != 0 && cachedVariableMessageSelector != n) {
                MI_CpuFill8(&textParameters, 0, sizeof(textParameters));
                textParameters.bgIndex = 1;
                textParameters.fontPaletteEntryIndex = 0;
                textParameters.positionX = SUB_SCREEN_POSITIONS[0x58 / 2];
                textParameters.positionY = SUB_SCREEN_POSITIONS[0x5a / 2];
                textParameters.encodedText = gMenuGraphicsSubScreenMessageTextStorage;
                goto wc2;
            wb2:
                taskContext->yieldToScheduler(1);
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
                MI_CpuFill8(&textParameters, 0, sizeof(textParameters));
                textParameters.bgIndex = 1;
                textParameters.fontPaletteEntryIndex = 0;
                textParameters.positionX = SUB_SCREEN_POSITIONS[0x5c / 2];
                textParameters.positionY = SUB_SCREEN_POSITIONS[0x5e / 2];
                Text_Copy(calendarTextBuffer, Msg_GetString((u16)(w.x14 + 0x3e0 + 0x2000), 0, 0));
                Text_Concat(calendarTextBuffer, calendarTextBuffer, Msg_GetString(0x2328, 0, 0));
                Text_Concat(calendarTextBuffer, calendarTextBuffer, Msg_GetString((u16)(n + 0x328 + 0x2000), 0, 0));
                textParameters.messageId = n + 0x328 + 0x2000;
                textParameters.encodedText = calendarTextBuffer;
                if (gMenuGraphicsSubScreenHeadingTextObjectId[2] != -1) Obj_DestroyById(gMenuGraphicsSubScreenCombinedMessageTextObjectId);
                gMenuGraphicsSubScreenHeadingTextObjectId[2] = Obj_CreateTileText(&textParameters);
                k = SaveData_GetByteVariable(0xc3);
                if (k != 0) {
                    MI_CpuFill8(&textParameters, 0, sizeof(textParameters));
                    textParameters.bgIndex = 1;
                    textParameters.fontPaletteEntryIndex = 0;
                    if ((((u32)SaveData_GetMainBlock()->auction.flagBytes[5] << 28) >> 31) == 1) {
                        textParameters.positionX = SUB_SCREEN_POSITIONS[0x64 / 2];
                        textParameters.positionY = SUB_SCREEN_POSITIONS[0x66 / 2];
                        w.x14 = SaveData_GetDaysUntilCalendarDate(SaveData_GetNextCalendarMonth(k), 1);
                        v = 0;
                        if (w.x14 == 0) {
                            textParameters.positionX = SUB_SCREEN_POSITIONS[0x60 / 2];
                            textParameters.positionY = SUB_SCREEN_POSITIONS[0x62 / 2];
                            w.x14 = SaveData_GetDaysUntilCalendarDate(k, 1);
                            v = 1;
                        }
                    } else {
                        textParameters.positionX = SUB_SCREEN_POSITIONS[0x60 / 2];
                        textParameters.positionY = SUB_SCREEN_POSITIONS[0x62 / 2];
                        w.x14 = SaveData_GetDaysUntilCalendarDate(k, 1);
                        v = 1;
                        if (w.x14 == 0) {
                            textParameters.positionX = SUB_SCREEN_POSITIONS[0x64 / 2];
                            textParameters.positionY = SUB_SCREEN_POSITIONS[0x66 / 2];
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
                    MenuGraphics_ApplySubBgTilemapVariant((u8 *)(gMenuGraphicsSubScreenMenuBg0TilemapResource.screenOffset + G2S_GetBG0ScrPtr()), v);
                } else {
                    if (gMenuGraphicsSubScreenHeadingTextObjectId[1] != -1) Obj_DestroyById(gMenuGraphicsSubScreenEncodedValueTextObjectId);
                }
            }
            gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 = (s32)((u32)gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 + 0x424u);
            if (gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 >= 0x100000) gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 = 0;
            Bg_SetSubScroll(2, 0, gMenuGraphicsSubScreenMenuControl.bg2ScrollYFx12 >> 12);
        }
        MenuGraphics_QueueSubOam();
        taskContext->yieldToScheduler(1);
    }
}
#undef MAIN_SAVE_BLOCK
#undef SUB_SCREEN_POSITIONS
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
#pragma opt_propagation reset

void MenuGraphics_ClearSceneTaskTextObjects(void)
{
    gMenuGraphicsSubScreenMenuControl.updatesSuspended = 1;
    gMenuGraphicsSubScreenMenuControl.taskReady = 0;
    Obj_DestroyById(gMenuGraphicsSubScreenHeadingTextObjectId);
    Obj_DestroyById(gMenuGraphicsSubScreenVariableMessageTextObjectId);
    Obj_DestroyById(gMenuGraphicsSubScreenCombinedMessageTextObjectId);
    Obj_DestroyById(gMenuGraphicsSubScreenEncodedValueTextObjectId);
}

void MenuGraphics_ReleaseSubScreenBgAndObjResources(void)
{
    if (gMenuGraphicsSubScreenMenuControl.resourcesLoaded == 0) return;
    MenuGraphics_ReleaseSubBgPalette(&gMenuGraphicsSubScreenMenuBgPaletteResource, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gMenuGraphicsSubScreenMenuBg0CharacterResource, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsSubScreenMenuBg0TilemapResource, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsSubScreenMenuBg2TilemapResource, 2, 0);
    MenuGraphics_ReleaseSubObjPalette(&gMenuGraphicsSubScreenMenuObjPaletteResource, 0);
    MenuGraphics_ReleaseSprites(&gMenuGraphicsSubScreenMenuSpriteResource.spriteLoad, 0);
    gMenuGraphicsSubScreenMenuControl.resourcesLoaded = 0;
}

u32 MenuGraphics_IsSubScreenMenuTaskReady(void)
{
    return gMenuGraphicsSubScreenMenuControl.taskReady;
}

void MenuGraphics_SetEntryResultCounterChanges(MenuGraphicsEntryResultCounterChangeSet *counterChangeBytes)
{
    gMenuGraphicsEntryResultCounterChangeBytes.changesPending = 1;
    gMenuGraphicsEntryResultCounterChangeBytes.changes = *counterChangeBytes;
}

void MenuGraphics_ClearEntryResultCounterChangesPending(void)
{
    gMenuGraphicsEntryResultCounterChangeBytes.changesPending = 0;
}

void MenuGraphics_SetSubScreenLayoutResetPending(u32 subScreenLayoutResetPending)
{
    gMenuGraphicsSubScreenMenuControl.layoutResetPending = subScreenLayoutResetPending;
}
