#include "types.h"

extern void func_02009594(void *, s32, s32);

void func_020ca704(u8 *a)
{
    func_02009594(a, 0, 0x144);
    a[0x142] = 1;
}
