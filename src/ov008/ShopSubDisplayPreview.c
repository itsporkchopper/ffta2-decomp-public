#include "item_data.h"
#include "menu_graphics_resource.h"

typedef struct { u8 pad[0x12]; s8 selectedIngredientSlot; u8 pad2[0x39]; u8 resultIconPaletteIndex; } ShopPreviewResetView;

typedef struct { u16 selectedIngredientIds[9]; s8 selectedIngredientSlot; } ShopSelectedIngredientView;

typedef struct {
    u8 pad[0x44];
    u32 subObjIconFallbackBufferAddress;
    u8 pad1[4];
    u8 resultIconPaletteIndex;
} ShopSubObjPreviewIconStateView;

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

typedef struct {
    u8 pad[0x4a];
    s16 scrollYStep;
} ShopPreviewScrollReadyView;

typedef struct {
    u8 pad0[6];
    u16 recipeGroupId;
    u8 pad8[2];
    u8 arr[6];
    u8 ingredientSelectionMode;
    u8 ingredientSlotCount;
    u8 pad12[0x3b];
    u8 flag0 : 1;
} ShopPreviewRecipeGroupView;

typedef struct {
    u8 pad[0x12];
    u8 selectedIngredientSlot;
    u8 pad2[0x3a];
    u8 flag0 : 1;
} ShopPreviewIngredientSlotView;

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
    u16 selectedIngredientIds[3];
} ShopPreviewDecrementView;

typedef struct {
    u16 selectedIngredientIds[3];
    u16 recipeGroupId;
    u16 matchedItemId;
    u8 pad_a[6];
    u8 ingredientSelectionMode;
    u8 ingredientSlotCount;
    s8 selectedIngredientSlot;
    u8 matchedIndicatorGroup;
    u8 indicatorGroupMask;
    u8 resultMarkerAnimationTick;
    u8 pad_16[0x48 - 0x16];
    s16 previewYOffset;
    u8 pad_4a[2];
    u8 resultIconPaletteIndex;
    u8 flag0 : 1;
    u8 showMatchIndicators : 1;
} ShopRecipePreviewAccess;

typedef struct {
    u8 *recipeRuntime;
    u8 pad[0xc];
    u8 blinkPhase;
} ShopPreviewGlobalAccess;

typedef struct {
    u8 pad[0x11];
    u8 ingredientSlotCount;
} ShopPreviewGroupLabelView;

typedef struct {
    u16 f0, f2, f4, f6, matchedItemId;
    u8 pad_a[6];
    u8 ingredientSelectionMode;
    u8 f11, f12, matchedIndicatorGroup, f14, resultMarkerAnimationTick;
    u8 pad_16[0x2a];
    u16 resultMessageIdCache;
    u8 pad_42[6];
    s16 previewYOffset, scrollYStep;
    u8 pad_4c;
    u8 flag0 : 1;
} ShopPreviewScrollView;

typedef struct {
    u32 pad[3];
    void (*yieldCallback)(u32);
} ShopSubDisplayPreviewTaskPrefixView;

typedef struct {
    u32 f0;
    u32 f4;
    u32 previewStopRequested;
    u32 previewReady;
} ShopPreviewTaskControlPrefixView;

typedef struct {
    u8 pad[0x44];
    u32 subObjIconFallbackBufferAddress;
    u8 pad2[0x4d - 0x48];
    u8 redrawRequested : 1;
} ShopPreviewTaskStatePrefixView;

typedef struct { u8 pad[0x30]; } ShopPreviewRecipeGroupEntry;

typedef struct {
    u8 pad[0xc];
    u32 previewReady;
} ShopPreviewReadyControlView;

typedef struct {
    u8 pad[8];
    u32 previewStopRequested;
    u32 previewReady;
} ShopPreviewStopControlView;

typedef struct {
    u8 pad[0x44];
    u32 subObjIconFallbackBufferAddress;
} ShopPreviewCleanupView;

typedef struct {
    u8 selectionAndIndicatorState[0x18];
    s32 textObjectIds[7];
    u16 textMessageIdCache[7];
    u8 resultMessageIdCacheResetGap[2];
    u32 subObjIconFallbackBufferAddress;
    s16 yOffset;
    s16 scrollYStep;
    u8 resultIconPaletteIndex;
    u8 renderFlags;
    u8 renderFlagsResetGap[2];
} ShopPreviewState;

typedef union {
    ShopPreviewState state;
    ShopPreviewResetView reset;
    ShopSelectedIngredientView selected;
    ShopSubObjPreviewIconStateView icon;
    ShopPreviewTransitionStatePrefixView transition;
    ShopPreviewScrollReadyView scrollReady;
    ShopPreviewRecipeGroupView recipeGroup;
    ShopPreviewIngredientSlotView ingredientSlot;
    ShopIngredientPreviewStatePrefixView ingredient;
    ShopPreviewDecrementView decrement;
    ShopRecipePreviewAccess sprites;
    ShopPreviewGroupLabelView groupLabel;
    ShopPreviewScrollView scroll;
    ShopPreviewTaskStatePrefixView taskState;
    ShopPreviewCleanupView cleanup;
} ShopRecipePreviewStorage;

typedef union {
    u8 *itemState;
    ShopPreviewGlobalAccess sprites;
    ShopPreviewTaskControlPrefixView task;
    ShopPreviewReadyControlView ready;
    ShopPreviewStopControlView stop;
} ShopPreviewRootViews;

// linker-alias: gShopPreviewIngredientDisplayCodes gShopRecipePreviewSelection 0xa .bss
// linker-alias: gShopPreviewIngredientMatchMasks gShopRecipePreviewSelection 0xd .bss
// linker-alias: gShopPreviewIngredientSelectionMode gShopRecipePreviewSelection 0x10 .bss
// linker-alias: gShopPreviewIngredientSlotCount gShopRecipePreviewSelection 0x11 .bss
// linker-alias: gShopPreviewSelectedIngredientSlot gShopRecipePreviewSelection 0x12 .bss
// linker-alias: gShopPreviewMatchedIndicatorGroup gShopRecipePreviewSelection 0x13 .bss
// linker-alias: gShopPreviewIndicatorGroupMask gShopRecipePreviewSelection 0x14 .bss
// linker-alias: gShopPreviewResultMarkerAnimationTick gShopRecipePreviewSelection 0x15 .bss
// linker-alias: gShopPreviewResultMarkerAnimationResetGap gShopRecipePreviewSelection 0x16 .bss
// linker-alias: gShopPreviewGroupLabelObjectIds gShopRecipePreviewSelection 0x18 .bss
// linker-alias: gShopPreviewIngredientSlot0TextObjectId gShopRecipePreviewSelection 0x24 .bss
// linker-alias: gShopPreviewIngredientSlot1TextObjectId gShopRecipePreviewSelection 0x28 .bss
// linker-alias: gShopPreviewIngredientSlot2TextObjectId gShopRecipePreviewSelection 0x2c .bss
// linker-alias: gShopPreviewResultTextObjectId gShopRecipePreviewSelection 0x30 .bss
// linker-alias: gShopPreviewTextMessageIdCache gShopRecipePreviewSelection 0x34 .bss
// linker-alias: gShopPreviewResultMessageIdCache gShopRecipePreviewSelection 0x40 .bss
// linker-alias: gShopPreviewResultMessageIdCacheResetGap gShopRecipePreviewSelection 0x42 .bss
// linker-alias: gShopPreviewSubObjIconFallbackBuffer gShopRecipePreviewSelection 0x44 .bss
// linker-alias: gShopPreviewYOffset gShopRecipePreviewSelection 0x48 .bss
// linker-alias: gShopPreviewScrollYStep gShopRecipePreviewSelection 0x4a .bss
// linker-alias: gShopPreviewResultIconPaletteIndex gShopRecipePreviewSelection 0x4c .bss
// linker-alias: gShopPreviewRenderFlags gShopRecipePreviewSelection 0x4d .bss
// linker-alias: gShopPreviewRenderFlagsResetGap gShopRecipePreviewSelection 0x4e .bss
MenuGraphicsPaletteResource gShopSubDisplayBgPaletteLoad;
MenuGraphicsCharacterResource gShopSubDisplayBgCharacterLoad;
MenuGraphicsTilemapResource gShopSubDisplayBgTilemapLoad;
MenuGraphicsPaletteResource gShopSubDisplayObjPaletteLoad;
MenuGraphicsSpriteResource gShopSubDisplaySpriteLoad;
ShopRecipePreviewStorage gShopRecipePreviewSelection;
u32 gShopSubBgIconSlotAddresses[3];

extern ShopPreviewRootViews gShop;
extern u32 gShopPreviewGroupLabelObjectIds[7];
extern s16 gShopPreviewGroupLabelRightX[];

void Shop_SetPreviewIngredientSlot(s32 ingredientSlot);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void SubBgChar_QueueTransfer(u32, void *, u32, u32, u32);
extern void *Mem_AllocByCategory(u32, u32);
extern s32 TransferQueue_PushAndFree(u32 transferKind, u32 destination, u32 sourceAddress, u32 byteCount);

void Shop_ResetSubDisplayPreviewState(void)
{
    s32 textObjectIndex;
    MI_CpuFill8(&gShopRecipePreviewSelection, 0, sizeof(gShopRecipePreviewSelection));
    textObjectIndex = 0;
    goto cond;
body:
    gShopPreviewGroupLabelObjectIds[textObjectIndex] = -1;
    textObjectIndex++;
cond:
    if (textObjectIndex < 7) goto body;
    gShopRecipePreviewSelection.reset.selectedIngredientSlot = -1;
    gShopRecipePreviewSelection.reset.resultIconPaletteIndex = 11;
}

u32 Shop_HasSelectedPreviewIngredient(void)
{
#ifdef BUGFIX
    if ((u32)gShopRecipePreviewSelection.selected.selectedIngredientSlot >= 3) {
        return 0;
    }
#else
    //! @bug Slot -1 reads before the ingredient array during the initial text show.
#endif
    return gShopRecipePreviewSelection.selected.selectedIngredientIds[gShopRecipePreviewSelection.selected.selectedIngredientSlot] != 0;
}

u32 Shop_GetPreviewIngredientBySlot(u32 ingredientSlot)
{
    if (ingredientSlot >= 3) {
        return 0;
    }
    return gShopRecipePreviewSelection.selected.selectedIngredientIds[ingredientSlot];
}

extern u32 SubBgChar_AllocBytes(u32 heapIndex, u32 sizeBytes);

void Shop_AllocateSubBgIconSlots(void)
{
    s32 iconSlotIndex = 0;
    goto cond;
body:
    gShopSubBgIconSlotAddresses[iconSlotIndex] = SubBgChar_AllocBytes(1, 0x80);
    iconSlotIndex++;
cond:
    if (iconSlotIndex < 3) goto body;
}

extern void SubBgChar_FreeAddress(u32 heapIndex, u32 address);

void Shop_ReleaseSubBgIconSlots(void)
{
    s32 iconSlotIndex = 0;
    goto cond;
body:
    SubBgChar_FreeAddress(1, gShopSubBgIconSlotAddresses[iconSlotIndex]);
    gShopSubBgIconSlotAddresses[iconSlotIndex] = -1;
    iconSlotIndex++;
cond:
    if (iconSlotIndex < 3) goto body;
}

extern u8 gShopSubBgIconFallbackBuffer[];

void Shop_QueueSubBgIconFallback(u32 ingredientSlot)
{
    SubBgChar_QueueTransfer(1, gShopSubBgIconFallbackBuffer, gShopSubBgIconSlotAddresses[ingredientSlot], 0x80, 0);
}

extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *buf, u32 itemId);
extern void Graphics_ConvertIndexedImageToTiles(void *dst, void *src, u32 destinationFormat, u32 sourceFormat, u32 widthPixels, u32 heightPixels, u32 pal);

void Shop_QueueSubBgItemIcon(u32 ingredientSlot, u32 itemId)
{
    u8 indexedIconPixels[0x80];
    u8 iconPaletteIndex;
    void *tileBuffer;
    u32 topRowDestination;
    u32 bottomRowDestination;
    u16 *topRowEntries;
    u16 *bottomRowEntries;
    if (itemId == 0) {
        Shop_QueueSubBgIconFallback(ingredientSlot);
        return;
    }
    iconPaletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(indexedIconPixels, itemId);
    tileBuffer = Mem_AllocByCategory(0x80, 0);
    Graphics_ConvertIndexedImageToTiles(tileBuffer, indexedIconPixels, 0, 3, 16, 16, 0);
    SubBgChar_QueueTransfer(1, tileBuffer, gShopSubBgIconSlotAddresses[ingredientSlot], 0x80, 1);
    switch (ingredientSlot) {
    case 0:
        topRowDestination = 0xd2;
        bottomRowDestination = topRowDestination + 0x40;
        break;
    case 1:
        topRowDestination = 0x1d2;
        bottomRowDestination = topRowDestination + 0x40;
        break;
    case 2:
        topRowDestination = 0x2d2;
        bottomRowDestination = topRowDestination + 0x40;
        break;
    default:
        bottomRowDestination = topRowDestination = 0;
        break;
    }
    topRowEntries = Mem_AllocByCategory(4, 0);
    bottomRowEntries = Mem_AllocByCategory(4, 0);
    topRowEntries[0] = (gShopSubBgIconSlotAddresses[ingredientSlot] >> 5) | ((iconPaletteIndex + 13) << 12);
    topRowEntries[1] = topRowEntries[0] + 1;
    bottomRowEntries[0] = topRowEntries[0] + 2;
    bottomRowEntries[1] = topRowEntries[0] + 3;
    TransferQueue_PushAndFree(0x19, topRowDestination, (u32)topRowEntries, 4);
    TransferQueue_PushAndFree(0x19, bottomRowDestination, (u32)bottomRowEntries, 4);
}

extern s32 TransferQueue_Push(u32 transferKind, u32 destination, u32 sourceAddress, u32 byteCount);

void Shop_QueueSubObjItemIcon(u32 itemId)
{
    u8 indexedIconPixels[0x80];
    void *tileBuffer;
    if (itemId == 0) {
        gShopRecipePreviewSelection.icon.resultIconPaletteIndex = 11;
        TransferQueue_Push(0x23, (u32)gShopSubDisplaySpriteLoad.textureOffset + 0x380, gShopRecipePreviewSelection.icon.subObjIconFallbackBufferAddress, 0x80);
        return;
    }
    gShopRecipePreviewSelection.icon.resultIconPaletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(indexedIconPixels, itemId) + 13;
    tileBuffer = Mem_AllocByCategory(0x80, 0);
    Graphics_ConvertIndexedImageToTiles(tileBuffer, indexedIconPixels, 0, 3, 16, 16, 0);
    TransferQueue_PushAndFree(0x23, (u32)gShopSubDisplaySpriteLoad.textureOffset + 0x380, (u32)tileBuffer, 0x80);
}

extern u8 gShopPreviewIngredientSlot0TextObjectId[];
extern u8 gShopPreviewIngredientSlot1TextObjectId[];
extern u8 gShopPreviewIngredientSlot2TextObjectId[];
extern u8 gShopPreviewResultTextObjectId[];
extern u8 gShopPreviewResultMessageIdCache[];

extern void Obj_DestroyById(void *objectIdAddress);
extern void Bg_SetSubScroll(u32 bgIndex, u32 xScroll, s32 yScroll);
extern void MenuText_UpdateCachedMessage(void *textObjectIdAddress, u32 messageId, s32 xPosition, s32 yPosition, u32 bgIndex, void *cachedMessageIdAddress, u32 fontPaletteEntryIndex);

void Shop_BeginSubDisplayPreviewTransition(u32 mode)
{
#define s (&gShopRecipePreviewSelection.transition)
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

#undef s

u32 Shop_IsPreviewScrollStopped(void)
{
    return gShopRecipePreviewSelection.scrollReady.scrollYStep == 0;
}

extern u8 gShopPreviewIngredientDisplayCodes[];

extern void Shop_SortRecipeIngredientIds(u16 *out, ItemRecipeData *ingredientIds);

void Shop_SetPreviewRecipeGroup(u32 recipeGroupId)
{
    ShopRecipeGroupData *recipeGroup = Shop_GetRecipeGroupData(recipeGroupId);
    u16 sortedIngredientIds[4];
    s32 i;
    if (recipeGroupId == 0 || recipeGroup == 0 || gShopRecipePreviewSelection.recipeGroup.ingredientSelectionMode == 1) {
        return;
    }
    gShopRecipePreviewSelection.recipeGroup.flag0 = 1;
    gShopRecipePreviewSelection.recipeGroup.recipeGroupId = recipeGroupId;
    Shop_SortRecipeIngredientIds(sortedIngredientIds, ItemRecipe_GetData(recipeGroup->entries[0].itemId));
    i = gShopRecipePreviewSelection.recipeGroup.ingredientSlotCount = 0;
    goto cond;
body:
    if (sortedIngredientIds[i] != 0) {
        ExtendedItemRecord *extendedItem = SystemData_GetExtendedItemRecord(sortedIngredientIds[i]);
        ((volatile u8 *)gShopPreviewIngredientDisplayCodes)[gShopRecipePreviewSelection.recipeGroup.ingredientSlotCount] = extendedItem->unk_04;
        ((volatile ShopPreviewRecipeGroupView *)&gShopRecipePreviewSelection.recipeGroup)->ingredientSlotCount++;
    }
    i++;
cond:
    if (i < 3) goto body;
}

void Shop_SetPreviewIngredientSlot(s32 ingredientSlot)
{
    gShopRecipePreviewSelection.ingredientSlot.selectedIngredientSlot = ingredientSlot;
    gShopRecipePreviewSelection.ingredientSlot.flag0 = 1;
}

#pragma push
extern u16 gShopPreviewTextMessageIdCache[];
extern s16 gShopPreviewTextAndIndicatorLayoutParams[];
extern u8 gShopPreviewIngredientMatchMasks[];

extern void Sound_PlayMenuHenseiEffect(u32 effectId);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void Sound_PlayMenuExtEffect(u32 effectId);
extern void ItemSelect_SetItemRowMarkerVisible(u32 itemSelector, u32 itemId, u32 setFlag);
extern void Shop_SortRecipeIngredientIds(u16 *sortedIngredientIdsOut, ItemRecipeData *recipeIngredientIds);
extern u32 ItemMenu_GetItemListingFlag(u32 itemId);
extern s32 Inventory_GetOwnedCount(u32 itemId);

#define FILL(k) \
    if (recipeGroup->entries[k].itemId != 0) { \
        recipeItemIds[k] = recipeGroup->entries[k].itemId; \
        recipeData[k] = ItemRecipe_GetData(recipeItemIds[k]); \
        indicatorGroups[k] = recipeGroup->entries[k].indicatorGroup; \
    }

#pragma opt_strength_reduction off
void Shop_SetPreviewIngredient(u32 itemSelector, u32 ingredientItemId)
{
    /*DECL-START*/
    ShopRecipeGroupData *recipeGroup;
    u32 ingredientSlot;
    u32 previousIngredientId;
    s32 recipeIndex;
    s32 ingredientIndex;
    u32 resultMessageId;
    /*DECL-END*/
    ItemRecipeData *recipeData[10];
    u8 indicatorGroups[10];
    u16 recipeItemIds[10];
    u16 sortedIngredientIds[3];

    recipeGroup = Shop_GetRecipeGroupData(gShopRecipePreviewSelection.ingredient.recipeGroupId);
    ingredientSlot = gShopRecipePreviewSelection.ingredient.selectedIngredientSlot;
    previousIngredientId = gShopRecipePreviewSelection.ingredient.selectedIngredientIds[ingredientSlot];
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
    gShopRecipePreviewSelection.ingredient.redrawRequested = 1;
    MenuText_UpdateCachedMessage(&gShopPreviewGroupLabelObjectIds[ingredientSlot + 3], (u16)(ingredientItemId + 0x2af8), gShopPreviewGroupLabelRightX[7], gShopPreviewTextAndIndicatorLayoutParams[ingredientSlot], 1, &gShopPreviewTextMessageIdCache[ingredientSlot + 3], 0);
    Shop_QueueSubBgItemIcon(ingredientSlot, ingredientItemId);
    gShopRecipePreviewSelection.ingredient.selectedIngredientIds[ingredientSlot] = ingredientItemId;
    MI_CpuFill8(recipeData, 0, 0x28);
    MI_CpuFill8(recipeItemIds, 0, 0x14);
    MI_CpuFill8(indicatorGroups, 0, 0xa);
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
    ((volatile ShopIngredientPreviewStatePrefixView *)&gShopRecipePreviewSelection.ingredient)->matchedItemId = 0;
    *(u16 *)(gShop.itemState + 0x18ba) = gShopRecipePreviewSelection.ingredient.matchedIndicatorGroup = 0;
    gShopRecipePreviewSelection.ingredient.showMatchIndicators = 0;
    gShopRecipePreviewSelection.ingredient.indicatorGroupMask = 0;
    recipeIndex = 0;
    goto cond;
body:
    {
        if (recipeData[recipeIndex] == 0) goto next;
        if (ItemMenu_GetItemListingFlag(recipeItemIds[recipeIndex]) != 0) goto next;
        Shop_SortRecipeIngredientIds(sortedIngredientIds, recipeData[recipeIndex]);
        if (sortedIngredientIds[ingredientSlot] == gShopRecipePreviewSelection.ingredient.selectedIngredientIds[ingredientSlot]) {
            gShopPreviewIngredientMatchMasks[ingredientSlot] |= 1 << (indicatorGroups[recipeIndex] - 1);
        }
        ingredientIndex = 0;
        goto jc;
    jb:
        if (sortedIngredientIds[ingredientIndex] != 0 && sortedIngredientIds[ingredientIndex] != gShopRecipePreviewSelection.ingredient.selectedIngredientIds[ingredientIndex]) goto jd;
        ingredientIndex++;
    jc:
        if (ingredientIndex < 3) goto jb;
    jd:
        if (ingredientIndex < 3) {
            if (gShopRecipePreviewSelection.ingredient.selectedIngredientIds[0] == 0 && gShopRecipePreviewSelection.ingredient.selectedIngredientIds[1] == 0 && gShopRecipePreviewSelection.ingredient.selectedIngredientIds[2] == 0) goto next;
            if (gShopRecipePreviewSelection.ingredient.selectedIngredientIds[0] != 0 && gShopRecipePreviewSelection.ingredient.selectedIngredientIds[0] != sortedIngredientIds[0]) goto next;
            if (gShopRecipePreviewSelection.ingredient.selectedIngredientIds[1] != 0 && gShopRecipePreviewSelection.ingredient.selectedIngredientIds[1] != sortedIngredientIds[1]) goto next;
            if (gShopRecipePreviewSelection.ingredient.selectedIngredientIds[2] != 0 && gShopRecipePreviewSelection.ingredient.selectedIngredientIds[2] != sortedIngredientIds[2]) goto next;
            gShopRecipePreviewSelection.ingredient.showMatchIndicators = 1;
            gShopRecipePreviewSelection.ingredient.indicatorGroupMask |= 1 << (indicatorGroups[recipeIndex] - 1);
        } else {
            gShopRecipePreviewSelection.ingredient.showMatchIndicators = 1;
            gShopRecipePreviewSelection.ingredient.indicatorGroupMask = 1 << (indicatorGroups[recipeIndex] - 1);
            gShopRecipePreviewSelection.ingredient.matchedItemId = recipeItemIds[recipeIndex];
            gShopRecipePreviewSelection.ingredient.matchedIndicatorGroup = indicatorGroups[recipeIndex];
            *(u16 *)(gShop.itemState + 0x18ba) = recipeItemIds[recipeIndex];
            Sound_PlayMenuExtEffect(0x1b);
        }
    }
next:
    recipeIndex++;
cond:
    if (recipeIndex < 10) goto body;
    if (gShopRecipePreviewSelection.ingredient.matchedItemId == 0) {
        resultMessageId = (u16)(gShopRecipePreviewSelection.ingredient.recipeGroupId + 0x5dc0);
    } else if (Inventory_GetOwnedCount(gShopRecipePreviewSelection.ingredient.matchedItemId) == 0) {
        resultMessageId = 0x4662;
    } else {
        resultMessageId = (u16)(gShopRecipePreviewSelection.ingredient.matchedItemId + 0x2af8);
    }
    MenuText_UpdateCachedMessage(gShopPreviewResultTextObjectId, resultMessageId, gShopPreviewGroupLabelRightX[0xb], gShopPreviewGroupLabelRightX[0xc], 3, gShopPreviewResultMessageIdCache, 0);
    Shop_QueueSubObjItemIcon(gShopRecipePreviewSelection.ingredient.matchedItemId);
}
#pragma opt_strength_reduction reset

#undef FILL
#pragma pop

extern void Inventory_AdjustQuantity(u32 itemId, s32 quantityDelta);

void Shop_RequestSelectedIngredientDecrements(void)
{
    if (gShopRecipePreviewSelection.decrement.selectedIngredientIds[0] != 0) {
        Inventory_AdjustQuantity(gShopRecipePreviewSelection.decrement.selectedIngredientIds[0], -1);
    }
    if (gShopRecipePreviewSelection.decrement.selectedIngredientIds[1] != 0) {
        Inventory_AdjustQuantity(gShopRecipePreviewSelection.decrement.selectedIngredientIds[1], -1);
    }
    if (gShopRecipePreviewSelection.decrement.selectedIngredientIds[2] != 0) {
        Inventory_AdjustQuantity(gShopRecipePreviewSelection.decrement.selectedIngredientIds[2], -1);
    }
}

#pragma push
extern u8 (gShopPreviewIngredientDisplayCodes[]);
extern u8 (gShopPreviewIngredientMatchMasks[]);


extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern void MenuGraphics_DrawSubSprites(s32 startOamIndex, void *spriteList, s32 b, s32 c, u32 priority, u32 e, s32 paletteOverride, u32 g);
extern void MenuGraphics_DrawSubSpriteRange(void *spriteList, u8 spriteIndex, s8 lastSpriteIndex, s32 c, s16 d, u32 priority, u32 f, s8 paletteOverride);
extern void MenuGraphics_QueueSubOam(void);
extern u32 Shop_GetRecipeSlotIndicatorGroup(u32 recipeRecord, u8 recipeSlotIndex);

#define C gShopPreviewGroupLabelRightX
#define B gShopRecipePreviewSelection.sprites
#define G40 gShop.sprites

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
    u8 indicatorGroupStates[8];

    SubOam_ClearRange(0, -1);
    i = 0;
    goto c1;
b1:
    selectedSpriteIndexOffset = 0;
    MenuGraphics_DrawSubSprites(-1, &gShopSubDisplaySpriteLoad.lists[gShopPreviewIngredientDisplayCodes[i] + 0x20], C[4], (s16)(C[6] * i + C[5]), 3, 0, -1, 0);
    if (i == B.selectedIngredientSlot) {
        selectedSpriteIndexOffset = 3;
    }
    slotSpriteIndex = i + 7 + selectedSpriteIndexOffset;
    MenuGraphics_DrawSubSpriteRange(&gShopSubDisplaySpriteLoad.lists[slotSpriteIndex], 0, 0, 0x80, 0x60, 3, 0, -1);
    if (B.showMatchIndicators == 1 && B.selectedIngredientIds[i] != 0) {
        paletteOverride = 3;
    } else {
        paletteOverride = 4;
    }
    MenuGraphics_DrawSubSpriteRange(&gShopSubDisplaySpriteLoad.lists[slotSpriteIndex], 1, -1, 0x80, 0x60, 3, 0, paletteOverride);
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
    MenuGraphics_DrawSubSpriteRange(&gShopSubDisplaySpriteLoad.lists[i + 0xf], j, j, 0x80, indicatorYOffset + 0x60, 1, 0, paletteOverride);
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
            MenuGraphics_DrawSubSprites(-1, &gShopSubDisplaySpriteLoad.lists[j], (s16)((u8)(C[15] * (4 - i)) + 0x80), 0x60, 2, 0, -1, 0);
        }
        i++;
c3:
        if (i < 5) goto b3;
    }
    if (B.ingredientSelectionMode == 1) {
        j = (s32)Shop_GetRecipeGroupData(B.recipeGroupId);
        MI_CpuFill8(indicatorGroupStates, 1, 5);
        i = 0;
        goto c4;
b4:
        switch (*(u32 *)(G40.recipeRuntime + G40.recipeRuntime[0x1715] * 0x30 + i * 4 + 0x33c)) {
        case 0:
            break;
        case 1:
            ka = Shop_GetRecipeSlotIndicatorGroup(j, i) - 1;
            if (indicatorGroupStates[ka] != 1) {
                if (indicatorGroupStates[ka] != 0) break;
            }
            indicatorGroupStates[ka] = 2;
            break;
        case 2:
            groupCode = Shop_GetRecipeSlotIndicatorGroup(j, i);
            if (B.matchedIndicatorGroup == groupCode) {
                groupIndex = groupCode - 1;
                indicatorGroupStates[groupIndex] = 4;
            } else {
                groupIndex = groupCode - 1;
                indicatorGroupStates[groupIndex] = 3;
            }
            break;
        case 3:
            kc = Shop_GetRecipeSlotIndicatorGroup(j, i) - 1;
            if (indicatorGroupStates[kc] == 1) {
                indicatorGroupStates[kc] = 0;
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
        switch (indicatorGroupStates[i]) {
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
            MenuGraphics_DrawSubSpriteRange(&gShopSubDisplaySpriteLoad.lists[14], i, i, 0x80, 0x5d, 1, 0, -1);
            break;
        }
        MenuGraphics_DrawSubSprites(-1, &gShopSubDisplaySpriteLoad.lists[indicatorSpriteIndex], (s16)(C[13] - i * C[15]), (s16)(j + (C[14] + B.previewYOffset)), 1, 0, -1, 0);
        i++;
c5:
        if (i < 5) goto b5;
        ((volatile OamSpritePart *)gShopSubDisplaySpriteLoad.lists[6].sprites)[5].paletteIndex = B.resultIconPaletteIndex;
        MenuGraphics_DrawSubSprites(-1, &gShopSubDisplaySpriteLoad.lists[6], 0x80, (s16)(B.previewYOffset + 0x60), 3, 0, -1, 0);
        MenuGraphics_DrawSubSprites(-1, &gShopSubDisplaySpriteLoad.lists[14], 0x80, (s16)(B.previewYOffset + 0x60), 2, 0, -1, 0);
    }
    if (B.matchedItemId != 0) {
        MenuGraphics_DrawSubSprites(-1, &gShopSubDisplaySpriteLoad.lists[B.resultMarkerAnimationTick / 12 + 0x29], 0x80, 0x60, 3, 0, -1, 0);
    }
    MenuGraphics_QueueSubOam();
}

#undef G40
#undef B
#undef C
#pragma pop

#pragma push
extern s16 gShopPreviewIngredientLayoutParams[];

extern s32 Msg_MeasureMaxLineWidth(u32 messageId, u32 arg);
extern void MenuText_UpdateCachedMessage(void *textObjectId, u32 messageId, s32 x, s32 y, u32 bgIndex, void *cachedMessageId, u32 g);
extern void Obj_DestroyById(void *p);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Shop_UpdatePreviewIngredientGroupLabels(void)
{
    s32 i;
    u32 messageId;
    s32 r;
    i = 0;
    goto c1;
b1:
    messageId = (u16)(gShopPreviewIngredientDisplayCodes[i] + 0x4687);
    r = Msg_MeasureMaxLineWidth(messageId, 0);
    r = (s16)(gShopPreviewGroupLabelRightX[0] - r);
    MenuText_UpdateCachedMessage(&gShopPreviewGroupLabelObjectIds[i], messageId, r, gShopPreviewIngredientLayoutParams[i], 1, &gShopPreviewTextMessageIdCache[i], 0);
    i++;
c1:
    if (i < (r = gShopRecipePreviewSelection.groupLabel.ingredientSlotCount)) goto b1;
    i = r;
    goto c2;
b2:
    Obj_DestroyById(&gShopPreviewGroupLabelObjectIds[i]);
    gShopPreviewTextMessageIdCache[i] = 0;
    i++;
c2:
    if (i < 3) goto b2;
}
#pragma pop

extern void Bg_SetSubScroll(u32 i, u32 b, s32 c);

void Shop_UpdateSubDisplayPreviewScroll(void)
{
    if (gShopRecipePreviewSelection.scroll.scrollYStep != 0) {
        gShopRecipePreviewSelection.scroll.flag0 = 1;
    }
    gShopRecipePreviewSelection.scroll.previewYOffset = gShopRecipePreviewSelection.scroll.previewYOffset + gShopRecipePreviewSelection.scroll.scrollYStep;
    Bg_SetSubScroll(3, 0, -gShopRecipePreviewSelection.scroll.previewYOffset);
    if (gShopRecipePreviewSelection.scroll.previewYOffset < 0) {
        gShopRecipePreviewSelection.scroll.previewYOffset = 0;
        gShopRecipePreviewSelection.scroll.scrollYStep = 0;
        Bg_SetSubScroll(3, 0, -gShopRecipePreviewSelection.scroll.previewYOffset);
    } else if (gShopRecipePreviewSelection.scroll.previewYOffset > 0x30) {
        gShopRecipePreviewSelection.scroll.previewYOffset = 0x30;
        gShopRecipePreviewSelection.scroll.scrollYStep = 0;
        gShopRecipePreviewSelection.scroll.ingredientSelectionMode = 0;
        Bg_SetSubScroll(3, 0, -gShopRecipePreviewSelection.scroll.previewYOffset);
        Obj_DestroyById(gShopPreviewResultTextObjectId);
        gShopRecipePreviewSelection.scroll.resultMessageIdCache = 0;
        gShopRecipePreviewSelection.scroll.matchedItemId = 0;
        gShopRecipePreviewSelection.scroll.matchedIndicatorGroup = 0;
        *(u16 *)(gShop.itemState + 0x18ba) = 0;
    }
    gShopRecipePreviewSelection.scroll.resultMarkerAnimationTick++;
    if (gShopRecipePreviewSelection.scroll.resultMarkerAnimationTick % 12 == 0) {
        gShopRecipePreviewSelection.scroll.flag0 = 1;
        if (gShopRecipePreviewSelection.scroll.resultMarkerAnimationTick >= 0x24) {
            gShopRecipePreviewSelection.scroll.resultMarkerAnimationTick = 0;
        }
    }
}

extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_BeginResourceLoad(void *loadState, u32 resourceIndex, u32 allocationCategory);
extern s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *resourceLoadState);
extern s32 MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *characterLoadState);
extern s32 MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *tilemapLoadState);
extern s32 MenuGraphics_FinishSpriteLoad(MenuGraphicsSpriteResource *spriteLoadState);
extern void MI_CpuCopy8(u32 sourceAddress, u32 destinationAddress, u32 byteCount);
extern void MenuGraphics_UploadSubBgPalette(MenuGraphicsPaletteResource *paletteLoadState);
extern void MenuGraphics_UploadSubBgCharacters(MenuGraphicsCharacterResource *characterLoadState, u32 bgIndex);
extern void MenuGraphics_UploadSubBgTilemap(MenuGraphicsTilemapResource *tilemapLoadState, u32 bgIndex);
extern void MenuGraphics_UploadSubObjPalette(MenuGraphicsPaletteResource *paletteLoadState);
extern void MenuGraphics_UploadSubObjTextures(MenuGraphicsSpriteResource *spriteLoadState);
extern void MenuGraphics_LoadSubResourcePositions(ShopSubDisplayPreviewTaskPrefixView *task, u32 sectionIndex, void *destination);

void Shop_RunSubDisplayPreviewTask(ShopSubDisplayPreviewTaskPrefixView *task)
{
    u32 fallbackIconBufferAddress;
    gShop.task.previewStopRequested = 0;
    gShop.task.previewReady = 0;
    MenuGraphics_ResetSubDisplay();
    MI_CpuFill8(&gShopSubDisplayBgPaletteLoad, 0, sizeof(gShopSubDisplayBgPaletteLoad));
    gShopSubDisplayBgPaletteLoad.paletteOffset = -1;
    gShopSubDisplayBgPaletteLoad.heapId = 5;
    MI_CpuFill8(&gShopSubDisplayBgCharacterLoad, 0, sizeof(gShopSubDisplayBgCharacterLoad));
    gShopSubDisplayBgCharacterLoad.characterOffset = -1;
    MI_CpuFill8(&gShopSubDisplayBgTilemapLoad, 0, sizeof(gShopSubDisplayBgTilemapLoad));
    gShopSubDisplayBgTilemapLoad.screenOffset = -1;
    gShopSubDisplayBgTilemapLoad.heapId = 5;
    MI_CpuFill8(&gShopSubDisplayObjPaletteLoad, 0, sizeof(gShopSubDisplayObjPaletteLoad));
    gShopSubDisplayObjPaletteLoad.paletteOffset = -1;
    gShopSubDisplayObjPaletteLoad.heapId = 5;
    MI_CpuFill8(&gShopSubDisplaySpriteLoad, 0, sizeof(gShopSubDisplaySpriteLoad));
    gShopSubDisplaySpriteLoad.textureOffset = -1;
    gShopSubDisplaySpriteLoad.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gShopSubDisplayBgPaletteLoad, 0x45, 2);
    MenuGraphics_BeginResourceLoad(&gShopSubDisplayBgCharacterLoad, 0x46, 2);
    MenuGraphics_BeginResourceLoad(&gShopSubDisplayBgTilemapLoad, 0x47, 2);
    MenuGraphics_BeginResourceLoad(&gShopSubDisplayObjPaletteLoad, 0x48, 2);
    MenuGraphics_BeginResourceLoad(&gShopSubDisplaySpriteLoad, 0x49, 2);
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(&gShopSubDisplayBgPaletteLoad) != 0
            && MenuGraphics_FinishCharacterLoad(&gShopSubDisplayBgCharacterLoad) != 0
            && MenuGraphics_FinishTilemapLoad(&gShopSubDisplayBgTilemapLoad) != 0
            && MenuGraphics_FinishResourceLoad(&gShopSubDisplayObjPaletteLoad) != 0
            && MenuGraphics_FinishSpriteLoad(&gShopSubDisplaySpriteLoad) != 0) {
            break;
        }
        task->yieldCallback(1);
    }
    fallbackIconBufferAddress = (u32)Mem_AllocByCategory(0x80, 0);
    gShopRecipePreviewSelection.taskState.subObjIconFallbackBufferAddress = fallbackIconBufferAddress;
    MI_CpuCopy8((u32)(gShopSubDisplaySpriteLoad.textureData + 0x380), fallbackIconBufferAddress, 0x80);
    MenuGraphics_UploadSubBgPalette(&gShopSubDisplayBgPaletteLoad);
    MenuGraphics_UploadSubBgCharacters(&gShopSubDisplayBgCharacterLoad, 0);
    MenuGraphics_UploadSubBgTilemap(&gShopSubDisplayBgTilemapLoad, 0);
    MenuGraphics_UploadSubObjPalette(&gShopSubDisplayObjPaletteLoad);
    MenuGraphics_UploadSubObjTextures(&gShopSubDisplaySpriteLoad);
    Shop_AllocateSubBgIconSlots();
    MenuGraphics_LoadSubResourcePositions(task, 2, (u8 *)gShopPreviewGroupLabelRightX);
    gShop.task.previewReady = 1;
    goto cond;
body:
    Shop_UpdateSubDisplayPreviewScroll();
    if (gShopRecipePreviewSelection.taskState.redrawRequested == 1) {
        gShopRecipePreviewSelection.taskState.redrawRequested = 0;
        Shop_DrawSubDisplayPreviewSprites();
        Shop_UpdatePreviewIngredientGroupLabels();
    }
    task->yieldCallback(1);
cond:
    if (gShop.task.previewStopRequested == 0) goto body;
}

extern void Task_Create(u32 heapId, void *entryPoint, u32 stackByteCount, u32 taskId);

void Shop_OpenSelectedPreview(void)
{
    Shop_ResetSubDisplayPreviewState();
    Shop_SetPreviewRecipeGroup(*(u16 *)((u8 *)&((ShopPreviewRecipeGroupEntry *)(gShop.itemState + 0x334))[gShop.itemState[0x1715]]));
    Task_Create(3, Shop_RunSubDisplayPreviewTask, 0x1000, 0xbc);
}

u32 Shop_IsPreviewReady(void)
{
    return gShop.ready.previewReady;
}

#pragma push
extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *palette, s32 clearPalette);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex, s32 clearVram);
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex, s32 clearVram);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *palette, s32 clearPalette);
extern void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *spriteResource, s32 clearVram);
extern void Mem_FreeAny(u32 ptr);

#pragma opt_strength_reduction off
void Shop_StopSubDisplayPreview(void)
{
    s32 i;
    gShop.stop.previewStopRequested = 1;
    gShop.stop.previewReady = 0;
    MenuGraphics_ReleaseSubBgPalette(&gShopSubDisplayBgPaletteLoad, 1);
    MenuGraphics_ReleaseSubBgCharacters(&gShopSubDisplayBgCharacterLoad, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(&gShopSubDisplayBgTilemapLoad, 0, 1);
    MenuGraphics_ReleaseSubObjPalette(&gShopSubDisplayObjPaletteLoad, 1);
    MenuGraphics_ReleaseSprites(&gShopSubDisplaySpriteLoad, 1);
    Mem_FreeAny(gShopRecipePreviewSelection.cleanup.subObjIconFallbackBufferAddress);
    Shop_ReleaseSubBgIconSlots();
    i = 0;
    goto c;
b:
    Obj_DestroyById(&gShopPreviewGroupLabelObjectIds[i]);
    i++;
c:
    if (i < 7) goto b;
}
#pragma opt_strength_reduction reset
#pragma pop
