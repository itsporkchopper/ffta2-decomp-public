#include "types.h"
extern void Unit_ClearEquipmentSlot(void *o, u32 i, s32 v);
#pragma opt_strength_reduction off
void Unit_UnequipFirstMatchingItem(u8 *unit, u32 id)
{
    s32 i; u32 equippedItemId;
    if (unit == 0) return;
    if (id < 1) return;
    if (id > 0x19b) return;
    i = 0;
    goto cond;
body:
    equippedItemId = *(u16 *)(unit + 0x44 + i * 2);
    if (equippedItemId == id) {
        Unit_ClearEquipmentSlot(unit, i & 0xff, 1);
        return;
    }
    i++;
cond:
    if (i < 5) goto body;
}
#pragma opt_strength_reduction reset
