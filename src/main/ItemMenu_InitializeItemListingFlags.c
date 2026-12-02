#include "item_data.h"
extern void ItemMenu_SetItemListingFlag(u32, u32);

void ItemMenu_InitializeItemListingFlags(void)
{
    u32 i = 0;
    goto cond;
body:
    if (ItemData_GetRecord(i)->flags.bits.flag06 == 1) {
        ItemMenu_SetItemListingFlag((u16)i, 1);
    } else {
        ItemMenu_SetItemListingFlag((u16)i, 0);
    }
    i++;
cond:
    if ((s32)i < 0x19c) goto body;
}
