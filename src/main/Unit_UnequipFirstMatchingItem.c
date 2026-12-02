#include "unit.h"
extern void Unit_ClearEquipmentSlot(void *unit, u32 slotIndex, s32 updateEquippedCount);
#pragma opt_strength_reduction off
void Unit_UnequipFirstMatchingItem(Unit *unit, u32 itemId)
{
    s32 i; u32 equippedItemId;
    if (unit == 0) return;
    if (itemId < 1) return;
    if (itemId > 0x19b) return;
    i = 0;
    goto cond;
body:
    equippedItemId = unit->equippedItemIds[i];
    if (equippedItemId == itemId) {
        Unit_ClearEquipmentSlot(unit, i & 0xff, 1);
        return;
    }
    i++;
cond:
    if (i < 5) goto body;
}
#pragma opt_strength_reduction reset
