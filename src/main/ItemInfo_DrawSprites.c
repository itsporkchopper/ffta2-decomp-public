#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct { u8 pageIndex; u8 pageCount; u16 abilityRowCount; u16 itemId; u8 pad6[0xa]; u32 *abilityProgressPointers; u32 unit; u32 *abilityProgressLimits; s32 abilityGroupSelector; u8 pad20[0x78]; s8 firstDetailOamIndex; } ItemInfoAbilityDisplayAccess;
typedef struct { s32 detailMode; u8 pad4[4]; s32 transitionState; s16 x; s16 y; } ItemInfoDetailPanelAccess;
typedef struct { u8 pad[0xc]; u8 *spriteLists; } SpriteListPointerAccess;
typedef struct { u8 packedProgress; } AbilityProgressByteAccess;
typedef struct { u8 progressPointerBytes[4]; u16 abilityId; u8 pad6; u8 progressDisplaySuppressed; u8 hasProgressPointer; u8 jobLabelId; u8 learningLimit; u8 packedProgress; } ItemAbilityLearningRowAccess;

extern ItemInfoAbilityDisplayAccess gItemInfoState[];
extern ItemInfoDetailPanelAccess gItemInfoDetailPanel[];
extern SpriteListPointerAccess gItemInfoSpriteLoad;
extern s16 gItemInfoViewLayoutPrefix[];
extern s8 gItemInfoRememberedDetailView[];
extern s16 gItemInfoItemDetailLayoutPrefix[];
extern s16 gItemInfoDetailAbilityIconAndProgressLayout[];

extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern s32 MenuGraphics_DrawSubSprites(s32 startOamIndex, void *spriteList, s32 x, s32 y, s32 priority, s32 f, s32 paletteOverride, s32 h);
extern void MenuGraphics_DrawSubSpriteRange(void *spriteList, s32 firstSpriteIndex, s32 lastSpriteIndex, s32 offsetX, s32 offsetY, s32 priority, s32 f, s32 paletteOverride);
extern void MenuGraphics_QueueSubOam(void);
extern u32 Unit_HasFixedLoadoutAbilityGroup(u32 unit);
extern u32 ItemAbility_BuildLearningRows(u32 unit, u32 itemId, u32 clearRowCount, void *learningRows);
extern u32 ItemInfo_GetAbilityIconIndex(u32 abilityId);
extern void ItemInfo_UploadAbilityProgressBar(u8 barSlot, u32 progressValue, u16 progressLimit);
extern void ItemInfo_UploadJobLabel(u8 labelSlotIndex, u32 jobLabelId);
extern s32 AbilityProgress_GetDisplayValue(u32 progressValue);
extern void ItemInfo_DrawNumber(s32 signedMode, s32 value, s32 maxDigits, s32 rightX, s32 y, s32 digitSpacing, s32 showLeadingZeros, s32 glyphBankSelector, s32 paletteOverride, s32 priority, s32 useOverflowGlyphs);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 _s32_div_f(s32 numerator, s32 denominator);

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
    switch (gItemInfoDetailPanel[0].detailMode) {
    case 0:
        break;
    case 1: {
        s32 firstOamIndex;
        firstOamIndex = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 8, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 2, 0, -1, 0);
        v1 = (s16)(gItemInfoDetailPanel[0].x + gItemInfoViewLayoutPrefix[0x54 / 2]);
        gItemInfoState[0].firstDetailOamIndex = firstOamIndex;
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].y + gItemInfoViewLayoutPrefix[0x56 / 2]), 1, 0, -1, 0);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].y + gItemInfoViewLayoutPrefix[0x58 / 2]), 1, 0, -1, 0);
        if (Unit_HasFixedLoadoutAbilityGroup(gItemInfoState[0].unit) != 0) {
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].y + gItemInfoViewLayoutPrefix[0x5a / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd8, v1, (s16)(gItemInfoDetailPanel[0].y + gItemInfoViewLayoutPrefix[0x5c / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xe0, v1, (s16)(gItemInfoDetailPanel[0].y + gItemInfoViewLayoutPrefix[0x5e / 2]), 1, 0, -1, 0);
        } else {
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd8, v1, (s16)(gItemInfoDetailPanel[0].y + gItemInfoViewLayoutPrefix[0x5a / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xe0, v1, (s16)(gItemInfoDetailPanel[0].y + gItemInfoViewLayoutPrefix[0x5c / 2]), 1, 0, -1, 0);
        }
        {
            s32 rowIndex = gItemInfoRememberedDetailView[0xc];
            if (rowIndex < 0) break;
            if (gItemInfoDetailPanel[0].transitionState != 2) break;
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x1f0, 0x80, (s16)(rowIndex * 16 + 0x60), 0, 0, -1, 0);
        }
        break;
    }
    case 4: {
        s32 abilityGroupIconIndex;
        gItemInfoState[0].firstDetailOamIndex = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x170, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 2, 0, -1, 0);
        switch (gItemInfoState[0].abilityGroupSelector) {
        case 0x60:
        case 0x61:
        case 0x62:
        default: abilityGroupIconIndex = 1; break;
        case 0x63: abilityGroupIconIndex = 2; break;
        case 0x64: abilityGroupIconIndex = 3; break;
        }
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + (abilityGroupIconIndex + 0x19) * 8, (s16)(gItemInfoDetailPanel[0].x + gItemInfoViewLayoutPrefix[0x98 / 2]), (s16)(gItemInfoDetailPanel[0].y + gItemInfoViewLayoutPrefix[0x9a / 2]), 1, 0, -1, 0);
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
                MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (abilityRowIndex + 0x2f) * 8, 0, 1, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
                goto n4;
            }
            MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (abilityRowIndex + 0x2f) * 8, 5, -1, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
            ItemInfo_UploadAbilityProgressBar(abilityRowIndex, ((AbilityProgressByteAccess *)p)->packedProgress, learningLimit);
            switch (abilityRowIndex) {
            case 0: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7c / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x80 / 2]; break;
            case 1: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7e / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x80 / 2]; break;
            case 2: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7c / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x82 / 2]; break;
            case 3: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7e / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x82 / 2]; break;
            case 4: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7c / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x84 / 2]; break;
            case 5: progressValueOffsetX = gItemInfoViewLayoutPrefix[0x7e / 2]; progressValueOffsetY = gItemInfoViewLayoutPrefix[0x84 / 2]; break;
            }
            ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(learningLimit), 3, (s16)(gItemInfoDetailPanel[0].x + progressValueOffsetX), (s16)(gItemInfoDetailPanel[0].y + progressValueOffsetY), gItemInfoViewLayoutPrefix[0xc / 2], 0, 0, -1, 0, 0);
        }
    n4:
        abilityRowIndex++;
    c4:
        if (abilityRowIndex < gItemInfoState[0].abilityRowCount) goto b4;
    after:
        if (gItemInfoState[0].pageCount > 1)
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x1e0, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1, 0);
        break;
    }
    case 2:
    case 3: {
        learningRowCount = ItemAbility_BuildLearningRows(gItemInfoState[0].unit, gItemInfoState[0].itemId, 3, learningRows);
        gItemInfoState[0].firstDetailOamIndex = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x10, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 2, 0, -1, 0);
        abilityRowIndex = 0;
        goto c3;
    b3:
        {
            p = learningRows + abilityRowIndex * 12;
            abilityIconIndex = ItemInfo_GetAbilityIconIndex(((ItemAbilityLearningRowAccess *)p)->abilityId);
            if (((ItemAbilityLearningRowAccess *)p)->progressDisplaySuppressed == 0) {
                if (((ItemAbilityLearningRowAccess *)p)->packedProgress & 0x80) {
                    MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (abilityRowIndex + 0x26) * 8, 0, 1, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
                } else {
                    ItemInfo_UploadJobLabel(abilityRowIndex, ((ItemAbilityLearningRowAccess *)p)->jobLabelId);
                    MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (abilityRowIndex + 0x26) * 8, 5, 6, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
                    if (((ItemAbilityLearningRowAccess *)p)->hasProgressPointer != 0) {
                        MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (abilityRowIndex + 0x26) * 8, 7, -1, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
                        ItemInfo_UploadAbilityProgressBar(abilityRowIndex, ((ItemAbilityLearningRowAccess *)p)->packedProgress, ((ItemAbilityLearningRowAccess *)p)->learningLimit);
                        ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(((ItemAbilityLearningRowAccess *)p)->learningLimit), 3, (s16)(gItemInfoDetailPanel[0].x + gItemInfoViewLayoutPrefix[0x60 / 2]), (s16)(gItemInfoDetailPanel[0].y + gItemInfoItemDetailLayoutPrefix[abilityRowIndex]), gItemInfoViewLayoutPrefix[0xc / 2], 0, 0, -1, 0, 0);
                    }
                }
            }
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + (abilityIconIndex + 0x19) * 8, (s16)(gItemInfoDetailPanel[0].x + gItemInfoViewLayoutPrefix[0x74 / 2]), (s16)(gItemInfoDetailPanel[0].y + gItemInfoDetailAbilityIconAndProgressLayout[abilityRowIndex]), 1, 0, -1, 0);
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
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x158, (s16)(_s32_div_f((s16)v1 * 0x2c, barDenominator) + 0x54), 0x60, 3, 0, -1, 0);
        v1 = Unit_GetProperty(gItemInfoState[0].unit, 0x1f);
        v1 = (s16)v1;
        ItemInfo_DrawNumber(0, v1, 3, gItemInfoViewLayoutPrefix[0x22 / 2], gItemInfoViewLayoutPrefix[0x24 / 2], gItemInfoViewLayoutPrefix[8 / 2], 0, 0, -1, 2, 0);
        barDenominator = Unit_GetProperty(gItemInfoState[0].unit, 0x20);
        barDenominator = (s16)barDenominator;
        ItemInfo_DrawNumber(0, barDenominator, 3, gItemInfoViewLayoutPrefix[0x26 / 2], gItemInfoViewLayoutPrefix[0x28 / 2], gItemInfoViewLayoutPrefix[8 / 2], 0, 0, -1, 2, 0);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x160, (s16)(_s32_div_f((s16)v1 * 0x2c, barDenominator) + 0x54), 0x60, 3, 0, -1, 0);
    }
    if (refreshOamRange != 0) MenuGraphics_QueueSubOam();
}
