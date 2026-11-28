#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u16 a, b; } ItemCategoryPanelTransitionHalfwordPair;

typedef struct { ItemCategoryPanelTransitionHalfwordPair transitionHalfwordPairs[4]; } CategoryPanelTransitionPairStorage;

typedef struct {
    u8 pad[0x1c];
    s16 xPosition;
    s16 yPosition;
    u8 pad20[4];
    u8 f24[0x58];
    u8 itemSelectObjectKind;
    u8 pad7d[3];
    u32 ready : 1;
    s32 closeRequested : 1;
    u32 closeRequestLatched : 1;
    u32 closed : 1;
    s32 destroyOnClose : 1;
    u8 hitRectManagerStorage[0x1c8 - 0x84];
    u8 b1c8;
    u8 selectedCategoryIndex;
    u8 categoryCount;
    u8 categoryIds[8];
} ItemCategoryPanelView;

typedef struct {
    u32 messageId;
    u32 argument0;
} CategoryPanelMessagePrefixView;

typedef struct {
    u8 pad[4];
    u8 categoryId;
    u8 pad2[11];
} ItemCategoryIdStrideView;

typedef struct {
    u16 categoryCount;
    u16 selectedCategoryIndex;
    u8 pad[0xc];
} CategoryTablePrefixView;

typedef struct {
    u8 b0;
    u8 pad[3];
    CategoryTablePrefixView *categoryTable;
    void *layoutResource;
} CategoryPanelCreationArgs;

typedef struct {
    u8 pad[4];
    s16 layoutOriginX;
    s16 layoutOriginY;
    u16 layoutWidth;
    u16 layoutHeight;
    s16 elementX;
    s16 elementY;
    u16 elementWidth;
    u16 elementHeight;
} Z;

typedef struct {
    u8 pad[8];
    u32 flagsAndWeights;
} CategoryTabElementPrefixView;

typedef struct { s32 left, top, right, bottom; } CategoryPanelHitRect;

extern const CategoryPanelTransitionPairStorage gItemSelectCategoryPanelTransitionPreset;
extern const u8 gItemSelectFirstHiddenCategoryElementId[];
extern const u8 gItemSelectFirstSelectedTabElementId[];
extern const u8 gItemSelectCategoryTabElementIdTail[];

extern Z *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, void *parentObject);
extern CategoryTabElementPrefixView *UiElement_FindById(void *elementStorage, u32 id);
extern void UiObj_SetRect(void *object, s16 xPosition, s16 yPosition, s32 width, u16 height);
extern void UiElement_SetVisibleWithChildren(void *element, s32 visible);
extern void HitRects_Init(void *hitRectManager);
extern void UiImage_SetTextureRectIndex(void *imageElement, u32 textureRectIndex);
extern void HitRects_Add(void *hitRectManager, void *rectangle, s32 flags);
extern void ItemSelect_SetCategorySelection(void *categoryPanel, u32 selectedIndex);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_ShowTree(void *object);
extern void HitRects_Register(void *hitRectManager);
extern void HitRects_Unregister(void *hitRectManager);
extern void UiObj_Destroy(void *object);
extern void UiObj_HideTree(void *object);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 ItemSelect_HandleCategoryPanelMessage(ItemCategoryPanelView *categoryPanel, CategoryPanelMessagePrefixView *message)
{
    switch (message->messageId) {
    case 1: {
        CategoryPanelCreationArgs *creationArgs;
        Z *layoutHeader;
        CategoryPanelHitRect tabHitRect;
        CategoryPanelTransitionPairStorage transitionPair;
        void *layoutResource;
        u32 sourceCategoryCount;
        s32 tabIndex;
        s32 hiddenTabCount;
        s32 tabTableByteOffset;
        u8 categoryId;
        u8 *categoryIdsOut;
        u32 selectedTabElementId;
        u32 textureRectIndex;
        CategoryTabElementPrefixView *selectedTabElement;
        creationArgs = (CategoryPanelCreationArgs *)message->argument0;
        categoryPanel->itemSelectObjectKind = 0x14;
        layoutResource = creationArgs->layoutResource;
        if (categoryPanel == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(categoryPanel->f24, layoutResource, 0xc, categoryPanel);
        }
        UiObj_SetRect(categoryPanel, layoutHeader->layoutOriginX, layoutHeader->layoutOriginY, layoutHeader->layoutWidth, layoutHeader->layoutHeight);
        tabIndex = 0;
        *(u32 *)((u8 *)categoryPanel + 0x80) = tabIndex;
        categoryPanel->b1c8 = creationArgs->b0;
        sourceCategoryCount = creationArgs->categoryTable->categoryCount;
        categoryPanel->categoryCount = sourceCategoryCount;
        hiddenTabCount = 8 - (sourceCategoryCount & 0xff);
        goto c1;
b1:
        UiElement_SetVisibleWithChildren(UiElement_FindById(categoryPanel->f24, *(const u16 *)(gItemSelectFirstHiddenCategoryElementId + tabIndex * 6)), 0);
        tabIndex++;
c1:
        if (tabIndex < hiddenTabCount) goto b1;
        HitRects_Init(categoryPanel->hitRectManagerStorage);
        tabIndex = 0;
        goto c2;
b2:
        {
            CategoryTablePrefixView *categoryTable;
            categoryIdsOut = categoryPanel->categoryIds;
            categoryTable = ((volatile CategoryPanelCreationArgs *)creationArgs)->categoryTable;
            tabTableByteOffset = (tabIndex + hiddenTabCount) * 6;
            categoryId = ((ItemCategoryIdStrideView *)categoryTable)[tabIndex].categoryId;
            selectedTabElementId = *(const volatile u16 *)(gItemSelectFirstSelectedTabElementId + tabTableByteOffset);
            categoryIdsOut[tabIndex] = categoryId;
            { u32 categoryTextureRectBaseIndex = 0x34; textureRectIndex = (u8)(categoryTextureRectBaseIndex + (categoryId - 1) * 2); }
            selectedTabElement = UiElement_FindById(categoryPanel->f24, selectedTabElementId);
            UiImage_SetTextureRectIndex(selectedTabElement, textureRectIndex);
            {
                Z *tabBounds = (Z *)selectedTabElement;
                tabHitRect.left = categoryPanel->xPosition + tabBounds->elementX;
                tabHitRect.top = categoryPanel->yPosition + tabBounds->elementY;
                tabHitRect.right = tabHitRect.left + tabBounds->elementWidth;
                tabHitRect.bottom = tabHitRect.top + tabBounds->elementHeight;
            }
            HitRects_Add(categoryPanel->hitRectManagerStorage, &tabHitRect, 4);
            UiImage_SetTextureRectIndex(UiElement_FindById(categoryPanel->f24, *(const u16 *)(gItemSelectCategoryTabElementIdTail + tabTableByteOffset)), (u8)(textureRectIndex + 1));
            tabIndex++;
        }
c2:
        if (tabIndex < categoryPanel->categoryCount) goto b2;
        ItemSelect_SetCategorySelection(categoryPanel, (u8)creationArgs->categoryTable->selectedCategoryIndex);
        if (categoryPanel->categoryCount == 1) {
            UiElement_FindById(categoryPanel->f24, 8)->flagsAndWeights &= ~0x400000;
            UiElement_FindById(categoryPanel->f24, 9)->flagsAndWeights &= ~0x400000;
        }
        transitionPair = gItemSelectCategoryPanelTransitionPreset;
        UiObj_ConfigureTransitions(categoryPanel, &transitionPair);
        UiObj_ShowTree(categoryPanel);
        break;
    }
    case 5:
        HitRects_Register(categoryPanel->hitRectManagerStorage);
        categoryPanel->ready = 1;
        break;
    case 8:
        if (categoryPanel->closeRequested) {
            UiObj_HideTree(categoryPanel);
            categoryPanel->closeRequested = 0;
        }
        break;
    case 4:
        HitRects_Unregister(categoryPanel->hitRectManagerStorage);
        break;
    case 6:
        categoryPanel->closed = 1;
        if (categoryPanel->destroyOnClose) {
            UiObj_Destroy(categoryPanel);
        }
        break;
    default:
        return Stub_ReturnZero(categoryPanel, 0);
    }
    return 0;
}
