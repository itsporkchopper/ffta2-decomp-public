#include "types.h"

extern void ItemSelect_SetItemFlags(void *p, u32 id, u32 mask, u32 set);

void ItemSelect_SetItemSelectable(u8 *selectorWindow, u32 id, s32 selectable)
{
    u8 *categoryTable = 0;
    if (selectorWindow == 0) return;
    if (selectorWindow[0x7c] == 0x13) categoryTable = selectorWindow + 0x374;
    if (categoryTable == 0) return;
    ItemSelect_SetItemFlags(categoryTable, id, 1, selectable == 0);
}
