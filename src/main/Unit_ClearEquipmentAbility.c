#include "types.h"

extern u32 Unit_PreviewEquipmentAbilityChange(s32 p);
extern void Unit_ClearEquipmentSlot(s32 p, u8 i, s32 one);

s32 Unit_ClearEquipmentAbility(s32 unit)
{
    u32 equipmentChangeMask;
    s32 i;
    if (unit == 0) {
        return 0;
    }
    equipmentChangeMask = Unit_PreviewEquipmentAbilityChange(unit);
    i = 0;
    goto cond;
body:
    if (equipmentChangeMask & (1 << i)) {
        Unit_ClearEquipmentSlot(unit, i, 1);
    }
    i++;
cond:
    if (i < 5) goto body;
    *(u16 *)(unit + 0x50) = 0;
    return 1;
}
