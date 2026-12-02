#include "unit.h"

extern u32 Unit_PreviewEquipmentAbilityChange(Unit *unit, s32 proposedAbilityId);
extern void Unit_ClearEquipmentSlot(Unit *unit, u8 slotIndex, s32 updateEquippedCount);

s32 Unit_ClearEquipmentAbility(Unit *unit, s32 proposedAbilityId)
{
    u32 equipmentChangeMask;
    s32 i;
    if (unit == 0) {
        return 0;
    }
    equipmentChangeMask = Unit_PreviewEquipmentAbilityChange(unit, proposedAbilityId);
    i = 0;
    goto cond;
body:
    if (equipmentChangeMask & (1 << i)) {
        Unit_ClearEquipmentSlot(unit, i, 1);
    }
    i++;
cond:
    if (i < 5) goto body;
    unit->equippedPAbilityId = 0;
    return 1;
}
