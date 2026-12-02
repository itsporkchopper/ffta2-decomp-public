#include "types.h"
#include "menu_graphics_resource.h"
#include "item_info_stat_tilemap_storage.h"

typedef struct { u16 abilityId; u16 entryIndex; u8 costOrItemCount; u8 rowFlags; u8 e[2]; } AbilityListRowAccess;

/* One row from ItemAbility_BuildLearningRows (12 bytes). */
typedef struct {
    u32 progressPointer;
    u16 abilityId;
    u8 pad6;
    u8 progressDisplaySuppressed;
    u8 hasProgressPointer;
    u8 jobLabelId;
    u8 learningLimit;
    u8 packedProgress;
} ItemInfoLearningRow;
typedef struct { u8 packedProgress; } AbilityProgressByteAccess;

typedef struct {
    u8 pageIndex;                          /* 0x00 */
    u8 pageCount;
    u16 abilityRowCount;
    u16 itemId;                            /* 0x04 */
    u8 pad06[6];
    u8 *sharedGraphicsData;                /* 0x0c */
    u32 *abilityProgressPointers;          /* 0x10 */
    u32 unit;                              /* 0x14 */
    u32 *abilityProgressLimits;            /* 0x18 */
    s32 abilityGroupSelector;              /* 0x1c */
    u32 f20;                               /* 0x20 */
    AbilityListRowAccess *abilityRows;     /* 0x24 */
    u8 pad28[4];
    u32 shutdownRequested;                 /* 0x2c */
    u32 f30;
    u32 detailRedrawRequested;             /* 0x34 */
    u32 fullRefreshRequested;              /* 0x38 */
    u32 ready;                             /* 0x3c */
    u8 pad40[0x94 - 0x40];                 /* gItemInfoStatTilemapPointers */
    u16 firstLabelMessageId;               /* 0x94 */
    u16 secondLabelMessageId;
    s8 firstDetailOamIndex;                /* 0x98 */
} ItemInfoState;

typedef struct {
    s32 detailView;                        /* 0x00 */
    u32 nextDetailView;
    u32 transitionState;                   /* 0x08 */
    s16 panelX;                            /* 0x0c */
    s16 panelY;
    s16 scrollTarget;                      /* 0x10 */
    s16 scrollStep;
    u8 pad14[0x50 - 0x14];
} ItemInfoDetailPanel;

s32 gItemInfoFirstUnitLabelObjectId = -1;
s32 gItemInfoSecondUnitLabelObjectId = -1;

/* ItemInfo_DrawSprites matches with the state declared without an extent. */
extern ItemInfoState gItemInfoState[];
extern ItemInfoDetailPanel gItemInfoDetailPanel;
extern MenuGraphicsSpriteResource gItemInfoSpriteLoad;
extern s16 gItemInfoViewLayoutPrefix[];
extern s8 gItemInfoRememberedDetailView[];
extern s16 gItemInfoItemDetailLayoutPrefix[];
extern s16 gItemInfoDetailAbilityIconAndProgressLayout[];

extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void TransferQueue_PushAndFree(u32 transferKind, u8 *destination, void *sourceBuffer, u32 byteCount);
extern void TransferQueue_Push(u32 transferKind, u8 *destination, void *sourceBuffer, u32 byteCount);
extern void Obj_DestroyById(void *objectIdInOut);
extern void Bg_SetSubScroll(u32 bgIndex, s32 scrollX, u32 scrollY);
extern void MenuGraphics_UploadSubBgTilemap(void *tilemap, u32 bgIndex);
extern void MenuGraphics_ReleaseSubBgTilemap(void *tilemap, u32 bgIndex, u32 clearVram);
extern void MenuGraphics_ReleaseSubBgPalette(void *palette, u32 clearPalette);
extern void MenuGraphics_ReleaseSubBgCharacters(void *characters, u32 bgIndex, u32 clearVram);
extern void MenuGraphics_ReleaseSprites(void *spriteResource, u32 clearVram);
extern void MenuGraphics_ReleaseSubObjPalette(void *palette, u32 clearPalette);
extern void MenuGraphics_DrawSubSpriteRange(void *spriteList, s32 firstSpriteIndex, s32 lastSpriteIndex, s32 offsetX, s32 offsetY, s32 priority, s32 colorMode, s32 paletteOverride);
extern void MenuGraphics_QueueSubOam(void);
extern s32 MenuGraphics_DrawSubSprites();
extern u64 _u32_div_f(u32 numerator, u32 denominator);
extern s32 _s32_div_f(s32 numerator, s32 denominator);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void MenuText_UpdateCachedMessage();
extern void ItemInfo_UpdateItemIcon(u32 iconSlot, u32 itemId, u32 bgIndex);
extern u32 Unit_HasFixedLoadoutAbilityGroup(u32 unit);
extern u32 ItemAbility_BuildLearningRows(u32 unit, u32 itemId, u32 clearRowCount, void *learningRows);
extern u32 Unit_BuildAbilityRows(u32 rowCapacity, void *outputRows, u32 unit, void *query);
extern u32 Unit_GetAbilityProgressPointer(u32 unit, u32 abilityId, u32 entryIndex, u32 unitType, void *learningLimitOutput, u32 e, u32 f);
extern s32 AbilityProgress_GetDisplayValue(u32 progressValue);
extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern void DC_FlushRange(void *p, u32 n);
extern void GXS_LoadBG2Scr(void *source, s32 destinationOffset, s32 byteCount);
extern u32 ItemInfo_GetAbilityIconIndex(u32 abilityId);
extern void ItemInfo_UploadAbilityProgressBar(u8 barSlot, u32 progressValue, u16 progressLimit);
extern void ItemInfo_UploadJobLabel(u8 labelSlotIndex, u32 jobLabelId);
extern void ItemInfo_DrawNumber(s32 signedMode, s32 value, s32 maxDigits, s32 rightX, s32 y, s32 digitSpacing, s32 showLeadingZeros, s32 glyphBankSelector, s32 paletteOverride, s32 priority, s32 useOverflowGlyphs);

void ItemInfo_UpdateUnitLabels(void)
{
    u16 messageId = Unit_GetProperty(gItemInfoState[0].unit, 9);
    if (gItemInfoState[0].firstLabelMessageId != messageId) {
        gItemInfoState[0].firstLabelMessageId = messageId;
        MenuText_UpdateCachedMessage(&gItemInfoFirstUnitLabelObjectId, messageId, gItemInfoViewLayoutPrefix[0], gItemInfoViewLayoutPrefix[1], 1, 0, 0);
    }
    messageId = Unit_GetProperty(gItemInfoState[0].unit, 0xc);
    if (gItemInfoState[0].secondLabelMessageId != messageId) {
        gItemInfoState[0].secondLabelMessageId = messageId;
        MenuText_UpdateCachedMessage(&gItemInfoSecondUnitLabelObjectId, messageId, gItemInfoViewLayoutPrefix[2], gItemInfoViewLayoutPrefix[3], 1, 0, 0);
    }
}

void ItemInfo_ClearUnitLabels(void)
{
    Obj_DestroyById(&gItemInfoFirstUnitLabelObjectId);
    Obj_DestroyById(&gItemInfoSecondUnitLabelObjectId);
    gItemInfoState[0].firstLabelMessageId = 0;
    gItemInfoState[0].secondLabelMessageId = 0;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void ItemInfo_DrawSprites(u32 refreshOamRange)
{
    u8 learningRows[0x24];
    s32 learningRowCount;
    s32 v1, barDenominator;
    s16 progressValueOffsetX, progressValueOffsetY;
    void *p;
    s32 abilityRowIndex;
    u32 abilityIconIndex;
    u32 learningLimit;
    if (refreshOamRange != 0) SubOam_ClearRange(gItemInfoState[0].firstDetailOamIndex, -1);
    switch (gItemInfoDetailPanel.detailView) {
    case 0:
        break;
    case 1: {
        s32 firstOamIndex;
        firstOamIndex = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x1, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 2, 0, -1, 0);
        v1 = (s16)(gItemInfoDetailPanel.panelX + gItemInfoViewLayoutPrefix[0x54 / 2]);
        gItemInfoState[0].firstDetailOamIndex = firstOamIndex;
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x1a, v1, (s16)(gItemInfoDetailPanel.panelY + gItemInfoViewLayoutPrefix[0x56 / 2]), 1, 0, -1, 0);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x1a, v1, (s16)(gItemInfoDetailPanel.panelY + gItemInfoViewLayoutPrefix[0x58 / 2]), 1, 0, -1, 0);
        if (Unit_HasFixedLoadoutAbilityGroup(gItemInfoState[0].unit) != 0) {
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x1a, v1, (s16)(gItemInfoDetailPanel.panelY + gItemInfoViewLayoutPrefix[0x5a / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x1b, v1, (s16)(gItemInfoDetailPanel.panelY + gItemInfoViewLayoutPrefix[0x5c / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x1c, v1, (s16)(gItemInfoDetailPanel.panelY + gItemInfoViewLayoutPrefix[0x5e / 2]), 1, 0, -1, 0);
        } else {
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x1b, v1, (s16)(gItemInfoDetailPanel.panelY + gItemInfoViewLayoutPrefix[0x5a / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x1c, v1, (s16)(gItemInfoDetailPanel.panelY + gItemInfoViewLayoutPrefix[0x5c / 2]), 1, 0, -1, 0);
        }
        {
            s32 rowIndex = gItemInfoRememberedDetailView[0xc];
            if (rowIndex < 0) break;
            if (gItemInfoDetailPanel.transitionState != 2) break;
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x3e, 0x80, (s16)(rowIndex * 16 + 0x60), 0, 0, -1, 0);
        }
        break;
    }
    case 4: {
        s32 abilityGroupIconIndex;
        gItemInfoState[0].firstDetailOamIndex = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x2e, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 2, 0, -1, 0);
        switch (gItemInfoState[0].abilityGroupSelector) {
        case 0x60:
        case 0x61:
        case 0x62:
        default: abilityGroupIconIndex = 1; break;
        case 0x63: abilityGroupIconIndex = 2; break;
        case 0x64: abilityGroupIconIndex = 3; break;
        }
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + (abilityGroupIconIndex + 0x19), (s16)(gItemInfoDetailPanel.panelX + gItemInfoViewLayoutPrefix[0x98 / 2]), (s16)(gItemInfoDetailPanel.panelY + gItemInfoViewLayoutPrefix[0x9a / 2]), 1, 0, -1, 0);
        if (gItemInfoState[0].abilityProgressPointers == 0 || gItemInfoState[0].abilityProgressLimits == 0) break;
        abilityRowIndex = 0;
        goto c4;
    b4:
        {
            p = (void *)gItemInfoState[0].abilityProgressPointers[gItemInfoState[0].pageIndex * 6 + abilityRowIndex];
            learningLimit = gItemInfoState[0].abilityProgressLimits[gItemInfoState[0].pageIndex * 6 + abilityRowIndex];
            if (abilityRowIndex >= 6) goto after;
            if (p == 0) goto n4;
            if (((AbilityProgressByteAccess *)p)->packedProgress & 0x80) {
                MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.lists + (abilityRowIndex + 0x2f), 0, 1, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 1, 0, -1);
                goto n4;
            }
            MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.lists + (abilityRowIndex + 0x2f), 5, -1, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 1, 0, -1);
            ItemInfo_UploadAbilityProgressBar(abilityRowIndex, ((AbilityProgressByteAccess *)p)->packedProgress, learningLimit);
            switch (abilityRowIndex) {
            case 0: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7c / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x80 / 2]; break;
            case 1: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7e / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x80 / 2]; break;
            case 2: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7c / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x82 / 2]; break;
            case 3: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7e / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x82 / 2]; break;
            case 4: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7c / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x84 / 2]; break;
            case 5: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7e / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x84 / 2]; break;
            }
            ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(learningLimit), 3, (s16)(gItemInfoDetailPanel.panelX + progressValueOffsetX), (s16)(gItemInfoDetailPanel.panelY + progressValueOffsetY), gItemInfoViewLayoutPrefix[0xc / 2], 0, 0, -1, 0, 0);
        }
    n4:
        abilityRowIndex++;
    c4:
        if (abilityRowIndex < gItemInfoState[0].abilityRowCount) goto b4;
    after:
        if (gItemInfoState[0].pageCount > 1)
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x3c, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 1, 0, -1, 0);
        break;
    }
    case 2:
    case 3: {
        learningRowCount = ItemAbility_BuildLearningRows(gItemInfoState[0].unit, gItemInfoState[0].itemId, 3, learningRows);
        gItemInfoState[0].firstDetailOamIndex = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x2, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 2, 0, -1, 0);
        abilityRowIndex = 0;
        goto c3;
    b3:
        {
            p = learningRows + abilityRowIndex * 12;
            abilityIconIndex = ItemInfo_GetAbilityIconIndex(((ItemInfoLearningRow *)p)->abilityId);
            if (((ItemInfoLearningRow *)p)->progressDisplaySuppressed == 0) {
                if (((ItemInfoLearningRow *)p)->packedProgress & 0x80) {
                    MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.lists + (abilityRowIndex + 0x26), 0, 1, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 1, 0, -1);
                } else {
                    ItemInfo_UploadJobLabel(abilityRowIndex, ((ItemInfoLearningRow *)p)->jobLabelId);
                    MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.lists + (abilityRowIndex + 0x26), 5, 6, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 1, 0, -1);
                    if (((ItemInfoLearningRow *)p)->hasProgressPointer != 0) {
                        MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.lists + (abilityRowIndex + 0x26), 7, -1, gItemInfoDetailPanel.panelX, gItemInfoDetailPanel.panelY, 1, 0, -1);
                        ItemInfo_UploadAbilityProgressBar(abilityRowIndex, ((ItemInfoLearningRow *)p)->packedProgress, ((ItemInfoLearningRow *)p)->learningLimit);
                        ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(((ItemInfoLearningRow *)p)->learningLimit), 3, (s16)(gItemInfoDetailPanel.panelX + gItemInfoViewLayoutPrefix[0x60 / 2]), (s16)(gItemInfoDetailPanel.panelY + gItemInfoItemDetailLayoutPrefix[abilityRowIndex]), gItemInfoViewLayoutPrefix[0xc / 2], 0, 0, -1, 0, 0);
                    }
                }
            }
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + (abilityIconIndex + 0x19), (s16)(gItemInfoDetailPanel.panelX + gItemInfoViewLayoutPrefix[0x74 / 2]), (s16)(gItemInfoDetailPanel.panelY + gItemInfoDetailAbilityIconAndProgressLayout[abilityRowIndex]), 1, 0, -1, 0);
        }
        abilityRowIndex++;
    c3:
        if (abilityRowIndex < learningRowCount) goto b3;
        break;
    }
    }
    {
        v1 = Unit_GetProperty(gItemInfoState[0].unit, 0x1d);
        v1 = (s16)v1;
        ItemInfo_DrawNumber(0, v1, 3, gItemInfoViewLayoutPrefix[0x1a / 2], gItemInfoViewLayoutPrefix[0x1c / 2], gItemInfoViewLayoutPrefix[8 / 2], 0, 0, -1, 2, 1);
        barDenominator = Unit_GetProperty(gItemInfoState[0].unit, 0x1e);
        barDenominator = (s16)barDenominator;
        ItemInfo_DrawNumber(0, barDenominator, 3, gItemInfoViewLayoutPrefix[0x1e / 2], gItemInfoViewLayoutPrefix[0x20 / 2], gItemInfoViewLayoutPrefix[8 / 2], 0, 0, -1, 2, 1);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x2b, (s16)(_s32_div_f((s16)v1 * 0x2c, barDenominator) + 0x54), 0x60, 3, 0, -1, 0);
        v1 = Unit_GetProperty(gItemInfoState[0].unit, 0x1f);
        v1 = (s16)v1;
        ItemInfo_DrawNumber(0, v1, 3, gItemInfoViewLayoutPrefix[0x22 / 2], gItemInfoViewLayoutPrefix[0x24 / 2], gItemInfoViewLayoutPrefix[8 / 2], 0, 0, -1, 2, 0);
        barDenominator = Unit_GetProperty(gItemInfoState[0].unit, 0x20);
        barDenominator = (s16)barDenominator;
        ItemInfo_DrawNumber(0, barDenominator, 3, gItemInfoViewLayoutPrefix[0x26 / 2], gItemInfoViewLayoutPrefix[0x28 / 2], gItemInfoViewLayoutPrefix[8 / 2], 0, 0, -1, 2, 0);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x2c, (s16)(_s32_div_f((s16)v1 * 0x2c, barDenominator) + 0x54), 0x60, 3, 0, -1, 0);
    }
    if (refreshOamRange != 0) MenuGraphics_QueueSubOam();
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
void ItemInfo_UploadStatTilemap(u32 tilemapIndex)
{
    s32 row;
    DC_FlushRange(gItemInfoStatTilemapPointers[tilemapIndex], 0x68);
    row = 0;
    goto cond;
body:
    GXS_LoadBG2Scr(gItemInfoStatTilemapPointers[tilemapIndex] + row * 8, (((row + 9) << 5) + 12) << 1, 8);
    row++;
cond:
    if (row < 0xd) goto body;
}
#pragma opt_strength_reduction reset
