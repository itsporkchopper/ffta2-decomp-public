#include "types.h"

extern u32 gShopSubBgIconSlotAddresses[];
extern void SubBgChar_FreeAddress(u32 a, u32 b);

void Shop_ReleaseSubBgIconSlots(void)
{
    s32 i = 0;
    goto cond;
body:
    SubBgChar_FreeAddress(1, gShopSubBgIconSlotAddresses[i]);
    gShopSubBgIconSlotAddresses[i] = -1;
    i++;
cond:
    if (i < 3) goto body;
}
