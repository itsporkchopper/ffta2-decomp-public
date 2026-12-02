#include "ui_object.h"

typedef struct { u16 a, b; } ItemCategoryPanelTransitionHalfwordPair;

typedef struct { ItemCategoryPanelTransitionHalfwordPair transitionHalfwordPairs[4]; } CategoryPanelTransitionPairStorage;

typedef struct {
    UiObj base;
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

typedef struct { s32 left, top, right, bottom; } CategoryPanelHitRect;

extern const CategoryPanelTransitionPairStorage gItemSelectCategoryPanelTransitionPreset;
typedef struct {
    u16 hiddenElementId;
    u16 selectedElementId;
    u16 unselectedElementId;
} ItemSelectCategoryTabElementIds;

// linker-alias: gItemSelectFirstSelectedTabElementId gItemSelectFirstHiddenCategoryElementId 2 .rodata
// linker-alias: gItemSelectCategoryTabElementIdTail gItemSelectFirstHiddenCategoryElementId 4 .rodata
const ItemSelectCategoryTabElementIds gItemSelectFirstHiddenCategoryElementId[] = {
    {0x0e, 0x0f, 0x10},
    {0x11, 0x12, 0x13},
    {0x14, 0x15, 0x16},
    {0x17, 0x18, 0x19},
    {0x1a, 0x1b, 0x1c},
    {0x1d, 0x1e, 0x1f},
    {0x20, 0x21, 0x22},
    {0x23, 0x24, 0x25},
};

extern const u8 gItemSelectFirstSelectedTabElementId[];
extern const u8 gItemSelectCategoryTabElementIdTail[];

extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, void *parentObject);
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiObj_SetRect(void *object, s16 xPosition, s16 yPosition, s32 width, u16 height);
extern void UiElement_SetVisibleWithChildren(void *element, s32 visible);
extern void HitRects_Init(void *hitRectManager);
extern void UiImage_SetTextureRectIndex(void *imageElement, u32 textureRectIndex);
extern void HitRects_Add(void *hitRectManager, void *rectangle, s32 flags);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_ShowTree(void *object);
extern void HitRects_Register(void *hitRectManager);
extern void HitRects_Unregister(void *hitRectManager);
extern void UiObj_Destroy(void *object);
extern void UiObj_HideTree(void *object);
extern u32 Stub_ReturnZero(void *o, s32 v);

extern void UiText_SetMessage(void *textElement, u32 messageId, u32 z);

#pragma opt_propagation off
#pragma opt_common_subs off
void ItemSelect_SetCategorySelection(ItemCategoryPanelView *categoryPanel, u32 selectedIndex)
{
    s32 hiddenTabCount;
    s32 tabIndex;

    if (categoryPanel == 0) return;
    if (selectedIndex >= categoryPanel->categoryCount) return;
    categoryPanel->selectedCategoryIndex = selectedIndex;
    UiText_SetMessage(UiElement_FindById(&categoryPanel->base.elementStorage, 0x26), (u16)(categoryPanel->categoryIds[categoryPanel->selectedCategoryIndex] + 0x46b4), 0);
    tabIndex = 0;
    hiddenTabCount = 8 - categoryPanel->categoryCount;
    goto cond;
body:
    {
        s32 tabRecordByteOffset = (tabIndex + hiddenTabCount) * 6;
        UiElement *tabElement;
        tabElement = UiElement_FindById(&categoryPanel->base.elementStorage, *(const u16 *)(gItemSelectFirstSelectedTabElementId + tabRecordByteOffset));
        tabElement->visible = tabIndex == selectedIndex;
        tabElement = UiElement_FindById(&categoryPanel->base.elementStorage, *(const u16 *)(gItemSelectCategoryTabElementIdTail + tabRecordByteOffset));
        tabElement->visible = tabIndex == selectedIndex ? 0 : (tabIndex = tabIndex, 1);
    }
    tabIndex++;
cond:
    if (tabIndex < categoryPanel->categoryCount) goto body;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset

#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 ItemSelect_HandleCategoryPanelMessage(ItemCategoryPanelView *categoryPanel, CategoryPanelMessagePrefixView *message)
{
    switch (message->messageId) {
    case 1: {
        CategoryPanelCreationArgs *creationArgs;
        UiLayoutHeader *layoutBounds;
        CategoryPanelHitRect tabHitRect;
        CategoryPanelTransitionPairStorage transitionStorage;
        void *layoutResource;
        u32 sourceCategoryCount;
        s32 tabIndex;
        s32 hiddenTabCount;
        s32 tabTableByteOffset;
        u8 categoryId;
        u8 *categoryIdsOut;
        u32 selectedTabElementId;
        u32 textureRectIndex;
        UiElement *selectedTabElement;
        creationArgs = (CategoryPanelCreationArgs *)message->argument0;
        categoryPanel->itemSelectObjectKind = 0x14;
        layoutResource = creationArgs->layoutResource;
        if (categoryPanel == 0) {
            layoutBounds = 0;
        } else {
            layoutBounds = UiElements_BuildFromLayout(&categoryPanel->base.elementStorage, layoutResource, 0xc, categoryPanel);
        }
        UiObj_SetRect(categoryPanel, layoutBounds->originX, layoutBounds->originY, layoutBounds->width, layoutBounds->height);
        tabIndex = 0;
        *(u32 *)((u8 *)categoryPanel + 0x80) = tabIndex;
        categoryPanel->b1c8 = creationArgs->b0;
        sourceCategoryCount = creationArgs->categoryTable->categoryCount;
        categoryPanel->categoryCount = sourceCategoryCount;
        hiddenTabCount = 8 - (sourceCategoryCount & 0xff);
        goto c1;
b1:
        UiElement_SetVisibleWithChildren(UiElement_FindById(&categoryPanel->base.elementStorage, *(const u16 *)((const u8 *)gItemSelectFirstHiddenCategoryElementId + tabIndex * 6)), 0);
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
            selectedTabElement = UiElement_FindById(&categoryPanel->base.elementStorage, selectedTabElementId);
            UiImage_SetTextureRectIndex(selectedTabElement, textureRectIndex);
            {
                UiElement *tabBounds = selectedTabElement;
                tabHitRect.left = categoryPanel->base.x + tabBounds->x;
                tabHitRect.top = categoryPanel->base.y + tabBounds->y;
                tabHitRect.right = tabHitRect.left + tabBounds->widthBits;
                tabHitRect.bottom = tabHitRect.top + tabBounds->heightBits;
            }
            HitRects_Add(categoryPanel->hitRectManagerStorage, &tabHitRect, 4);
            UiImage_SetTextureRectIndex(UiElement_FindById(&categoryPanel->base.elementStorage, *(const u16 *)(gItemSelectCategoryTabElementIdTail + tabTableByteOffset)), (u8)(textureRectIndex + 1));
            tabIndex++;
        }
c2:
        if (tabIndex < categoryPanel->categoryCount) goto b2;
        ItemSelect_SetCategorySelection(categoryPanel, (u8)creationArgs->categoryTable->selectedCategoryIndex);
        if (categoryPanel->categoryCount == 1) {
            ((UiElement *)UiElement_FindById(&categoryPanel->base.elementStorage, 8))->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
            ((UiElement *)UiElement_FindById(&categoryPanel->base.elementStorage, 9))->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        }
        transitionStorage = gItemSelectCategoryPanelTransitionPreset;
        UiObj_ConfigureTransitions(categoryPanel, &transitionStorage);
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
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
#pragma opt_propagation reset

const CategoryPanelTransitionPairStorage gItemSelectCategoryPanelTransitionPreset = { { { 15, 0 }, { 65504, 0 }, { 6, 0 }, { 65504, 0 } } };
