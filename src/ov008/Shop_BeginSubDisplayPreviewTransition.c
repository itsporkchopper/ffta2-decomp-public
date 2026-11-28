#include "types.h"

typedef struct {
    u16 ingredientSlot0ItemId, ingredientSlot1ItemId, ingredientSlot2ItemId, recipeGroupId, matchedItemId;
    u8 pad_a[3];
    u8 ingredientSlot0MatchMask, ingredientSlot1MatchMask, ingredientSlot2MatchMask, ingredientSelectionMode;
    u8 pad_11[0x29];
    u16 ingredientSlot0CachedMessageId, ingredientSlot1CachedMessageId, ingredientSlot2CachedMessageId;
    u8 pad_40[8];
    s16 previewYOffset, previewScrollYStep;
    u8 pad_4c;
    u8 renderFlags;
} ShopPreviewTransitionStatePrefixView;

extern ShopPreviewTransitionStatePrefixView gShopRecipePreviewSelection;
extern u8 gShopPreviewIngredientSlot0TextObjectId[];
extern u8 gShopPreviewIngredientSlot1TextObjectId[];
extern u8 gShopPreviewIngredientSlot2TextObjectId[];
extern u8 gShopPreviewResultTextObjectId[];
extern u8 gShopPreviewResultMessageIdCache[];
extern s16 gShopPreviewGroupLabelRightX[];

extern void Shop_SetPreviewIngredientSlot(s32 ingredientSlot);
extern void Shop_QueueSubBgIconFallback(u32 ingredientSlot);
extern void Shop_QueueSubObjItemIcon(u32 itemId);
extern void Obj_DestroyById(void *objectIdAddress);
extern void Bg_SetSubScroll(u32 bgIndex, u32 xScroll, s32 yScroll);
extern void MenuText_UpdateCachedMessage(void *textObjectIdAddress, u32 messageId, s32 xPosition, s32 yPosition, u32 bgIndex, void *cachedMessageIdAddress, u32 fontPaletteEntryIndex);

void Shop_BeginSubDisplayPreviewTransition(u32 mode)
{
#define s (&gShopRecipePreviewSelection)
    if (s->ingredientSelectionMode == mode) {
        return;
    }
    if (mode == 0) {
        s->previewScrollYStep = 8;
        Shop_SetPreviewIngredientSlot(-1);
        s->ingredientSlot0ItemId = 0;
        s->ingredientSlot1ItemId = 0;
        s->ingredientSlot2ItemId = 0;
        Obj_DestroyById(gShopPreviewIngredientSlot0TextObjectId);
        s->ingredientSlot0CachedMessageId = 0;
        Obj_DestroyById(gShopPreviewIngredientSlot1TextObjectId);
        s->ingredientSlot1CachedMessageId = 0;
        Obj_DestroyById(gShopPreviewIngredientSlot2TextObjectId);
        s->ingredientSlot2CachedMessageId = 0;
        Shop_QueueSubBgIconFallback(0);
        Shop_QueueSubBgIconFallback(1);
        Shop_QueueSubBgIconFallback(2);
        s->ingredientSlot0MatchMask = 0;
        s->ingredientSlot1MatchMask = 0;
        s->ingredientSlot2MatchMask = 0;
        s->matchedItemId = 0;
        s->renderFlags &= ~2;
    } else if (mode == 1) {
        s->ingredientSelectionMode = 1;
        s->previewYOffset = 0x30;
        s->previewScrollYStep = -8;
        Bg_SetSubScroll(3, 0, -s->previewYOffset);
        MenuText_UpdateCachedMessage(gShopPreviewResultTextObjectId, (u16)(s->recipeGroupId + 0x5dc0), gShopPreviewGroupLabelRightX[0xb], gShopPreviewGroupLabelRightX[0xc], 3, gShopPreviewResultMessageIdCache, 0);
        Shop_QueueSubObjItemIcon(0);
    }
}
