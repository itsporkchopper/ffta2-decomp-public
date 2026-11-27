#include "types.h"

extern u8 gItemInfoRememberedDetailView[];
extern void ItemInfo_RequestDetailView(u32 a);

void ItemInfo_ShowEquipment(u32 equipmentSlot)
{
    ItemInfo_RequestDetailView(1);
    gItemInfoRememberedDetailView[0xc] = equipmentSlot;
    if ((s32)equipmentSlot >= 5) {
        gItemInfoRememberedDetailView[0xc] = 4;
    }
}
