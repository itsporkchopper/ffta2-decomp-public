#include "types.h"

extern u8 gItemMenuEquipmentItemState[];
extern void ItemMenu_SetItemListingFlag(u32 a, s32 b);
extern void ItemMenu_SetEquipmentRowIndicatorFlag(u32 a, s32 b);

void ItemMenu_ReleaseEquipmentItemState(u32 a)
{
    u32 n = ((gItemMenuEquipmentItemState[a] & 0x3f) - 1) & 0xff;
    gItemMenuEquipmentItemState[a] = (gItemMenuEquipmentItemState[a] & 0xc0) | (n & 0x3f);
    if (n != 0) return;
    if (gItemMenuEquipmentItemState[a] & 0x40) {
        ItemMenu_SetItemListingFlag(a, 1);
        gItemMenuEquipmentItemState[a] &= ~0x40;
    }
    if (gItemMenuEquipmentItemState[a] & 0x80) {
        ItemMenu_SetEquipmentRowIndicatorFlag(a, 1);
        gItemMenuEquipmentItemState[a] &= ~0x80;
    }
}
