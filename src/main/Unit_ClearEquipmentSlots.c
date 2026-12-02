#include "types.h"
extern void Unit_ClearEquipmentSlot(void *unit, u32 i, s32 flag);
void Unit_ClearEquipmentSlots(void *unit)
{
    s32 i;
    if (unit == 0) return;
    i = 0;
    goto cond;
body:
    Unit_ClearEquipmentSlot(unit, i & 0xff, 1);
    i++;
cond:
    if (i < 5) goto body;
}
