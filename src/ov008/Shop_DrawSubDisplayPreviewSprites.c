#include "types.h"

typedef struct {
    u32 a;
    u32 sprites;
} ShopPreviewSpriteListAccess;

typedef struct {
    u16 selectedIngredientIds[3];
    u16 recipeGroupId;
    u16 matchedItemId;
    u8 pad_a[6];
    u8 f10;
    u8 ingredientSlotCount;
    s8 selectedIngredientSlot;
    u8 matchedIndicatorGroup;
    u8 indicatorGroupMask;
    u8 f15;
    u8 pad_16[0x48 - 0x16];
    s16 previewYOffset;
    u8 pad_4a[2];
    u8 f4c;
    u8 flag0 : 1;
    u8 showMatchIndicators : 1;
} ShopRecipePreviewAccess;

typedef struct {
    u8 *recipeRuntime;
    u8 pad[0xc];
    u8 blinkPhase;
} ShopPreviewGlobalAccess;

extern ShopRecipePreviewAccess (gShopRecipePreviewSelection);
extern ShopPreviewGlobalAccess (gShop);
extern u32 (gShopSubDisplaySpriteLoad[10]);
extern s16 (gShopPreviewGroupLabelRightX[]);
extern u8 (gShopPreviewIngredientDisplayCodes[]);
extern u8 (gShopPreviewIngredientMatchMasks[]);


extern void SubOam_ClearRange(s32 a, s32 b);
extern void MenuGraphics_DrawSubSprites(s32 a, void *p, s32 b, s32 c, u32 d, u32 e, s32 f, u32 g);
extern void MenuGraphics_DrawSubSpriteRange(void *p, u8 a, s8 b, s32 c, s16 d, u32 e, u32 f, s8 g);
extern void MenuGraphics_QueueSubOam(void);
extern u32 Shop_GetRecipeGroupData(u32 v);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Shop_GetRecipeSlotIndicatorGroup(u32 a, u8 b);

#define TAB ((ShopPreviewSpriteListAccess *)gShopSubDisplaySpriteLoad[3])
#define C gShopPreviewGroupLabelRightX
#define B gShopRecipePreviewSelection
#define G40 gShop

#pragma optimization_level 2
void Shop_DrawSubDisplayPreviewSprites(void)
{
    s32 i;
    s32 j;
    s32 indicatorSpriteIndex;
    s32 selectedSpriteIndexOffset;
    s32 indicatorYOffset;
    s32 slotSpriteIndex;
    s32 paletteOverride;
    s32 ka;
    s32 groupCode;
    s32 groupIndex;
    s32 kc;
    u8 buf[8];

    SubOam_ClearRange(0, -1);
    i = 0;
    goto c1;
b1:
    selectedSpriteIndexOffset = 0;
    MenuGraphics_DrawSubSprites(-1, &TAB[gShopPreviewIngredientDisplayCodes[i] + 0x20], C[4], (s16)(C[6] * i + C[5]), 3, 0, -1, 0);
    if (i == B.selectedIngredientSlot) {
        selectedSpriteIndexOffset = 3;
    }
    slotSpriteIndex = i + 7 + selectedSpriteIndexOffset;
    MenuGraphics_DrawSubSpriteRange(&TAB[slotSpriteIndex], 0, 0, 0x80, 0x60, 3, 0, -1);
    if (B.showMatchIndicators == 1 && B.selectedIngredientIds[i] != 0) {
        paletteOverride = 3;
    } else {
        paletteOverride = 4;
    }
    MenuGraphics_DrawSubSpriteRange(&TAB[slotSpriteIndex], 1, -1, 0x80, 0x60, 3, 0, paletteOverride);
    j = 0;
    goto c2;
b2:
    indicatorYOffset = 0;
    if (gShopPreviewIngredientMatchMasks[i] & (1 << j)) {
        paletteOverride = 3;
    } else {
        paletteOverride = 4;
    }
    if (B.matchedItemId != 0) {
        if (B.indicatorGroupMask & (1 << j)) {
            indicatorYOffset = -3;
        }
    }
    MenuGraphics_DrawSubSpriteRange(&TAB[i + 0xf], j, j, 0x80, indicatorYOffset + 0x60, 1, 0, paletteOverride);
    j++;
c2:
    if (j < 5) goto b2;
    i++;
c1:
    if (i < B.ingredientSlotCount) goto b1;
    if (B.showMatchIndicators == 1) {
        j = 0x12;
        switch (B.ingredientSlotCount) {
        case 2:
            if (B.matchedItemId != 0) {
                j = 0x13;
            } else if (B.selectedIngredientIds[0] != 0) {
                j = 0x1a;
            } else if (B.selectedIngredientIds[1] != 0) {
                j = 0x1b;
            } else if (B.selectedIngredientIds[2] != 0) {
                j = 0x1c;
            }
            break;
        case 3:
            if (B.matchedItemId == 0) {
                if (B.selectedIngredientIds[0] != 0) {
                    if (B.selectedIngredientIds[1] != 0) {
                        j = 0x14;
                    } else if (B.selectedIngredientIds[2] != 0) {
                        j = 0x16;
                    } else {
                        j = 0x1a;
                    }
                } else if (B.selectedIngredientIds[1] != 0) {
                    if (B.selectedIngredientIds[2] != 0) {
                        j = 0x15;
                    } else {
                        j = 0x1b;
                    }
                } else {
                    j = 0x1c;
                }
            }
        }
        i = 0;
        goto c3;
b3:
        if (B.indicatorGroupMask & (1 << i)) {
            MenuGraphics_DrawSubSprites(-1, &TAB[j], (s16)((u8)(C[15] * (4 - i)) + 0x80), 0x60, 2, 0, -1, 0);
        }
        i++;
c3:
        if (i < 5) goto b3;
    }
    if (B.f10 == 1) {
        j = Shop_GetRecipeGroupData(B.recipeGroupId);
        MI_CpuFill8(buf, 1, 5);
        i = 0;
        goto c4;
b4:
        switch (*(u32 *)(G40.recipeRuntime + G40.recipeRuntime[0x1715] * 0x30 + i * 4 + 0x33c)) {
        case 0:
            break;
        case 1:
            ka = Shop_GetRecipeSlotIndicatorGroup(j, i) - 1;
            if (buf[ka] != 1) {
                if (buf[ka] != 0) break;
            }
            buf[ka] = 2;
            break;
        case 2:
            groupCode = Shop_GetRecipeSlotIndicatorGroup(j, i);
            if (B.matchedIndicatorGroup == groupCode) {
                groupIndex = groupCode - 1;
                buf[groupIndex] = 4;
            } else {
                groupIndex = groupCode - 1;
                buf[groupIndex] = 3;
            }
            break;
        case 3:
            kc = Shop_GetRecipeSlotIndicatorGroup(j, i) - 1;
            if (buf[kc] == 1) {
                buf[kc] = 0;
            }
            break;
        }
        i++;
c4:
        if (i < 10) goto b4;
        i = 0;
        goto c5;
b5:
        j = 0;
        switch (buf[i]) {
        default:
            indicatorSpriteIndex = 4;
            break;
        case 1:
            indicatorSpriteIndex = 5;
            break;
        case 2:
            indicatorSpriteIndex = 2;
            break;
        case 3:
            indicatorSpriteIndex = 1;
            break;
        case 4:
            G40.blinkPhase++;
            if (G40.blinkPhase >= 4) {
                G40.blinkPhase = 0;
            }
            if (G40.blinkPhase / 2 > 0) {
                indicatorSpriteIndex = 3;
            } else {
                indicatorSpriteIndex = 1;
            }
            j = -3;
            MenuGraphics_DrawSubSpriteRange(&TAB[14], i, i, 0x80, 0x5d, 1, 0, -1);
            break;
        }
        MenuGraphics_DrawSubSprites(-1, &TAB[indicatorSpriteIndex], (s16)(C[13] - i * C[15]), (s16)(j + (C[14] + B.previewYOffset)), 1, 0, -1, 0);
        i++;
c5:
        if (i < 5) goto b5;
        ((volatile u8 *)((u32 *)TAB)[13])[0x5d] = B.f4c;
        MenuGraphics_DrawSubSprites(-1, &TAB[6], 0x80, (s16)(B.previewYOffset + 0x60), 3, 0, -1, 0);
        MenuGraphics_DrawSubSprites(-1, &TAB[14], 0x80, (s16)(B.previewYOffset + 0x60), 2, 0, -1, 0);
    }
    if (B.matchedItemId != 0) {
        MenuGraphics_DrawSubSprites(-1, &TAB[B.f15 / 12 + 0x29], 0x80, 0x60, 3, 0, -1, 0);
    }
    MenuGraphics_QueueSubOam();
}
