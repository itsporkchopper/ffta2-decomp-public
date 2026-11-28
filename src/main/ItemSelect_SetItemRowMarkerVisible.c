#include "types.h"

extern void ItemSelect_SetItemFlags(void *categoryTable, u32 itemId, u32 flagMask, u32 setFlags);

void ItemSelect_SetItemRowMarkerVisible(u8 *itemSelectWindow, u32 itemId, u32 visible)
{
    u8 *categoryTable = 0;
    if (itemSelectWindow == 0) return;
    if (itemSelectWindow[0x7c] == 0x13) categoryTable = itemSelectWindow + 0x374;
    if (categoryTable == 0) return;
    ItemSelect_SetItemFlags(categoryTable, itemId, 2, visible);
}
