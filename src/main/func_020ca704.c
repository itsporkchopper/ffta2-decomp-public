#include "types.h"

extern void MI_CpuFill8(void *, s32, s32);

void func_020ca704(u8 *a)
{
    MI_CpuFill8(a, 0, 0x144);
    a[0x142] = 1;
}
