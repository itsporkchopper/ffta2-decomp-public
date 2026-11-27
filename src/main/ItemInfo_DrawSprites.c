#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct { u8 pageIndex; u8 pageCount; u16 abilityRowCount; u16 itemId; u8 pad6[0xa]; u32 *abilityProgressPointers; u32 unit; u32 *abilityProgressLimits; s32 abilityGroupSelector; u8 pad20[0x78]; s8 firstDetailOamIndex; } ItemInfoAbilityDisplayAccess;
typedef struct { s32 detailMode; u8 pad4[4]; s32 f8; s16 x; s16 y; } ItemInfoDetailPanelAccess;
typedef struct { u8 pad[0xc]; u8 *spriteLists; } SpriteListPointerAccess;
typedef struct { u8 packedProgress; } AbilityProgressByteAccess;
typedef struct { u8 progressPointerBytes[4]; u16 abilityId; u8 pad6; u8 b7; u8 hasProgressPointer; u8 jobLabelId; u8 learningLimit; u8 packedProgress; } ItemAbilityLearningRowAccess;

extern ItemInfoAbilityDisplayAccess gItemInfoState[];
extern ItemInfoDetailPanelAccess gItemInfoDetailPanel[];
extern SpriteListPointerAccess gItemInfoSpriteLoad;
extern s16 data_02132c14[];
extern s8 gItemInfoRememberedDetailView[];
extern s16 data_02132c76[];
extern s16 data_02132c8a[];

extern void SubOam_ClearRange(s32 a, s32 b);
extern s32 MenuGraphics_DrawSubSprites(s32 a, void *p, s32 x, s32 y, s32 e, s32 f, s32 g, s32 h);
extern void MenuGraphics_DrawSubSpriteRange(void *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void MenuGraphics_QueueSubOam(void);
extern u32 Unit_HasFixedLoadoutAbilityGroup(u32 o);
extern u32 ItemAbility_BuildLearningRows(u32 o, u32 h, u32 c, void *out);
extern u32 ItemInfo_GetAbilityIconIndex(u32 a);
extern void ItemInfo_UploadAbilityProgressBar(u8 a, u32 b, u16 c);
extern void ItemInfo_UploadJobLabel(u8 a, u32 b);
extern s32 AbilityProgress_GetDisplayValue(u32 a);
extern void ItemInfo_DrawNumber(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern u32 Unit_GetProperty(u32 o, u32 i);
extern s32 _s32_div_f(s32 a, s32 b);

void ItemInfo_DrawSprites(u32 refreshOamRange)
{
    u8 learningRows[0x24];
    s32 learningRowCount;
    s32 v1, barDenominator;
    s16 x, y;
    void *p;
    s32 i;
    u32 abilityIconIndex;
    u32 learningLimit;
    if (refreshOamRange != 0) SubOam_ClearRange(gItemInfoState[0].firstDetailOamIndex, -1);
    switch (gItemInfoDetailPanel[0].detailMode) {
    case 0:
        break;
    case 1: {
        s32 firstOamIndex;
        firstOamIndex = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 8, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 2, 0, -1, 0);
        v1 = (s16)(gItemInfoDetailPanel[0].x + data_02132c14[0x54 / 2]);
        gItemInfoState[0].firstDetailOamIndex = firstOamIndex;
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].y + data_02132c14[0x56 / 2]), 1, 0, -1, 0);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].y + data_02132c14[0x58 / 2]), 1, 0, -1, 0);
        if (Unit_HasFixedLoadoutAbilityGroup(gItemInfoState[0].unit) != 0) {
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].y + data_02132c14[0x5a / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd8, v1, (s16)(gItemInfoDetailPanel[0].y + data_02132c14[0x5c / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xe0, v1, (s16)(gItemInfoDetailPanel[0].y + data_02132c14[0x5e / 2]), 1, 0, -1, 0);
        } else {
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xd8, v1, (s16)(gItemInfoDetailPanel[0].y + data_02132c14[0x5a / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xe0, v1, (s16)(gItemInfoDetailPanel[0].y + data_02132c14[0x5c / 2]), 1, 0, -1, 0);
        }
        {
            s32 rowIndex = gItemInfoRememberedDetailView[0xc];
            if (rowIndex < 0) break;
            if (gItemInfoDetailPanel[0].f8 != 2) break;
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
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + (abilityGroupIconIndex + 0x19) * 8, (s16)(gItemInfoDetailPanel[0].x + data_02132c14[0x98 / 2]), (s16)(gItemInfoDetailPanel[0].y + data_02132c14[0x9a / 2]), 1, 0, -1, 0);
        if (gItemInfoState[0].abilityProgressPointers == 0 || gItemInfoState[0].abilityProgressLimits == 0) break;
        i = 0;
        goto c4;
    b4:
        {
            p = (void *)gItemInfoState[0].abilityProgressPointers[gItemInfoState[0].pageIndex * 6 + i];
            learningLimit = gItemInfoState[0].abilityProgressLimits[gItemInfoState[0].pageIndex * 6 + i];
            if (i >= 6) goto after;
            if (p == 0) goto n4;
            if (((AbilityProgressByteAccess *)p)->packedProgress & 0x80) {
                MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (i + 0x2f) * 8, 0, 1, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
                goto n4;
            }
            MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (i + 0x2f) * 8, 5, -1, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
            ItemInfo_UploadAbilityProgressBar(i, ((AbilityProgressByteAccess *)p)->packedProgress, learningLimit);
            switch (i) {
            case 0: x = data_02132c14[0x7c / 2]; y = data_02132c14[0x80 / 2]; break;
            case 1: x = data_02132c14[0x7e / 2]; y = data_02132c14[0x80 / 2]; break;
            case 2: x = data_02132c14[0x7c / 2]; y = data_02132c14[0x82 / 2]; break;
            case 3: x = data_02132c14[0x7e / 2]; y = data_02132c14[0x82 / 2]; break;
            case 4: x = data_02132c14[0x7c / 2]; y = data_02132c14[0x84 / 2]; break;
            case 5: x = data_02132c14[0x7e / 2]; y = data_02132c14[0x84 / 2]; break;
            }
            ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(learningLimit), 3, (s16)(gItemInfoDetailPanel[0].x + x), (s16)(gItemInfoDetailPanel[0].y + y), data_02132c14[0xc / 2], 0, 0, -1, 0, 0);
        }
    n4:
        i++;
    c4:
        if (i < gItemInfoState[0].abilityRowCount) goto b4;
    after:
        if (gItemInfoState[0].pageCount > 1)
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x1e0, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1, 0);
        break;
    }
    case 2:
    case 3: {
        learningRowCount = ItemAbility_BuildLearningRows(gItemInfoState[0].unit, gItemInfoState[0].itemId, 3, learningRows);
        gItemInfoState[0].firstDetailOamIndex = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x10, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 2, 0, -1, 0);
        i = 0;
        goto c3;
    b3:
        {
            p = learningRows + i * 12;
            abilityIconIndex = ItemInfo_GetAbilityIconIndex(((ItemAbilityLearningRowAccess *)p)->abilityId);
            if (((ItemAbilityLearningRowAccess *)p)->b7 == 0) {
                if (((ItemAbilityLearningRowAccess *)p)->packedProgress & 0x80) {
                    MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (i + 0x26) * 8, 0, 1, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
                } else {
                    ItemInfo_UploadJobLabel(i, ((ItemAbilityLearningRowAccess *)p)->jobLabelId);
                    MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (i + 0x26) * 8, 5, 6, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
                    if (((ItemAbilityLearningRowAccess *)p)->hasProgressPointer != 0) {
                        MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (i + 0x26) * 8, 7, -1, gItemInfoDetailPanel[0].x, gItemInfoDetailPanel[0].y, 1, 0, -1);
                        ItemInfo_UploadAbilityProgressBar(i, ((ItemAbilityLearningRowAccess *)p)->packedProgress, ((ItemAbilityLearningRowAccess *)p)->learningLimit);
                        ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(((ItemAbilityLearningRowAccess *)p)->learningLimit), 3, (s16)(gItemInfoDetailPanel[0].x + data_02132c14[0x60 / 2]), (s16)(gItemInfoDetailPanel[0].y + data_02132c76[i]), data_02132c14[0xc / 2], 0, 0, -1, 0, 0);
                    }
                }
            }
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + (abilityIconIndex + 0x19) * 8, (s16)(gItemInfoDetailPanel[0].x + data_02132c14[0x74 / 2]), (s16)(gItemInfoDetailPanel[0].y + data_02132c8a[i]), 1, 0, -1, 0);
        }
        i++;
    c3:
        if (i < learningRowCount) goto b3;
        break;
    }
    }
    {
        v1 = Unit_GetProperty(gItemInfoState[0].unit, 0x1d);
        v1 = (s16)v1;
        ItemInfo_DrawNumber(0, v1, 3, data_02132c14[0x1a / 2], data_02132c14[0x1c / 2], data_02132c14[8 / 2], 0, 0, -1, 2, 1);
        barDenominator = Unit_GetProperty(gItemInfoState[0].unit, 0x1e);
        barDenominator = (s16)barDenominator;
        ItemInfo_DrawNumber(0, barDenominator, 3, data_02132c14[0x1e / 2], data_02132c14[0x20 / 2], data_02132c14[8 / 2], 0, 0, -1, 2, 1);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x158, (s16)(_s32_div_f((s16)v1 * 0x2c, barDenominator) + 0x54), 0x60, 3, 0, -1, 0);
        v1 = Unit_GetProperty(gItemInfoState[0].unit, 0x1f);
        v1 = (s16)v1;
        ItemInfo_DrawNumber(0, v1, 3, data_02132c14[0x22 / 2], data_02132c14[0x24 / 2], data_02132c14[8 / 2], 0, 0, -1, 2, 0);
        barDenominator = Unit_GetProperty(gItemInfoState[0].unit, 0x20);
        barDenominator = (s16)barDenominator;
        ItemInfo_DrawNumber(0, barDenominator, 3, data_02132c14[0x26 / 2], data_02132c14[0x28 / 2], data_02132c14[8 / 2], 0, 0, -1, 2, 0);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x160, (s16)(_s32_div_f((s16)v1 * 0x2c, barDenominator) + 0x54), 0x60, 3, 0, -1, 0);
    }
    if (refreshOamRange != 0) MenuGraphics_QueueSubOam();
}
