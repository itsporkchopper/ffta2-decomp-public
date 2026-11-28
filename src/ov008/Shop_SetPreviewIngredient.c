#include "types.h"

typedef struct {
    u16 selectedIngredientIds[3];
    u16 recipeGroupId;
    u16 matchedItemId;
    u8 pad_a[3];
    u8 ingredientMatchMasks[3];
    u8 ingredientSelectionMode, ingredientSlotCount;
    u8 selectedIngredientSlot;
    u8 matchedIndicatorGroup;
    u8 indicatorGroupMask;
    u8 pad_15[0x38];
    u8 redrawRequested : 1;
    u8 showMatchIndicators : 1;
} ShopIngredientPreviewStatePrefixView;

typedef struct {
    u16 id;
    u8 n;
    u8 pad;
} ShopRecipeGroupEntryView;

typedef struct {
    u32 hdr;
    ShopRecipeGroupEntryView e[10];
} ShopRecipeGroupRecordView;

extern ShopIngredientPreviewStatePrefixView gShopRecipePreviewSelection;
extern u32 gShopPreviewGroupLabelObjectIds[];
extern u16 gShopPreviewTextMessageIdCache[];
extern s16 gShopPreviewGroupLabelRightX[];
extern s16 gShopPreviewTextAndIndicatorLayoutParams[];
extern u8 *gShop;
extern u8 gShopPreviewIngredientMatchMasks[];
extern u8 gShopPreviewResultTextObjectId[];
extern u8 gShopPreviewResultMessageIdCache[];

extern ShopRecipeGroupRecordView *Shop_GetRecipeGroupData(u32 recipeGroupId);
extern u16 *ItemRecipe_GetData(s32 itemId);
extern void Sound_PlayMenuHenseiEffect(u32 effectId);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void Sound_PlayMenuExtEffect(u32 effectId);
extern void ItemSelect_SetItemRowMarkerVisible(u32 itemSelector, u32 itemId, u32 setFlag);
extern void MenuText_UpdateCachedMessage(void *textObjectIdAddress, u32 messageId, s32 xPosition, s32 yPosition, u32 bgIndex, void *cachedMessageIdAddress, u32 fontPaletteEntryIndex);
extern void Shop_QueueSubBgItemIcon(u32 ingredientSlot, u32 itemId);
extern void Shop_SortRecipeIngredientIds(u16 *sortedIngredientIdsOut, u16 *recipeIngredientIds);
extern void Shop_QueueSubObjItemIcon(u32 itemId);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 ItemMenu_GetItemListingFlag(u32 itemId);
extern u32 Inventory_GetOwnedCount(u32 itemId);

#define FILL(k) \
    if (r->e[k].id != 0) { \
        ids[k] = r->e[k].id; \
        vals[k] = ItemRecipe_GetData(ids[k]); \
        cnt[k] = r->e[k].n; \
    }

#pragma opt_strength_reduction off
void Shop_SetPreviewIngredient(u32 itemSelector, u32 ingredientItemId)
{
    /*DECL-START*/
    ShopRecipeGroupRecordView *r;
    u32 ingredientSlot;
    u32 previousIngredientId;
    s32 recipeIndex;
    s32 ingredientIndex;
    u32 resultMessageId;
    /*DECL-END*/
    u16 *vals[10];
    u8 cnt[10];
    u16 ids[10];
    u16 sortedIngredientIds[3];

    r = Shop_GetRecipeGroupData(gShopRecipePreviewSelection.recipeGroupId);
    ingredientSlot = gShopRecipePreviewSelection.selectedIngredientSlot;
    previousIngredientId = gShopRecipePreviewSelection.selectedIngredientIds[ingredientSlot];
    if (ingredientItemId == 0) {
        if (previousIngredientId != 0) {
            Sound_PlayMenuHenseiEffect(1);
            ItemSelect_SetItemRowMarkerVisible(itemSelector, previousIngredientId, 0);
        } else {
            Sound_PlayMenuEffect(10);
        }
    } else {
        Sound_PlayMenuHenseiEffect(0);
        if (previousIngredientId != 0) {
            ItemSelect_SetItemRowMarkerVisible(itemSelector, previousIngredientId, 0);
        }
        ItemSelect_SetItemRowMarkerVisible(itemSelector, ingredientItemId, 1);
    }
    gShopRecipePreviewSelection.redrawRequested = 1;
    MenuText_UpdateCachedMessage(&gShopPreviewGroupLabelObjectIds[ingredientSlot + 3], (u16)(ingredientItemId + 0x2af8), gShopPreviewGroupLabelRightX[7], gShopPreviewTextAndIndicatorLayoutParams[ingredientSlot], 1, &gShopPreviewTextMessageIdCache[ingredientSlot + 3], 0);
    Shop_QueueSubBgItemIcon(ingredientSlot, ingredientItemId);
    gShopRecipePreviewSelection.selectedIngredientIds[ingredientSlot] = ingredientItemId;
    MI_CpuFill8(vals, 0, 0x28);
    MI_CpuFill8(ids, 0, 0x14);
    MI_CpuFill8(cnt, 0, 0xa);
    FILL(0)
    FILL(1)
    FILL(2)
    FILL(3)
    FILL(4)
    FILL(5)
    FILL(6)
    FILL(7)
    FILL(8)
    FILL(9)
    ((volatile u8 *)gShopPreviewIngredientMatchMasks)[ingredientSlot] = 0;
    ((volatile ShopIngredientPreviewStatePrefixView *)&gShopRecipePreviewSelection)->matchedItemId = 0;
    *(u16 *)(gShop + 0x18ba) = gShopRecipePreviewSelection.matchedIndicatorGroup = 0;
    gShopRecipePreviewSelection.showMatchIndicators = 0;
    gShopRecipePreviewSelection.indicatorGroupMask = 0;
    recipeIndex = 0;
    goto cond;
body:
    {
        if (vals[recipeIndex] == 0) goto next;
        if (ItemMenu_GetItemListingFlag(ids[recipeIndex]) != 0) goto next;
        Shop_SortRecipeIngredientIds(sortedIngredientIds, vals[recipeIndex]);
        if (sortedIngredientIds[ingredientSlot] == gShopRecipePreviewSelection.selectedIngredientIds[ingredientSlot]) {
            gShopPreviewIngredientMatchMasks[ingredientSlot] |= 1 << (cnt[recipeIndex] - 1);
        }
        ingredientIndex = 0;
        goto jc;
    jb:
        if (sortedIngredientIds[ingredientIndex] != 0 && sortedIngredientIds[ingredientIndex] != gShopRecipePreviewSelection.selectedIngredientIds[ingredientIndex]) goto jd;
        ingredientIndex++;
    jc:
        if (ingredientIndex < 3) goto jb;
    jd:
        if (ingredientIndex < 3) {
            if (gShopRecipePreviewSelection.selectedIngredientIds[0] == 0 && gShopRecipePreviewSelection.selectedIngredientIds[1] == 0 && gShopRecipePreviewSelection.selectedIngredientIds[2] == 0) goto next;
            if (gShopRecipePreviewSelection.selectedIngredientIds[0] != 0 && gShopRecipePreviewSelection.selectedIngredientIds[0] != sortedIngredientIds[0]) goto next;
            if (gShopRecipePreviewSelection.selectedIngredientIds[1] != 0 && gShopRecipePreviewSelection.selectedIngredientIds[1] != sortedIngredientIds[1]) goto next;
            if (gShopRecipePreviewSelection.selectedIngredientIds[2] != 0 && gShopRecipePreviewSelection.selectedIngredientIds[2] != sortedIngredientIds[2]) goto next;
            gShopRecipePreviewSelection.showMatchIndicators = 1;
            gShopRecipePreviewSelection.indicatorGroupMask |= 1 << (cnt[recipeIndex] - 1);
        } else {
            gShopRecipePreviewSelection.showMatchIndicators = 1;
            gShopRecipePreviewSelection.indicatorGroupMask = 1 << (cnt[recipeIndex] - 1);
            gShopRecipePreviewSelection.matchedItemId = ids[recipeIndex];
            gShopRecipePreviewSelection.matchedIndicatorGroup = cnt[recipeIndex];
            *(u16 *)(gShop + 0x18ba) = ids[recipeIndex];
            Sound_PlayMenuExtEffect(0x1b);
        }
    }
next:
    recipeIndex++;
cond:
    if (recipeIndex < 10) goto body;
    if (gShopRecipePreviewSelection.matchedItemId == 0) {
        resultMessageId = (u16)(gShopRecipePreviewSelection.recipeGroupId + 0x5dc0);
    } else if (Inventory_GetOwnedCount(gShopRecipePreviewSelection.matchedItemId) == 0) {
        resultMessageId = 0x4662;
    } else {
        resultMessageId = (u16)(gShopRecipePreviewSelection.matchedItemId + 0x2af8);
    }
    MenuText_UpdateCachedMessage(gShopPreviewResultTextObjectId, resultMessageId, gShopPreviewGroupLabelRightX[0xb], gShopPreviewGroupLabelRightX[0xc], 3, gShopPreviewResultMessageIdCache, 0);
    Shop_QueueSubObjItemIcon(gShopRecipePreviewSelection.matchedItemId);
}
#pragma opt_strength_reduction reset
