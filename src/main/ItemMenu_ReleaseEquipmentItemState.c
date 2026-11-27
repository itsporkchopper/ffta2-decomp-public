#include "types.h"

extern u8 data_02132440[];
extern void ItemMenu_SetItemListingFlag(u32 a, s32 b);
extern void func_0210a534(u32 a, s32 b);

void ItemMenu_ReleaseEquipmentItemState(u32 a)
{
    u32 n = ((data_02132440[a] & 0x3f) - 1) & 0xff;
    data_02132440[a] = (data_02132440[a] & 0xc0) | (n & 0x3f);
    if (n != 0) return;
    if (data_02132440[a] & 0x40) {
        ItemMenu_SetItemListingFlag(a, 1);
        data_02132440[a] &= ~0x40;
    }
    if (data_02132440[a] & 0x80) {
        func_0210a534(a, 1);
        data_02132440[a] &= ~0x80;
    }
}
