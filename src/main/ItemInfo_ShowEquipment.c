#include "types.h"

extern u8 data_0211e87c[];
extern void ItemInfo_RequestDetailView(u32 a);

void ItemInfo_ShowEquipment(u32 equipmentSlot)
{
    ItemInfo_RequestDetailView(1);
    data_0211e87c[0xc] = equipmentSlot;
    if ((s32)equipmentSlot >= 5) {
        data_0211e87c[0xc] = 4;
    }
}
