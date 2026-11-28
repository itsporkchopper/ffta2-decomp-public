#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off

typedef struct {
    u32 f0;
    u32 f4;
    u32 pad : 22;
    u32 visible : 1;
} ItemSelectCategoryTabVisibilityPrefixView;

typedef struct {
    u8 pad[0x24];
    u8 layoutData[0x1a5];
    u8 selectedIndex;
    u8 categoryCount;
    u8 categoryIds[8];
} ItemSelectCategoryPanelSelectionPrefixView;

extern ItemSelectCategoryTabVisibilityPrefixView *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 z);
extern const u8 gItemSelectFirstSelectedTabElementId[];
extern const u8 gItemSelectCategoryTabElementIdTail[];

void ItemSelect_SetCategorySelection(ItemSelectCategoryPanelSelectionPrefixView *categoryPanel, u32 selectedIndex)
{
    s32 hiddenTabCount;
    s32 tabIndex;

    if (categoryPanel == 0) return;
    if (selectedIndex >= categoryPanel->categoryCount) return;
    categoryPanel->selectedIndex = selectedIndex;
    UiText_SetMessage(UiElement_FindById(categoryPanel->layoutData, 0x26), (u16)(categoryPanel->categoryIds[categoryPanel->selectedIndex] + 0x46b4), 0);
    tabIndex = 0;
    hiddenTabCount = 8 - categoryPanel->categoryCount;
    goto cond;
body:
    {
        s32 tableOffset = (tabIndex + hiddenTabCount) * 6;
        ItemSelectCategoryTabVisibilityPrefixView *tabImage;
        tabImage = UiElement_FindById(categoryPanel->layoutData, *(const u16 *)(gItemSelectFirstSelectedTabElementId + tableOffset));
        tabImage->visible = tabIndex == selectedIndex;
        tabImage = UiElement_FindById(categoryPanel->layoutData, *(const u16 *)(gItemSelectCategoryTabElementIdTail + tableOffset));
        tabImage->visible = tabIndex == selectedIndex ? 0 : (tabIndex = tabIndex, 1);
    }
    tabIndex++;
cond:
    if (tabIndex < categoryPanel->categoryCount) goto body;
}
