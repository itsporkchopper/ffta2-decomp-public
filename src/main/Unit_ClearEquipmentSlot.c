#include "unit.h"
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern u32 Unit_GetEquipmentSlotAbilityLossMask(void *unit, u32 slotIndex);
extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern void Inventory_DecrementEquippedCount(u32 itemId);
extern s32 Unit_ClearEquipmentAbility(Unit *unit, s32 proposedAbilityId);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
static inline s32 chk(Unit *unit, u32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }

u32 Unit_ClearEquipmentSlot(Unit *unit, u32 slotIndex, s32 flag)
{
    u16 originalEquipment[5];
    u32 itemId, r;
    s32 unitFlagsBits0And2And5Clear, unitFlagsBits0And2Clear;
    if (unit == 0) return 0;
    if (slotIndex >= 5) return 0;
    itemId = unit->equippedItemIds[slotIndex];
    if (itemId < 1 || itemId > 0x19b) return 0;
    MI_CpuCopy8(unit->equippedItemIds, originalEquipment, 10);
    r = Unit_GetEquipmentSlotAbilityLossMask(unit, slotIndex);
    unitFlagsBits0And2And5Clear = 0;
    unitFlagsBits0And2Clear = 0;
    if (!chk(unit, 1)) {
        if (!chk(unit, 4)) unitFlagsBits0And2Clear = 1;
    }
    if (unitFlagsBits0And2Clear) {
        if (!chk(unit, 0x20)) unitFlagsBits0And2And5Clear = 1;
    }
    if (unitFlagsBits0And2And5Clear && flag) Inventory_DecrementEquippedCount(itemId);
    unit->equippedItemIds[slotIndex] = 0;
    if (r & 1) unit->equippedRAbilityId = 0;
    if (r & 2) Unit_ClearEquipmentAbility(unit, 0);
    r = 0;
    flag = 0;
    goto cond;
body:
    if (originalEquipment[flag] != unit->equippedItemIds[flag]) r |= 1 << flag;
    flag++;
cond:
    if (flag < 5) goto body;
    return r;
}
