#include "types.h"
extern void Unit_ClearEquipmentSlot(void *o, u32 i, s32 v);
void func_020f160c(void *o)
{
    s32 i;
    if (o == 0) return;
    i = 0;
    goto cond;
body:
    Unit_ClearEquipmentSlot(o, i & 0xff, 1);
    i++;
cond:
    if (i < 5) goto body;
}
