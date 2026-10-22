#include "types.h"

extern void func_02008d34(u8 *p);

u16 func_ov013_02136ac0(void)
{
    u8 buf[6];
    u16 sum;
    s32 i;

    func_02008d34(buf);
    sum = 0;
    for (i = 0; i < 6; i++) {
        sum = sum + buf[i];
    }
    sum = sum + *(u32 *)0x27ffc3c;
    sum = sum * 13;
    return sum % 10 + 30;
}
