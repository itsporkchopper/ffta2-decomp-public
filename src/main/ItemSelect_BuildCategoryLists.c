#pragma opt_loop_invariants off
#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off

typedef struct { u8 a, b; } ItemSelectCategoryIdPair;
typedef struct { ItemSelectCategoryIdPair p[4]; } ItemSelectCategoryOrder;

typedef struct {
    u8 categoryId;
    u8 selectionOffset;
    u16 itemCount;
    u16 firstVisibleIndex;
    u16 selectedIndex;
    u16 *itemIds;
    u8 *itemFlags;
} ItemSelectBuiltCategoryRecordView;

typedef struct {
    u16 categoryCount;
    u16 selectedCategoryIndex;
    ItemSelectBuiltCategoryRecordView categories[1];
} ItemSelectBuiltCategoryTablePrefixView;

typedef struct { u16 categoryId, firstVisibleIndex, preferredItemId, selectionOffset; } ItemSelectSavedCategorySelectionView;

typedef struct {
    u16 preferredCategoryId;
    u16 preferredCategoryIndex;
    u16 categoryStateCount;
    ItemSelectSavedCategorySelectionView categoryStates[1];
} ItemSelectSavedCategoryStatePrefixView;

extern const ItemSelectCategoryOrder gItemSelectCategoryOrder;
extern u32 ItemSelect_CollectOwnedItemsByCategory(u32 categoryId, u16 *itemIdsOut, u32 maximumCount);
extern void ItemMenu_SortItemIds(void *itemIds, u32 itemCount);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);

void ItemSelect_BuildCategoryLists(ItemSelectBuiltCategoryTablePrefixView *categoryListsOut, s32 unused, u16 *itemIdBuffer, u8 *itemFlagBuffer, ItemSelectSavedCategoryStatePrefixView *savedStateInput)
{
    ItemSelectCategoryOrder categoryOrder;
    ItemSelectSavedCategoryStatePrefixView *savedSelectionState = savedStateInput;
    ItemSelectBuiltCategoryTablePrefixView *categoryLists = categoryListsOut;
    u32 categoryIndex;
    u32 categoryMask;
    u32 collectedItemCount;
    u32 itemBufferOffset;
    u32 categoryId;
    u16 *categoryItemIds;
    ItemSelectBuiltCategoryRecordView *categoryList;
    u32 itemIndex;
    ItemSelectSavedCategorySelectionView *savedCategoryStates;
    s32 savedCategoryIndex;
    u32 preferredItemId;
    ItemSelectSavedCategorySelectionView *savedCategoryState;
    u32 preferredCategoryIndex;

    categoryOrder = gItemSelectCategoryOrder;
    itemBufferOffset = 0;
    categoryLists->categoryCount = 0;
    categoryLists->selectedCategoryIndex = 0;
    categoryIndex = 0;
    categoryMask = *(u16 *)((u8 *)savedSelectionState + 0x86);
    goto c1;
b1:
    if (categoryMask != 0) {
        if (!(categoryMask & (1 << ((u8 *)&categoryOrder)[categoryIndex]))) goto next;
    }
    categoryId = ((u8 *)&categoryOrder)[categoryIndex];
    categoryItemIds = itemIdBuffer + itemBufferOffset;
    collectedItemCount = ItemSelect_CollectOwnedItemsByCategory(categoryId, categoryItemIds, (u16)(0xcc - itemBufferOffset));
    if (categoryMask == 0 && collectedItemCount == 0) goto next;
    categoryList = &categoryLists->categories[categoryLists->categoryCount];
    categoryList->categoryId = categoryId;
    categoryList->itemCount = collectedItemCount;
    categoryList->firstVisibleIndex = 0;
    categoryList->selectedIndex = 0;
    categoryList->itemIds = categoryItemIds;
    categoryList->itemFlags = itemFlagBuffer + itemBufferOffset;
    if (collectedItemCount != 0) {
        ItemMenu_SortItemIds(categoryList->itemIds, (u8)collectedItemCount);
        MI_CpuFill8(categoryList->itemFlags, 0, collectedItemCount);
        itemBufferOffset += collectedItemCount;
    }
    categoryLists->categoryCount++;
next:
    categoryIndex++;
c1:
    if (categoryIndex < 8) goto b1;
    preferredCategoryIndex = savedSelectionState->preferredCategoryIndex;
    categoryLists->selectedCategoryIndex = preferredCategoryIndex;
    if (preferredCategoryIndex >= categoryLists->categoryCount) {
        categoryLists->selectedCategoryIndex = (u8)(categoryLists->categoryCount - 1);
    }
    categoryIndex = 0;
    goto c2;
b2:
    if (savedSelectionState->preferredCategoryId == categoryLists->categories[categoryIndex].categoryId) {
        categoryLists->selectedCategoryIndex = (u8)categoryIndex;
        goto d2;
    }
    categoryIndex++;
c2:
    if ((s32)categoryIndex < ((volatile ItemSelectBuiltCategoryTablePrefixView *)categoryLists)->categoryCount) goto b2;
d2:
    categoryIndex = 0;
    goto c3;
b3:
    categoryList = &categoryLists->categories[categoryIndex];
    savedCategoryIndex = 0;
    savedCategoryStates = savedSelectionState->categoryStates;
    goto c4;
b4:
    savedCategoryState = &savedCategoryStates[savedCategoryIndex];
    if (categoryList->categoryId == savedCategoryState->categoryId) {
        categoryList->firstVisibleIndex = savedCategoryState->firstVisibleIndex;
        categoryList->selectionOffset = savedCategoryState->selectionOffset;
        categoryList->selectedIndex = savedCategoryState->firstVisibleIndex + savedCategoryState->selectionOffset;
        { u16 itemCount = categoryList->itemCount; if (categoryList->selectedIndex >= itemCount) categoryList->selectedIndex = itemCount - 1; }
        preferredItemId = savedCategoryState->preferredItemId;
        if (preferredItemId != 0) {
            itemIndex = 0;
            goto c5;
b5:
            if (preferredItemId == categoryList->itemIds[itemIndex]) {
                categoryList->selectedIndex = itemIndex;
                categoryList->selectionOffset = 0xff;
                goto n4;
            }
            itemIndex = (u16)(itemIndex + 1);
c5:
            if (itemIndex < categoryList->itemCount) goto b5;
        }
    }
n4:
    savedCategoryIndex++;
c4:
    if (savedCategoryIndex < savedSelectionState->categoryStateCount) goto b4;
    categoryIndex++;
c3:
    if ((s32)categoryIndex < categoryLists->categoryCount) goto b3;
}

const ItemSelectCategoryOrder gItemSelectCategoryOrder = { { { 1, 2 }, { 3, 4 }, { 5, 6 }, { 7, 8 } } };
