#include "types.h"
extern void Unit_ClearEquipmentSlot(void *o, u32 i, s32 v);
#pragma opt_strength_reduction off
void func_020f1644(u8 *o, u32 id)
{
    s32 i; u32 t;
    if (o == 0) return;
    if (id < 1) return;
    if (id > 0x19b) return;
    i = 0;
    goto cond;
body:
    t = *(u16 *)(o + 0x44 + i * 2);
    if (t == id) {
        Unit_ClearEquipmentSlot(o, i & 0xff, 1);
        return;
    }
    i++;
cond:
    if (i < 5) goto body;
}
#pragma opt_strength_reduction reset
