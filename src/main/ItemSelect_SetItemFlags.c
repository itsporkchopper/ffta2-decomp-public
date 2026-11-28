#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct {
    u16 f0;
    u16 itemCount;
    u32 pad;
    u16 *itemIds;
    u8 *itemFlags;
} ItemSelectionCategoryRecordView;

typedef struct {
    u16 categoryCount;
    u16 pad;
    ItemSelectionCategoryRecordView categories[1];
} ItemSelectionCategoryTablePrefixView;

void ItemSelect_SetItemFlags(ItemSelectionCategoryTablePrefixView *categoryTable, u32 itemId, u32 mask, u32 set)
{
    s32 itemIndex;
    s32 z;
    u32 listedItemId;
    ItemSelectionCategoryRecordView *categories;
    ItemSelectionCategoryRecordView *category;
    s32 categoryIndex;

    if (categoryTable == 0) return;
    categories = categoryTable->categories;
    z = 0;
    categoryIndex = z;
    goto c1;
b1:
    itemIndex = z;
    category = &categories[categoryIndex];
    goto c2;
b2:
    listedItemId = category->itemIds[itemIndex];
    if (listedItemId == itemId) {
        if (set != 0) {
            category->itemFlags[itemIndex] |= mask;
        } else {
            category->itemFlags[itemIndex] &= ~mask;
        }
        return;
    }
    itemIndex++;
c2:
    if (itemIndex < ((volatile ItemSelectionCategoryRecordView *)category)->itemCount) goto b2;
    categoryIndex++;
c1:
    if (categoryIndex < ((volatile ItemSelectionCategoryTablePrefixView *)categoryTable)->categoryCount) goto b1;
}
