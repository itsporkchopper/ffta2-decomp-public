#include "types.h"

typedef struct { u8 pad[0x24]; u8 lo : 6; u8 f : 1; } E;
extern E *ItemData_GetRecord(u32);
extern void ItemMenu_SetItemListingFlag(u32, u32);

void ItemMenu_InitializeItemListingFlags(void)
{
    u32 i = 0;
    goto cond;
body:
    if (ItemData_GetRecord(i)->f == 1) {
        ItemMenu_SetItemListingFlag((u16)i, 1);
    } else {
        ItemMenu_SetItemListingFlag((u16)i, 0);
    }
    i++;
cond:
    if ((s32)i < 0x19c) goto body;
}
