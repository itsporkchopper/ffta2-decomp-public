#include "types.h"
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 Unit_GetEquipmentSlotAbilityLossMask(void *o, u32 i);
extern u32 Unit_GetProperty(void *o, u32 i);
extern void Inventory_DecrementEquippedCount(u32 id);
extern void Unit_ClearEquipmentAbility(void *o, u32 v);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
static inline s32 chk(u8 *unit, u32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }

u32 Unit_ClearEquipmentSlot(u8 *unit, u32 slotIndex, s32 flag)
{
    u16 originalEquipment[5];
    u32 id, r;
    s32 a, b;
    if (unit == 0) return 0;
    if (slotIndex >= 5) return 0;
    id = *(u16 *)(unit + slotIndex * 2 + 0x44);
    if (id < 1 || id > 0x19b) return 0;
    MI_CpuCopy8(unit + 0x44, originalEquipment, 10);
    r = Unit_GetEquipmentSlotAbilityLossMask(unit, slotIndex);
    a = 0;
    b = 0;
    if (!chk(unit, 1)) {
        if (!chk(unit, 4)) b = 1;
    }
    if (b) {
        if (!chk(unit, 0x20)) a = 1;
    }
    if (a && flag) Inventory_DecrementEquippedCount(id);
    *(u16 *)(unit + slotIndex * 2 + 0x44) = 0;
    if (r & 1) *(u16 *)(unit + 0x4e) = 0;
    if (r & 2) Unit_ClearEquipmentAbility(unit, 0);
    r = 0;
    flag = 0;
    goto cond;
body:
    if (originalEquipment[flag] != *(u16 *)(unit + flag * 2 + 0x44)) r |= 1 << flag;
    flag++;
cond:
    if (flag < 5) goto body;
    return r;
}
