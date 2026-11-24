#include "types.h"

extern u32 func_020b87b0(s32 p);
extern void Unit_ClearEquipmentSlot(s32 p, u8 i, s32 one);

s32 func_020b8920(s32 p)
{
    u32 m;
    s32 i;
    if (p == 0) {
        return 0;
    }
    m = func_020b87b0(p);
    i = 0;
    goto cond;
body:
    if (m & (1 << i)) {
        Unit_ClearEquipmentSlot(p, i, 1);
    }
    i++;
cond:
    if (i < 5) goto body;
    *(u16 *)(p + 0x50) = 0;
    return 1;
}
